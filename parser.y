%{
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

%}

/* ------------------------------------------------------------------ */
/*  Union for semantic values                                          */
/* ------------------------------------------------------------------ */
%union {
    char *str_val;
}

/* ------------------------------------------------------------------ */
/*  Tokens                                                             */
/* ------------------------------------------------------------------ */
%token <str_val> IDENTIFIER INT_LITERAL FLOAT_LITERAL
%token <str_val> STR_LITERAL CHAR_LITERAL BOOL_LITERAL

%token KW_INT KW_FLOAT KW_DOUBLE KW_CHAR KW_STRING KW_BOOL KW_VOID KW_AUTO
%token KW_IF KW_ELSE KW_WHILE KW_FOR KW_DO
%token KW_RETURN KW_BREAK KW_CONTINUE
%token KW_COUT KW_CIN KW_ENDL

%token OP_LSHIFT OP_RSHIFT
%token OP_LE OP_GE OP_EQ OP_NEQ
%token OP_AND OP_OR
%token OP_INC OP_DEC
%token OP_PLUSEQ OP_MINUSEQ OP_MULEQ OP_DIVEQ

%type <str_val> expr literal type_spec opt_else
%type <str_val> cout_chain cin_chain
%type <str_val> id_list

/* ------------------------------------------------------------------ */
/*  Operator precedence  (lowest → highest)                           */
/* ------------------------------------------------------------------ */
%right '=' OP_PLUSEQ OP_MINUSEQ OP_MULEQ OP_DIVEQ
%left  OP_OR
%left  OP_AND
%left  OP_EQ OP_NEQ
%left  '<' '>' OP_LE OP_GE
%left  '+' '-'
%left  '*' '/' '%'
%right '!' UMINUS
%left  OP_INC OP_DEC

%start program

%%

/* ==================================================================
   TOP-LEVEL PROGRAM
   ================================================================== */
program
    : {
        /* Emit standard C++ header */
        emit("#include <iostream>\n");
        emit("#include <string>\n");
        emit("using namespace std;\n\n");
        emit("int main() {\n");
        indent_level++;
      }
      stmt_list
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
    ;

/* ==================================================================
   STATEMENT LIST
   ================================================================== */
stmt_list
    : /* empty */
    | stmt_list stmt
    ;

/* ==================================================================
   SINGLE STATEMENT
   ================================================================== */
stmt
    : decl_stmt
    | assign_stmt
    | incdec_stmt
    | if_stmt
    | while_stmt
    | do_while_stmt
    | for_stmt
    | cout_stmt
    | cin_stmt
    | return_stmt
    | break_stmt
    | continue_stmt
    | block
    | ';'   { emit_indent(); emit(";\n"); }
    ;

/* ==================================================================
   BLOCK  { stmt_list }
   ================================================================== */
block
    : '{'
      { emit(" {\n"); scope_push(); indent_level++; }
      stmt_list
      '}'
      { indent_level--; scope_pop(); emit_indent(); emit("}\n"); }
    ;

/* ==================================================================
   TYPE SPECIFIER  (explicit type keyword)
   ================================================================== */
type_spec
    : KW_INT     { $$ = strdup("int");    }
    | KW_FLOAT   { $$ = strdup("float");  }
    | KW_DOUBLE  { $$ = strdup("double"); }
    | KW_CHAR    { $$ = strdup("char");   }
    | KW_STRING  { $$ = strdup("string"); }
    | KW_BOOL    { $$ = strdup("bool");   }
    | KW_AUTO    { $$ = strdup("auto");   }
    | KW_VOID    { $$ = strdup("void");   }
    ;

/* ==================================================================
   DECLARATION STATEMENT
   Cases:
     (A) Typed:      int  a = expr;   or   int a;
     (B) Pythonic:   a = 23;          (type inferred)
   ================================================================== */
decl_stmt
    /* (A) Typed with initializer */
    : type_spec IDENTIFIER '=' expr ';'
      {
        sym_insert($2, $1);
        emit_indent();
        emit("%s %s = %s;\n", $1, $2, $4);
        free($1); free($2); free($4);
      }
    /* (A) Typed without initializer */
    | type_spec IDENTIFIER ';'
      {
        sym_insert($2, $1);
        emit_indent();
        emit("%s %s;\n", $1, $2);
        free($1); free($2);
      }
    /* (A) Typed multi-decl: int a, b, c; */
    | type_spec { strncpy(multi_decl_type, $1, 63); } id_list ';'
      {
        emit(";\n");
        free($1);
        free($3);
      }
    ;

/* list of identifiers for multi-decl (with optional initializers) */
id_list
    : IDENTIFIER
      {
        /* First identifier in list — emit "    type name" */
        sym_insert($1, multi_decl_type);
        emit_indent();
        emit("%s %s", multi_decl_type, $1);
        $$ = $1;
      }
    | id_list ',' IDENTIFIER
      {
        sym_insert($3, multi_decl_type);
        emit(", %s", $3);
        free($3);
        $$ = $1;
      }
    | id_list ',' IDENTIFIER '=' expr
      {
        sym_insert($3, multi_decl_type);
        emit(", %s = %s", $3, $5);
        free($3); free($5);
        $$ = $1;
      }
    ;

/* ==================================================================
   ASSIGNMENT STATEMENT  (also handles pythonic auto-type decl)
   ================================================================== */
assign_stmt
    /* Python-style: a = expr;  — declare+assign with inferred type */
    : IDENTIFIER '=' expr ';'
      {
        if (!sym_lookup($1)) {
            /* New variable – infer type */
            const char *t = infer_type($3);
            sym_insert($1, t);
            emit_indent();
            emit("%s %s = %s;\n", t, $1, $3);
        } else {
            /* Already declared – plain assignment */
            emit_indent();
            emit("%s = %s;\n", $1, $3);
        }
        free($1); free($3);
      }
    /* Compound assignments */
    | IDENTIFIER OP_PLUSEQ  expr ';' { emit_indent(); emit("%s += %s;\n",$1,$3); free($1);free($3); }
    | IDENTIFIER OP_MINUSEQ expr ';' { emit_indent(); emit("%s -= %s;\n",$1,$3); free($1);free($3); }
    | IDENTIFIER OP_MULEQ   expr ';' { emit_indent(); emit("%s *= %s;\n",$1,$3); free($1);free($3); }
    | IDENTIFIER OP_DIVEQ   expr ';' { emit_indent(); emit("%s /= %s;\n",$1,$3); free($1);free($3); }
    ;

/* ==================================================================
   INCREMENT / DECREMENT STATEMENT
   ================================================================== */
incdec_stmt
    : IDENTIFIER OP_INC ';' { emit_indent(); emit("%s++;\n",$1); free($1); }
    | IDENTIFIER OP_DEC ';' { emit_indent(); emit("%s--;\n",$1); free($1); }
    | OP_INC IDENTIFIER ';' { emit_indent(); emit("++%s;\n",$2); free($2); }
    | OP_DEC IDENTIFIER ';' { emit_indent(); emit("--%s;\n",$2); free($2); }
    ;

/* ==================================================================
   IF / ELSE IF / ELSE
   ================================================================== */
if_stmt
    : KW_IF '(' expr ')'
      { emit_indent(); emit("if (%s)", $3); free($3); }
      block_or_stmt
      opt_else
    ;

opt_else
    : /* empty */           { $$ = NULL; }
    | KW_ELSE KW_IF '(' expr ')'
      { emit_indent(); emit("else if (%s)", $4); free($4); }
      block_or_stmt opt_else  { $$ = NULL; }
    | KW_ELSE
      { emit_indent(); emit("else"); }
      block_or_stmt           { $$ = NULL; }
    ;

block_or_stmt
    : block
    | stmt
    ;

/* ==================================================================
   WHILE LOOP
   ================================================================== */
while_stmt
    : KW_WHILE '(' expr ')'
      { emit_indent(); emit("while (%s)", $3); free($3); }
      block_or_stmt
    ;

/* ==================================================================
   DO-WHILE LOOP
   ================================================================== */
do_while_stmt
    : KW_DO
      { emit_indent(); emit("do"); }
      block
      KW_WHILE '(' expr ')' ';'
      { emit_indent(); emit("while (%s);\n", $6); free($6); }
    ;

/* ==================================================================
   FOR LOOP
   Supports:  for (init; cond; step)
   init can be:  type id = expr   |   id = expr   |  empty
   ================================================================== */
for_stmt
    : KW_FOR '('
      for_init ';'
      for_cond ';'
      for_step ')'
      { emit(")"); }
      block_or_stmt
    ;

for_init
    : /* empty */
      { emit_indent(); emit("for ("); }
    | type_spec IDENTIFIER '=' expr
      {
        sym_insert($2, $1);
        emit_indent();
        emit("for (%s %s = %s", $1, $2, $4);
        free($1); free($2); free($4);
      }
    | IDENTIFIER '=' expr
      {
        if (!sym_lookup($1)) {
            const char *t = infer_type($3);
            sym_insert($1, t);
            emit_indent();
            emit("for (%s %s = %s", t, $1, $3);
        } else {
            emit_indent();
            emit("for (%s = %s", $1, $3);
        }
        free($1); free($3);
      }
    ;

for_cond
    : /* empty */ { emit("; "); }
    | expr        { emit("; %s", $1); free($1); }
    ;

for_step
    : /* empty */
    | expr           { emit("; %s", $1); free($1); }
    | IDENTIFIER OP_INC { emit("; %s++", $1); free($1); }
    | IDENTIFIER OP_DEC { emit("; %s--", $1); free($1); }
    | OP_INC IDENTIFIER { emit("; ++%s", $2); free($2); }
    | OP_DEC IDENTIFIER { emit("; --%s", $2); free($2); }
    | IDENTIFIER OP_PLUSEQ  expr { emit("; %s += %s",$1,$3); free($1);free($3); }
    | IDENTIFIER OP_MINUSEQ expr { emit("; %s -= %s",$1,$3); free($1);free($3); }
    ;

/* ==================================================================
   COUT STATEMENT
   cout << expr << expr << endl;
   ================================================================== */
cout_stmt
    : KW_COUT cout_chain ';'
      { emit_indent(); emit("cout%s;\n", $2); free($2); }
    ;

cout_chain
    : OP_LSHIFT expr
      {
        char *buf = malloc(strlen($2) + 8);
        sprintf(buf, " << %s", $2);
        free($2); $$ = buf;
      }
    | OP_LSHIFT KW_ENDL
      { $$ = strdup(" << endl"); }
    | cout_chain OP_LSHIFT expr
      {
        char *buf = malloc(strlen($1) + strlen($3) + 8);
        sprintf(buf, "%s << %s", $1, $3);
        free($1); free($3); $$ = buf;
      }
    | cout_chain OP_LSHIFT KW_ENDL
      {
        char *buf = malloc(strlen($1) + 12);
        sprintf(buf, "%s << endl", $1);
        free($1); $$ = buf;
      }
    ;

/* ==================================================================
   CIN STATEMENT
   cin >> var >> var;
   ================================================================== */
cin_stmt
    : KW_CIN cin_chain ';'
      { emit_indent(); emit("cin%s;\n", $2); free($2); }
    ;

cin_chain
    : OP_RSHIFT IDENTIFIER
      {
        /* If unknown, infer as auto for now */
        if (!sym_lookup($2)) sym_insert($2, "auto");
        char *buf = malloc(strlen($2) + 8);
        sprintf(buf, " >> %s", $2);
        free($2); $$ = buf;
      }
    | cin_chain OP_RSHIFT IDENTIFIER
      {
        if (!sym_lookup($3)) sym_insert($3, "auto");
        char *buf = malloc(strlen($1) + strlen($3) + 8);
        sprintf(buf, "%s >> %s", $1, $3);
        free($1); free($3); $$ = buf;
      }
    ;

/* ==================================================================
   RETURN / BREAK / CONTINUE
   ================================================================== */
return_stmt
    : KW_RETURN expr ';' { emit_indent(); emit("return %s;\n",$2); free($2); }
    | KW_RETURN ';'      { emit_indent(); emit("return;\n"); }
    ;

break_stmt
    : KW_BREAK ';'    { emit_indent(); emit("break;\n"); }
    ;

continue_stmt
    : KW_CONTINUE ';' { emit_indent(); emit("continue;\n"); }
    ;

/* ==================================================================
   EXPRESSIONS
   ================================================================== */
expr
    : literal               { $$ = $1; }
    | IDENTIFIER            { $$ = $1; }
    | IDENTIFIER OP_INC     { char *b=malloc(strlen($1)+4); sprintf(b,"%s++",$1); free($1); $$=b; }
    | IDENTIFIER OP_DEC     { char *b=malloc(strlen($1)+4); sprintf(b,"%s--",$1); free($1); $$=b; }
    | OP_INC IDENTIFIER     { char *b=malloc(strlen($2)+4); sprintf(b,"++%s",$2); free($2); $$=b; }
    | OP_DEC IDENTIFIER     { char *b=malloc(strlen($2)+4); sprintf(b,"--%s",$2); free($2); $$=b; }
    | expr '+' expr         { char *b=malloc(strlen($1)+strlen($3)+4); sprintf(b,"%s + %s",$1,$3); free($1);free($3); $$=b; }
    | expr '-' expr         { char *b=malloc(strlen($1)+strlen($3)+4); sprintf(b,"%s - %s",$1,$3); free($1);free($3); $$=b; }
    | expr '*' expr         { char *b=malloc(strlen($1)+strlen($3)+4); sprintf(b,"%s * %s",$1,$3); free($1);free($3); $$=b; }
    | expr '/' expr         { char *b=malloc(strlen($1)+strlen($3)+4); sprintf(b,"%s / %s",$1,$3); free($1);free($3); $$=b; }
    | expr '%' expr         { char *b=malloc(strlen($1)+strlen($3)+4); sprintf(b,"%s %% %s",$1,$3); free($1);free($3); $$=b; }
    | expr '<' expr         { char *b=malloc(strlen($1)+strlen($3)+4); sprintf(b,"%s < %s",$1,$3);  free($1);free($3); $$=b; }
    | expr '>' expr         { char *b=malloc(strlen($1)+strlen($3)+4); sprintf(b,"%s > %s",$1,$3);  free($1);free($3); $$=b; }
    | expr OP_LE expr       { char *b=malloc(strlen($1)+strlen($3)+5); sprintf(b,"%s <= %s",$1,$3); free($1);free($3); $$=b; }
    | expr OP_GE expr       { char *b=malloc(strlen($1)+strlen($3)+5); sprintf(b,"%s >= %s",$1,$3); free($1);free($3); $$=b; }
    | expr OP_EQ expr       { char *b=malloc(strlen($1)+strlen($3)+5); sprintf(b,"%s == %s",$1,$3); free($1);free($3); $$=b; }
    | expr OP_NEQ expr      { char *b=malloc(strlen($1)+strlen($3)+5); sprintf(b,"%s != %s",$1,$3); free($1);free($3); $$=b; }
    | expr OP_AND expr      { char *b=malloc(strlen($1)+strlen($3)+6); sprintf(b,"%s && %s",$1,$3); free($1);free($3); $$=b; }
    | expr OP_OR expr       { char *b=malloc(strlen($1)+strlen($3)+6); sprintf(b,"%s || %s",$1,$3); free($1);free($3); $$=b; }
    | '!' expr              { char *b=malloc(strlen($2)+3); sprintf(b,"!%s",$2); free($2); $$=b; }
    | '-' expr %prec UMINUS { char *b=malloc(strlen($2)+3); sprintf(b,"-%s",$2); free($2); $$=b; }
    | '(' expr ')'          { char *b=malloc(strlen($2)+3); sprintf(b,"(%s)",$2); free($2); $$=b; }
    ;

/* ==================================================================
   LITERALS
   ================================================================== */
literal
    : INT_LITERAL   { $$ = $1; }
    | FLOAT_LITERAL { $$ = $1; }
    | STR_LITERAL   { $$ = $1; }
    | CHAR_LITERAL  { $$ = $1; }
    | BOOL_LITERAL  { $$ = $1; }
    ;

%%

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