#ifndef SCOPE_H
#define SCOPE_H

#include "hash_table.h"
#include "symbol.h"

struct scope {
    struct hash_table *table;
    struct scope *next;
    int pos;
};

void scope_enter();
void scope_exit();
int scope_level();
struct symbol;  // This is dumb
void scope_bind(const char *, struct symbol *);
struct symbol *scope_lookup(const char *);
struct symbol *scope_lookup_current(const char *);

#endif
