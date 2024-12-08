#ifndef EXPR_H
#define EXPR_H

#include <stdlib.h>
#include "symbol.h"
#include "helper.h"

typedef enum {
    EXPR_ADD,
    EXPR_SUB,
    EXPR_MUL,
    EXPR_DIV,
    EXPR_NAME,
    EXPR_ASSIGN,
    EXPR_INTEGER_LITERAL,
    EXPR_BOOLEAN_LITERAL,
    EXPR_CHAR_LITERAL,
    EXPR_STRING_LITERAL,
    EXPR_CALL,
    EXPR_ARG,
    EXPR_SUBSCRIPT,
    EXPR_AND,
    EXPR_OR,
    EXPR_NOT,
    EXPR_EXP,
    EXPR_MOD,
    EXPR_LT,
    EXPR_GT,
    EXPR_LTE,
    EXPR_GTE,
    EXPR_EQ,
    EXPR_NEQ,
    EXPR_INCR,
    EXPR_DECR,
    EXPR_ARR,
    EXPR_ARRDEREF
} expr_t;

static const char * const EXPR_LABEL[] = {
    [EXPR_ADD] = "EXPR_ADD",
    [EXPR_SUB] = "EXPR_SUB",
    [EXPR_MUL] = "EXPR_MUL",
    [EXPR_DIV] = "EXPR_DIV",
    [EXPR_NAME] = "EXPR_NAME",
    [EXPR_ASSIGN] = "EXPR_ASSIGN",
    [EXPR_INTEGER_LITERAL] = "EXPR_INTEGER_LITERAL",
    [EXPR_BOOLEAN_LITERAL] = "EXPR_BOOLEAN_LITERAL",
    [EXPR_CHAR_LITERAL] = "EXPR_CHAR_LITERAL",
    [EXPR_STRING_LITERAL] = "EXPR_STRING_LITERAL",
    [EXPR_CALL] = "EXPR_CALL",
    [EXPR_ARG] = "EXPR_ARG",
    [EXPR_SUBSCRIPT] = "EXPR_SUBSCRIPT",
    [EXPR_AND] = "EXPR_AND",
    [EXPR_OR] = "EXPR_OR",
    [EXPR_NOT] = "EXPR_NOT",
    [EXPR_EXP] = "EXPR_EXP",
    [EXPR_MOD] = "EXPR_MOD",
    [EXPR_LT] = "EXPR_LT",
    [EXPR_GT] = "EXPR_GT",
    [EXPR_LTE] = "EXPR_LTE",
    [EXPR_GTE] = "EXPR_GTE",
    [EXPR_EQ] = "EXPR_EQ",
    [EXPR_NEQ] = "EXPR_NEQ",
    [EXPR_INCR] = "EXPR_INCR",
    [EXPR_DECR] = "EXPR_DECR",
    [EXPR_ARR] = "EXPR_ARR",
    [EXPR_ARRDEREF] = "EXPR_ARRDEREF"
};

struct expr {
    /* used by all kinds of exprs */
    expr_t kind;
    struct expr *left;
    struct expr *right;

    /* used by various leaf exprs */
    const char *name;
    int integer_literal;
    const char * string_literal;
    unsigned int char_literal;
    struct symbol *symbol;

    /* used for code generation*/
    int reg;
};

struct expr * expr_create( expr_t , struct expr *, struct expr * );

struct expr * expr_create_name( const char * );
struct expr * expr_create_integer_literal( int  );
struct expr * expr_create_boolean_literal( int  );
struct expr * expr_create_char_literal( unsigned int  );
struct expr * expr_create_string_literal( const char * );

void expr_resolve(struct expr *, unsigned int *);
struct type *expr_typecheck(struct expr *, unsigned int *);
void expr_codegen(struct expr *);

char * expr_list_string(struct expr*);
char *expr_2dot(struct expr *, struct dot_node_counter *);

#endif
