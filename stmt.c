#include "stmt.h"
#include "expr.h"
#include "decl.h"
#include "scope.h"
#include "print.h"


struct stmt * stmt_create( stmt_t kind, 
                    struct decl *decl, 
                    struct expr *init_expr, 
                    struct expr *expr, 
                    struct expr *next_expr, 
                    struct stmt *body, 
                    struct stmt *else_body, 
                    struct stmt *next ){
    struct stmt * s = malloc(sizeof(*s));
    s->kind = kind;
    s->decl = decl;
    s->init_expr = init_expr;
    s->expr = expr;
    s->next_expr = expr;
    s->body = body;
    s->else_body = else_body;
    s->next = next;
    return s;
}

void stmt_resolve(struct stmt *s, unsigned int *errors){

    if(s == NULL){
        return;
    }

    switch(s->kind){
        case STMT_DECL:
            decl_resolve(s->decl, errors);
            break;
	    case STMT_EXPR:
            expr_resolve(s->expr, errors);
            break;
	    case STMT_IF:
            expr_resolve(s->expr, errors);
            stmt_resolve(s->body, errors);
            break;
	    case STMT_IF_ELSE:
            expr_resolve(s->expr, errors);
            stmt_resolve(s->body, errors);
            stmt_resolve(s->else_body, errors);
            break;
	    case STMT_FOR:
            expr_resolve(s->init_expr, errors);
            expr_resolve(s->expr, errors);
            expr_resolve(s->next_expr, errors);
            stmt_resolve(s->body, errors);
            break;
	    case STMT_PRINT:
            expr_resolve(s->expr, errors);
            break;
	    case STMT_RETURN:
            expr_resolve(s->expr, errors);
            break;
	    case STMT_BLOCK:
            scope_enter();
            stmt_resolve(s->body, errors);
            scope_exit();
            break;
    }

    stmt_resolve(s->next, errors);
}

void stmt_typecheck( struct stmt *s, struct decl *d, unsigned int *errors )
{
    if(!s) return;
    struct type *t;
    switch (s->kind)
    {
    case STMT_EXPR:
        t = expr_typecheck(s->expr, errors);
        type_delete(t);
        break;
    case STMT_IF:
    case STMT_IF_ELSE:
        t = expr_typecheck(s->expr, errors);
        if (t->kind != TYPE_BOOLEAN)
        {
            printf("typecheck error: condition should be boolean. currently is ");
            type_print(t);
            printf(" (");
            printf(") \n");
            (*errors)++;
        }
        type_delete(t);
        stmt_typecheck(s->body, d, errors);
        stmt_typecheck(s->else_body, d, errors);
        break;
    case STMT_DECL:
        decl_typecheck(s->decl, errors);
        break;
    case STMT_FOR:
        t = expr_typecheck(s->init_expr, errors);
        type_delete(t);
        
        t = expr_typecheck(s->expr, errors);
        if (t->kind != TYPE_BOOLEAN)
        {
            printf("typecheck error: condition should be boolean. currently is ");
            type_print(t);
            printf(" (");
            printf(") \n");
            (*errors)++;
        }
        type_delete(t);

        t = expr_typecheck(s->next_expr, errors);
        type_delete(t);

        stmt_typecheck(s->body, d, errors);
        break;
    case STMT_PRINT:
        t = expr_typecheck(s->expr, errors);
        type_delete(t);
        break;
    case STMT_RETURN:
        struct type *retype = expr_typecheck(s->expr, errors);
        if (retype == NULL)
            retype = type_create(TYPE_VOID, NULL, NULL, NULL);
        if (!type_equals(retype, d->symbol->type->subtype))
        {
            printf("typecheck error: return type must match function return. Return Type is ");
            type_print(retype);
            printf(" (");
            printf(") \n");
            (*errors)++;
        }
        t = expr_typecheck(s->expr, errors);
        type_delete(t);
        break;
    case STMT_BLOCK:
        stmt_typecheck(s->body, d, errors);
    }
    
    stmt_typecheck(s->next, d, errors);
}