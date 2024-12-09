#include "decl.h"

#include <string.h>

#include "assemhelper.h"
#include "expr.h"
#include "helper.h"
#include "print.h"
#include "scope.h"
#include "type.h"

extern struct scope *scope_top;
extern int funcexit;
int localcounter;

struct decl *decl_create(char *name,
                         struct type *type,
                         struct expr *value,
                         struct stmt *code,
                         struct decl *next) {
    struct decl *d = malloc(sizeof(*d));
    d->name = name;
    d->type = type;
    d->value = value;
    d->code = code;
    d->next = next;
    d->localvars = 0;
    return d;
}

void decl_print_resolution(struct decl *d) {
    if (scope_level() == 1) {
        fprintf(stderr, "%s resolves to global %s\n", d->name, d->name);
    } else {
        fprintf(stderr, "%s resolves to local %d\n", d->name, d->symbol->which);
    }
}

void decl_resolve(struct decl *d, unsigned int *errors) {
    if (scope_top == NULL) {
        scope_enter();
    }

    if (d == NULL) {
        return;
    }

    symbol_t kind;

    if (scope_level() == 1) {
        kind = SYMBOL_GLOBAL;
    } else {
        kind = SYMBOL_LOCAL;
    }

    d->symbol = symbol_create(kind, d->type, d->name);

    expr_resolve(d->value, errors);

    if (d->type->kind != TYPE_FUNCTION) {
        if (scope_lookup_current(d->name)) {
            fprintf(stderr, "resolve error: %s is already defined in this scope\n", d->name);
            (*errors)++;
        } else {
            scope_bind(d->name, d->symbol);
            decl_print_resolution(d);
        }
    } else {
        struct symbol *f = scope_lookup_current(d->name);
        if (f != NULL) {
            if (f->type->params) {
                if (!param_list_cmp(f->type->params, d->type->params)) {
                    // AST doesn't differentiate prototype from function and code information is lost in symbol table
                    // meaning repopulating symbol table entry with code isn't possible
                    fprintf(stderr, "resolve error: function %s is already defined in this scope\n", d->name);
                    (*errors)++;
                } else {
                    scope_bind(d->name, d->symbol);
                    decl_print_resolution(d);
                }
            } else {
                scope_bind(d->name, d->symbol);
                decl_print_resolution(d);
            }
        } else {
            scope_bind(d->name, d->symbol);
            decl_print_resolution(d);
        }

        localcounter = 0;
        scope_enter();
        param_list_resolve(d->type->params, errors);
        stmt_resolve(d->code, errors);
        scope_exit();
        d->localvars = localcounter;
    }
    decl_resolve(d->next, errors);
}

void decl_typecheck(struct decl *d, unsigned int *errors) {
    if (!d)
        return;
    if (d->value) {
        struct type *t;
        t = expr_typecheck(d->value, errors);
        if (d->type->kind == TYPE_ARRAY) {
            if (t->kind != TYPE_ARRAY) {
                printf("typecheck error: mismatch between assigned value ");
                type_print(t);
                printf(" (");
                decl_print(d);
                printf(") and initialization ");
                type_print(d->symbol->type);
                printf(" (");
                printf(") \n");
                (*errors)++;
            }
        } else if (!type_equals(t, d->type)) {
            printf("typecheck error: mismatch between assigned value ");
            type_print(t);
            printf(" (");
            decl_print(d);
            printf(") and initialization ");
            type_print(d->symbol->type);
            printf(" (");
            printf(") \n");
            (*errors)++;
        }
    }
    if (d->code) {
        if (d->symbol) {
            if (!type_equals(d->symbol->type->subtype, d->type->subtype)) {
                printf("typecheck error: Function return type  ");
                type_print(d->type->subtype);
                printf(" (");
                decl_print(d);
                printf(") should match protoype return type\n ");
                type_print(d->symbol->type->subtype);
                printf(" (");
                printf(") \n");
                (*errors)++;
            }
        }
        stmt_typecheck(d->code, d, errors);
    }

    decl_typecheck(d->next, errors);
}

void decl_codegen(struct decl *d)  // WRONG
{
    if (!d)
        return;
    switch (d->symbol->kind) {
        case SYMBOL_LOCAL:
            switch (d->type->kind) {
                case TYPE_STRING:
                    if (d->value->string_literal) {
                        instruction_write(".data\n%s: \n",
                                          data_name(d->value->reg));
                        instruction_write(".string \"%s\"\n",
                                          d->value->string_literal);

                        instruction_write(".text\n");
                        instruction_write("  MOVQ $%s, %s\n",
                                          data_name(d->value->reg),
                                          symbol_codegen(d->symbol));
                    } else {
                        instruction_write("  MOVQ $%s, %s\n",
                                          symbol_codegen(scope_lookup(d->value->name)),
                                          symbol_codegen(d->symbol));
                        /*instruction_write("  MOVQ %s, %s\n",
                                          scratch_name(e->left->reg),
                                          symbol_codegen(scope_lookup(e->left->name)));
                    */}

                    break;
                default:
                    if (d->value) {
                        expr_codegen(d->value);
                        instruction_write("  MOVQ %s, %s\n",
                                          scratch_name(d->value->reg),
                                          symbol_codegen(d->symbol));
                        scratch_free(d->value->reg);
                    }
                    break;
            }
            break;
        case SYMBOL_GLOBAL:
            switch (d->type->kind) {
                case TYPE_STRING:
                    data_write(".data\n%s:\n\t.string\t\"%s\"\n.text\n", d->name, d->value->string_literal);
                    break;
                case TYPE_CHARACTER:
                    data_write(".data\n%s:\n\t.byte\t%u\n.text\n", d->name, d->value->char_literal);
                    break;
                case TYPE_ARRAY:
                    instruction_write(".global %s\n.data\n%s: \n",
                                      d->name, d->name);
                    struct expr *e = d->value;
                    if (e) {
                        if (d->type->subtype->kind != TYPE_INTEGER) {
                            printf("array not implemented");
                            exit(1);
                        }
                        instruction_write(".quad ");
                        instruction_write("%d", e->left->integer_literal);
                        while (e->right) {
                            e = e->right;
                            instruction_write(", %d", e->integer_literal);
                        }
                        instruction_write("\n");
                    }
                    instruction_write(".text\n");
                    break;
                case TYPE_FUNCTION:
                    instruction_write(".global %s\n%s: \n", d->name, d->name);
                    instruction_write("  PUSHQ %%rbp\n");
                    instruction_write("  MOVQ %%rsp, %%rbp\n");
                    param_list_codegen(d->type->params);
                    instruction_write("  SUBQ $%d, %%rsp\n", (d->localvars) * 8);
                    instruction_write("  PUSHQ %%rbx\n");
                    instruction_write("  PUSHQ %%r12\n");
                    instruction_write("  PUSHQ %%r13\n");
                    instruction_write("  PUSHQ %%r14\n");
                    instruction_write("  PUSHQ %%r15\n");
                    funcexit = label_create();
                    stmt_codegen(d->code);
                    instruction_write("%s: \n", label_name(funcexit));
                    instruction_write("  POPQ %%r15\n");
                    instruction_write("  POPQ %%r14\n");
                    instruction_write("  POPQ %%r13\n");
                    instruction_write("  POPQ %%r12\n");
                    instruction_write("  POPQ %%rbx\n");
                    instruction_write("  MOVQ %%rbp, %%rsp\n");
                    instruction_write("  POPQ %%rbp\n");
                    instruction_write("  RET\n");
                    break;
                default:
                    if (d->value) {
                        if (d->type->kind == TYPE_CHARACTER) {
                            instruction_write(".data\n%s: .quad %c", d->name, d->value->char_literal);
                        } else {
                            instruction_write(".data\n%s: .quad %d", d->name, d->value->integer_literal);
                        }
                        instruction_write("\n.text\n");
                    }
                    break;
            }
        default:
            break;
    }
    decl_codegen(d->next);
}

char *decl_2dot(struct decl *d, struct dot_node_counter *counter, bool compact) {
    char buffer[256], fields[128];
    char *target, *node;

    if (d == NULL) return NULL;

    node = (char *)malloc(10);
    sprintf(node, "decl_%04d", counter->decl++);

    fields[0] = 0;
    if ((target = type_2dot(d->type, counter, compact)) != NULL) {
        printf("  %s:type -> %s [color=1]\n", node, target);
        strcat(fields, "<type>type|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<type>type|");
    }
    if ((target = expr_2dot(d->value, counter, compact)) != NULL) {
        printf("  %s:value -> %s [color=1]\n", node, target);
        strcat(fields, "<value>value|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<value>value|");
    }
    if ((target = stmt_2dot(d->code, counter, compact)) != NULL) {
        printf("  %s:code -> %s [color=1]\n", node, target);
        strcat(fields, "<code>code|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<code>code|");
    }
    if ((target = symbol_2dot(d->symbol, counter, compact)) != NULL) {
        printf("  %s:symbol -> %s [color=1]\n", node, target);
        strcat(fields, "<symbol>symbol|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<symbol>symbol|");
    }
    if ((target = decl_2dot(d->next, counter, compact)) != NULL) {
        printf("  %s:next -> %s [color=1]\n", node, target);
        strcat(fields, "<next>next|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<next>next|");
    }
    if (strlen(fields) > 0) fields[strlen(fields)-1] = 0;

    sprintf(buffer,
            "  %s [shape=record label=\"{DECL \\\"%s\\\" | {%s}}\" color=1];\n",
            node, d->name, fields);
    printf("%s", buffer);

    return node;
}
