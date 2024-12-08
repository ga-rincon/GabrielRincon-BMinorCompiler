#include "type.h"

#include <string.h>

#include "expr.h"
#include "helper.h"

struct type *type_create(type_t kind,
                         struct type *subtype,
                         struct param_list *params,
                         struct expr *array_size) {
    struct type *t = malloc(sizeof(*t));
    t->kind = kind;
    t->subtype = subtype;
    t->params = params;
    t->array_size = array_size;
    return t;
}

bool type_equals(struct type *a, struct type *b) {
    if (a == NULL && b == NULL) return true;
    if (!a || !b) {
        return false;
    }

    if (a->kind == b->kind) {
        if (type_equals(a->subtype, b->subtype)) return true;
    }

    return false;
}

struct type *type_copy(struct type *t) {
    if (!t) {
        return NULL;
    }

    struct type *cop = type_create(t->kind, type_copy(t->subtype), param_list_copy(t->params), t->array_size);
    return cop;
}
void type_delete(struct type *t) {
    if (!t) {
        return;
    }

    param_list_delete(t->params);
    type_delete(t->subtype);

    free(t);
}

char *type_2dot(struct type *t, struct dot_node_counter *counter) {
    char buffer[256], fields[128];
    char *target, *node;

    if (t == NULL) return NULL;

    node = (char *)malloc(10);
    sprintf(node, "type_%04d", counter->type++);

    fields[0] = 0;
    if ((target = param_list_2dot(t->params, counter)) != NULL) {
        printf("  %s:params -> %s [color=2]\n", node, target);
        !fields[0] ? strcat(fields, "<params>params") : strcat(fields, "|<params>params");
        free(target);
    }
    if ((target = type_2dot(t->subtype, counter)) != NULL) {
        printf("  %s:subtype -> %s [color=2]\n", node, target);
        !fields[0] ? strcat(fields, "<subtype>subtype") : strcat(fields, "|<subtype>subtype");
        free(target);
    }
    if ((target = expr_2dot(t->array_size, counter)) != NULL) {
        printf("  %s:array_size -> %s [color=2]\n", node, target);
        !fields[0] ? strcat(fields, "<array_size>array_size") : strcat(fields, "|<array_size>array_size");
        free(target);
    }

    sprintf(buffer,
            "  %s [shape=record label=\"{%s | {%s}}\" color=2];\n",
            node, TYPE_LABEL[t->kind], fields);
    printf("%s", buffer);

    return node;
}
