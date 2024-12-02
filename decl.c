#include <string.h>
#include "decl.h"
#include "scope.h"
#include "print.h"
#include "helper.h"
#include "assemhelper.h"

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
            decl_print_resolution(d);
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
            if (t->kind != TYPE_ARRAY)
            {
                printf("typecheck error: mismatch between assigned value ");
                type_print(t);
                printf(" (");
                decl_print(d);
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
            decl_print(d);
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
                decl_print(d);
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

void decl_codegen(struct decl *d) //WRONG
{
    if (!d)
        return;
    if (d->value)
    {
        struct type *t;
        t = expr_codegen(d->value);
        if (d->type->kind == TYPE_ARRAY)
        {
            if (t->kind != TYPE_ARRAY)
            {
                /*
                printf("typecheck error: mismatch between assigned value ");
                type_print(t);
                printf(" (");
                decl_print(d);
                printf(") and initialization ");
                type_print(d->symbol->type);
                printf(" (");
                printf(") \n");
                */
            }
        }
        else if (!type_equals(t, d->type))
        {
            /*
            printf("typecheck error: mismatch between assigned value ");
            type_print(t);
            printf(" (");
            decl_print(d);
            printf(") and initialization ");
            type_print(d->symbol->type);
            printf(" (");
            printf(") \n");
            */
        }
    }
    if (d->code)
    {
        if (d->symbol)
        {
            if (!type_equals(d->symbol->type->subtype, d->type->subtype))
            {
                /*
                printf("typecheck error: Function return type  ");
                type_print(d->type->subtype);
                printf(" (");
                decl_print(d);
                printf(") should match protoype return type\n ");
                type_print(d->symbol->type->subtype);
                printf(" (");
                printf(") \n");
                */
            }
            
        }
        stmt_codegen(d->code);
    }
    decl_codegen(d->next);
}

char *decl_2dot(struct decl *d, struct dot_node_counter *counter) {
    char buffer[256], fields[128];
    char *target, *node;

    if (d == NULL) return NULL;

    node = (char *)malloc(10);
    sprintf(node, "decl_%04d", counter->decl++);

	fields[0] = 0;
    if ((target = type_2dot(d->type, counter)) != NULL) {
        printf("  %s:type -> %s [color=1]\n", node, target);
		!fields[0] ? strcat(fields, "<type>type") : strcat(fields, "|<type>type");
        free(target);
    }
    if ((target = expr_2dot(d->value, counter)) != NULL) {
        printf("  %s:value -> %s [color=1]\n", node, target);
		!fields[0] ? strcat(fields, "<value>value") : strcat(fields, "|<value>value");
        free(target);
    }
    if ((target = stmt_2dot(d->code, counter)) != NULL) {
        printf("  %s:code -> %s [color=1]\n", node, target);
		!fields[0] ? strcat(fields, "<code>code") : strcat(fields, "|<code>code");
        free(target);
    }
    if ((target = symbol_2dot(d->symbol, counter)) != NULL) {
        printf("  %s:symbol -> %s [color=1]\n", node, target);
		!fields[0] ? strcat(fields, "<symbol>symbol") : strcat(fields, "|<symbol>symbol");
        free(target);
    }
    if ((target = decl_2dot(d->next, counter)) != NULL) {
        printf("  %s:next -> %s [color=1]\n", node, target);
		!fields[0] ? strcat(fields, "<next>next") : strcat(fields, "|<next>next");
        free(target);
    }

    sprintf(buffer,
        "  %s [shape=record label=\"{DECL \\\"%s\\\" | {%s}}\" color=1];\n",
        node, d->name, fields
    );
    printf("%s", buffer);

    return node;
}
