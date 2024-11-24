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