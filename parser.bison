%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "helper.h"

extern char *yytext;
extern int yylex();
int yyerror( char *str);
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


%%

    program : instructions
    ;

    instructions : instruction instructions
    | %empty
    ;

    /* valid_instruction is just any valid singular instruction, naming is hard */

    instruction : code_block
    | valid_instruction
    ;

    valid_instruction : declaration
    | statement
    ;

    code_block : TOKEN_L_CRLY_BRACKET instructions TOKEN_R_CRLY_BRACKET
    ;

    // There are cases were expr_list isn't needed and those are handed locally rather than globally
    expr_list : expr TOKEN_COMMA expr_list
    | expr
    ;

/*#################*/
/*   Declaration   */
/*#################*/

    declaration: name type opt_value TOKEN_SEMICOLON
    | name type TOKEN_SEMICOLON
    | name TOKEN_FUNCTION_NAME type TOKEN_L_REG_BRACKET function_parameter TOKEN_R_REG_BRACKET TOKEN_ASSIGNMENT code_block
    | name TOKEN_FUNCTION_NAME type TOKEN_L_REG_BRACKET TOKEN_R_REG_BRACKET TOKEN_ASSIGNMENT code_block
    ;

    name : id TOKEN_COLON
    ;

    type : TOKEN_INT_NAME
    | TOKEN_BOOL_NAME
    | TOKEN_CHAR_NAME
    | TOKEN_STRING_NAME
    | TOKEN_VOID
    | TOKEN_ARRAY_NAME TOKEN_L_SQ_BRACKET expr TOKEN_R_SQ_BRACKET type
    | TOKEN_ARRAY_NAME TOKEN_L_SQ_BRACKET TOKEN_R_SQ_BRACKET type
    ;

    opt_value : TOKEN_ASSIGNMENT expr
    ;

    function_parameter : name type TOKEN_COMMA function_parameter
    | name type
    ;

/*#################*/
/*   Statements    */
/*#################*/

    statement: while_loop
    | for_loop
    | conditional
    | print TOKEN_SEMICOLON
    | return TOKEN_SEMICOLON
    | expr TOKEN_SEMICOLON
    ;

    while_loop: TOKEN_WHILE TOKEN_L_REG_BRACKET expr TOKEN_R_REG_BRACKET instruction
    ;

    opt_expr: expr
    | %empty
    ;

    for_loop: TOKEN_FOR TOKEN_L_REG_BRACKET opt_expr TOKEN_SEMICOLON opt_expr TOKEN_SEMICOLON opt_expr TOKEN_R_REG_BRACKET instruction
    ;

    conditional: TOKEN_IF TOKEN_L_REG_BRACKET expr TOKEN_R_REG_BRACKET instruction
    | TOKEN_IF TOKEN_L_REG_BRACKET expr TOKEN_R_REG_BRACKET instruction TOKEN_ELSE instruction
    ;

    print: TOKEN_PRINT expr_list
    | TOKEN_PRINT
    ;

    return: TOKEN_RETURN opt_expr
    ;

/*#################*/
/*   Expressions   */
/*#################*/

    compu_1: TOKEN_L_REG_BRACKET expr TOKEN_R_REG_BRACKET
    | value
    ;

    compu_2: compu_2 TOKEN_POSTFIX_INC
    | compu_2 TOKEN_POSTFIX_DEC
    | compu_1
    ;

    compu_3: TOKEN_SUB compu_2
    | TOKEN_LOGICAL_NOT compu_2
    | compu_2
    ;

    compu_4: compu_4 TOKEN_EXP compu_3
    | compu_3
    ;

    compu_5: compu_5 TOKEN_MUL compu_4
    | compu_5 TOKEN_DIV compu_4
    | compu_5 TOKEN_MOD compu_4
    | compu_4
    ;

    compu_6: compu_6 TOKEN_ADD compu_5
    | compu_6 TOKEN_SUB compu_5
    | compu_5
    ;

    compu_7: compu_7 TOKEN_LT compu_6
    | compu_7 TOKEN_LT_ET compu_6
    | compu_7 TOKEN_N_ET compu_6
    | compu_7 TOKEN_ET compu_6
    | compu_7 TOKEN_GT_ET compu_6
    | compu_7 TOKEN_GT compu_6
    | compu_6

    compu_8: compu_8 TOKEN_LOGICAL_AND compu_7
    | compu_7

    compu_9: compu_9 TOKEN_LOGICAL_OR compu_8
    | compu_8
    
    expr: expr TOKEN_ASSIGNMENT compu_9
    | compu_9
    ;

/*#################*/
/*     Literals    */
/*#################*/
// This seciton is isolated to make AST code cleaner

    id :        TOKEN_IDENT
    ;

    numeric :   TOKEN_INT
    ;

    string :    TOKEN_STRING
    ;

    char :      TOKEN_CHAR
    ;

    //Don't group these two, you messed it up last time
    true :      TOKEN_TRUE
    ;

    false :     TOKEN_FALSE
    ;
    
    value : id
    | numeric
    | string
    | char
    | true
    | false
    | id index
    | id TOKEN_L_REG_BRACKET expr_list TOKEN_R_REG_BRACKET
    | id TOKEN_L_REG_BRACKET TOKEN_R_REG_BRACKET
    | TOKEN_L_CRLY_BRACKET expr_list TOKEN_R_CRLY_BRACKET

    index : TOKEN_L_SQ_BRACKET expr_list TOKEN_R_SQ_BRACKET index
    | TOKEN_L_SQ_BRACKET expr_list TOKEN_R_SQ_BRACKET
    ;



%%

/* This function is called whenever the parser fails to parse the input */
int yyerror( char *s ) {
    printf("parse error: %s\n",s);
    return 1;
}

