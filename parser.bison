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


/*
        1. Declaration (int, bool, char, string, array, function)
            1.1 int      - <TOKEN_IDENT> : <TOKEN_INT_NAME>;                                               // Possible Initializer in the form <= TOKEN_INT> 
            1.2 bool     - <TOKEN_IDENT> : <TOKEN_BOOL_NAME>;                                              // Possible Initializer in the form <= TOKEN_TRUE|TOKEN_FALSE>    
            1.3 char     - <TOKEN_IDENT> : <TOKEN_CHAR_NAME>;                                              // Possible Initializer in the form <= TOKEN_CHAR>      
            1.4 string   - <TOKEN_IDENT> : <TOKEN_STRING_NAME>;                                            // Possible Initializer in the form <= TOKEN_STRING>       
            1.5 array    - <TOKEN_IDENT> : <TOKEN_ARRAY_NAME> [<TOKEN_INT>] <Atomic Type>;                 // Possible Initializer in the form <= {list of CSVs}>  
            1.6 function - <TOKEN_IDENT> : <TOKEN_FUNCTION_NAME> <Return Type> ( <list of input params> ); // Possible Initializer in the form <= {<expr>*, <TOKEN_RETURN}>?>  

        2. Assignment (int, bool, char, string, array, function)
            2.1 int      - <TOKEN_IDENT> = TOKEN_INT;
            2.2 bool     - <TOKEN_IDENT> = TOKEN_TRUE| TOKEN_FALSE; 
            2.3 char     - <TOKEN_IDENT> = TOKEN_CHAR; 
            2.4 string   - <TOKEN_IDENT> = TOKEN_STRING;   
            2.5 array    - <TOKEN_IDENT> = {list of CSVs};  
            2.6 function - <TOKEN_IDENT> = {<function_expr>+};     

        3. Arithmetic Operation (Brackets Expoments Division Multiplication Modulus Addition Subtraction)
            3.1 () - <int_val>(<int_val>)  // Int value within the Brackets should be evaluated first
            3.2 ^  - <int_val>^<int_val>   // The first int value is exponentiated by the second
            3.3 /  - <int_val>/<int_val>   // The first int value is divided by the second
            3.4 *  - <int_val>*<int_val>   // The first int value is multipled by the second
            3.5 %  - <int_val>%<int_val>   // The remainder of the division is returned
            3.6 +  - <int_val>+<int_val>   // The first int value is added to the second
            3.7 -  - <int_val>-<int_val>   // The second int value is subtracted from the first
            3.x All these operations should only be perfromed with int values

        4. Conditional Statement (if, else)
            4.1 if   - if(<bool_expr>){<conditional_expr>*}
            4.2 else - else {<conditional_expr>*} // This statement is an optional addition to 3.1, it can not exist on its own

        5. Loop (for, while)
            5.1 for(<assignment>; <bool_expr>; <arithmetic>){<loop_expr>*}
            5.2 while(<bool_expr>) {<loop_expr>*}
        
        6. Types of Experessions
            6.1 bool_expr        - Must return a bool value, limited to LOGICAL_NOT, LOGICAL_AND, LOGICAL_OR, EQUAL_TO, NOT_EQUAL_TO, LT, GT, LT_ET, GT_ET
            6.2 conditional_expr - Any statement that can be run in a Conditional, everything except: RETURN
            6.3 loop_expr        - Any statement that can be run in a Loop
    */


/* Here is the grammar: program is the start symbol. */

    program : exprs
    ;

    exprs: expr exprs
    | %empty
    ;

    expr: expr_decl
    | expr_assi TOKEN_SEMICOLON
    | expr_arith TOKEN_SEMICOLON
    | expr_ret TOKEN_SEMICOLON
    | expr_cond
    | expr_loop
    | function_call TOKEN_SEMICOLON
    | stmt_print TOKEN_SEMICOLON
    | code_block
    ;

    expr_ret: TOKEN_RETURN value
    ;

    code_block: TOKEN_L_CRLY_BRACKET exprs TOKEN_R_CRLY_BRACKET
    ;


/*################################################################################################*/
/*                                      DECLARATION                                               */
/*################################################################################################*/

/*========================================== UNIVERSAL ===========================================*/
    expr_decl: TOKEN_IDENT TOKEN_COLON decl_type
    ;

    decl_type: TOKEN_INT_NAME                 int_init  TOKEN_SEMICOLON
    | TOKEN_BOOL_NAME                         bool_init TOKEN_SEMICOLON
    | TOKEN_CHAR_NAME                         char_init TOKEN_SEMICOLON
    | TOKEN_STRING_NAME                       str_init  TOKEN_SEMICOLON
    | TOKEN_ARRAY_NAME arr_size arr_type                TOKEN_SEMICOLON
    | TOKEN_FUNCTION_NAME func_ret param_list func_init
    ;

/*=========================================== INTEGER ============================================*/
    int_init: TOKEN_ASSIGNMENT expr_arith
    | TOKEN_ASSIGNMENT array_with_index
    | %empty              
    ;
/*=========================================== BOOLEAN ============================================*/
    bool_init: TOKEN_ASSIGNMENT boolean_expr
    | TOKEN_ASSIGNMENT array_with_index
    | %empty
    ;
/*========================================== CHARACTER ============================================*/
    char_init: TOKEN_ASSIGNMENT TOKEN_CHAR
    | TOKEN_ASSIGNMENT array_with_index
    | %empty
    ;
/*============================================ STRING =============================================*/
    str_init: TOKEN_ASSIGNMENT TOKEN_STRING
    | TOKEN_ASSIGNMENT array_with_index
    | %empty
    ;
/*============================================= ARRAY =============================================*/

    arr_size: TOKEN_L_SQ_BRACKET expr_arith TOKEN_R_SQ_BRACKET multi_d_arr
    | TOKEN_L_SQ_BRACKET TOKEN_IDENT TOKEN_R_SQ_BRACKET /* Will cause issues at runtime if IDENT is not int, should be checked when AST is avalible*/
    ;

    multi_d_arr: TOKEN_ARRAY_NAME TOKEN_L_SQ_BRACKET expr_arith TOKEN_R_SQ_BRACKET
    | %empty
    ;

    arr_type: TOKEN_INT_NAME opt_assign arr_init_int
    | TOKEN_BOOL_NAME opt_assign arr_init_bool 
    | TOKEN_CHAR_NAME opt_assign arr_init_char
    | TOKEN_STRING_NAME opt_assign arr_init_str
    ;

    opt_assign: TOKEN_ASSIGNMENT
    | %empty
    ;

/*----------------------------------- optional initializer ----------------------------------------*/
    arr_init_int: TOKEN_L_CRLY_BRACKET int_val csi TOKEN_R_CRLY_BRACKET
    | %empty
    ;
    arr_init_bool: TOKEN_L_CRLY_BRACKET bool_val csb TOKEN_R_CRLY_BRACKET
    | %empty
    ;
    arr_init_char: TOKEN_L_CRLY_BRACKET TOKEN_CHAR csc TOKEN_R_CRLY_BRACKET
    | %empty
    ;
    arr_init_str: TOKEN_L_CRLY_BRACKET TOKEN_STRING css TOKEN_R_CRLY_BRACKET
    | %empty
    ;

/*---------------------------------- comma seperated values ---------------------------------------*/
    csi: TOKEN_COMMA int_val  csi /* Comma Seperated Integer */
    | %empty
    ;

    csb: TOKEN_COMMA TOKEN_TRUE csb /* Comma Seperated Boolean */
    | TOKEN_COMMA TOKEN_FALSE csb
    | %empty
    ;

    csc: TOKEN_COMMA TOKEN_CHAR  csc /* Comma Seperated Char */
    | %empty
    ;

    css: TOKEN_COMMA TOKEN_STRING  css /* Comma Seperated String */
    | %empty
    ;

/*============================================ FUNCTION ===========================================*/
    func_ret: TOKEN_INT_NAME
    | TOKEN_BOOL_NAME
    | TOKEN_CHAR_NAME
    | TOKEN_STRING_NAME
    | TOKEN_ARRAY_NAME
    | TOKEN_VOID
    ;

    param_list: TOKEN_L_REG_BRACKET func_var_decl param TOKEN_R_REG_BRACKET| // 1+ params
    | TOKEN_L_REG_BRACKET TOKEN_R_REG_BRACKET                                 // No params
    ;

    param: TOKEN_COMMA func_var_decl param
    | %empty
    ;

    func_var_decl: TOKEN_IDENT TOKEN_COLON type_name
    ;

    type_name: TOKEN_INT_NAME
    | TOKEN_BOOL_NAME
    | TOKEN_CHAR_NAME
    | TOKEN_STRING_NAME
    | array_decl
    ;

    array_decl: TOKEN_ARRAY_NAME TOKEN_L_SQ_BRACKET TOKEN_R_SQ_BRACKET type_name
    ;

    func_init: TOKEN_ASSIGNMENT code_block
    | TOKEN_SEMICOLON
    ;

/*################################################################################################*/
/*                                      ASSIGNMENT                                                */
/*################################################################################################*/

    expr_assi: TOKEN_IDENT TOKEN_ASSIGNMENT value   // Type checking for ident = atomic can be checked by parser, but AST needed for ident = ident
    | array_with_index TOKEN_ASSIGNMENT value 
    ;

    array_with_index: TOKEN_IDENT arr_index
    ;

    arr_index: TOKEN_L_SQ_BRACKET expr_arith TOKEN_R_SQ_BRACKET arr_index
    | %empty
    ;

    value: atomic_value
    | function_call
    | expr_arith
    | array_with_index
    ;
    
    atomic_value: bool_val
    | TOKEN_INT
    | TOKEN_CHAR
    | TOKEN_STRING
    | function_call
    ;

/*################################################################################################*/
/*                                      ARITHMETIC                                                */
/*################################################################################################*/

    int_val: TOKEN_INT
    | function_call
    | TOKEN_IDENT        // Needs to be checked with AST, will cause issues if not checked 
    ;

    arith_1: TOKEN_L_REG_BRACKET expr_arith TOKEN_R_REG_BRACKET
    | int_val
    ;

    arith_2: arith_2 TOKEN_POSTFIX_INC
    | arith_2 TOKEN_POSTFIX_DEC
    | arith_1
    ;

    arith_3: TOKEN_SUB arith_2
    | arith_2
    ;

    arith_4: arith_4 TOKEN_EXP arith_3
    | arith_3
    ;

    arith_5: arith_5 TOKEN_MUL arith_4
    | arith_5 TOKEN_DIV arith_4
    | arith_5 TOKEN_MOD arith_4
    | arith_4
    ;

    arith_6: arith_6 TOKEN_ADD arith_5
    | arith_6 TOKEN_SUB arith_5
    | arith_5
    ;

    expr_arith: arith_6
    ;


/*################################################################################################*/
/*                                      CONDITIONAL                                               */
/*################################################################################################*/

    expr_cond: TOKEN_IF bracketed_boolean_expr expr opt_else
    ;

    opt_else: TOKEN_ELSE expr
    | %empty
    ;

/*################################################################################################*/
/*                                           LOOP                                                 */
/*################################################################################################*/

    expr_loop: for_loop
    | while_loop
    ;

    while_loop: TOKEN_WHILE bracketed_boolean_expr code_block
    ;


    for_expr_decl: TOKEN_IDENT TOKEN_ASSIGNMENT expr_arith
    | %empty
    ;

    for_boolean_expr: boolean_expr
    | %empty
    ;

    for_expr_arith: expr_arith
    | %empty
    ;

    for_loop: TOKEN_FOR TOKEN_L_REG_BRACKET for_expr_decl TOKEN_SEMICOLON for_boolean_expr TOKEN_SEMICOLON for_expr_arith TOKEN_R_REG_BRACKET for_loop_end
    ;

    for_loop_end: exprs
    ;

/*################################################################################################*/
/*                                           BOOL                                                 */
/*################################################################################################*/

    bool_val: function_call
    | expr_comparable comparisson_token expr_comparable
    | TOKEN_TRUE
    | TOKEN_FALSE 
    | TOKEN_IDENT
    ;

    expr_comparable: TOKEN_CHAR
    | function_call
    | TOKEN_IDENT
    | expr_arith
    ;

    comparisson_token: TOKEN_LT
    | TOKEN_LT_ET
    | TOKEN_N_ET
    | TOKEN_ET
    | TOKEN_GT_ET
    | TOKEN_GT
    ;

    bool_1: bool_val 
    | TOKEN_L_REG_BRACKET boolean_expr TOKEN_R_REG_BRACKET
    ;

    bool_2: TOKEN_LOGICAL_NOT bool_1
    | bool_1
    ;

    bool_3: bool_3 TOKEN_LOGICAL_AND bool_2
    | bool_2
    ;

    bool_4: bool_4 TOKEN_LOGICAL_OR bool_3
    | bool_3
    ;

    boolean_expr: bool_4
    ;

    bracketed_boolean_expr: TOKEN_L_REG_BRACKET boolean_expr TOKEN_R_REG_BRACKET
    | TOKEN_L_REG_BRACKET function_call TOKEN_R_REG_BRACKET
    ;
    
/*################################################################################################*/
/*                                           PRINT                                                 */
/*################################################################################################*/

    stmt_print: TOKEN_PRINT print_list
    ;

    print_list: value TOKEN_COMMA print_list
    | value
    | %empty
    ;


/*################################################################################################*/
/*                                         FUNCTION                                                 */
/*################################################################################################*/

    function_call: TOKEN_IDENT TOKEN_L_REG_BRACKET func_call_params TOKEN_R_REG_BRACKET
    ;

    func_call_params: value TOKEN_COMMA func_call_params
    | value
    | %empty
    ;

%%

/* This function is called whenever the parser fails to parse the input */
int yyerror( char *s ) {
    printf("parse error: %s\n",s);
    return 1;
}

