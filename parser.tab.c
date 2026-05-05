/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

/*
 * ============================================================
 *  C++ LITE COMPILER - PARSER (parser.y)
 *  Bison grammar for C++ Lite with auto type inference
 *
 *  Features:
 *    - Variable declarations WITH or WITHOUT data types
 *    - Auto type inference (int, float, double, char, string, bool)
 *    - if / else if / else
 *    - while, do-while, for loops
 *    - cout / cin I/O
 *    - Arithmetic & logical expressions
 *    - Nested blocks / scope
 *    - Outputs complete C++ code to output.txt
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

/* ---- Forward declarations ---- */
void yyerror(const char *s);
int  yylex(void);

/* ---- External from lexer ---- */
extern int  line_num;
extern FILE *yyin;

/* ---- Output file ---- */
FILE *out_fp = NULL;

/* ------------------------------------------------------------------ */
/*  Symbol Table  (simple flat + scope-stack approach)                 */
/* ------------------------------------------------------------------ */
#define MAX_SYMBOLS 1024
#define MAX_SCOPE   64

typedef struct {
    char  name[128];
    char  type[32];   /* "int","float","double","char","string","bool" */
    int   scope;
} Symbol;

static Symbol sym_table[MAX_SYMBOLS];
static int    sym_count = 0;
static int    cur_scope = 0;

/* Push / pop scope */
static void scope_push(void) { cur_scope++; }
static void scope_pop(void)  {
    /* Remove symbols belonging to cur_scope */
    for (int i = sym_count - 1; i >= 0; i--) {
        if (sym_table[i].scope == cur_scope) sym_count = i;
        else break;
    }
    cur_scope--;
}

/* Lookup – returns type string or NULL */
static const char *sym_lookup(const char *name) {
    for (int i = sym_count - 1; i >= 0; i--)
        if (strcmp(sym_table[i].name, name) == 0)
            return sym_table[i].type;
    return NULL;
}

/* Insert symbol */
static void sym_insert(const char *name, const char *type) {
    if (sym_count >= MAX_SYMBOLS) {
        fprintf(stderr, "Symbol table overflow\n"); return;
    }
    strncpy(sym_table[sym_count].name, name, 127);
    strncpy(sym_table[sym_count].type, type, 31);
    sym_table[sym_count].scope = cur_scope;
    sym_count++;
}

/* ------------------------------------------------------------------ */
/*  Type inference from literal / expression                           */
/* ------------------------------------------------------------------ */
static const char *infer_type(const char *val) {
    if (!val) return "auto";

    /* bool */
    if (strcmp(val,"true")==0 || strcmp(val,"false")==0) return "bool";

    /* char literal  'x' */
    if (val[0]=='\'' ) return "char";

    /* string literal "..." */
    if (val[0]=='"'  ) return "string";

    /* float / double: contains '.' */
    if (strchr(val,'.') ) return "double";

    /* integer */
    int is_int = 1;
    int start  = (val[0]=='-') ? 1 : 0;
    for (int i = start; val[i]; i++)
        if (val[i]<'0'||val[i]>'9') { is_int=0; break; }
    if (is_int && val[start]) return "int";

    /* expression result - look up in symbol table */
    const char *t = sym_lookup(val);
    if (t) return t;

    return "auto";
}

/* ------------------------------------------------------------------ */
/*  Code buffer  (we collect output lines, then write file)           */
/* ------------------------------------------------------------------ */
#define MAX_CODE (1 << 20)   /* 1 MB */
static char code_buf[MAX_CODE];
static int  code_pos = 0;

static void emit(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    code_pos += vsnprintf(code_buf + code_pos, MAX_CODE - code_pos, fmt, ap);
    va_end(ap);
}

/* indent helper */
static int indent_level = 0;
static void emit_indent(void) {
    for (int i = 0; i < indent_level; i++) emit("    ");
}

/* multi-decl type storage (used by id_list rule) */
static char multi_decl_type[64] = {0};


#line 208 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IDENTIFIER = 3,                 /* IDENTIFIER  */
  YYSYMBOL_INT_LITERAL = 4,                /* INT_LITERAL  */
  YYSYMBOL_FLOAT_LITERAL = 5,              /* FLOAT_LITERAL  */
  YYSYMBOL_STR_LITERAL = 6,                /* STR_LITERAL  */
  YYSYMBOL_CHAR_LITERAL = 7,               /* CHAR_LITERAL  */
  YYSYMBOL_BOOL_LITERAL = 8,               /* BOOL_LITERAL  */
  YYSYMBOL_KW_INT = 9,                     /* KW_INT  */
  YYSYMBOL_KW_FLOAT = 10,                  /* KW_FLOAT  */
  YYSYMBOL_KW_DOUBLE = 11,                 /* KW_DOUBLE  */
  YYSYMBOL_KW_CHAR = 12,                   /* KW_CHAR  */
  YYSYMBOL_KW_STRING = 13,                 /* KW_STRING  */
  YYSYMBOL_KW_BOOL = 14,                   /* KW_BOOL  */
  YYSYMBOL_KW_VOID = 15,                   /* KW_VOID  */
  YYSYMBOL_KW_AUTO = 16,                   /* KW_AUTO  */
  YYSYMBOL_KW_IF = 17,                     /* KW_IF  */
  YYSYMBOL_KW_ELSE = 18,                   /* KW_ELSE  */
  YYSYMBOL_KW_WHILE = 19,                  /* KW_WHILE  */
  YYSYMBOL_KW_FOR = 20,                    /* KW_FOR  */
  YYSYMBOL_KW_DO = 21,                     /* KW_DO  */
  YYSYMBOL_KW_RETURN = 22,                 /* KW_RETURN  */
  YYSYMBOL_KW_BREAK = 23,                  /* KW_BREAK  */
  YYSYMBOL_KW_CONTINUE = 24,               /* KW_CONTINUE  */
  YYSYMBOL_KW_COUT = 25,                   /* KW_COUT  */
  YYSYMBOL_KW_CIN = 26,                    /* KW_CIN  */
  YYSYMBOL_KW_ENDL = 27,                   /* KW_ENDL  */
  YYSYMBOL_OP_LSHIFT = 28,                 /* OP_LSHIFT  */
  YYSYMBOL_OP_RSHIFT = 29,                 /* OP_RSHIFT  */
  YYSYMBOL_OP_LE = 30,                     /* OP_LE  */
  YYSYMBOL_OP_GE = 31,                     /* OP_GE  */
  YYSYMBOL_OP_EQ = 32,                     /* OP_EQ  */
  YYSYMBOL_OP_NEQ = 33,                    /* OP_NEQ  */
  YYSYMBOL_OP_AND = 34,                    /* OP_AND  */
  YYSYMBOL_OP_OR = 35,                     /* OP_OR  */
  YYSYMBOL_OP_INC = 36,                    /* OP_INC  */
  YYSYMBOL_OP_DEC = 37,                    /* OP_DEC  */
  YYSYMBOL_OP_PLUSEQ = 38,                 /* OP_PLUSEQ  */
  YYSYMBOL_OP_MINUSEQ = 39,                /* OP_MINUSEQ  */
  YYSYMBOL_OP_MULEQ = 40,                  /* OP_MULEQ  */
  YYSYMBOL_OP_DIVEQ = 41,                  /* OP_DIVEQ  */
  YYSYMBOL_42_ = 42,                       /* '='  */
  YYSYMBOL_43_ = 43,                       /* '<'  */
  YYSYMBOL_44_ = 44,                       /* '>'  */
  YYSYMBOL_45_ = 45,                       /* '+'  */
  YYSYMBOL_46_ = 46,                       /* '-'  */
  YYSYMBOL_47_ = 47,                       /* '*'  */
  YYSYMBOL_48_ = 48,                       /* '/'  */
  YYSYMBOL_49_ = 49,                       /* '%'  */
  YYSYMBOL_50_ = 50,                       /* '!'  */
  YYSYMBOL_UMINUS = 51,                    /* UMINUS  */
  YYSYMBOL_52_ = 52,                       /* ';'  */
  YYSYMBOL_53_ = 53,                       /* '{'  */
  YYSYMBOL_54_ = 54,                       /* '}'  */
  YYSYMBOL_55_ = 55,                       /* ','  */
  YYSYMBOL_56_ = 56,                       /* '('  */
  YYSYMBOL_57_ = 57,                       /* ')'  */
  YYSYMBOL_YYACCEPT = 58,                  /* $accept  */
  YYSYMBOL_program = 59,                   /* program  */
  YYSYMBOL_60_1 = 60,                      /* $@1  */
  YYSYMBOL_stmt_list = 61,                 /* stmt_list  */
  YYSYMBOL_stmt = 62,                      /* stmt  */
  YYSYMBOL_block = 63,                     /* block  */
  YYSYMBOL_64_2 = 64,                      /* $@2  */
  YYSYMBOL_type_spec = 65,                 /* type_spec  */
  YYSYMBOL_decl_stmt = 66,                 /* decl_stmt  */
  YYSYMBOL_67_3 = 67,                      /* $@3  */
  YYSYMBOL_id_list = 68,                   /* id_list  */
  YYSYMBOL_assign_stmt = 69,               /* assign_stmt  */
  YYSYMBOL_incdec_stmt = 70,               /* incdec_stmt  */
  YYSYMBOL_if_stmt = 71,                   /* if_stmt  */
  YYSYMBOL_72_4 = 72,                      /* $@4  */
  YYSYMBOL_opt_else = 73,                  /* opt_else  */
  YYSYMBOL_74_5 = 74,                      /* $@5  */
  YYSYMBOL_75_6 = 75,                      /* $@6  */
  YYSYMBOL_block_or_stmt = 76,             /* block_or_stmt  */
  YYSYMBOL_while_stmt = 77,                /* while_stmt  */
  YYSYMBOL_78_7 = 78,                      /* $@7  */
  YYSYMBOL_do_while_stmt = 79,             /* do_while_stmt  */
  YYSYMBOL_80_8 = 80,                      /* $@8  */
  YYSYMBOL_for_stmt = 81,                  /* for_stmt  */
  YYSYMBOL_82_9 = 82,                      /* $@9  */
  YYSYMBOL_for_init = 83,                  /* for_init  */
  YYSYMBOL_for_cond = 84,                  /* for_cond  */
  YYSYMBOL_for_step = 85,                  /* for_step  */
  YYSYMBOL_cout_stmt = 86,                 /* cout_stmt  */
  YYSYMBOL_cout_chain = 87,                /* cout_chain  */
  YYSYMBOL_cin_stmt = 88,                  /* cin_stmt  */
  YYSYMBOL_cin_chain = 89,                 /* cin_chain  */
  YYSYMBOL_return_stmt = 90,               /* return_stmt  */
  YYSYMBOL_break_stmt = 91,                /* break_stmt  */
  YYSYMBOL_continue_stmt = 92,             /* continue_stmt  */
  YYSYMBOL_expr = 93,                      /* expr  */
  YYSYMBOL_literal = 94                    /* literal  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   557

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  58
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  37
/* YYNRULES -- Number of rules.  */
#define YYNRULES  112
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  205

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   297


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    50,     2,     2,     2,    49,     2,     2,
      56,    57,    47,    45,    55,    46,     2,    48,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    52,
      43,    42,    44,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    53,     2,    54,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    51
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   187,   187,   187,   214,   215,   222,   223,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     243,   242,   253,   254,   255,   256,   257,   258,   259,   260,
     271,   279,   287,   287,   297,   305,   312,   326,   342,   343,
     344,   345,   352,   353,   354,   355,   363,   362,   369,   371,
     370,   374,   373,   379,   380,   388,   387,   397,   396,   413,
     409,   419,   420,   427,   443,   444,   448,   449,   450,   451,
     452,   453,   454,   455,   463,   468,   474,   476,   482,   495,
     500,   508,   521,   522,   526,   530,   537,   538,   539,   540,
     541,   542,   543,   544,   545,   546,   547,   548,   549,   550,
     551,   552,   553,   554,   555,   556,   557,   558,   565,   566,
     567,   568,   569
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "IDENTIFIER",
  "INT_LITERAL", "FLOAT_LITERAL", "STR_LITERAL", "CHAR_LITERAL",
  "BOOL_LITERAL", "KW_INT", "KW_FLOAT", "KW_DOUBLE", "KW_CHAR",
  "KW_STRING", "KW_BOOL", "KW_VOID", "KW_AUTO", "KW_IF", "KW_ELSE",
  "KW_WHILE", "KW_FOR", "KW_DO", "KW_RETURN", "KW_BREAK", "KW_CONTINUE",
  "KW_COUT", "KW_CIN", "KW_ENDL", "OP_LSHIFT", "OP_RSHIFT", "OP_LE",
  "OP_GE", "OP_EQ", "OP_NEQ", "OP_AND", "OP_OR", "OP_INC", "OP_DEC",
  "OP_PLUSEQ", "OP_MINUSEQ", "OP_MULEQ", "OP_DIVEQ", "'='", "'<'", "'>'",
  "'+'", "'-'", "'*'", "'/'", "'%'", "'!'", "UMINUS", "';'", "'{'", "'}'",
  "','", "'('", "')'", "$accept", "program", "$@1", "stmt_list", "stmt",
  "block", "$@2", "type_spec", "decl_stmt", "$@3", "id_list",
  "assign_stmt", "incdec_stmt", "if_stmt", "$@4", "opt_else", "$@5", "$@6",
  "block_or_stmt", "while_stmt", "$@7", "do_while_stmt", "$@8", "for_stmt",
  "$@9", "for_init", "for_cond", "for_step", "cout_stmt", "cout_chain",
  "cin_stmt", "cin_chain", "return_stmt", "break_stmt", "continue_stmt",
  "expr", "literal", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-85)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-72)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     -85,     9,   -85,   -85,   257,   515,   -85,   -85,   -85,   -85,
     -85,   -85,   -85,   -85,   -26,   -18,   -11,   -85,    36,   -15,
      -6,    25,    39,    66,    71,   -85,   -85,   -85,   -85,    73,
     -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,
     -85,   -85,    27,    31,   156,   156,   156,   156,   156,   156,
     156,   534,    24,    -1,   -85,   -85,   -85,   -85,   -85,    81,
      82,   156,   156,   -85,   156,   142,   -85,   -85,   -85,    44,
     -20,    84,   -19,    41,    43,   -85,   -31,    93,   -85,   -85,
     209,   338,   361,   384,   407,   254,   282,    55,    95,    47,
      83,   -85,   -85,   -85,   -85,   -85,   -85,   289,   156,   156,
     156,   156,   156,   156,   156,   156,   156,   156,   156,   156,
     156,   -85,   -85,   453,   102,   -85,   -85,   100,   -85,   -85,
     -85,   211,   156,   -85,   -85,   -21,   -85,   -85,   -85,   -85,
     -85,   -85,   -85,   156,    62,   156,    56,   -85,   -33,   -33,
     487,   487,   480,   460,   -33,   -33,   -25,   -25,   -85,   -85,
     -85,   -85,   453,   -85,   -85,   430,   -85,   108,   257,   257,
     453,   156,    61,   453,   156,   -85,    74,   -85,   -85,    97,
     -85,   453,   163,   310,   156,   104,   -85,   -10,   116,   119,
      68,   453,    75,   453,    67,   257,    69,    76,   156,   156,
      77,    78,   -85,   -85,   156,   -85,   453,   453,   257,   317,
     -85,   -85,   257,    97,   -85
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       2,     0,     4,     1,     3,     0,    22,    23,    24,    25,
      26,    27,    29,    28,     0,     0,     0,    57,     0,     0,
       0,     0,     0,     0,     0,    19,    20,     5,    18,     0,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    61,     0,    87,   108,   109,   110,   111,   112,     0,
       0,     0,     0,    83,     0,     0,    86,    84,    85,     0,
       0,     0,     0,     0,     0,     4,     0,     0,    42,    43,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    88,    89,    90,    91,   106,   105,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    82,    76,    75,     0,    74,    80,     0,    79,    44,
      45,     0,     0,    31,    34,     0,    38,    39,    40,    41,
      37,    46,    55,     0,     0,    64,     0,   107,    99,   100,
     101,   102,   103,   104,    97,    98,    92,    93,    94,    95,
      96,    78,    77,    81,    21,     0,    33,     0,     0,     0,
      63,     0,     0,    65,     0,    30,    35,    54,    18,    48,
      56,    62,    66,     0,     0,    51,    47,    87,     0,     0,
       0,    67,     0,    36,     0,     0,    88,    89,     0,     0,
      90,    91,    59,    58,     0,    52,    72,    73,     0,     0,
      60,    49,     0,    48,    50
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -85,   -85,   -85,    57,     3,    15,   -85,    80,   -85,   -85,
     -85,   -85,   -85,   -85,   -85,   -66,   -85,   -85,   -84,   -85,
     -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,
     -85,   -85,   -85,   -85,   -85,   -44,   -85
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,     4,   167,   168,    75,    29,    30,    77,
     125,    31,    32,    33,   158,   176,   202,   185,   169,    34,
     159,    35,    52,    36,   198,    89,   162,   180,    37,    70,
      38,    72,    39,    40,    41,    65,    66
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      80,    81,    82,    83,    84,    85,    86,    27,   114,     3,
     117,   122,   106,   107,   108,   109,   110,    95,    96,    28,
      97,   123,   108,   109,   110,   113,   186,   187,   188,   189,
      49,   156,   115,   118,   157,    91,    92,    67,    50,    53,
      54,    55,    56,    57,    58,    51,    68,    53,    54,    55,
      56,    57,    58,    69,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,    90,    71,    73,
     152,   112,    59,    60,    74,   170,    76,    26,   155,    78,
      59,    60,    61,    79,    93,    94,    62,   116,    63,   160,
      61,   163,    64,   119,    62,   120,   124,   133,   134,   135,
      64,   195,   136,   153,   161,    53,    54,    55,    56,    57,
      58,   166,   164,   172,   200,   175,   174,   171,   203,   190,
     173,   184,   191,   194,    27,   192,   -68,   193,   181,   151,
     183,    88,   121,   -69,   -70,   -71,    28,   204,    59,    60,
       0,     0,     0,     0,   196,   197,     0,     0,    61,     0,
     199,     0,    62,     0,     0,     0,     0,     0,    64,    53,
      54,    55,    56,    57,    58,     0,   177,    54,    55,    56,
      57,    58,    98,    99,   100,   101,   102,   103,     0,     0,
       0,     0,     0,     0,     0,   104,   105,   106,   107,   108,
     109,   110,    59,    60,   111,     0,     0,     0,     0,   178,
     179,     0,    61,     0,     0,     0,    62,     0,     0,    61,
       0,     0,    64,    62,     5,     0,     0,     0,     0,    64,
       6,     7,     8,     9,    10,    11,    12,    13,    14,     0,
      15,    16,    17,    18,    19,    20,    21,    22,     0,    98,
      99,   100,   101,   102,   103,     0,     0,    23,    24,     0,
       0,     0,   104,   105,   106,   107,   108,   109,   110,     0,
       5,   126,     0,    25,    26,   154,     6,     7,     8,     9,
      10,    11,    12,    13,    14,     0,    15,    16,    17,    18,
      19,    20,    21,    22,    98,    99,   100,   101,   102,   103,
       0,     0,     0,    23,    24,     0,     0,   104,   105,   106,
     107,   108,   109,   110,     0,     0,     0,     0,     0,    25,
      26,   131,    98,    99,   100,   101,   102,   103,     0,    98,
      99,   100,   101,   102,   103,   104,   105,   106,   107,   108,
     109,   110,   104,   105,   106,   107,   108,   109,   110,   132,
      98,    99,   100,   101,   102,   103,   137,    98,    99,   100,
     101,   102,   103,   104,   105,   106,   107,   108,   109,   110,
     104,   105,   106,   107,   108,   109,   110,   182,    98,    99,
     100,   101,   102,   103,   201,     0,     0,     0,     0,     0,
       0,   104,   105,   106,   107,   108,   109,   110,     0,     0,
     127,    98,    99,   100,   101,   102,   103,     0,     0,     0,
       0,     0,     0,     0,   104,   105,   106,   107,   108,   109,
     110,     0,     0,   128,    98,    99,   100,   101,   102,   103,
       0,     0,     0,     0,     0,     0,     0,   104,   105,   106,
     107,   108,   109,   110,     0,     0,   129,    98,    99,   100,
     101,   102,   103,     0,     0,     0,     0,     0,     0,     0,
     104,   105,   106,   107,   108,   109,   110,     0,     0,   130,
      98,    99,   100,   101,   102,   103,     0,     0,     0,     0,
       0,     0,     0,   104,   105,   106,   107,   108,   109,   110,
       0,     0,   165,    98,    99,   100,   101,   102,   103,     0,
      98,    99,   100,   101,   102,     0,   104,   105,   106,   107,
     108,   109,   110,   104,   105,   106,   107,   108,   109,   110,
      98,    99,   100,   101,     0,     0,     0,    98,    99,     0,
       0,     0,     0,   104,   105,   106,   107,   108,   109,   110,
     104,   105,   106,   107,   108,   109,   110,    87,     0,     0,
       0,     0,     0,     6,     7,     8,     9,    10,    11,    12,
      13,    42,    43,    44,    45,    46,    47,    48
};

static const yytype_int16 yycheck[] =
{
      44,    45,    46,    47,    48,    49,    50,     4,    28,     0,
      29,    42,    45,    46,    47,    48,    49,    61,    62,     4,
      64,    52,    47,    48,    49,    69,    36,    37,    38,    39,
      56,    52,    52,    52,    55,    36,    37,    52,    56,     3,
       4,     5,     6,     7,     8,    56,    52,     3,     4,     5,
       6,     7,     8,    28,    98,    99,   100,   101,   102,   103,
     104,   105,   106,   107,   108,   109,   110,    52,    29,     3,
     114,    27,    36,    37,     3,   159,     3,    53,   122,    52,
      36,    37,    46,    52,     3,     3,    50,     3,    52,   133,
      46,   135,    56,    52,    50,    52,     3,    42,     3,    52,
      56,   185,    19,     3,    42,     3,     4,     5,     6,     7,
       8,     3,    56,    52,   198,    18,    42,   161,   202,     3,
     164,    17,     3,    56,   121,    57,    57,    52,   172,    27,
     174,    51,    75,    57,    57,    57,   121,   203,    36,    37,
      -1,    -1,    -1,    -1,   188,   189,    -1,    -1,    46,    -1,
     194,    -1,    50,    -1,    -1,    -1,    -1,    -1,    56,     3,
       4,     5,     6,     7,     8,    -1,     3,     4,     5,     6,
       7,     8,    30,    31,    32,    33,    34,    35,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    43,    44,    45,    46,    47,
      48,    49,    36,    37,    52,    -1,    -1,    -1,    -1,    36,
      37,    -1,    46,    -1,    -1,    -1,    50,    -1,    -1,    46,
      -1,    -1,    56,    50,     3,    -1,    -1,    -1,    -1,    56,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    -1,
      19,    20,    21,    22,    23,    24,    25,    26,    -1,    30,
      31,    32,    33,    34,    35,    -1,    -1,    36,    37,    -1,
      -1,    -1,    43,    44,    45,    46,    47,    48,    49,    -1,
       3,    52,    -1,    52,    53,    54,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    -1,    19,    20,    21,    22,
      23,    24,    25,    26,    30,    31,    32,    33,    34,    35,
      -1,    -1,    -1,    36,    37,    -1,    -1,    43,    44,    45,
      46,    47,    48,    49,    -1,    -1,    -1,    -1,    -1,    52,
      53,    57,    30,    31,    32,    33,    34,    35,    -1,    30,
      31,    32,    33,    34,    35,    43,    44,    45,    46,    47,
      48,    49,    43,    44,    45,    46,    47,    48,    49,    57,
      30,    31,    32,    33,    34,    35,    57,    30,    31,    32,
      33,    34,    35,    43,    44,    45,    46,    47,    48,    49,
      43,    44,    45,    46,    47,    48,    49,    57,    30,    31,
      32,    33,    34,    35,    57,    -1,    -1,    -1,    -1,    -1,
      -1,    43,    44,    45,    46,    47,    48,    49,    -1,    -1,
      52,    30,    31,    32,    33,    34,    35,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    43,    44,    45,    46,    47,    48,
      49,    -1,    -1,    52,    30,    31,    32,    33,    34,    35,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    43,    44,    45,
      46,    47,    48,    49,    -1,    -1,    52,    30,    31,    32,
      33,    34,    35,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      43,    44,    45,    46,    47,    48,    49,    -1,    -1,    52,
      30,    31,    32,    33,    34,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    43,    44,    45,    46,    47,    48,    49,
      -1,    -1,    52,    30,    31,    32,    33,    34,    35,    -1,
      30,    31,    32,    33,    34,    -1,    43,    44,    45,    46,
      47,    48,    49,    43,    44,    45,    46,    47,    48,    49,
      30,    31,    32,    33,    -1,    -1,    -1,    30,    31,    -1,
      -1,    -1,    -1,    43,    44,    45,    46,    47,    48,    49,
      43,    44,    45,    46,    47,    48,    49,     3,    -1,    -1,
      -1,    -1,    -1,     9,    10,    11,    12,    13,    14,    15,
      16,    36,    37,    38,    39,    40,    41,    42
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    59,    60,     0,    61,     3,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    19,    20,    21,    22,    23,
      24,    25,    26,    36,    37,    52,    53,    62,    63,    65,
      66,    69,    70,    71,    77,    79,    81,    86,    88,    90,
      91,    92,    36,    37,    38,    39,    40,    41,    42,    56,
      56,    56,    80,     3,     4,     5,     6,     7,     8,    36,
      37,    46,    50,    52,    56,    93,    94,    52,    52,    28,
      87,    29,    89,     3,     3,    64,     3,    67,    52,    52,
      93,    93,    93,    93,    93,    93,    93,     3,    65,    83,
      63,    36,    37,     3,     3,    93,    93,    93,    30,    31,
      32,    33,    34,    35,    43,    44,    45,    46,    47,    48,
      49,    52,    27,    93,    28,    52,     3,    29,    52,    52,
      52,    61,    42,    52,     3,    68,    52,    52,    52,    52,
      52,    57,    57,    42,     3,    52,    19,    57,    93,    93,
      93,    93,    93,    93,    93,    93,    93,    93,    93,    93,
      93,    27,    93,     3,    54,    93,    52,    55,    72,    78,
      93,    42,    84,    93,    56,    52,     3,    62,    63,    76,
      76,    93,    52,    93,    42,    18,    73,     3,    36,    37,
      85,    93,    57,    93,    17,    75,    36,    37,    38,    39,
       3,     3,    57,    52,    56,    76,    93,    93,    82,    93,
      76,    57,    74,    76,    73
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    58,    60,    59,    61,    61,    62,    62,    62,    62,
      62,    62,    62,    62,    62,    62,    62,    62,    62,    62,
      64,    63,    65,    65,    65,    65,    65,    65,    65,    65,
      66,    66,    67,    66,    68,    68,    68,    69,    69,    69,
      69,    69,    70,    70,    70,    70,    72,    71,    73,    74,
      73,    75,    73,    76,    76,    78,    77,    80,    79,    82,
      81,    83,    83,    83,    84,    84,    85,    85,    85,    85,
      85,    85,    85,    85,    86,    87,    87,    87,    87,    88,
      89,    89,    90,    90,    91,    92,    93,    93,    93,    93,
      93,    93,    93,    93,    93,    93,    93,    93,    93,    93,
      93,    93,    93,    93,    93,    93,    93,    93,    94,    94,
      94,    94,    94
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     2,     0,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       0,     4,     1,     1,     1,     1,     1,     1,     1,     1,
       5,     3,     0,     4,     1,     3,     5,     4,     4,     4,
       4,     4,     3,     3,     3,     3,     0,     7,     0,     0,
       8,     0,     3,     1,     1,     0,     6,     0,     8,     0,
      10,     0,     4,     3,     0,     1,     0,     1,     2,     2,
       2,     2,     3,     3,     3,     2,     2,     3,     3,     3,
       2,     3,     3,     2,     2,     2,     1,     1,     2,     2,
       2,     2,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     2,     2,     3,     1,     1,
       1,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* $@1: %empty  */
#line 187 "parser.y"
      {
        /* Emit standard C++ header */
        emit("#include <iostream>\n");
        emit("#include <string>\n");
        emit("using namespace std;\n\n");
        emit("int main() {\n");
        indent_level++;
      }
#line 1509 "parser.tab.c"
    break;

  case 3: /* program: $@1 stmt_list  */
#line 196 "parser.y"
      {
        indent_level--;
        emit("\n    return 0;\n");
        emit("}\n");

        /* Write to output file */
        if (out_fp) {
            fprintf(out_fp, "%s", code_buf);
            fclose(out_fp);
            printf("\n[Compiler] Output written to output.txt\n");
        }
      }
#line 1526 "parser.tab.c"
    break;

  case 19: /* stmt: ';'  */
#line 235 "parser.y"
            { emit_indent(); emit(";\n"); }
#line 1532 "parser.tab.c"
    break;

  case 20: /* $@2: %empty  */
#line 243 "parser.y"
      { emit(" {\n"); scope_push(); indent_level++; }
#line 1538 "parser.tab.c"
    break;

  case 21: /* block: '{' $@2 stmt_list '}'  */
#line 246 "parser.y"
      { indent_level--; scope_pop(); emit_indent(); emit("}\n"); }
#line 1544 "parser.tab.c"
    break;

  case 22: /* type_spec: KW_INT  */
#line 253 "parser.y"
                 { (yyval.str_val) = strdup("int");    }
#line 1550 "parser.tab.c"
    break;

  case 23: /* type_spec: KW_FLOAT  */
#line 254 "parser.y"
                 { (yyval.str_val) = strdup("float");  }
#line 1556 "parser.tab.c"
    break;

  case 24: /* type_spec: KW_DOUBLE  */
#line 255 "parser.y"
                 { (yyval.str_val) = strdup("double"); }
#line 1562 "parser.tab.c"
    break;

  case 25: /* type_spec: KW_CHAR  */
#line 256 "parser.y"
                 { (yyval.str_val) = strdup("char");   }
#line 1568 "parser.tab.c"
    break;

  case 26: /* type_spec: KW_STRING  */
#line 257 "parser.y"
                 { (yyval.str_val) = strdup("string"); }
#line 1574 "parser.tab.c"
    break;

  case 27: /* type_spec: KW_BOOL  */
#line 258 "parser.y"
                 { (yyval.str_val) = strdup("bool");   }
#line 1580 "parser.tab.c"
    break;

  case 28: /* type_spec: KW_AUTO  */
#line 259 "parser.y"
                 { (yyval.str_val) = strdup("auto");   }
#line 1586 "parser.tab.c"
    break;

  case 29: /* type_spec: KW_VOID  */
#line 260 "parser.y"
                 { (yyval.str_val) = strdup("void");   }
#line 1592 "parser.tab.c"
    break;

  case 30: /* decl_stmt: type_spec IDENTIFIER '=' expr ';'  */
#line 272 "parser.y"
      {
        sym_insert((yyvsp[-3].str_val), (yyvsp[-4].str_val));
        emit_indent();
        emit("%s %s = %s;\n", (yyvsp[-4].str_val), (yyvsp[-3].str_val), (yyvsp[-1].str_val));
        free((yyvsp[-4].str_val)); free((yyvsp[-3].str_val)); free((yyvsp[-1].str_val));
      }
#line 1603 "parser.tab.c"
    break;

  case 31: /* decl_stmt: type_spec IDENTIFIER ';'  */
#line 280 "parser.y"
      {
        sym_insert((yyvsp[-1].str_val), (yyvsp[-2].str_val));
        emit_indent();
        emit("%s %s;\n", (yyvsp[-2].str_val), (yyvsp[-1].str_val));
        free((yyvsp[-2].str_val)); free((yyvsp[-1].str_val));
      }
#line 1614 "parser.tab.c"
    break;

  case 32: /* $@3: %empty  */
#line 287 "parser.y"
                { strncpy(multi_decl_type, (yyvsp[0].str_val), 63); }
#line 1620 "parser.tab.c"
    break;

  case 33: /* decl_stmt: type_spec $@3 id_list ';'  */
#line 288 "parser.y"
      {
        emit(";\n");
        free((yyvsp[-3].str_val));
        free((yyvsp[-1].str_val));
      }
#line 1630 "parser.tab.c"
    break;

  case 34: /* id_list: IDENTIFIER  */
#line 298 "parser.y"
      {
        /* First identifier in list — emit "    type name" */
        sym_insert((yyvsp[0].str_val), multi_decl_type);
        emit_indent();
        emit("%s %s", multi_decl_type, (yyvsp[0].str_val));
        (yyval.str_val) = (yyvsp[0].str_val);
      }
#line 1642 "parser.tab.c"
    break;

  case 35: /* id_list: id_list ',' IDENTIFIER  */
#line 306 "parser.y"
      {
        sym_insert((yyvsp[0].str_val), multi_decl_type);
        emit(", %s", (yyvsp[0].str_val));
        free((yyvsp[0].str_val));
        (yyval.str_val) = (yyvsp[-2].str_val);
      }
#line 1653 "parser.tab.c"
    break;

  case 36: /* id_list: id_list ',' IDENTIFIER '=' expr  */
#line 313 "parser.y"
      {
        sym_insert((yyvsp[-2].str_val), multi_decl_type);
        emit(", %s = %s", (yyvsp[-2].str_val), (yyvsp[0].str_val));
        free((yyvsp[-2].str_val)); free((yyvsp[0].str_val));
        (yyval.str_val) = (yyvsp[-4].str_val);
      }
#line 1664 "parser.tab.c"
    break;

  case 37: /* assign_stmt: IDENTIFIER '=' expr ';'  */
#line 327 "parser.y"
      {
        if (!sym_lookup((yyvsp[-3].str_val))) {
            /* New variable – infer type */
            const char *t = infer_type((yyvsp[-1].str_val));
            sym_insert((yyvsp[-3].str_val), t);
            emit_indent();
            emit("%s %s = %s;\n", t, (yyvsp[-3].str_val), (yyvsp[-1].str_val));
        } else {
            /* Already declared – plain assignment */
            emit_indent();
            emit("%s = %s;\n", (yyvsp[-3].str_val), (yyvsp[-1].str_val));
        }
        free((yyvsp[-3].str_val)); free((yyvsp[-1].str_val));
      }
#line 1683 "parser.tab.c"
    break;

  case 38: /* assign_stmt: IDENTIFIER OP_PLUSEQ expr ';'  */
#line 342 "parser.y"
                                     { emit_indent(); emit("%s += %s;\n",(yyvsp[-3].str_val),(yyvsp[-1].str_val)); free((yyvsp[-3].str_val));free((yyvsp[-1].str_val)); }
#line 1689 "parser.tab.c"
    break;

  case 39: /* assign_stmt: IDENTIFIER OP_MINUSEQ expr ';'  */
#line 343 "parser.y"
                                     { emit_indent(); emit("%s -= %s;\n",(yyvsp[-3].str_val),(yyvsp[-1].str_val)); free((yyvsp[-3].str_val));free((yyvsp[-1].str_val)); }
#line 1695 "parser.tab.c"
    break;

  case 40: /* assign_stmt: IDENTIFIER OP_MULEQ expr ';'  */
#line 344 "parser.y"
                                     { emit_indent(); emit("%s *= %s;\n",(yyvsp[-3].str_val),(yyvsp[-1].str_val)); free((yyvsp[-3].str_val));free((yyvsp[-1].str_val)); }
#line 1701 "parser.tab.c"
    break;

  case 41: /* assign_stmt: IDENTIFIER OP_DIVEQ expr ';'  */
#line 345 "parser.y"
                                     { emit_indent(); emit("%s /= %s;\n",(yyvsp[-3].str_val),(yyvsp[-1].str_val)); free((yyvsp[-3].str_val));free((yyvsp[-1].str_val)); }
#line 1707 "parser.tab.c"
    break;

  case 42: /* incdec_stmt: IDENTIFIER OP_INC ';'  */
#line 352 "parser.y"
                            { emit_indent(); emit("%s++;\n",(yyvsp[-2].str_val)); free((yyvsp[-2].str_val)); }
#line 1713 "parser.tab.c"
    break;

  case 43: /* incdec_stmt: IDENTIFIER OP_DEC ';'  */
#line 353 "parser.y"
                            { emit_indent(); emit("%s--;\n",(yyvsp[-2].str_val)); free((yyvsp[-2].str_val)); }
#line 1719 "parser.tab.c"
    break;

  case 44: /* incdec_stmt: OP_INC IDENTIFIER ';'  */
#line 354 "parser.y"
                            { emit_indent(); emit("++%s;\n",(yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); }
#line 1725 "parser.tab.c"
    break;

  case 45: /* incdec_stmt: OP_DEC IDENTIFIER ';'  */
#line 355 "parser.y"
                            { emit_indent(); emit("--%s;\n",(yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); }
#line 1731 "parser.tab.c"
    break;

  case 46: /* $@4: %empty  */
#line 363 "parser.y"
      { emit_indent(); emit("if (%s)", (yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); }
#line 1737 "parser.tab.c"
    break;

  case 48: /* opt_else: %empty  */
#line 369 "parser.y"
                            { (yyval.str_val) = NULL; }
#line 1743 "parser.tab.c"
    break;

  case 49: /* $@5: %empty  */
#line 371 "parser.y"
      { emit_indent(); emit("else if (%s)", (yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); }
#line 1749 "parser.tab.c"
    break;

  case 50: /* opt_else: KW_ELSE KW_IF '(' expr ')' $@5 block_or_stmt opt_else  */
#line 372 "parser.y"
                              { (yyval.str_val) = NULL; }
#line 1755 "parser.tab.c"
    break;

  case 51: /* $@6: %empty  */
#line 374 "parser.y"
      { emit_indent(); emit("else"); }
#line 1761 "parser.tab.c"
    break;

  case 52: /* opt_else: KW_ELSE $@6 block_or_stmt  */
#line 375 "parser.y"
                              { (yyval.str_val) = NULL; }
#line 1767 "parser.tab.c"
    break;

  case 55: /* $@7: %empty  */
#line 388 "parser.y"
      { emit_indent(); emit("while (%s)", (yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); }
#line 1773 "parser.tab.c"
    break;

  case 57: /* $@8: %empty  */
#line 397 "parser.y"
      { emit_indent(); emit("do"); }
#line 1779 "parser.tab.c"
    break;

  case 58: /* do_while_stmt: KW_DO $@8 block KW_WHILE '(' expr ')' ';'  */
#line 400 "parser.y"
      { emit_indent(); emit("while (%s);\n", (yyvsp[-2].str_val)); free((yyvsp[-2].str_val)); }
#line 1785 "parser.tab.c"
    break;

  case 59: /* $@9: %empty  */
#line 413 "parser.y"
      { emit(")"); }
#line 1791 "parser.tab.c"
    break;

  case 61: /* for_init: %empty  */
#line 419 "parser.y"
      { emit_indent(); emit("for ("); }
#line 1797 "parser.tab.c"
    break;

  case 62: /* for_init: type_spec IDENTIFIER '=' expr  */
#line 421 "parser.y"
      {
        sym_insert((yyvsp[-2].str_val), (yyvsp[-3].str_val));
        emit_indent();
        emit("for (%s %s = %s", (yyvsp[-3].str_val), (yyvsp[-2].str_val), (yyvsp[0].str_val));
        free((yyvsp[-3].str_val)); free((yyvsp[-2].str_val)); free((yyvsp[0].str_val));
      }
#line 1808 "parser.tab.c"
    break;

  case 63: /* for_init: IDENTIFIER '=' expr  */
#line 428 "parser.y"
      {
        if (!sym_lookup((yyvsp[-2].str_val))) {
            const char *t = infer_type((yyvsp[0].str_val));
            sym_insert((yyvsp[-2].str_val), t);
            emit_indent();
            emit("for (%s %s = %s", t, (yyvsp[-2].str_val), (yyvsp[0].str_val));
        } else {
            emit_indent();
            emit("for (%s = %s", (yyvsp[-2].str_val), (yyvsp[0].str_val));
        }
        free((yyvsp[-2].str_val)); free((yyvsp[0].str_val));
      }
#line 1825 "parser.tab.c"
    break;

  case 64: /* for_cond: %empty  */
#line 443 "parser.y"
                  { emit("; "); }
#line 1831 "parser.tab.c"
    break;

  case 65: /* for_cond: expr  */
#line 444 "parser.y"
                  { emit("; %s", (yyvsp[0].str_val)); free((yyvsp[0].str_val)); }
#line 1837 "parser.tab.c"
    break;

  case 67: /* for_step: expr  */
#line 449 "parser.y"
                     { emit("; %s", (yyvsp[0].str_val)); free((yyvsp[0].str_val)); }
#line 1843 "parser.tab.c"
    break;

  case 68: /* for_step: IDENTIFIER OP_INC  */
#line 450 "parser.y"
                        { emit("; %s++", (yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); }
#line 1849 "parser.tab.c"
    break;

  case 69: /* for_step: IDENTIFIER OP_DEC  */
#line 451 "parser.y"
                        { emit("; %s--", (yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); }
#line 1855 "parser.tab.c"
    break;

  case 70: /* for_step: OP_INC IDENTIFIER  */
#line 452 "parser.y"
                        { emit("; ++%s", (yyvsp[0].str_val)); free((yyvsp[0].str_val)); }
#line 1861 "parser.tab.c"
    break;

  case 71: /* for_step: OP_DEC IDENTIFIER  */
#line 453 "parser.y"
                        { emit("; --%s", (yyvsp[0].str_val)); free((yyvsp[0].str_val)); }
#line 1867 "parser.tab.c"
    break;

  case 72: /* for_step: IDENTIFIER OP_PLUSEQ expr  */
#line 454 "parser.y"
                                 { emit("; %s += %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); }
#line 1873 "parser.tab.c"
    break;

  case 73: /* for_step: IDENTIFIER OP_MINUSEQ expr  */
#line 455 "parser.y"
                                 { emit("; %s -= %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); }
#line 1879 "parser.tab.c"
    break;

  case 74: /* cout_stmt: KW_COUT cout_chain ';'  */
#line 464 "parser.y"
      { emit_indent(); emit("cout%s;\n", (yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); }
#line 1885 "parser.tab.c"
    break;

  case 75: /* cout_chain: OP_LSHIFT expr  */
#line 469 "parser.y"
      {
        char *buf = malloc(strlen((yyvsp[0].str_val)) + 8);
        sprintf(buf, " << %s", (yyvsp[0].str_val));
        free((yyvsp[0].str_val)); (yyval.str_val) = buf;
      }
#line 1895 "parser.tab.c"
    break;

  case 76: /* cout_chain: OP_LSHIFT KW_ENDL  */
#line 475 "parser.y"
      { (yyval.str_val) = strdup(" << endl"); }
#line 1901 "parser.tab.c"
    break;

  case 77: /* cout_chain: cout_chain OP_LSHIFT expr  */
#line 477 "parser.y"
      {
        char *buf = malloc(strlen((yyvsp[-2].str_val)) + strlen((yyvsp[0].str_val)) + 8);
        sprintf(buf, "%s << %s", (yyvsp[-2].str_val), (yyvsp[0].str_val));
        free((yyvsp[-2].str_val)); free((yyvsp[0].str_val)); (yyval.str_val) = buf;
      }
#line 1911 "parser.tab.c"
    break;

  case 78: /* cout_chain: cout_chain OP_LSHIFT KW_ENDL  */
#line 483 "parser.y"
      {
        char *buf = malloc(strlen((yyvsp[-2].str_val)) + 12);
        sprintf(buf, "%s << endl", (yyvsp[-2].str_val));
        free((yyvsp[-2].str_val)); (yyval.str_val) = buf;
      }
#line 1921 "parser.tab.c"
    break;

  case 79: /* cin_stmt: KW_CIN cin_chain ';'  */
#line 496 "parser.y"
      { emit_indent(); emit("cin%s;\n", (yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); }
#line 1927 "parser.tab.c"
    break;

  case 80: /* cin_chain: OP_RSHIFT IDENTIFIER  */
#line 501 "parser.y"
      {
        /* If unknown, infer as auto for now */
        if (!sym_lookup((yyvsp[0].str_val))) sym_insert((yyvsp[0].str_val), "auto");
        char *buf = malloc(strlen((yyvsp[0].str_val)) + 8);
        sprintf(buf, " >> %s", (yyvsp[0].str_val));
        free((yyvsp[0].str_val)); (yyval.str_val) = buf;
      }
#line 1939 "parser.tab.c"
    break;

  case 81: /* cin_chain: cin_chain OP_RSHIFT IDENTIFIER  */
#line 509 "parser.y"
      {
        if (!sym_lookup((yyvsp[0].str_val))) sym_insert((yyvsp[0].str_val), "auto");
        char *buf = malloc(strlen((yyvsp[-2].str_val)) + strlen((yyvsp[0].str_val)) + 8);
        sprintf(buf, "%s >> %s", (yyvsp[-2].str_val), (yyvsp[0].str_val));
        free((yyvsp[-2].str_val)); free((yyvsp[0].str_val)); (yyval.str_val) = buf;
      }
#line 1950 "parser.tab.c"
    break;

  case 82: /* return_stmt: KW_RETURN expr ';'  */
#line 521 "parser.y"
                         { emit_indent(); emit("return %s;\n",(yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); }
#line 1956 "parser.tab.c"
    break;

  case 83: /* return_stmt: KW_RETURN ';'  */
#line 522 "parser.y"
                         { emit_indent(); emit("return;\n"); }
#line 1962 "parser.tab.c"
    break;

  case 84: /* break_stmt: KW_BREAK ';'  */
#line 526 "parser.y"
                      { emit_indent(); emit("break;\n"); }
#line 1968 "parser.tab.c"
    break;

  case 85: /* continue_stmt: KW_CONTINUE ';'  */
#line 530 "parser.y"
                      { emit_indent(); emit("continue;\n"); }
#line 1974 "parser.tab.c"
    break;

  case 86: /* expr: literal  */
#line 537 "parser.y"
                            { (yyval.str_val) = (yyvsp[0].str_val); }
#line 1980 "parser.tab.c"
    break;

  case 87: /* expr: IDENTIFIER  */
#line 538 "parser.y"
                            { (yyval.str_val) = (yyvsp[0].str_val); }
#line 1986 "parser.tab.c"
    break;

  case 88: /* expr: IDENTIFIER OP_INC  */
#line 539 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-1].str_val))+4); sprintf(b,"%s++",(yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); (yyval.str_val)=b; }
#line 1992 "parser.tab.c"
    break;

  case 89: /* expr: IDENTIFIER OP_DEC  */
#line 540 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-1].str_val))+4); sprintf(b,"%s--",(yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); (yyval.str_val)=b; }
#line 1998 "parser.tab.c"
    break;

  case 90: /* expr: OP_INC IDENTIFIER  */
#line 541 "parser.y"
                            { char *b=malloc(strlen((yyvsp[0].str_val))+4); sprintf(b,"++%s",(yyvsp[0].str_val)); free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2004 "parser.tab.c"
    break;

  case 91: /* expr: OP_DEC IDENTIFIER  */
#line 542 "parser.y"
                            { char *b=malloc(strlen((yyvsp[0].str_val))+4); sprintf(b,"--%s",(yyvsp[0].str_val)); free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2010 "parser.tab.c"
    break;

  case 92: /* expr: expr '+' expr  */
#line 543 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+4); sprintf(b,"%s + %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2016 "parser.tab.c"
    break;

  case 93: /* expr: expr '-' expr  */
#line 544 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+4); sprintf(b,"%s - %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2022 "parser.tab.c"
    break;

  case 94: /* expr: expr '*' expr  */
#line 545 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+4); sprintf(b,"%s * %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2028 "parser.tab.c"
    break;

  case 95: /* expr: expr '/' expr  */
#line 546 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+4); sprintf(b,"%s / %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2034 "parser.tab.c"
    break;

  case 96: /* expr: expr '%' expr  */
#line 547 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+4); sprintf(b,"%s %% %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2040 "parser.tab.c"
    break;

  case 97: /* expr: expr '<' expr  */
#line 548 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+4); sprintf(b,"%s < %s",(yyvsp[-2].str_val),(yyvsp[0].str_val));  free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2046 "parser.tab.c"
    break;

  case 98: /* expr: expr '>' expr  */
#line 549 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+4); sprintf(b,"%s > %s",(yyvsp[-2].str_val),(yyvsp[0].str_val));  free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2052 "parser.tab.c"
    break;

  case 99: /* expr: expr OP_LE expr  */
#line 550 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+5); sprintf(b,"%s <= %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2058 "parser.tab.c"
    break;

  case 100: /* expr: expr OP_GE expr  */
#line 551 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+5); sprintf(b,"%s >= %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2064 "parser.tab.c"
    break;

  case 101: /* expr: expr OP_EQ expr  */
#line 552 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+5); sprintf(b,"%s == %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2070 "parser.tab.c"
    break;

  case 102: /* expr: expr OP_NEQ expr  */
#line 553 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+5); sprintf(b,"%s != %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2076 "parser.tab.c"
    break;

  case 103: /* expr: expr OP_AND expr  */
#line 554 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+6); sprintf(b,"%s && %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2082 "parser.tab.c"
    break;

  case 104: /* expr: expr OP_OR expr  */
#line 555 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-2].str_val))+strlen((yyvsp[0].str_val))+6); sprintf(b,"%s || %s",(yyvsp[-2].str_val),(yyvsp[0].str_val)); free((yyvsp[-2].str_val));free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2088 "parser.tab.c"
    break;

  case 105: /* expr: '!' expr  */
#line 556 "parser.y"
                            { char *b=malloc(strlen((yyvsp[0].str_val))+3); sprintf(b,"!%s",(yyvsp[0].str_val)); free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2094 "parser.tab.c"
    break;

  case 106: /* expr: '-' expr  */
#line 557 "parser.y"
                            { char *b=malloc(strlen((yyvsp[0].str_val))+3); sprintf(b,"-%s",(yyvsp[0].str_val)); free((yyvsp[0].str_val)); (yyval.str_val)=b; }
#line 2100 "parser.tab.c"
    break;

  case 107: /* expr: '(' expr ')'  */
#line 558 "parser.y"
                            { char *b=malloc(strlen((yyvsp[-1].str_val))+3); sprintf(b,"(%s)",(yyvsp[-1].str_val)); free((yyvsp[-1].str_val)); (yyval.str_val)=b; }
#line 2106 "parser.tab.c"
    break;

  case 108: /* literal: INT_LITERAL  */
#line 565 "parser.y"
                    { (yyval.str_val) = (yyvsp[0].str_val); }
#line 2112 "parser.tab.c"
    break;

  case 109: /* literal: FLOAT_LITERAL  */
#line 566 "parser.y"
                    { (yyval.str_val) = (yyvsp[0].str_val); }
#line 2118 "parser.tab.c"
    break;

  case 110: /* literal: STR_LITERAL  */
#line 567 "parser.y"
                    { (yyval.str_val) = (yyvsp[0].str_val); }
#line 2124 "parser.tab.c"
    break;

  case 111: /* literal: CHAR_LITERAL  */
#line 568 "parser.y"
                    { (yyval.str_val) = (yyvsp[0].str_val); }
#line 2130 "parser.tab.c"
    break;

  case 112: /* literal: BOOL_LITERAL  */
#line 569 "parser.y"
                    { (yyval.str_val) = (yyvsp[0].str_val); }
#line 2136 "parser.tab.c"
    break;


#line 2140 "parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 572 "parser.y"


/* ==================================================================
   ERROR HANDLER
   ================================================================== */
void yyerror(const char *s) {
    fprintf(stderr, "\n[Parser Error] Line %d: %s\n", line_num, s);
}

/* ==================================================================
   MAIN  (entry point - reading is done from main.cpp via pipe/arg)
   ================================================================== */
int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file.cpl> [output_file.txt]\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        fprintf(stderr, "Error: Cannot open input file '%s'\n", argv[1]);
        return 1;
    }

    const char *out_name = (argc >= 3) ? argv[2] : "output.txt";
    out_fp = fopen(out_name, "w");
    if (!out_fp) {
        fprintf(stderr, "Error: Cannot open output file '%s'\n", out_name);
        fclose(yyin);
        return 1;
    }

    printf("==============================================\n");
    printf("  C++ LITE COMPILER  —  Auto Type Inference  \n");
    printf("==============================================\n");
    printf("[Compiler] Parsing '%s' ...\n\n", argv[1]);

    int result = yyparse();

    fclose(yyin);

    if (result == 0) {
        printf("[Compiler] Compilation SUCCESSFUL\n");
        printf("[Compiler] Output: %s\n", out_name);
    } else {
        printf("[Compiler] Compilation FAILED — see errors above\n");
        fclose(out_fp);
        return 1;
    }

    return 0;
}
