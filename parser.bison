%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "helper.h"
#include "decl.h"
#include "stmt.h"
#include "expr.h"
#include "type.h"
#include "param_list.h"

extern char *yytext;
extern int yylex();
int yyerror( char *str);
struct decl* ast = NULL;
%}

%token TOKEN_EOF
%token TOKEN_INT_NAME
%token TOKEN_CHAR_NAME
%token TOKEN_BOOL_NAME
%token TOKEN_ARRAY_NAME
%token TOKEN_STRING_NAME
%token TOKEN_FUNCTION_NAME
%token TOKEN_PRINT
%token TOKEN_RETURN
%token TOKEN_VOID
%token TOKEN_IDENT
%token TOKEN_WHILE
%token TOKEN_FOR
%token TOKEN_IF
%token TOKEN_ELSE
%token TOKEN_TRUE
%token TOKEN_FALSE
%token TOKEN_INT
%token TOKEN_CHAR
%token TOKEN_STRING
%token TOKEN_SEMICOLON
%token TOKEN_L_REG_BRACKET
%token TOKEN_R_REG_BRACKET
%token TOKEN_L_SQ_BRACKET
%token TOKEN_R_SQ_BRACKET
%token TOKEN_L_CRLY_BRACKET
%token TOKEN_R_CRLY_BRACKET
%token TOKEN_COLON
%token TOKEN_COMMA
%token TOKEN_POSTFIX_INC
%token TOKEN_POSTFIX_DEC
%token TOKEN_LOGICAL_NOT
%token TOKEN_EXP
%token TOKEN_MUL
%token TOKEN_DIV
%token TOKEN_MOD
%token TOKEN_ADD
%token TOKEN_SUB
%token TOKEN_LT
%token TOKEN_LT_ET
%token TOKEN_GT
%token TOKEN_GT_ET
%token TOKEN_ET
%token TOKEN_N_ET
%token TOKEN_LOGICAL_AND
%token TOKEN_LOGICAL_OR
%token TOKEN_ASSIGNMENT
%token TOKEN_ERROR

%union {
 struct decl *decl;
 struct stmt *stmt;
 struct expr *expr;
 struct type *type;
 struct param_list *param_list;
 char *name;
 }

%type <decl> program foundational declaration
%type <type> type
%type <stmt> statement matched_statement unmatched_statement other_statement instructions return print while_loop for_loop code_block
%type <expr> value compu_1 compu_2 compu_3 compu_4 compu_5 compu_6 compu_7 compu_8 compu_9 expr expr_list opt_expr numeric string char true false index
%type <param_list> function_parameter
%type <name> name id

%%

    program : foundational                                                             {ast = $1;}
    | %empty                                                                           {ast = NULL;}
    ;

    foundational : declaration                                                         {$$ = $1;}
    | declaration foundational                                                         {$1->next = $2; $$ = $1;}
    ; 

    instructions : statement instructions                                              {$1->next = $2; $$ = $1;}
    | statement                                                                        {$$ = $1;}
    ;

    /* valid_instruction is just any valid singular instruction, naming is hard */

    code_block : TOKEN_L_CRLY_BRACKET instructions TOKEN_R_CRLY_BRACKET                {$$ = stmt_create(STMT_BLOCK, 0, 0, 0, 0, $2, 0, 0);}
    ;

    // There are cases were expr_list isn't needed and those are handed locally rather than globally
    expr_list : expr TOKEN_COMMA expr_list                                             {$$ = expr_create(EXPR_ARG, $1, $3);}
    | expr                                                                             {$$ = expr_create(EXPR_ARG, $1, 0);}
    ;

/*#################*/
/*   Declaration   */
/*#################*/

    declaration: name type TOKEN_ASSIGNMENT expr TOKEN_SEMICOLON                                                            {$$ = decl_create($1, $2, $4, 0, 0);}
    | name type TOKEN_SEMICOLON                                                                                             {$$ = decl_create($1, $2, 0, 0, 0);}
    | name TOKEN_FUNCTION_NAME type TOKEN_L_REG_BRACKET function_parameter TOKEN_R_REG_BRACKET TOKEN_ASSIGNMENT code_block  {$$ = decl_create($1, type_create(TYPE_FUNCTION, $3, $5, 0), 0, $8, 0);}
    | name TOKEN_FUNCTION_NAME type TOKEN_L_REG_BRACKET TOKEN_R_REG_BRACKET TOKEN_ASSIGNMENT code_block                     {$$ = decl_create($1, type_create(TYPE_FUNCTION, $3, 0, 0), 0, $7, 0);}
    | name TOKEN_FUNCTION_NAME type TOKEN_L_REG_BRACKET function_parameter TOKEN_R_REG_BRACKET TOKEN_SEMICOLON              {$$ = decl_create($1, type_create(TYPE_FUNCTION, $3, $5, 0), 0, 0, 0);}
    | name TOKEN_FUNCTION_NAME type TOKEN_L_REG_BRACKET TOKEN_R_REG_BRACKET TOKEN_SEMICOLON                                 {$$ = decl_create($1, type_create(TYPE_FUNCTION, $3, 0, 0), 0, 0, 0);}
    ;

    name : id TOKEN_COLON                                                {$$ = $1;}
    ;

    type : TOKEN_INT_NAME                                                {$$ = type_create(TYPE_INTEGER, 0, 0, 0);}
    | TOKEN_BOOL_NAME                                                    {$$ = type_create(TYPE_BOOLEAN, 0, 0, 0);}
    | TOKEN_CHAR_NAME                                                    {$$ = type_create(TYPE_CHARACTER, 0, 0, 0);}
    | TOKEN_STRING_NAME                                                  {$$ = type_create(TYPE_STRING, 0, 0, 0);}
    | TOKEN_VOID                                                         {$$ = type_create(TYPE_INTEGER, 0, 0, 0);}
    | TOKEN_ARRAY_NAME TOKEN_L_SQ_BRACKET value TOKEN_R_SQ_BRACKET type  {$$ = type_create(TYPE_ARRAY, $5, 0, $3);}
    | TOKEN_ARRAY_NAME TOKEN_L_SQ_BRACKET TOKEN_R_SQ_BRACKET type        {$$ = type_create(TYPE_ARRAY, $4, 0, 0);}
    ;

    function_parameter : name type TOKEN_COMMA function_parameter        {$$ = param_list_create($1, $2, $4);}
    | name type                                                          {$$ = param_list_create($1, $2, 0);} // TYPE_VOID
    ;

/*#################*/
/*   Statements    */
/*#################*/

    statement: matched_statement                                                       {$$ = $1;}
    | unmatched_statement                                                              {$$ = $1;}
    ;

    matched_statement : TOKEN_IF TOKEN_L_REG_BRACKET expr TOKEN_R_REG_BRACKET matched_statement TOKEN_ELSE matched_statement    {$$ = stmt_create(STMT_IF_ELSE, 0, 0, $3, 0, $5, $7, 0);}
    | for_loop matched_statement                                                                                                {$1->body = $2; $$ = $1;}
    | while_loop matched_statement                                                                                              {$1->body = $2; $$ = $1;}
    | other_statement                                                                                                           {$$ = $1;}
    ;

    unmatched_statement : TOKEN_IF TOKEN_L_REG_BRACKET expr TOKEN_R_REG_BRACKET statement                       {$$ = stmt_create(STMT_IF, 0, 0, $3, 0, $5, 0, 0);}
    | TOKEN_IF TOKEN_L_REG_BRACKET expr TOKEN_R_REG_BRACKET matched_statement TOKEN_ELSE unmatched_statement    {$$ = stmt_create(STMT_IF_ELSE, 0, 0, $3, 0, $5, $7, 0);}
    | for_loop unmatched_statement                                                                              {$1->body = $2; $$ = $1;}
    | while_loop unmatched_statement                                                                            {$1->body = $2; $$ = $1;}
    ;

    while_loop: TOKEN_WHILE TOKEN_L_REG_BRACKET expr TOKEN_R_REG_BRACKET                                        {$$ = stmt_create(STMT_FOR, 0, 0, $3, 0, 0, 0, 0);}
    ;

    for_loop: TOKEN_FOR TOKEN_L_REG_BRACKET opt_expr TOKEN_SEMICOLON opt_expr TOKEN_SEMICOLON opt_expr TOKEN_R_REG_BRACKET      {$$ = stmt_create(STMT_FOR, 0, $3, $5, $7, 0, 0, 0);}
    ;

    opt_expr: expr                              {$$ = $1;}
    | %empty                                    {$$ = 0;}
    ;

    print: TOKEN_PRINT expr_list                {$$ = stmt_create(STMT_PRINT, 0, 0, $2, 0, 0, 0, 0);}
    | TOKEN_PRINT                               {$$ = stmt_create(STMT_PRINT, 0, 0, 0, 0, 0, 0, 0);}
    ;

    return: TOKEN_RETURN expr                   {$$ = stmt_create(STMT_RETURN, 0, 0, $2, 0, 0, 0, 0);} 
    | TOKEN_RETURN                              {$$ = stmt_create(STMT_RETURN, 0, 0, 0, 0, 0, 0, 0);}                           
    ;

    other_statement : print TOKEN_SEMICOLON  {$$ = $1;}
    | return TOKEN_SEMICOLON                 {$$ = $1;}
    | expr TOKEN_SEMICOLON                   {$$ = stmt_create(STMT_EXPR, 0, 0, $1, 0, 0, 0, 0);} /*STMT_EXPR*/
    | declaration                            {$$ = stmt_create(STMT_DECL, $1, 0, 0, 0, 0, 0, 0);}
    | code_block                             {$$ = $1;}
    ;

/*#################*/
/*   Expressions   */
/*#################*/

    compu_1: TOKEN_L_REG_BRACKET expr TOKEN_R_REG_BRACKET   {$$ = $2;}
    | value                                                 {$$ = $1;}
    ;

    compu_2: compu_2 TOKEN_POSTFIX_INC                      {$$ = expr_create(EXPR_INCR, $1, 0);}
    | compu_2 TOKEN_POSTFIX_DEC                             {$$ = expr_create(EXPR_DECR, $1, 0);}
    | compu_1                                               {$$ = $1;}
    ;

    compu_3: TOKEN_SUB compu_2                              {$$ = expr_create(EXPR_MUL, expr_create_integer_literal(-1), $2);}
    | TOKEN_LOGICAL_NOT compu_2                             {$$ = expr_create(EXPR_NOT, $2, 0);}
    | compu_2                                               {$$ = $1;}
    ;

    compu_4: compu_4 TOKEN_EXP compu_3                      {$$ = expr_create(EXPR_EXP, $1, $3);}
    | compu_3                                               {$$ = $1;}
    ;

    compu_5: compu_5 TOKEN_MUL compu_4                      {$$ = expr_create(EXPR_MUL, $1, $3);}
    | compu_5 TOKEN_DIV compu_4                             {$$ = expr_create(EXPR_DIV, $1, $3);}
    | compu_5 TOKEN_MOD compu_4                             {$$ = expr_create(EXPR_MOD, $1, $3);}
    | compu_4                                               {$$ = $1;}
    ;

    compu_6: compu_6 TOKEN_ADD compu_5                      {$$ = expr_create(EXPR_ADD, $1, $3);}
    | compu_6 TOKEN_SUB compu_5                             {$$ = expr_create(EXPR_SUB, $1, $3);}
    | compu_5                                               {$$ = $1;}
    ;

    compu_7: compu_7 TOKEN_LT compu_6                       {$$ = expr_create(EXPR_LT, $1, $3);}
    | compu_7 TOKEN_LT_ET compu_6                           {$$ = expr_create(EXPR_LTE, $1, $3);}
    | compu_7 TOKEN_N_ET compu_6                            {$$ = expr_create(EXPR_NEQ, $1, $3);}
    | compu_7 TOKEN_ET compu_6                              {$$ = expr_create(EXPR_EQ, $1, $3);}
    | compu_7 TOKEN_GT_ET compu_6                           {$$ = expr_create(EXPR_GTE, $1, $3);}
    | compu_7 TOKEN_GT compu_6                              {$$ = expr_create(EXPR_GT, $1, $3);}
    | compu_6                                               {$$ = $1;}

    compu_8: compu_8 TOKEN_LOGICAL_AND compu_7              {$$ = expr_create(EXPR_AND, $1, $3);}
    | compu_7                                               {$$ = $1;}

    compu_9: compu_9 TOKEN_LOGICAL_OR compu_8               {$$ = expr_create(EXPR_OR, $1, $3);}
    | compu_8                                               {$$ = $1;}
    
    expr: expr TOKEN_ASSIGNMENT compu_9                     {$$ = expr_create(EXPR_ASSIGN, $1, $3);}
    | compu_9                                               {$$ = $1;}
    ;

/*#################*/
/*     Literals    */
/*#################*/
// This seciton is isolated to make AST code cleaner

    id :        TOKEN_IDENT     {$$ = strdup(yytext);}
    ;

    numeric :   TOKEN_INT       {$$ = expr_create_integer_literal(atoi(yytext));}
    ;

    string :    TOKEN_STRING    {$$ = expr_create_string_literal(strdup(yytext));}
    ;

    char :      TOKEN_CHAR      {$$ = expr_create_char_literal(atoi(yytext));}
    ;

    //Don't group these two, you messed it up last time
    true :      TOKEN_TRUE      {$$ = expr_create_boolean_literal(1);}
    ;

    false :     TOKEN_FALSE     {$$ = expr_create_boolean_literal(0);}
    ;
    
    value : id                                              {$$ = expr_create_name($1);}
    | numeric                                               {$$ = $1;}
    | string                                                {$$ = $1;}
    | char                                                  {$$ = $1;}
    | true                                                  {$$ = $1;}
    | false                                                 {$$ = $1;}
    | id index                                              {$$ = expr_create(EXPR_ARRDEREF, expr_create_name($1), $2);}
    | id TOKEN_L_REG_BRACKET expr_list TOKEN_R_REG_BRACKET  {$$ = expr_create(EXPR_CALL, expr_create_name($1), expr_create(EXPR_ARG, $3, 0));}
    | id TOKEN_L_REG_BRACKET TOKEN_R_REG_BRACKET            {$$ = expr_create(EXPR_CALL, expr_create_name($1), 0);}
    | TOKEN_L_CRLY_BRACKET expr_list TOKEN_R_CRLY_BRACKET   {$$ = expr_create(EXPR_ARR, $2, 0);}
    ;

    index : TOKEN_L_SQ_BRACKET expr TOKEN_R_SQ_BRACKET index   {$$ = expr_create(EXPR_SUBSCRIPT, $2, $4);}
    | TOKEN_L_SQ_BRACKET expr TOKEN_R_SQ_BRACKET               {$$ = expr_create(EXPR_SUBSCRIPT, $2, 0);}
    ;



%%

/* This function is called whenever the parser fails to parse the input */
int yyerror( char *s ) {
    printf("parse error: %s\n",s);
    return 1;
}
