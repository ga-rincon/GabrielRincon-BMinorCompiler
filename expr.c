#include "expr.h"

#include <string.h>

#include "assemhelper.h"
#include "helper.h"
#include "print.h"
#include "scope.h"

struct expr *expr_create(expr_t kind,
                         struct expr *left,
                         struct expr *right) {
    struct expr *e = malloc(sizeof(*e));
    e->kind = kind;
    e->left = left;
    e->right = right;
    return e;
}

struct expr *expr_create_name(const char *n) {
    struct expr *e = expr_create(EXPR_NAME, 0, 0);
    e->name = n;
    return e;
}

struct expr *expr_create_integer_literal(int c) {
    struct expr *e = expr_create(EXPR_INTEGER_LITERAL, 0, 0);
    e->integer_literal = c;
    return e;
}

struct expr *expr_create_boolean_literal(int c) {
    struct expr *e = expr_create(EXPR_BOOLEAN_LITERAL, 0, 0);
    e->integer_literal = c;
    return e;
}

struct expr *expr_create_char_literal(unsigned int c) {
    struct expr *e = expr_create(EXPR_CHAR_LITERAL, 0, 0);
    e->char_literal = c;
    return e;
}

struct expr *expr_create_string_literal(const char *str) {
    struct expr *e = expr_create(EXPR_STRING_LITERAL, 0, 0);
    e->string_literal = str;
    return e;
}

void expr_resolve(struct expr *e, unsigned int *errors) {
    if (e == NULL) {
        return;
    }

    if (e->kind != EXPR_NAME) {
        expr_resolve(e->left, errors);
        expr_resolve(e->right, errors);
    } else {
        e->symbol = scope_lookup(e->name);
        if (!(e->symbol)) {
            printf("resolve error: %s not found\n", e->name);
            (*errors)++;
        }
    }
}

char *expr_list_string(struct expr *e) {
    if (e && e->left != NULL) {
        char snum[16];
        sprintf(snum, "%d", e->left->integer_literal);
        return strcat(snum, expr_list_string(e->right));
    } else {
        return NULL;
    }
}

struct type *expr_typecheck(struct expr *e, unsigned int *errors) {
    if (!e)
        return NULL;
    struct type *lt = expr_typecheck(e->left, errors);
    struct type *rt = expr_typecheck(e->right, errors);
    struct type *result;
    // struct symbol * sym;
    switch (e->kind) {
        case EXPR_INTEGER_LITERAL:
            result = type_create(TYPE_INTEGER, 0, 0, 0);
            break;
        case EXPR_STRING_LITERAL:
            result = type_create(TYPE_STRING, 0, 0, 0);
            break;
        case EXPR_BOOLEAN_LITERAL:
            result = type_create(TYPE_BOOLEAN, 0, 0, 0);
            break;
        case EXPR_CHAR_LITERAL:
            result = type_create(TYPE_CHARACTER, 0, 0, 0);
            break;
        case EXPR_ADD:
        case EXPR_SUB:
        case EXPR_MUL:
        case EXPR_DIV:
        case EXPR_EXP:
        case EXPR_MOD:
            if (lt->kind != TYPE_INTEGER || rt->kind != TYPE_INTEGER) {
                printf("typecheck error: cannot perform artimetic between ");
                type_print(lt);
                printf(" (");
                expr_print(e->left, 0, 0);
                printf(") and ");
                type_print(rt);
                printf(" (");
                expr_print(e->right, 0, 0);
                printf(")\n");
                (*errors)++;
            }
            result = type_create(TYPE_INTEGER, 0, 0, 0);
            break;
        case EXPR_AND:
        case EXPR_OR:
            if (lt->kind != TYPE_BOOLEAN || rt->kind != TYPE_BOOLEAN) {
                printf("typecheck error: cannot perform logical operation between ");
                type_print(lt);
                printf(" (");
                expr_print(e->left, 0, 0);
                printf(") and ");
                type_print(rt);
                printf(" (");
                expr_print(e->right, 0, 0);
                printf(")\n");
                (*errors)++;
            }
            result = type_create(TYPE_BOOLEAN, 0, 0, 0);
            break;
        case EXPR_NOT:
            if (lt->kind != TYPE_BOOLEAN) {
                printf("typecheck error: cannot negate ");
                type_print(lt);
                printf(" (");
                expr_print(e->left, 0, 0);
                printf(")\n");
                (*errors)++;
            }
            result = type_create(TYPE_BOOLEAN, 0, 0, 0);
            break;
        case EXPR_EQ:
        case EXPR_NEQ:
        case EXPR_LT:
        case EXPR_GT:
        case EXPR_LTE:
        case EXPR_GTE:
            if (!type_equals(lt, rt)) {
                printf("typecheck error: cannot compare a ");
                type_print(lt);
                printf(" (");
                expr_print(e->left, 0, 0);
                printf(") to a ");
                type_print(rt);
                printf(" (");
                expr_print(e->right, 0, 0);
                printf(")\n");
                (*errors)++;
            }
            if (lt->kind == TYPE_VOID ||
                lt->kind == TYPE_ARRAY ||
                lt->kind == TYPE_FUNCTION) {
                printf("typecheck error: cannot compare ");
                type_print(lt);
                printf(" (");
                expr_print(e->left, 0, 0);
                printf(") to ");
                type_print(rt);
                printf(" (");
                expr_print(e->right, 0, 0);
                printf(")\n");
                (*errors)++;
            }
            result = type_create(TYPE_BOOLEAN, 0, 0, 0);
            break;
        case EXPR_ARRDEREF:
            if (lt->kind == TYPE_ARRAY) {
                if (rt->kind != TYPE_INTEGER) {
                    printf("typecheck error: cannot subscript ");
                    type_print(lt);
                    printf(" (");
                    expr_print(e->left, 0, 0);
                    printf(") with ");
                    type_print(rt);
                    printf(" (");
                    expr_print(e->right, 0, 0);
                    printf(")\n");
                    (*errors)++;
                }
                result = type_copy(lt->subtype);
            } else {
                printf("typecheck error:  ");
                type_print(lt);
                printf(" (");
                expr_print(e->left, 0, 0);
                printf(") is not subscriptable with ");
                type_print(rt);
                printf(" (");
                expr_print(e->right, 0, 0);
                printf(")\n");
                (*errors)++;
                result = type_copy(lt);
            }
            break;
        case EXPR_SUBSCRIPT:
            result = type_create(TYPE_BOOLEAN, 0, 0, 0);
        case EXPR_INCR:
        case EXPR_DECR:
            if (lt->kind != TYPE_INTEGER) {
                printf("typecheck error: cannot perform suffix operation on ");
                type_print(lt);
                printf(" (");
                expr_print(e->left, 0, 0);
                printf(")\n");
                (*errors)++;
            }
            result = type_create(TYPE_INTEGER, 0, 0, 0);
            break;
        case EXPR_NAME:
            if (e->symbol == NULL) {
                if (scope_lookup(e->name)) {
                    e->symbol = scope_lookup(e->name);
                    result = type_copy(e->symbol->type);
                } else {
                    printf("typecheck error: ");
                    type_print(lt);
                    printf(" (");
                    expr_print(e, 0, 0);
                    printf(") may not have been initialized (assumed to be integer)\n");
                    (*errors)++;
                    result = type_create(TYPE_INTEGER, 0, 0, 0);
                    break;
                }
            } else {
                result = type_copy(e->symbol->type);
            }
            break;
        case EXPR_ASSIGN:
            if (!type_equals(lt, rt)) {
                printf("typecheck error: cannot assign ");
                type_print(rt);
                printf(" (");
                expr_print(e->right, 0, 0);
                printf(") to ");
                type_print(lt);
                printf(" (");
                expr_print(e->left, 0, 0);
                printf(")\n\n");
                (*errors)++;
            }
            result = type_copy(lt);
            break;
        case EXPR_CALL:
            if (lt->kind != TYPE_FUNCTION) {
                printf("typecheck error: ");
                type_print(rt);
                printf(" (");
                expr_print(e->left, 0, 0);
                printf(") is not a function\n");
                (*errors)++;
                result = type_copy(lt);
                break;
            } else {
                if (e->right != NULL) {
                    if (e->right->left->kind == EXPR_ARG) {
                        if (!param_list_call_cmp(e->right->left, e->left->symbol->type->params, errors)) {
                            printf("typecheck error: function call ");
                            type_print(rt);
                            printf(" (");
                            expr_print(e->left, 0, 0);
                            printf(") does not match function signature\n");
                            (*errors)++;
                        }
                        result = type_copy(lt->subtype);
                        break;
                    } else {
                        if (e->left->symbol->type->params != NULL) {
                            printf("typecheck error: function call ");
                            type_print(rt);
                            printf(" (");
                            expr_print(e->left, 0, 0);
                            printf(") does not match function signature\n");
                            (*errors)++;
                        }
                        result = type_copy(lt->subtype);
                        break;
                    }
                }
            }
        case EXPR_ARG:
            result = type_create(TYPE_INTEGER, 0, 0, 0);  // Signature matching is done is resolution/function typechecking
            break;
        case EXPR_ARR:
            result = type_create(TYPE_ARRAY, 0, 0, 0);
            break;
    }
    type_delete(lt);
    type_delete(rt);
    return result;
}

void expr_codegen(struct expr *e) {
    if (!e)
        return;

    int trueEntry;
    int endEntry;
    int temp;
    int data;
    switch (e->kind) {
        // Leaf node: allocate register and load value.
        case EXPR_NAME:
            e->reg = scratch_alloc();

            if (e->symbol->kind == SYMBOL_GLOBAL && e->symbol->type->kind == TYPE_STRING) {
                instruction_write("  LEAQ %s, %s\n",
                                  symbol_codegen(e->symbol),
                                  scratch_name(e->reg));
                break;
            } else {
                instruction_write("  MOVQ %s, %s\n",
                                  symbol_codegen(e->symbol),
                                  scratch_name(e->reg));
                break;
            }
        // Interior node: generate children, then add them.
        case EXPR_ASSIGN:
            expr_codegen(e->left);
            expr_codegen(e->right);
            instruction_write("  MOVQ %s, %s\n",
                              scratch_name(e->right->reg),
                              scratch_name(e->left->reg));
            instruction_write("  MOVQ %s, %s\n",
                              scratch_name(e->left->reg),
                              symbol_codegen(e->left->symbol));
            e->reg = e->left->reg;
            break;
        case EXPR_INTEGER_LITERAL:
            e->reg = scratch_alloc();
            instruction_write("  MOVQ $%d, %s\n",
                              e->integer_literal,
                              scratch_name(e->reg));
            break;
        case EXPR_STRING_LITERAL:
            data = data_create();
            data_write(".data\n%s:\n\t.string\t\"%s\"\n.text\n", data_name(data), e->string_literal);
            e->reg = scratch_alloc();
            instruction_write("  LEAQ %s, %s\n",
                              data_name(data),
                              scratch_name(e->reg));
            break;
        case EXPR_BOOLEAN_LITERAL:
            e->reg = scratch_alloc();
            instruction_write("  MOVQ $%d, %s\n",
                              e->integer_literal,
                              scratch_name(e->reg));
            break;
        case EXPR_CHAR_LITERAL:
            e->reg = scratch_alloc();
            instruction_write("  MOVQ $%u, %s\n",
                              e->char_literal,
                              scratch_name(e->reg));
            break;
        case EXPR_ADD:
            expr_codegen(e->left);
            expr_codegen(e->right);
            instruction_write("  ADDQ %s, %s\n",
                              scratch_name(e->left->reg),
                              scratch_name(e->right->reg));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_SUB:
            expr_codegen(e->left);
            expr_codegen(e->right);
            instruction_write("  SUBQ %s, %s\n",
                              scratch_name(e->right->reg),
                              scratch_name(e->left->reg));
            e->reg = e->left->reg;
            scratch_free(e->right->reg);
            break;
        case EXPR_MUL:
            expr_codegen(e->left);
            expr_codegen(e->right);
            instruction_write("  MOVQ %s, %%rax\n",
                              scratch_name(e->left->reg));
            instruction_write("  IMULQ %s\n",
                              scratch_name(e->right->reg));
            instruction_write("  MOVQ %%rax, %s\n",
                              scratch_name(e->right->reg));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_DIV:
            expr_codegen(e->left);
            expr_codegen(e->right);
            instruction_write("  MOVQ %s, %%rax\n",
                              scratch_name(e->left->reg));
            instruction_write("  CQO\n");
            instruction_write("  IDIVQ %s\n",
                              scratch_name(e->right->reg));
            instruction_write("  MOVQ %%rax, %s\n",
                              scratch_name(e->right->reg));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_MOD:
            expr_codegen(e->left);
            expr_codegen(e->right);
            instruction_write("  MOVQ %s, %%rax\n",
                              scratch_name(e->left->reg));
            instruction_write("  CQO\n");
            instruction_write("  IDIVQ %s\n",
                              scratch_name(e->right->reg));
            instruction_write("  MOVQ %%rdx, %s\n",
                              scratch_name(e->right->reg));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_EXP:
            expr_codegen(e->left);
            expr_codegen(e->right);
            instruction_write("  MOVQ %s, %%rdi\n",
                              scratch_name(e->left->reg));
            instruction_write("  MOVQ %s, %%rsi\n",
                              scratch_name(e->right->reg));
            instruction_write("  CALL integer_power\n");
            e->reg = e->right->reg;
            instruction_write("  MOVQ %%rax, %s\n",
                              scratch_name(e->reg));
            scratch_free(e->left->reg);
            break;
        case EXPR_AND:
            expr_codegen(e->left);
            expr_codegen(e->right);
            instruction_write("  ANDQ %s, %s\n",
                              scratch_name(e->right->reg),
                              scratch_name(e->left->reg));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_OR:
            expr_codegen(e->left);
            expr_codegen(e->right);
            instruction_write("  ORQ %s, %s\n",
                              scratch_name(e->right->reg),
                              scratch_name(e->left->reg));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_NOT:
            expr_codegen(e->left);
            instruction_write("  NOTQ %s\n",
                              scratch_name(e->left->reg));
            e->reg = e->left->reg;
            break;
        case EXPR_EQ:
            expr_codegen(e->left);
            expr_codegen(e->right);
            trueEntry = label_create();
            endEntry = label_create();
            instruction_write("  CMP %s, %s\n",  // Compare the two values
                              scratch_name(e->right->reg),
                              scratch_name(e->left->reg));
            instruction_write("  JE %s\n",  // If they are equal, go to the true condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $0, %s\n",  // Assume false and jump to end
                              scratch_name(e->right->reg));
            instruction_write("  JMP %s\n",
                              label_name(endEntry));
            instruction_write("%s: \n",  // True condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $1, %s\n",
                              scratch_name(e->right->reg));
            instruction_write("%s: \n",  // End condition
                              label_name(endEntry));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_NEQ:
            expr_codegen(e->left);
            expr_codegen(e->right);
            trueEntry = label_create();
            endEntry = label_create();
            instruction_write("  CMP %s, %s\n",  // Compare the two values
                              scratch_name(e->right->reg),
                              scratch_name(e->left->reg));
            instruction_write("  JNE %s\n",  // If they are equal, go to the true condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $0, %s\n",  // Assume false and jump to end
                              scratch_name(e->right->reg));
            instruction_write("  JMP %s\n",
                              label_name(endEntry));
            instruction_write("%s: \n",  // True condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $1, %s\n",
                              scratch_name(e->right->reg));
            instruction_write("%s: \n",  // End condition
                              label_name(endEntry));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_LT:
            expr_codegen(e->left);
            expr_codegen(e->right);
            trueEntry = label_create();
            endEntry = label_create();
            instruction_write("  CMP %s, %s\n",  // Compare the two values
                              scratch_name(e->right->reg),
                              scratch_name(e->left->reg));
            instruction_write("  JL %s\n",  // If they are equal, go to the true condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $0, %s\n",  // Assume false and jump to end
                              scratch_name(e->right->reg));
            instruction_write("  JMP %s\n",
                              label_name(endEntry));
            instruction_write("%s: \n",  // True condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $1, %s\n",
                              scratch_name(e->right->reg));
            instruction_write("%s: \n",  // End condition
                              label_name(endEntry));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_GT:
            expr_codegen(e->left);
            expr_codegen(e->right);
            trueEntry = label_create();
            endEntry = label_create();
            instruction_write("  CMP %s, %s\n",  // Compare the two values
                              scratch_name(e->right->reg),
                              scratch_name(e->left->reg));
            instruction_write("  JG %s\n",  // If they are equal, go to the true condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $0, %s\n",  // Assume false and jump to end
                              scratch_name(e->right->reg));
            instruction_write("  JMP %s\n",
                              label_name(endEntry));
            instruction_write("%s: \n",  // True condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $1, %s\n",
                              scratch_name(e->right->reg));
            instruction_write("%s: \n",  // End condition
                              label_name(endEntry));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_LTE:
            expr_codegen(e->left);
            expr_codegen(e->right);
            trueEntry = label_create();
            endEntry = label_create();
            instruction_write("  CMP %s, %s\n",  // Compare the two values
                              scratch_name(e->right->reg),
                              scratch_name(e->left->reg));
            instruction_write("  JLE %s\n",  // If they are equal, go to the true condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $0, %s\n",  // Assume false and jump to end
                              scratch_name(e->right->reg));
            instruction_write("  JMP %s\n",
                              label_name(endEntry));
            instruction_write("%s: \n",  // True condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $1, %s\n",
                              scratch_name(e->right->reg));
            instruction_write("%s: \n",  // End condition
                              label_name(endEntry));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_GTE:
            expr_codegen(e->left);
            expr_codegen(e->right);
            trueEntry = label_create();
            endEntry = label_create();
            instruction_write("  CMP %s, %s\n",  // Compare the two values
                              scratch_name(e->right->reg),
                              scratch_name(e->left->reg));
            instruction_write("  JGE %s\n",  // If they are equal, go to the true condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $0, %s\n",  // Assume false and jump to end
                              scratch_name(e->right->reg));
            instruction_write("  JMP %s\n",
                              label_name(endEntry));
            instruction_write("%s: \n",  // True condition
                              label_name(trueEntry));
            instruction_write("  MOVQ $1, %s\n",
                              scratch_name(e->right->reg));
            instruction_write("%s: \n",  // End condition
                              label_name(endEntry));
            e->reg = e->right->reg;
            scratch_free(e->left->reg);
            break;
        case EXPR_ARRDEREF:
            expr_codegen(e->right);
            e->reg = scratch_alloc();
            instruction_write("  LEAQ %s, %s\n",
                              symbol_codegen(e->left->symbol),
                              scratch_name(e->reg));
            instruction_write("  MOVQ %s, %%rax\n",
                              scratch_name(e->right->reg));
            instruction_write("  IMULQ $8\n");
            instruction_write("  ADDQ %%rax, %s\n",
                              scratch_name(e->reg));
            scratch_free(e->right->reg);
            break;
        case EXPR_SUBSCRIPT:  // TODO if time allows
            break;
        case EXPR_INCR:
            expr_codegen(e->left);
            instruction_write("  ADDQ $1, %s\n",
                              scratch_name(e->left->reg));
            if(e->left->kind == EXPR_NAME){
                instruction_write("  MOVQ %s, %s\n", 
                                scratch_name(e->left->reg),
                                symbol_codegen(e->left->symbol));
            }
            e->reg = e->left->reg;
            break;
        case EXPR_DECR:
            expr_codegen(e->left);
            instruction_write("  SUBQ $1, %s\n",
                              scratch_name(e->left->reg));
            if(e->left->kind == EXPR_NAME){
                instruction_write("  MOVQ %s, %s\n", 
                                scratch_name(e->left->reg),
                                symbol_codegen(e->left->symbol));
            }
            e->reg = e->left->reg;
            break;
        case EXPR_CALL:
            expr_codegen(e->right);
            instruction_write("  PUSHQ %%r10\nPUSHQ %%r11\n");
            instruction_write("  CALL %s\n",
                              e->left->name);
            instruction_write("  POPQ %%r11\nPOPQ %%r10\n");
            e->reg = scratch_alloc();
            instruction_write("  MOVQ %%rax, %s\n",
                              scratch_name(e->reg));
            break;
        case EXPR_ARG:
            expr_codegen(e->left);
            temp = arg_alloc();
            instruction_write("  MOVQ %s, %s\n",
                              scratch_name(e->left->reg),
                              arg_name(temp));
            scratch_free(e->left->reg);
            expr_codegen(e->right);
            arg_free();
            break;
        case EXPR_ARR:
            break;
    }
}

char *expr_2dot(struct expr *e, struct dot_node_counter *counter, bool compact) {
    char buffer[256], fields[128];
    char *target, *node;

    if (e == NULL) return NULL;

    node = (char *)malloc(10);
    sprintf(node, "expr_%04d", counter->expr++);

    fields[0] = 0;
    if ((target = expr_2dot(e->left, counter, compact)) != NULL) {
        printf("  %s:left -> %s [color=3]\n", node, target);
        strcat(fields, "<left>left|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<left>left|");
    }
    if ((target = expr_2dot(e->right, counter, compact)) != NULL) {
        printf("  %s:right -> %s [color=3]\n", node, target);
        strcat(fields, "<right>right|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<right>right|");
    }
    if ((target = symbol_2dot(e->symbol, counter, compact)) != NULL) {
        printf("  %s:symbol -> %s [color=3]\n", node, target);
        strcat(fields, "<symbol>symbol|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<symbol>symbol|");
    }
    if (strlen(fields) > 0) fields[strlen(fields)-1] = 0;

    if (e->kind == EXPR_INTEGER_LITERAL) {
        sprintf(buffer,
                "  %s [shape=record label=\"{%s|%d}\" color=3];\n",
                node, EXPR_LABEL[e->kind], e->integer_literal);
        //if (fields[0]) fprintf(stderr, "Warning none of the fields should present in a literal expression\n");
    } else if (e->kind == EXPR_CHAR_LITERAL) {
        if (e->char_literal == '\\') {
            sprintf(buffer,
                    "  %s [shape=record label=\"{%s|\\\\}\" color=3];\n",
                    node, EXPR_LABEL[e->kind]);
        } else {
            sprintf(buffer,
                    "  %s [shape=record label=\"{%s|%c}\" color=3];\n",
                    node, EXPR_LABEL[e->kind], e->char_literal);
        }
        //if (fields[0]) fprintf(stderr, "Warning none of the fields should present in a literal expression\n");
    } else if (e->kind == EXPR_STRING_LITERAL) {
        sprintf(buffer,
                "  %s [shape=record label=\"{%s|\\\"%s\\\"}\" color=3];\n",
                node, EXPR_LABEL[e->kind], e->string_literal);
        //if (fields[0]) fprintf(stderr, "Warning none of the fields should present in a literal expression\n");
    } else if (e->kind == EXPR_NAME) {
        sprintf(buffer,
                "  %s [shape=record label=\"{%s|\\\"%s\\\"}\" color=3];\n",
                node, EXPR_LABEL[e->kind], e->name ? e->name : "");
    } else {
        sprintf(buffer,
                "  %s [shape=record label=\"{%s | {%s}}\" color=3];\n",
                node, EXPR_LABEL[e->kind], fields);
    }
    printf("%s", buffer);

    return node;
}
