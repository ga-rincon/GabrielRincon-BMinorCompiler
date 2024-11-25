#ifndef PARAM_LIST_H
#define PARAM_LIST_H

#include "type.h"
#include <stdio.h>
#include <stdlib.h>
#include "symbol.h"
#include "scope.h"
#include <stdbool.h>

struct expr;

struct param_list {
	char *name;
	struct type *type;
	struct symbol *symbol;
	struct param_list *next;
};

struct param_list * param_list_create( char *name, struct type *type, struct param_list *next );

void param_list_resolve(struct param_list *, unsigned int *errors);

bool param_list_cmp(struct param_list *, struct param_list *);
struct param_list * param_list_copy(struct param_list * );
void param_list_delete( struct param_list * );
bool param_list_call_cmp(struct expr *, struct param_list *);

#endif
