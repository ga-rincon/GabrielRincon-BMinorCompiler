#include "symbol.h"
#include "helper.h"

struct symbol * symbol_create( symbol_t kind,
                                struct type *type,
                                char *name ) {
struct symbol *s = malloc(sizeof(*s));
s->kind = kind;
s->type = type;
s->name = name;
return s;
}

char *symbol_2dot(struct symbol *s, struct dot_node_counter *counter) {
    char buffer[256];
    char *target;
    char *node;

    if (s == NULL) return NULL;

    node = (char *)malloc(12);
    sprintf(node, "symbol_%04d", counter->symbol++);

    if ((target = type_2dot(s->type, counter)) != NULL) {
        printf("  %s:type -> %s [color=6]\n", node, target);
        free(target);
    }

    sprintf(buffer,
        "  %s [shape=record label=\"{%s \\\"%s\\\" | {<type>type|which = %d}}\" color=6];\n",
        node, SYMBOL_LABEL[s->kind], s->name, s->which
    );
    printf("%s", buffer);

    return node;
}
