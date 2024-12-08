#ifndef HELPER_H
#define HELPER_H

#include "token.h"

// const char * enumToStr(yytoken_kind_t);

// This is to add an individual sequence number to each type of node in the dot
// diagram
struct dot_node_counter {
    int decl;
    int type;
    int expr;
    int params;
    int stmt;
    int symbol;
};

#endif
