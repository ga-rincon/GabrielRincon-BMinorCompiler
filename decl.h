#ifndef DECL_H
#define DECL_H

#include <stdio.h>
#include <stdlib.h>

#include "expr.h"
#include "helper.h"
#include "param_list.h"
#include "stmt.h"
#include "type.h"

struct decl {
    char *name;
    struct type *type;
    struct expr *value;
    struct stmt *code;
    struct symbol *symbol;
    struct decl *next;
    int localvars;
};

struct decl *decl_create(char *, struct type *, struct expr *, struct stmt *, struct decl *);

void decl_resolve(struct decl *, unsigned int *);
void decl_typecheck(struct decl *, unsigned int *);
void decl_codegen(struct decl *);
char *decl_2dot(struct decl *, struct dot_node_counter *, bool);

#endif
