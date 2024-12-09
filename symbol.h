#ifndef SYMBOL_H
#define SYMBOL_H

#include "helper.h"
#include "type.h"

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

static const char *const SYMBOL_LABEL[] = {
    [SYMBOL_LOCAL] = "SYMBOL_LOCAL",
    [SYMBOL_PARAM] = "SYMBOL_PARAM",
    [SYMBOL_GLOBAL] = "SYMBOL_GLOBAL"};

struct symbol *symbol_create(symbol_t kind, struct type *type, char *name);
char *symbol_2dot(struct symbol *, struct dot_node_counter *, bool);

/* This function returns a string which is a fragment of an
instruction, representing the address computation needed
for a given symbol */
const char *symbol_codegen(struct symbol *);

#endif
