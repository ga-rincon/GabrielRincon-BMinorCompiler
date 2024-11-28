#include "type.h"

struct type * type_create( type_t kind, 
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

bool type_equals( struct type *a, struct type *b )
{
    if(a == NULL && b == NULL) return true;
    if(!a || !b){
        return false;
    }
    
    if( a->kind == b->kind ) {
        if(type_equals(a->subtype, b->subtype)) return true;
    }

    return false;
}

struct type * type_copy( struct type *t )
{
    if(!t){
        return NULL;
    }

    struct type * cop = type_create(t->kind, type_copy(t->subtype), param_list_copy(t->params), t->array_size);
    return cop;
}
void type_delete( struct type *t )
{
    if(!t){
        return;
    }

    param_list_delete(t->params);
    type_delete(t->subtype);

    free(t);
}
