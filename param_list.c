#include "param_list.h"

#include <string.h>

#include "assemhelper.h"
#include "expr.h"
#include "helper.h"
#include "scope.h"

extern struct scope *scope_top;

struct param_list *param_list_create(char *name,
                                     struct type *type,
                                     struct param_list *next) {
    struct param_list *p = malloc(sizeof(*p));
    p->name = name;
    p->type = type;
    p->next = next;
    return p;
}

bool param_list_cmp(struct param_list *p, struct param_list *q) {
    while (p != NULL && q != NULL) {
        if (p->type->kind != q->type->kind) {
            return false;
        } else {
            return param_list_cmp(p->next, q->next);
        }
    }
    if (p == NULL && q == NULL) {
        return true;
    } else {
        return false;
    }
}

void param_list_resolve(struct param_list *p, unsigned int *errors) {
    if (p == NULL) {
        return;
    }

    if (scope_lookup_current(p->name)) {
        fprintf(stderr, "resolve error: %s is already defined in this scope\n", p->name);
        (*errors)++;
    } else {
        p->symbol = symbol_create(SYMBOL_PARAM, p->type, p->name);
        scope_bind(p->name, p->symbol);
        fprintf(stderr, "%s resolves to param %d\n", p->name, scope_top->pos - 1);
    }

    param_list_resolve(p->next, errors);
}

struct param_list *param_list_copy(struct param_list *p) {
    if (!p) {
        return NULL;
    }

    struct param_list *cop = param_list_create(p->name, type_copy(p->type), param_list_copy(p->next));
    return cop;
}

void param_list_delete(struct param_list *p) {
    if (!p) {
        return;
    }

    param_list_delete(p->next);
    type_delete(p->type);

    free(p);
}

bool param_list_call_cmp(struct expr *p, struct param_list *q, unsigned int *errors) {
    if (!p && !q) {
        return true;
    }
    if (!p || !q) {
        return false;
    }
    if (p->right == NULL) {
        if (type_equals(expr_typecheck(p->left, errors), q->type)) {
            return param_list_call_cmp(NULL, q->next, errors);
        } else {
            return false;
        }
    } else {
        if (type_equals(expr_typecheck(p->left, 0), q->type)) {
            if (q->next) {
                return param_list_call_cmp(p->right, q->next, errors);
            } else {
                return false;
            }
        } else {
            return false;
        }
    }
}

void param_list_codegen(struct param_list *p) {
    if (!p) {
        return;
    }

    int arg = arg_alloc();
    instruction_write("  PUSHQ %s\n",
                      arg_name(arg));
    p = p->next;
}

char *param_list_2dot(struct param_list *p, struct dot_node_counter *counter, bool compact) {
    char buffer[256], fields[128];
    char *target, *node;

    if (p == NULL) return NULL;

    node = (char *)malloc(11);
    sprintf(node, "param_%04d", counter->decl++);

    fields[0] = 0;
    if ((target = type_2dot(p->type, counter, compact)) != NULL) {
        printf("  %s:type -> %s [color=4]\n", node, target);
        strcat(fields, "<type>type|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<type>type|");
    }
    if ((target = symbol_2dot(p->symbol, counter, compact)) != NULL) {
        printf("  %s:symbol -> %s [color=4]\n", node, target);
        strcat(fields, "<symbol>symbol|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<symbol>symbol|");
    }
    if ((target = param_list_2dot(p->next, counter, compact)) != NULL) {
        printf("  %s:next -> %s [color=4]\n", node, target);
        strcat(fields, "<next>next|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<next>next|");
    }
    if (strlen(fields) > 0) fields[strlen(fields)-1] = 0;

    sprintf(buffer,
            "  %s [shape=record label=\"{PARAM_LIST \\\"%s\\\" | {%s}}\" color=4];\n",
            node, p->name, fields);
    printf("%s", buffer);

    return node;
}
