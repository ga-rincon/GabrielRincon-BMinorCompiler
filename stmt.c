#include "stmt.h"

#include <string.h>

#include "assemhelper.h"
#include "decl.h"
#include "expr.h"
#include "helper.h"
#include "print.h"
#include "scope.h"

int funcexit;

void stmt_print_stmt_type(struct type *);

struct stmt *stmt_create(stmt_t kind,
                         struct decl *decl,
                         struct expr *init_expr,
                         struct expr *expr,
                         struct expr *next_expr,
                         struct stmt *body,
                         struct stmt *else_body,
                         struct stmt *next) {
    struct stmt *s = malloc(sizeof(*s));
    s->kind = kind;
    s->decl = decl;
    s->init_expr = init_expr;
    s->expr = expr;
    s->next_expr = next_expr;
    s->body = body;
    s->else_body = else_body;
    s->next = next;
    return s;
}

void stmt_resolve(struct stmt *s, unsigned int *errors) {
    if (s == NULL) {
        return;
    }

    switch (s->kind) {
        case STMT_DECL:
            decl_resolve(s->decl, errors);
            break;
        case STMT_EXPR:
            expr_resolve(s->expr, errors);
            break;
        case STMT_IF:
        case STMT_IF_ELSE:
            expr_resolve(s->expr, errors);
            stmt_resolve(s->body, errors);
            stmt_resolve(s->else_body, errors);
            break;
        case STMT_FOR:
            expr_resolve(s->init_expr, errors);
            expr_resolve(s->expr, errors);
            expr_resolve(s->next_expr, errors);
            stmt_resolve(s->body, errors);
            break;
        case STMT_PRINT:
            expr_resolve(s->expr, errors);
            break;
        case STMT_RETURN:
            expr_resolve(s->expr, errors);
            break;
        case STMT_BLOCK:
            stmt_resolve(s->body, errors);
            break;
    }

    stmt_resolve(s->next, errors);
}

void stmt_typecheck(struct stmt *s, struct decl *d, unsigned int *errors) {
    if (!s) return;
    struct type *t;
    struct type *retype;
    switch (s->kind) {
        case STMT_EXPR:
            t = expr_typecheck(s->expr, errors);
            type_delete(t);
            break;
        case STMT_IF:
        case STMT_IF_ELSE:
            t = expr_typecheck(s->expr, errors);
            if (t->kind != TYPE_BOOLEAN) {
                printf("typecheck error: condition should be boolean. currently is ");
                type_print(t);
                printf(" (");
                printf(") \n");
                (*errors)++;
            }
            type_delete(t);
            stmt_typecheck(s->body, d, errors);
            stmt_typecheck(s->else_body, d, errors);
            break;
        case STMT_DECL:
            decl_typecheck(s->decl, errors);
            break;
        case STMT_FOR:
            if (s->init_expr) {
                t = expr_typecheck(s->init_expr, errors);
                type_delete(t);
            }

            if (s->expr) {
                t = expr_typecheck(s->expr, errors);
                if (t->kind != TYPE_BOOLEAN) {
                    printf("typecheck error: condition should be boolean. currently is ");
                    type_print(t);
                    printf(" (");
                    printf(") \n");
                    (*errors)++;
                }
                type_delete(t);
            }

            if (s->next_expr) {
                t = expr_typecheck(s->next_expr, errors);
                type_delete(t);
            }

            stmt_typecheck(s->body, d, errors);
            break;
        case STMT_PRINT:
            t = expr_typecheck(s->expr, errors);
            type_delete(t);
            break;
        case STMT_RETURN:
            retype = expr_typecheck(s->expr, errors);
            if (retype == NULL)
                retype = type_create(TYPE_VOID, NULL, NULL, NULL);
            if (!type_equals(retype, d->symbol->type->subtype)) {
                printf("typecheck error: return type must match function return. Return Type is ");
                type_print(retype);
                printf(" (");
                printf(") \n");
                (*errors)++;
            }
            t = expr_typecheck(s->expr, errors);
            type_delete(t);
            break;
        case STMT_BLOCK:
            stmt_typecheck(s->body, d, errors);
    }

    stmt_typecheck(s->next, d, errors);
}

void stmt_codegen(struct stmt *s) {
    if (!s) return;
    int elsecase, exitcase, loopcase;
    struct expr *e;

    switch (s->kind) {
        case STMT_EXPR:
            expr_codegen(s->expr);
            scratch_free(s->expr->reg);
            break;
        case STMT_IF:
        case STMT_IF_ELSE:
            elsecase = label_create();
            exitcase = label_create();
            expr_codegen(s->expr);
            instruction_write("  CMP $0, %s\n",
                              scratch_name(s->expr->reg));
            scratch_free(s->expr->reg);
            instruction_write("  JE %s\n",
                              label_name(elsecase));

            stmt_codegen(s->body);
            instruction_write("  JMP %s\n",
                              label_name(exitcase));

            instruction_write("%s: \n",
                              label_name(elsecase));
            stmt_codegen(s->else_body);
            instruction_write("%s: \n",
                              label_name(exitcase));
            break;
        case STMT_DECL:
            decl_codegen(s->decl);
            break;
        case STMT_FOR:
            loopcase = label_create();
            exitcase = label_create();
            if (s->init_expr) {
                expr_codegen(s->init_expr);
                scratch_free(s->init_expr->reg);
            }

            instruction_write("%s: \n",
                              label_name(loopcase));
            if (s->expr) {
                expr_codegen(s->expr);
                instruction_write("  CMP $0, %s\n",
                                  scratch_name(s->expr->reg));
                scratch_free(s->expr->reg);
                instruction_write("  JE %s\n",
                                  label_name(exitcase));
            }

            stmt_codegen(s->body);
            if (s->next_expr) {
                expr_codegen(s->next_expr);
                scratch_free(s->next_expr->reg);
            }
            instruction_write("  JMP %s\n",
                              label_name(loopcase));
            instruction_write("%s: \n",
                              label_name(exitcase));
            break;
        case STMT_PRINT:  // TODO implement
            e = s->expr;
            while (e) {
                expr_codegen(e->left);
                if (e->left->kind == EXPR_NAME) {
                    if (e->left->symbol->kind == SYMBOL_GLOBAL && e->left->symbol->type->kind == TYPE_STRING) {
                        instruction_write("  MOVQ $%s, %%rdi\n",
                                          symbol_codegen(e->left->symbol));
                        instruction_write("  CALL print_string\n");
                    } else {
                        instruction_write("  MOVQ %s, %%rdi\n",
                                          scratch_name(e->left->reg));
                        stmt_print_stmt_type(e->left->symbol->type);
                    }
                } else if (e->left->kind == EXPR_STRING_LITERAL) {
                    instruction_write("  MOVQ %s, %%rdi\n",
                                      scratch_name(e->left->reg));
                    stmt_print_stmt_expr(e->left);
                } else {
                    instruction_write("  MOVQ %s, %%rdi\n",
                                      scratch_name(e->left->reg));
                    stmt_print_stmt_expr(e->left);
                }
                scratch_free(e->left->reg);
                e = e->right;
            }
            break;
        case STMT_RETURN:
            expr_codegen(s->expr);
            instruction_write("  MOVQ %s, %%rax\n",
                              scratch_name(s->expr->reg));
            instruction_write("  JMP %s\n",
                              label_name(funcexit));
            scratch_free(s->expr->reg);
        case STMT_BLOCK:
            stmt_codegen(s->body);
            break;
    }
    stmt_codegen(s->next);
}

char *stmt_2dot(struct stmt *s, struct dot_node_counter *counter, bool compact) {
    char buffer[256], fields[128];
    char *target, *node;

    if (s == NULL) return NULL;

    node = (char *)malloc(10);
    sprintf(node, "stmt_%04d", counter->stmt++);

    fields[0] = 0;
    if ((target = decl_2dot(s->decl, counter, compact)) != NULL) {
        printf("  %s:decl -> %s [color=5]\n", node, target);
        strcat(fields, "<decl>decl|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<decl>decl|");
    }
    if ((target = expr_2dot(s->init_expr, counter, compact)) != NULL) {
        printf("  %s:init_expr -> %s [color=5]\n", node, target);
        strcat(fields, "<init_expr>init_expr|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<init_expr>init_expr|");
    }
    if ((target = expr_2dot(s->expr, counter, compact)) != NULL) {
        printf("  %s:expr -> %s [color=5]\n", node, target);
        strcat(fields, "<expr>expr|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<expr>expr|");
    }
    if ((target = expr_2dot(s->next_expr, counter, compact)) != NULL) {
        printf("  %s:next_expr -> %s [color=5]\n", node, target);
        strcat(fields, "<next_expr>next_expr|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<next_expr>next_expr|");
    }
    if ((target = stmt_2dot(s->body, counter, compact)) != NULL) {
        printf("  %s:body -> %s [color=5]\n", node, target);
        strcat(fields, "<body>body|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<body>body|");
    }
    if ((target = stmt_2dot(s->else_body, counter, compact)) != NULL) {
        printf("  %s:else_body -> %s [color=5]\n", node, target);
        strcat(fields, "<else_body>else_body|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<else_body>else_body|");
    }
    if ((target = stmt_2dot(s->next, counter, compact)) != NULL) {
        printf("  %s:next -> %s [color=5]\n", node, target);
        strcat(fields, "<next>next|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<next>next|");
    }
    if (strlen(fields) > 0) fields[strlen(fields)-1] = 0;

    sprintf(buffer,
            "  %s [shape=record label=\"{%s | {%s}}\" color=5];\n",
            node, STMT_LABEL[s->kind], fields

    );
    printf("%s", buffer);

    return node;
}

void stmt_print_stmt_type(struct type *t) {
    switch (t->kind) {
        case TYPE_BOOLEAN:
            instruction_write("  CALL print_boolean\n");
            break;
        case TYPE_CHARACTER:
            instruction_write("  CALL print_character\n");
            break;
        case TYPE_INTEGER:
            instruction_write("  CALL print_integer\n");
            break;
        case TYPE_STRING:
            instruction_write("  CALL print_string\n");
            break;
        case TYPE_ARRAY:
        case TYPE_FUNCTION:
            stmt_print_stmt_type(t->subtype);
        default:
            break;
    }
}

void stmt_print_stmt_expr(struct expr *e) {
    switch (e->kind) {
        case EXPR_ADD:
        case EXPR_SUB:
        case EXPR_MUL:
        case EXPR_DIV:
        case EXPR_EXP:
        case EXPR_MOD:
        case EXPR_INCR:
        case EXPR_DECR:
        case EXPR_INTEGER_LITERAL:
            instruction_write("  CALL print_integer\n");
            break;
        case EXPR_BOOLEAN_LITERAL:
        case EXPR_AND:
        case EXPR_OR:
        case EXPR_NOT:
        case EXPR_LT:
        case EXPR_GT:
        case EXPR_LTE:
        case EXPR_GTE:
        case EXPR_EQ:
        case EXPR_NEQ:
            instruction_write("  CALL print_boolean\n");
            break;
        case EXPR_CHAR_LITERAL:
            instruction_write("  CALL print_character\n");
            break;
        case EXPR_STRING_LITERAL:
            instruction_write("  CALL print_string\n");
            break;
        case EXPR_NAME:
            stmt_print_stmt_type(e->symbol->type);
            break;
        case EXPR_ASSIGN:
        case EXPR_CALL:
            stmt_print_stmt_expr(e->left);
            break;
        case EXPR_ARG:
            break;  // Invalid?
        case EXPR_SUBSCRIPT:
            break;  // Because there is no test case
        case EXPR_ARR:
            break;  // Because there is no test case
        case EXPR_ARRDEREF:
            break;  // Because there is no test case
    }
}
