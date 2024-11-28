#include "expr.h"
#include "scope.h"
#include <string.h>
#include "print.h"
#include "helper.h"

struct expr *expr_create(expr_t kind,
                         struct expr *left,
                         struct expr *right)
{
    struct expr *e = malloc(sizeof(*e));
    e->kind = kind;
    e->left = left;
    e->right = right;
    return e;
}

struct expr *expr_create_name(const char *n)
{
    struct expr *e = expr_create(EXPR_NAME, 0, 0);
    e->name = n;
    return e;
}

struct expr *expr_create_integer_literal(int c)
{
    struct expr *e = expr_create(EXPR_INTEGER_LITERAL, 0, 0);
    e->integer_literal = c;
    return e;
}

struct expr *expr_create_boolean_literal(int c)
{
    struct expr *e = expr_create(EXPR_BOOLEAN_LITERAL, 0, 0);
    e->integer_literal = c;
    return e;
}

struct expr *expr_create_char_literal(char c)
{
    struct expr *e = expr_create(EXPR_CHAR_LITERAL, 0, 0);
    e->char_literal = c;
    return e;
}

struct expr *expr_create_string_literal(const char *str)
{
    struct expr *e = expr_create(EXPR_STRING_LITERAL, 0, 0);
    e->string_literal = str;
    return e;
}

void expr_resolve(struct expr *e, unsigned int *errors)
{

    if (e == NULL)
    {
        return;
    }

    if (e->kind != EXPR_NAME)
    {
        expr_resolve(e->left, errors);
        expr_resolve(e->right, errors);
    }
    else
    {
        if (!(e->symbol = scope_lookup(e->name)))
        {
            printf("resolve error: %s not found\n", e->name);
            (*errors)++;
        }
    }
}

char *expr_list_string(struct expr *e)
{
    if (e && e->left != NULL)
    {
        char snum[16]; // TODO: Improve
        sprintf(snum, "%d", e->left->integer_literal);
        return strcat(snum, expr_list_string(e->right));
    }
    else
    {
        return NULL;
    }
}

struct type *expr_typecheck(struct expr *e, unsigned int *errors)
{
    if (!e)
        return NULL;
    struct type *lt = expr_typecheck(e->left, errors);
    struct type *rt = expr_typecheck(e->right, errors);
    struct type *result;
    switch (e->kind)
    {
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
        if (lt->kind != TYPE_INTEGER || rt->kind != TYPE_INTEGER)
        {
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
        if (lt->kind != TYPE_BOOLEAN || rt->kind != TYPE_BOOLEAN)
        {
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
        if (lt->kind != TYPE_BOOLEAN)
        {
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
        if (!type_equals(lt, rt))
        {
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
            lt->kind == TYPE_FUNCTION)
        {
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
    case EXPR_ARRDEREF: // DO NOT KNOW
        if (lt->kind == TYPE_ARRAY)
        {
            if (rt->kind != TYPE_INTEGER)
            {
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
        }
        else
        {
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
        if (lt->kind != TYPE_INTEGER)
        {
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
        if (e->symbol == NULL)
        {
            printf("typecheck error: ");
            type_print(lt);
            printf(" (");
            expr_print(e->left, 0, 0);
            printf(") may not have been initialized (assumed to be integer)\n");
            (*errors)++;
            result = type_create(TYPE_INTEGER, 0, 0, 0);
            break;
        }
        else
        {
            result = type_copy(e->symbol->type);
        }
        break;
    case EXPR_ASSIGN:
        if (!type_equals(lt, rt))
        {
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
        if (lt->kind != TYPE_FUNCTION)
        {
            printf("typecheck error: ");
            type_print(rt);
            printf(" (");
            expr_print(e->left, 0, 0);
            printf(") is not a function\n");
            (*errors)++;
            result = type_copy(lt);
            break;
        }
        else
        {
            if (e->right != NULL)
            {
                if (e->right->left->kind == EXPR_ARG)
                {
                    if (!param_list_call_cmp(e->right->left, e->left->symbol->type->params))
                    {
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
                else
                {
                    if (e->left->symbol->type->params != NULL)
                    {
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
        result = type_create(TYPE_INTEGER, 0, 0, 0); // Signature matching is done is resolution/function typechecking
        break;
    case EXPR_ARR:
        result = type_create(TYPE_ARRAY, 0, 0, 0);
        break;
    }
    type_delete(lt);
    type_delete(rt);
    return result;
}

char *expr_2dot(struct expr *e, struct dot_node_counter *counter) {
    char buffer[256], fields[128];
    char *target, *node;

    if (e == NULL) return NULL;

    node = (char *)malloc(10);
    sprintf(node, "expr_%04d", counter->expr++);

	fields[0] = 0;
    if ((target = expr_2dot(e->left, counter)) != NULL) {
		!fields[0] ? strcat(fields, "<left>left") : strcat(fields, "|<left>left");
        printf("  %s:left -> %s [color=3]\n", node, target);
        free(target);
    }
    if ((target = expr_2dot(e->right, counter)) != NULL) {
		!fields[0] ? strcat(fields, "<right>right") : strcat(fields, "|<right>right");
        printf("  %s:right -> %s [color=3]\n", node, target);
        free(target);
    }
    if ((target = symbol_2dot(e->symbol, counter)) != NULL) {
		!fields[0] ? strcat(fields, "<symbol>symbol") : strcat(fields, "|<symbol>symbol");
        printf("  %s:symbol -> %s [color=3]\n", node, target);
        free(target);
    }

    if (e->kind == EXPR_INTEGER_LITERAL) {
        sprintf(buffer,
            "  %s [shape=record label=\"{%s|%d}\" color=3];\n",
            node, EXPR_LABEL[e->kind], e->integer_literal
        );
		if (fields[0]) fprintf(stderr, "Warning none of the fields should present in a literal expression\n");
    } else if (e->kind == EXPR_CHAR_LITERAL) {
        if (e->char_literal == '\\') {
			sprintf(buffer,
				"  %s [shape=record label=\"{%s|\\\\}\" color=3];\n",
				node, EXPR_LABEL[e->kind]
			);
		} else {
			sprintf(buffer,
				"  %s [shape=record label=\"{%s|%c}\" color=3];\n",
				node, EXPR_LABEL[e->kind], e->char_literal
			);
		}
		if (fields[0]) fprintf(stderr, "Warning none of the fields should present in a literal expression\n");
    } else if (e->kind == EXPR_STRING_LITERAL) {
		sprintf(buffer,
			"  %s [shape=record label=\"{%s|\\\"%s\\\"}\" color=3];\n",
			node, EXPR_LABEL[e->kind], e->string_literal
		);
		if (fields[0]) fprintf(stderr, "Warning none of the fields should present in a literal expression\n");
    } else if (e->kind == EXPR_NAME) {
        sprintf(buffer,
            "  %s [shape=record label=\"{%s|\\\"%s\\\"}\" color=3];\n",
            node, EXPR_LABEL[e->kind], e->name ? e->name : ""
        );
    } else {
        sprintf(buffer,
            "  %s [shape=record label=\"{%s | {%s}}\" color=3];\n",
            node, EXPR_LABEL[e->kind], fields
        );
    }
    printf("%s", buffer);

    return node;
}
