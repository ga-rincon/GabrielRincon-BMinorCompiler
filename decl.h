#ifndef DECL_H
#define DECL_H

#include <stdio.h>
#include <stdlib.h>
#include "type.h"
#include "stmt.h"
#include "param_list.h"
#include "expr.h"
#include "helper.h"

struct decl {
	char *name;
	struct type *type;
	struct expr *value;
	struct stmt *code;
	struct symbol *symbol;
	struct decl *next;
};

struct decl * decl_create( char *name, struct type *type, struct expr *value, struct stmt *code, struct decl *next );

void decl_resolve(struct decl *d, unsigned int *);
void decl_typecheck(struct decl *d, unsigned int *);
char *decl_2dot(struct decl *, struct dot_node_counter *);

#endif
