#include "param_list.h"
#include "scope.h"

extern struct scope * scope_top;

struct param_list * param_list_create( char *name, 
                                struct type *type, 
                                struct param_list *next ){
    struct param_list *p = malloc(sizeof(*p));
    p->name = name;
    p->type = type;
    p->next = next;
    return p;
}

int param_list_cmp(struct param_list *p, struct param_list *q) {
    while (p != NULL && q != NULL) {
        if (p->type != q->type) {
            return 1;
        }
    }
    if(p == NULL && q == NULL){
        return 0;
    } else {
        return 1;
    }
}

void param_list_resolve(struct param_list *p){

    if(p == NULL){
        return;
    }

    if(scope_lookup_current(p->name)){
        fprintf(stderr, "resolve error: %s is already defined in this scope\n", p->name);
        exit(1);
    } else {
        scope_bind(p->name, symbol_create(SYMBOL_PARAM, p->type, p->name));
        fprintf(stderr, "%s resolves to param %d\n", p->name, scope_top->pos-1);
    }

    param_list_resolve(p->next);
}