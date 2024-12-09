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

char *type_2dot(struct type *t, struct dot_node_counter *counter, bool compact) {
    char buffer[256], fields[128];
    char *target, *node;

    if (t == NULL) return NULL;

    node = (char *)malloc(10);
    sprintf(node, "type_%04d", counter->type++);

    fields[0] = 0;
    if ((target = param_list_2dot(t->params, counter, compact)) != NULL) {
        printf("  %s:params -> %s [color=2]\n", node, target);
        strcat(fields, "<params>params|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<params>params|");
    }
    if ((target = type_2dot(t->subtype, counter, compact)) != NULL) {
        printf("  %s:subtype -> %s [color=2]\n", node, target);
        strcat(fields, "<subtype>subtype|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<subtype>subtype|");
    }
    if ((target = expr_2dot(t->array_size, counter, compact)) != NULL) {
        printf("  %s:array_size -> %s [color=2]\n", node, target);
        strcat(fields, "<array_size>array_size|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<array_size>array_size|");
    }
    if (strlen(fields) > 0) fields[strlen(fields)-1] = 0;

    sprintf(buffer,
            "  %s [shape=record label=\"{%s | {%s}}\" color=2];\n",
            node, TYPE_LABEL[t->kind], fields);
    printf("%s", buffer);

    return node;
}
