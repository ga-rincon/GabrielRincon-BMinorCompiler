#include "symbol.h"

#include <string.h>

#include "helper.h"

struct symbol *symbol_create(symbol_t kind,
                             struct type *type,
                             char *name) {
    struct symbol *s = malloc(sizeof(*s));
    s->kind = kind;
    s->type = type;
    s->name = name;
    return s;
}

char *symbol_2dot(struct symbol *s, struct dot_node_counter *counter, bool compact) {
    char buffer[256], fields[128];
    char *target, *node;

    if (s == NULL) return NULL;

    node = (char *)malloc(12);
    sprintf(node, "symbol_%04d", counter->symbol++);

    fields[0] = 0;
    if ((target = type_2dot(s->type, counter, compact)) != NULL) {
        printf("  %s:type -> %s [color=6]\n", node, target);
        strcat(fields, "<type>type|");
        free(target);
    } else if (!compact) {
        strcat(fields, "<type>type|");
    }
    if (strlen(fields) > 0) fields[strlen(fields)-1] = 0;

    sprintf(buffer,
            "  %s [shape=record label=\"{%s \\\"%s\\\" | {%swhich = %d}}\" color=6];\n",
            node, SYMBOL_LABEL[s->kind], s->name, fields, s->which);
    printf("%s", buffer);

    return node;
}

/* This function returns a string which is a fragment of an
instruction, representing the address computation needed
for a given symbol */
const char *symbol_codegen(struct symbol *s) {
    if (s->kind == SYMBOL_GLOBAL) return s->name;

    int stackoffset = (s->which * 8 + 8) * -1;
    char *pos = malloc(10);
    sprintf(pos, "%d(%%rbp)", stackoffset);
    return pos;
}
