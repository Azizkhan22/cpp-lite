/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    IDENTIFIER = 258,              /* IDENTIFIER  */
    INT_LITERAL = 259,             /* INT_LITERAL  */
    FLOAT_LITERAL = 260,           /* FLOAT_LITERAL  */
    STR_LITERAL = 261,             /* STR_LITERAL  */
    CHAR_LITERAL = 262,            /* CHAR_LITERAL  */
    BOOL_LITERAL = 263,            /* BOOL_LITERAL  */
    KW_INT = 264,                  /* KW_INT  */
    KW_FLOAT = 265,                /* KW_FLOAT  */
    KW_DOUBLE = 266,               /* KW_DOUBLE  */
    KW_CHAR = 267,                 /* KW_CHAR  */
    KW_STRING = 268,               /* KW_STRING  */
    KW_BOOL = 269,                 /* KW_BOOL  */
    KW_VOID = 270,                 /* KW_VOID  */
    KW_AUTO = 271,                 /* KW_AUTO  */
    KW_IF = 272,                   /* KW_IF  */
    KW_ELSE = 273,                 /* KW_ELSE  */
    KW_WHILE = 274,                /* KW_WHILE  */
    KW_FOR = 275,                  /* KW_FOR  */
    KW_DO = 276,                   /* KW_DO  */
    KW_RETURN = 277,               /* KW_RETURN  */
    KW_BREAK = 278,                /* KW_BREAK  */
    KW_CONTINUE = 279,             /* KW_CONTINUE  */
    KW_COUT = 280,                 /* KW_COUT  */
    KW_CIN = 281,                  /* KW_CIN  */
    KW_ENDL = 282,                 /* KW_ENDL  */
    OP_LSHIFT = 283,               /* OP_LSHIFT  */
    OP_RSHIFT = 284,               /* OP_RSHIFT  */
    OP_LE = 285,                   /* OP_LE  */
    OP_GE = 286,                   /* OP_GE  */
    OP_EQ = 287,                   /* OP_EQ  */
    OP_NEQ = 288,                  /* OP_NEQ  */
    OP_AND = 289,                  /* OP_AND  */
    OP_OR = 290,                   /* OP_OR  */
    OP_INC = 291,                  /* OP_INC  */
    OP_DEC = 292,                  /* OP_DEC  */
    OP_PLUSEQ = 293,               /* OP_PLUSEQ  */
    OP_MINUSEQ = 294,              /* OP_MINUSEQ  */
    OP_MULEQ = 295,                /* OP_MULEQ  */
    OP_DIVEQ = 296,                /* OP_DIVEQ  */
    UMINUS = 297                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 141 "parser.y"

    char *str_val;

#line 110 "parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
