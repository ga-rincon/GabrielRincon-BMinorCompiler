#include "stmt.h"
#include "expr.h"
#include "decl.h"
#include "scope.h"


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

void stmt_resolve(struct stmt *s){

    if(s == NULL){
        return;
    }

    switch(s->kind){
        case STMT_DECL:
            decl_resolve(s->decl);
            break;
	    case STMT_EXPR:
            expr_resolve(s->expr);
            break;
	    case STMT_IF:
            expr_resolve(s->expr);
            stmt_resolve(s->body);
            break;
	    case STMT_IF_ELSE:
            expr_resolve(s->expr);
            stmt_resolve(s->body);
            stmt_resolve(s->else_body);
            break;
	    case STMT_FOR:
            expr_resolve(s->init_expr);
            expr_resolve(s->expr);
            expr_resolve(s->next_expr);
            stmt_resolve(s->body);
            break;
	    case STMT_PRINT:
            expr_resolve(s->expr);
            break;
	    case STMT_RETURN:
            expr_resolve(s->expr);
            break;
	    case STMT_BLOCK:
            scope_enter();
            stmt_resolve(s->body);
            scope_exit();
            break;
    }

    stmt_resolve(s->next);
}