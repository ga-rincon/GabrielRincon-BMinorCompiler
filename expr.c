#include "expr.h"
#include "scope.h"
#include <string.h>

struct expr * expr_create( expr_t kind, 
                    struct expr *left, 
                    struct expr *right ) {
    struct expr *e = malloc(sizeof(*e));
    e->kind = kind;
    e->left = left;
    e->right = right;
    return e;
}

struct expr * expr_create_name( const char *n ){
    struct expr *e = expr_create(EXPR_NAME, 0, 0);
    e->name = n;
    return e;
}

struct expr * expr_create_integer_literal( int c ){
    struct expr *e = expr_create(EXPR_INTEGER_LITERAL, 0, 0);
    e->integer_literal = c;
    return e;
}

struct expr * expr_create_boolean_literal( int c ){
    struct expr *e = expr_create(EXPR_BOOLEAN_LITERAL, 0, 0);
    e->integer_literal = c;
    return e;
}

struct expr * expr_create_char_literal( char c ){
    struct expr *e = expr_create(EXPR_CHAR_LITERAL, 0, 0);
    e->char_literal = c;
    return e;
}

struct expr * expr_create_string_literal( const char *str ){
    struct expr *e = expr_create(EXPR_STRING_LITERAL, 0, 0);
    e->string_literal = str;
    return e;
}

void expr_resolve(struct expr *e){

    if(e == NULL){
        return;
    }

    if(e->kind != EXPR_NAME){
        expr_resolve(e->left);
        expr_resolve(e->right);
    } else {
        if(!(e->symbol = scope_lookup(e->name))){
            fprintf(stderr, "resolve error: %s not found\n", e->name);
            exit(1);
        }
    }
}

char * expr_list_string(struct expr* e){
    if(e){
        char snum[16];                                          //TODO: Improve
        sprintf(snum, "%d", e->left->integer_literal);
        return strcat(snum , expr_list_string(e->right));
    } else {
        return NULL;
    }
}