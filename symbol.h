#ifndef SYMBOL_H
#define SYMBOL_H

#include "type.h"
#include "helper.h"

typedef enum {
    SYMBOL_LOCAL,
    SYMBOL_PARAM,
    SYMBOL_GLOBAL
} symbol_t;

struct symbol {
    symbol_t kind;
    struct type *type;
    char *name;
    int which;
};

static const char * const SYMBOL_LABEL[] = {
    [SYMBOL_LOCAL] = "SYMBOL_LOCAL",
    [SYMBOL_PARAM] = "SYMBOL_PARAM",
    [SYMBOL_GLOBAL] = "SYMBOL_GLOBAL"
};

struct symbol * symbol_create( symbol_t kind, struct type *type, char *name );
char *symbol_2dot(struct symbol *, struct dot_node_counter *);

#endif
