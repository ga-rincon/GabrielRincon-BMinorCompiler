#ifndef STMT_H
#define STMT_H

#include <stdlib.h>
#include "decl.h"
#include "helper.h"

typedef enum {
    STMT_DECL,
    STMT_EXPR,
    STMT_IF,
    STMT_IF_ELSE,
    STMT_FOR,
    STMT_PRINT,
    STMT_RETURN,
    STMT_BLOCK
} stmt_t;

static const char * const STMT_LABEL[] = {
    [STMT_DECL] = "STMT_DECL",
    [STMT_EXPR] = "STMT_EXPR",
    [STMT_IF] = "STMT_IF",
    [STMT_IF_ELSE] = "STMT_IF_ELSE",
    [STMT_FOR] = "STMT_FOR",
    [STMT_PRINT] = "STMT_PRINT",
    [STMT_RETURN] = "STMT_RETURN",
    [STMT_BLOCK] = "STMT_BLOCK"
};

struct stmt {
    stmt_t kind;
    struct decl *decl;
    struct expr *init_expr;
    struct expr *expr;
    struct expr *next_expr;
    struct stmt *body;
    struct stmt *else_body;
    struct stmt *next;
};

struct stmt * stmt_create( stmt_t kind, struct decl *decl, struct expr *init_expr, struct expr *expr, struct expr *next_expr, struct stmt *body, struct stmt *else_body, struct stmt *next );

void stmt_resolve(struct stmt *, unsigned int *);
void stmt_typecheck( struct stmt *, struct decl *, unsigned int *);
void stmt_codegen( struct stmt *);
char *stmt_2dot(struct stmt *, struct dot_node_counter *);

void stmt_print_stmt_expr(struct expr *);
void stmt_print_stmt_type(struct type *);

#endif
