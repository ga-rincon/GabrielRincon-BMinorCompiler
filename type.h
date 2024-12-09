#ifndef TYPE_H
#define TYPE_H

#include <stdbool.h>
#include <stdlib.h>

#include "helper.h"
#include "param_list.h"

typedef enum {
    TYPE_VOID,
    TYPE_BOOLEAN,
    TYPE_CHARACTER,
    TYPE_INTEGER,
    TYPE_STRING,
    TYPE_ARRAY,
    TYPE_FUNCTION,
} type_t;

static const char *const TYPE_LABEL[] = {
    [TYPE_VOID] = "TYPE_VOID",
    [TYPE_BOOLEAN] = "TYPE_BOOLEAN",
    [TYPE_CHARACTER] = "TYPE_CHARACTER",
    [TYPE_INTEGER] = "TYPE_INTEGER",
    [TYPE_STRING] = "TYPE_STRING",
    [TYPE_ARRAY] = "TYPE_ARRAY",
    [TYPE_FUNCTION] = "TYPE_FUNCTION"};

struct type {
    type_t kind;
    struct param_list *params;
    struct type *subtype;
    struct expr *array_size;
};

struct type *type_create(type_t kind, struct type *subtype, struct param_list *params, struct expr *array_size);

bool type_equals(struct type *, struct type *);
struct type *type_copy(struct type *);
void type_delete(struct type *);
char *type_2dot(struct type *, struct dot_node_counter *, bool);

#endif
