%{
#include "token.h"
#include "helper.h"
%}

%option nounput
%option noinput
%option yylineno

DIGIT  [0-9]
LETTER [a-zA-Z]
SYMBOL [^("|{DIGIT}|{LETTER})] 

%%
(" "|\t|\n)  /* skip whitespace */
while                                { return TOKEN_WHILE; }
for                                  { return TOKEN_FOR; }
if                                   { return TOKEN_IF; }
else                                 { return TOKEN_ELSE; }
true|false                           { return TOKEN_BOOL; }
{LETTER}({DIGIT}|{LETTER})*          { return TOKEN_IDENT; }
\"[{DIGIT}|{LETTER}|{SYMBOL}]*\"     { return TOKEN_STRING; }
\[{DIGIT}+\]                         { return TOKEN_ARRAY_SUBSCRIPT; }
\(({DIGIT}|{LETTER}|{SYMBOL})\)+     { return TOKEN_FUNCTION_CALL;}
\+\+                                 { return TOKEN_POSTFIX_INC; }
--                                   { return TOKEN_POSTFIX_DEC; }
-                                    { return TOKEN_UNARY_NEG; }
\!                                   { return TOKEN_LOGICAL_NOT; }
\^                                   { return TOKEN_EXP; }
\*                                   { return TOKEN_MUL; }
\/                                   { return TOKEN_DIV; }
%                                    { return TOKEN_MOD; }
\+                                   { return TOKEN_ADD; }
-                                    { return TOKEN_SUB; }
\<                                   { return TOKEN_LT; }
\<=                                  { return TOKEN_LT_ET; }
>                                    { return TOKEN_GT; }
>=                                   { return TOKEN_GT_ET; }
==                                   { return TOKEN_ET; }
!=                                   { return TOKEN_N_ET; }
&&                                   { return TOKEN_LOGICAL_AND; }
\|\|                                 { return TOKEN_LOGICAL_OR; }
\=                                   { return TOKEN_ASSIGNMENT; }
.                                    { return TOKEN_ERROR; }
%%
int yywrap() { return 1; }