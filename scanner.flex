%{
#include "token.h"
#include "helper.h"

void unscape(char * yytext);
void toASCII(char * yytext);
%}

%option nounput
%option noinput
%option yylineno

DIGIT  [0-9]
LETTER [a-zA-Z]
CHAR   [!-~] /* might cause issues with ' " */
ESCAPE [\\0|\\n]

%%
(\/\/.*\n)          /* Single-line comment */
\/\*(([^\*])|(\*+[^\/\*]))*\*+\/ /* This type of comment */
(" "|\t|\n)       /* Skip Whitespace and Semi-Colons*/

\;                                              { return TOKEN_SEMICOLON; }
integer                                         { return TOKEN_INT_NAME; }
char                                            { return TOKEN_CHAR_NAME; }
boolean                                         { return TOKEN_BOOL_NAME; }
array                                           { return TOKEN_ARRAY_NAME; }
string                                          { return TOKEN_STRING_NAME; }
function                                        { return TOKEN_FUNCTION_NAME; }
print                                           { return TOKEN_PRINT; }
return                                          { return TOKEN_RETURN; }
void                                            { return TOKEN_VOID; }
while                                           { return TOKEN_WHILE; }
for                                             { return TOKEN_FOR; }
if                                              { return TOKEN_IF; }
else                                            { return TOKEN_ELSE; }
true                                            { return TOKEN_TRUE; }
false                                           { return TOKEN_FALSE; }
\(                                              { return TOKEN_L_REG_BRACKET; }
\)                                              { return TOKEN_R_REG_BRACKET; }
\[                                              { return TOKEN_L_SQ_BRACKET; }
\]                                              { return TOKEN_R_SQ_BRACKET; }
\{                                              { return TOKEN_L_CRLY_BRACKET; }
\}                                              { return TOKEN_R_CRLY_BRACKET; }
\:                                              { return TOKEN_COLON; }
\,                                              { return TOKEN_COMMA; }
\+\+                                            { return TOKEN_POSTFIX_INC; }
\-\-                                            { return TOKEN_POSTFIX_DEC; }
\!                                              { return TOKEN_LOGICAL_NOT; }
\^                                              { return TOKEN_EXP; }
\*                                              { return TOKEN_MUL; }
\/                                              { return TOKEN_DIV; }
\%                                              { return TOKEN_MOD; }
\+                                              { return TOKEN_ADD; }
\-                                              { return TOKEN_SUB; }
\<                                              { return TOKEN_LT; }
\<=                                             { return TOKEN_LT_ET; }
>                                               { return TOKEN_GT; }
>=                                              { return TOKEN_GT_ET; }
==                                              { return TOKEN_ET; }
!=                                              { return TOKEN_N_ET; }
&&                                              { return TOKEN_LOGICAL_AND; }
\|\|                                            { return TOKEN_LOGICAL_OR; }
\=                                              { return TOKEN_ASSIGNMENT; }

(_|{LETTER})({LETTER}|{DIGIT}|_)*               { return TOKEN_IDENT; }
{DIGIT}+                                        { return TOKEN_INT; }
\'([^'\\\n]|\\[^\n\s])\'                        { unscape(yytext); toASCII(yytext); return TOKEN_CHAR; }
\"([^"\\\n]|\\[^\n\s]){0,256}\"                 { unscape(yytext); return TOKEN_STRING; }
.                                               { return TOKEN_ERROR; }
%%
int yywrap() { return 1; }

void unscape(char * yytext){
    
    char * curr = yytext;
    char * clairvoyance = yytext;

    curr ++;

    while(*curr != '\0') {
/*
        if(*curr == '\\'){
            curr ++;
            switch(*curr) {
                case '"':
                    *clairvoyance = '\"';
                    break;
                case '\\':
                    *clairvoyance = '\\';
                    break;
                case 'n':
                    *clairvoyance = '\n';
                    break;
                case 't':
                    *clairvoyance = '\t';
                    break;
                default:
                    *clairvoyance = *curr;
            }
        } else {
*/
            *clairvoyance = *curr;
/*
        }
*/
        curr++;
        clairvoyance++;
    }

    clairvoyance --;
    *clairvoyance = '\0';
}

void toASCII(char * yytext){
    sprintf(yytext, "%u", (unsigned int) yytext[0]);
}
