#include "scope.h"

extern int localcounter;

struct scope *scope_top = NULL;

void scope_enter() {
    struct scope *p = (struct scope *)malloc(sizeof(struct scope));
    p->table = hash_table_create(0, NULL);
    p->next = scope_top;
    p->pos = 0;
    scope_top = p;
}

void scope_exit() {
    struct scope *p = scope_top;
    scope_top = scope_top->next;
    hash_table_delete(p->table);
    free(p);
}

int scope_level() {
    int level = 0;
    struct scope *p = scope_top;
    while (p != NULL) {
        level++;
        p = p->next;
    }

    return level;
}

void scope_bind(const char *name, struct symbol *sym) {
    if (scope_top == NULL) {
        return;
    }

    hash_table_insert(scope_top->table, name, sym);
    scope_top->pos++;

    localcounter++;
    sym->which = scope_top->pos - 1;

    return;
}

struct symbol *scope_lookup(const char *name) {
    struct scope *p = scope_top;
    while (p != NULL) {
        struct symbol *q = (struct symbol *)hash_table_lookup(p->table, name);
        if (q != NULL) {
            return q;
        }
        p = p->next;
    }

    return NULL;
}

struct symbol *scope_lookup_current(const char *name) {
    return (struct symbol *)hash_table_lookup(scope_top->table, name);
}
