%{
/*
 * ============================================================
 *  C++ LITE COMPILER - LEXER (lexer.l)
 *  Flex lexical analyzer for C++ Lite with auto type inference
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

int line_num = 1;

%}

%option noyywrap

/* ---- Regex Definitions ---- */
DIGIT       [0-9]
LETTER      [a-zA-Z_]
ALNUM       [a-zA-Z0-9_]

INT_LIT     -?{DIGIT}+
FLOAT_LIT   -?{DIGIT}+"."{DIGIT}+
BOOL_TRUE   "true"
BOOL_FALSE  "false"
CHAR_LIT    '([^'\\]|\\.)'
STR_LIT     \"([^\"\\]|\\.)*\"
ID          {LETTER}{ALNUM}*
NEWLINE     \n
WS          [ \t\r]+
COMMENT_L   "//"[^\n]*
COMMENT_B   "/*"([^*]|\*+[^*/])*\*+"/"

%%

{COMMENT_L}     { /* skip single-line comments */ }
{COMMENT_B}     { /* skip block comments */
                  for(int i = 0; yytext[i]; i++)
                      if(yytext[i] == '\n') line_num++;
                }

{NEWLINE}       { line_num++; }
{WS}            { /* skip whitespace */ }

"int"           { return KW_INT;    }
"float"         { return KW_FLOAT;  }
"double"        { return KW_DOUBLE; }
"char"          { return KW_CHAR;   }
"string"        { return KW_STRING; }
"bool"          { return KW_BOOL;   }
"void"          { return KW_VOID;   }
"auto"          { return KW_AUTO;   }

"if"            { return KW_IF;     }
"else"          { return KW_ELSE;   }
"while"         { return KW_WHILE;  }
"for"           { return KW_FOR;    }
"do"            { return KW_DO;     }
"return"        { return KW_RETURN; }
"break"         { return KW_BREAK;  }
"continue"      { return KW_CONTINUE; }

"cout"          { return KW_COUT;   }
"cin"           { return KW_CIN;    }
"endl"          { return KW_ENDL;   }

"<<"            { return OP_LSHIFT; }
">>"            { return OP_RSHIFT; }
"<="            { return OP_LE;     }
">="            { return OP_GE;     }
"=="            { return OP_EQ;     }
"!="            { return OP_NEQ;    }
"&&"            { return OP_AND;    }
"||"            { return OP_OR;     }
"++"            { return OP_INC;    }
"--"            { return OP_DEC;    }
"+="            { return OP_PLUSEQ; }
"-="            { return OP_MINUSEQ;}
"*="            { return OP_MULEQ;  }
"/="            { return OP_DIVEQ;  }

"+"             { return '+'; }
"-"             { return '-'; }
"*"             { return '*'; }
"/"             { return '/'; }
"%"             { return '%'; }
"="             { return '='; }
"<"             { return '<'; }
">"             { return '>'; }
"!"             { return '!'; }
";"             { return ';'; }
","             { return ','; }
"("             { return '('; }
")"             { return ')'; }
"{"             { return '{'; }
"}"             { return '}'; }
"["             { return '['; }
"]"             { return ']'; }

{BOOL_TRUE}     { yylval.str_val = strdup("true");  return BOOL_LITERAL; }
{BOOL_FALSE}    { yylval.str_val = strdup("false"); return BOOL_LITERAL; }

{FLOAT_LIT}     { yylval.str_val = strdup(yytext); return FLOAT_LITERAL; }
{INT_LIT}       { yylval.str_val = strdup(yytext); return INT_LITERAL;   }
{CHAR_LIT}      { yylval.str_val = strdup(yytext); return CHAR_LITERAL;  }
{STR_LIT}       { yylval.str_val = strdup(yytext); return STR_LITERAL;   }

{ID}            { yylval.str_val = strdup(yytext); return IDENTIFIER;    }

.               {
                  fprintf(stderr, "Lexer Error: Unknown character '%s' at line %d\n",
                          yytext, line_num);
                }

%%
