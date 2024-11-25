#include "decl.h"
#include "scope.h"
#include "print.h"

extern struct scope * scope_top;

struct decl * decl_create ( char *name ,
                    struct  type *type,
                    struct  expr *value,
                    struct  stmt *code,
                    struct  decl *next) {
    struct decl *d = malloc(sizeof(*d));
    d->name = name;
    d->type = type;
    d->value = value;
    d->code = code;
    d->next = next;
    return d;
}

void decl_print_resolution(struct decl* d){
    if(scope_level() == 1){
        fprintf(stderr, "%s resolves to global %s\n", d->name, d->name);
    } else {
        fprintf(stderr, "%s resolves to local %d\n", d->name, scope_top->pos-1);
    }
}

void decl_resolve(struct decl *d, unsigned int *errors){

    if(scope_top == NULL){
        scope_enter();
    }

    if(d == NULL){
        return;
    }

    symbol_t kind;

    if(scope_level() == 1){
        kind = SYMBOL_GLOBAL;
    } else {
        kind = SYMBOL_LOCAL;
    }

    d->symbol = symbol_create(kind, d->type, d->name);

    expr_resolve(d->value, errors);

    if(d->type->kind != TYPE_FUNCTION){
        if(scope_lookup_current(d->name)){
            fprintf(stderr, "resolve error: %s is already defined in this scope\n", d->name);
            (*errors)++;
        } else {
            scope_bind(d->name, d->symbol);
        }
    } else {
        struct symbol *f = scope_lookup_current(d->name);
        if(f != NULL) {
            if(f->type->params){
                if (!param_list_cmp(f->type->params, d->type->params)) {
                    // AST doesn't differentiate prototype from function and code information is lost in symbol table 
                    // meaning repopulating symbol table entry with code isn't possible
                    fprintf(stderr, "resolve error: function %s is already defined in this scope\n", d->name);
                    (*errors)++;
                } else {
                    scope_bind(d->name, d->symbol);
                    decl_print_resolution(d);
                }
            } else {
                scope_bind(d->name, d->symbol);
                decl_print_resolution(d);
            }
        } else {
            scope_bind(d->name, d->symbol);
            decl_print_resolution(d);
        }

        scope_enter();
        param_list_resolve(d->type->params, errors);
        stmt_resolve(d->code, errors);
        scope_exit();
    }
    decl_resolve(d->next, errors);
}

void decl_typecheck(struct decl *d, unsigned int *errors)
{
    if (!d)
        return;
    if (d->value)
    {
        struct type *t;
        t = expr_typecheck(d->value, errors);
        if (d->type->kind == TYPE_ARRAY)
        {
            if (!type_equals(t, d->type->subtype))
            {
                printf("typecheck error: mismatch between assigned value ");
                type_print(t);
                printf(" (");
                // expr_print(e->right);
                printf(") and initialization ");
                type_print(d->symbol->type);
                printf(" (");
                printf(") \n");
                (*errors)++;
            }
        }
        else if (!type_equals(t, d->type))
        {
            printf("typecheck error: mismatch between assigned value ");
            type_print(t);
            printf(" (");
            // expr_print(e->right);
            printf(") and initialization ");
            type_print(d->symbol->type);
            printf(" (");
            printf(") \n");
            (*errors)++;
        }
    }
    if (d->code)
    {
        if (d->symbol)
        {
            if (!type_equals(d->symbol->type->subtype, d->type->subtype))
            {
                printf("typecheck error: Function return type  ");
                type_print(d->type->subtype);
                printf(" (");
                // expr_print(e->right);
                printf(") should match protoype return type\n ");
                type_print(d->symbol->type->subtype);
                printf(" (");
                printf(") \n");
                (*errors)++;
            }
            
        }
        stmt_typecheck(d->code, d, errors);
    }

    decl_typecheck(d->next, errors);
}
