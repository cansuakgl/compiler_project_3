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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int yylex();
extern int yylineno;
extern char* yytext;
extern FILE* yyin;

void yyerror(const char *s) {
    fprintf(stderr, "Parse error: %s at line %d\n", s, yylineno);
}
#line 27 "parser.y"

#include "ast.h"
#include "semantic_analyzer.h"
#ifndef SEMANTIC_ONLY
#include "codegen/codegen.h"
#include "codegen/vm.h"
#endif
ASTNode* ast_root = NULL;

#line 95 "parser.tab.c"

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
  YYSYMBOL_TOKEN_VAR = 3,                  /* TOKEN_VAR  */
  YYSYMBOL_TOKEN_IF = 4,                   /* TOKEN_IF  */
  YYSYMBOL_TOKEN_ELSE = 5,                 /* TOKEN_ELSE  */
  YYSYMBOL_TOKEN_WHILE = 6,                /* TOKEN_WHILE  */
  YYSYMBOL_TOKEN_FOR = 7,                  /* TOKEN_FOR  */
  YYSYMBOL_TOKEN_RETURN = 8,               /* TOKEN_RETURN  */
  YYSYMBOL_TOKEN_FUNK = 9,                 /* TOKEN_FUNK  */
  YYSYMBOL_TOKEN_TRUE = 10,                /* TOKEN_TRUE  */
  YYSYMBOL_TOKEN_FALSE = 11,               /* TOKEN_FALSE  */
  YYSYMBOL_TOKEN_NULL = 12,                /* TOKEN_NULL  */
  YYSYMBOL_TOKEN_PRINT = 13,               /* TOKEN_PRINT  */
  YYSYMBOL_TOKEN_IN = 14,                  /* TOKEN_IN  */
  YYSYMBOL_TOKEN_TO = 15,                  /* TOKEN_TO  */
  YYSYMBOL_TOKEN_FROM = 16,                /* TOKEN_FROM  */
  YYSYMBOL_TOKEN_DEMAND = 17,              /* TOKEN_DEMAND  */
  YYSYMBOL_TOKEN_INT = 18,                 /* TOKEN_INT  */
  YYSYMBOL_TOKEN_STR = 19,                 /* TOKEN_STR  */
  YYSYMBOL_TOKEN_BOOL = 20,                /* TOKEN_BOOL  */
  YYSYMBOL_TOKEN_LIST = 21,                /* TOKEN_LIST  */
  YYSYMBOL_TOKEN_IDENTIFIER = 22,          /* TOKEN_IDENTIFIER  */
  YYSYMBOL_TOKEN_INT_LITERAL = 23,         /* TOKEN_INT_LITERAL  */
  YYSYMBOL_TOKEN_STR_LITERAL = 24,         /* TOKEN_STR_LITERAL  */
  YYSYMBOL_TOKEN_PLUS = 25,                /* TOKEN_PLUS  */
  YYSYMBOL_TOKEN_MINUS = 26,               /* TOKEN_MINUS  */
  YYSYMBOL_TOKEN_MUL = 27,                 /* TOKEN_MUL  */
  YYSYMBOL_TOKEN_DIV = 28,                 /* TOKEN_DIV  */
  YYSYMBOL_TOKEN_GT = 29,                  /* TOKEN_GT  */
  YYSYMBOL_TOKEN_LT = 30,                  /* TOKEN_LT  */
  YYSYMBOL_TOKEN_GTE = 31,                 /* TOKEN_GTE  */
  YYSYMBOL_TOKEN_LTE = 32,                 /* TOKEN_LTE  */
  YYSYMBOL_TOKEN_EQ = 33,                  /* TOKEN_EQ  */
  YYSYMBOL_TOKEN_NEQ = 34,                 /* TOKEN_NEQ  */
  YYSYMBOL_TOKEN_ASSIGN = 35,              /* TOKEN_ASSIGN  */
  YYSYMBOL_TOKEN_LPAREN = 36,              /* TOKEN_LPAREN  */
  YYSYMBOL_TOKEN_RPAREN = 37,              /* TOKEN_RPAREN  */
  YYSYMBOL_TOKEN_LBRACE = 38,              /* TOKEN_LBRACE  */
  YYSYMBOL_TOKEN_RBRACE = 39,              /* TOKEN_RBRACE  */
  YYSYMBOL_TOKEN_SEMICOLON = 40,           /* TOKEN_SEMICOLON  */
  YYSYMBOL_TOKEN_COMMA = 41,               /* TOKEN_COMMA  */
  YYSYMBOL_TOKEN_LBRACKET = 42,            /* TOKEN_LBRACKET  */
  YYSYMBOL_TOKEN_RBRACKET = 43,            /* TOKEN_RBRACKET  */
  YYSYMBOL_TOKEN_COLON = 44,               /* TOKEN_COLON  */
  YYSYMBOL_TOKEN_EOF = 45,                 /* TOKEN_EOF  */
  YYSYMBOL_TOKEN_NEWLINE = 46,             /* TOKEN_NEWLINE  */
  YYSYMBOL_TOKEN_ERROR = 47,               /* TOKEN_ERROR  */
  YYSYMBOL_TOKEN_COMMENT = 48,             /* TOKEN_COMMENT  */
  YYSYMBOL_YYACCEPT = 49,                  /* $accept  */
  YYSYMBOL_program = 50,                   /* program  */
  YYSYMBOL_terminator = 51,                /* terminator  */
  YYSYMBOL_statement_list = 52,            /* statement_list  */
  YYSYMBOL_simple_stmt = 53,               /* simple_stmt  */
  YYSYMBOL_compound_stmt = 54,             /* compound_stmt  */
  YYSYMBOL_type_specifier = 55,            /* type_specifier  */
  YYSYMBOL_var_decl = 56,                  /* var_decl  */
  YYSYMBOL_func_decl = 57,                 /* func_decl  */
  YYSYMBOL_param_list_opt = 58,            /* param_list_opt  */
  YYSYMBOL_param_list = 59,                /* param_list  */
  YYSYMBOL_block = 60,                     /* block  */
  YYSYMBOL_statement_block = 61,           /* statement_block  */
  YYSYMBOL_if_block_stmt = 62,             /* if_block_stmt  */
  YYSYMBOL_else_if_chain = 63,             /* else_if_chain  */
  YYSYMBOL_else_clause = 64,               /* else_clause  */
  YYSYMBOL_while_stmt = 65,                /* while_stmt  */
  YYSYMBOL_for_stmt = 66,                  /* for_stmt  */
  YYSYMBOL_list_literal = 67,              /* list_literal  */
  YYSYMBOL_list_items = 68,                /* list_items  */
  YYSYMBOL_arg_list_opt = 69,              /* arg_list_opt  */
  YYSYMBOL_arg_list = 70,                  /* arg_list  */
  YYSYMBOL_expression = 71                 /* expression  */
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
#define YYLAST   385

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  49
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  23
/* YYNRULES -- Number of rules.  */
#define YYNRULES  77
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  145

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   303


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
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    88,    88,   102,   106,   107,   111,   115,   116,   120,
     122,   127,   132,   137,   140,   146,   154,   155,   156,   157,
     161,   163,   164,   165,   169,   175,   183,   192,   193,   197,
     202,   209,   213,   222,   226,   227,   231,   235,   236,   240,
     246,   253,   260,   271,   277,   287,   291,   300,   308,   318,
     319,   323,   328,   335,   336,   340,   345,   352,   354,   355,
     356,   357,   358,   360,   366,   372,   378,   385,   391,   397,
     403,   409,   415,   425,   430,   433,   439,   445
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
  "\"end of file\"", "error", "\"invalid token\"", "TOKEN_VAR",
  "TOKEN_IF", "TOKEN_ELSE", "TOKEN_WHILE", "TOKEN_FOR", "TOKEN_RETURN",
  "TOKEN_FUNK", "TOKEN_TRUE", "TOKEN_FALSE", "TOKEN_NULL", "TOKEN_PRINT",
  "TOKEN_IN", "TOKEN_TO", "TOKEN_FROM", "TOKEN_DEMAND", "TOKEN_INT",
  "TOKEN_STR", "TOKEN_BOOL", "TOKEN_LIST", "TOKEN_IDENTIFIER",
  "TOKEN_INT_LITERAL", "TOKEN_STR_LITERAL", "TOKEN_PLUS", "TOKEN_MINUS",
  "TOKEN_MUL", "TOKEN_DIV", "TOKEN_GT", "TOKEN_LT", "TOKEN_GTE",
  "TOKEN_LTE", "TOKEN_EQ", "TOKEN_NEQ", "TOKEN_ASSIGN", "TOKEN_LPAREN",
  "TOKEN_RPAREN", "TOKEN_LBRACE", "TOKEN_RBRACE", "TOKEN_SEMICOLON",
  "TOKEN_COMMA", "TOKEN_LBRACKET", "TOKEN_RBRACKET", "TOKEN_COLON",
  "TOKEN_EOF", "TOKEN_NEWLINE", "TOKEN_ERROR", "TOKEN_COMMENT", "$accept",
  "program", "terminator", "statement_list", "simple_stmt",
  "compound_stmt", "type_specifier", "var_decl", "func_decl",
  "param_list_opt", "param_list", "block", "statement_block",
  "if_block_stmt", "else_if_chain", "else_clause", "while_stmt",
  "for_stmt", "list_literal", "list_items", "arg_list_opt", "arg_list",
  "expression", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-70)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     -70,     4,   144,   -70,   -15,   -23,    -3,    -4,    -2,    13,
     -70,   -70,   -70,     7,    -2,   -70,   -70,   -70,   -70,    23,
     -70,   -70,    -2,    -2,   161,   -70,   -70,   -70,    17,   -70,
      43,   -70,   -70,   -70,   -70,   -70,   -70,   217,    32,    -2,
      -2,     3,   343,    34,    -2,   343,    -2,    26,   235,   -70,
     -18,   343,   -70,    51,    -2,    -2,    -2,    -2,    -2,    -2,
      -2,    -2,    -2,    -2,    -2,    -2,    -2,   253,   271,    -2,
      -2,    54,    55,    47,   343,    56,   -70,    -2,   -70,    -2,
     -16,   -16,    26,    26,     2,     2,     2,     2,    53,    53,
     343,   198,   343,    58,    58,   289,   180,   -70,    69,    60,
      57,   -70,    -2,   -70,   343,   343,   -70,   -70,    95,   -70,
     -70,    -2,   -70,    58,   156,   343,    98,    -1,   107,   289,
     -70,   -70,    91,   -70,   -70,   -70,    17,   -70,    78,   -70,
       1,   -70,   -70,   -70,   -70,    -2,    87,   -70,   307,    -2,
      58,   325,   -70,    58,   -70
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       4,     0,     2,     1,     0,     0,     0,     0,    13,     0,
      59,    60,    61,     0,     0,    20,    21,    22,    23,    62,
      57,    58,     0,     0,     0,     3,     8,     7,     0,     6,
       0,     9,    16,    17,    18,    19,    77,    15,     0,     0,
       0,     0,    12,     0,    53,    11,    53,    73,     0,    50,
       0,    51,     5,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    27,     0,    54,    55,     0,    74,     0,    49,     0,
      63,    64,    65,    66,    67,    68,    69,    70,    71,    72,
      14,     0,    25,     0,     0,     0,     0,    29,     0,     0,
      28,    10,     0,    76,    52,    24,    75,    34,    39,    46,
      48,     0,    30,     0,     0,    56,     0,     0,    41,     0,
      26,    31,     0,    33,    38,    37,     0,    36,     0,    40,
       0,    42,    47,    32,    35,     0,     0,    45,     0,     0,
       0,     0,    43,     0,    44
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -70,   -70,   -27,   -70,     9,    10,   -69,   -70,   -70,   -70,
     -70,   -53,   -70,   -70,   -70,   -70,   -70,   -70,   -70,   -70,
      82,   -70,    -8
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,    27,     2,    28,    29,    30,    31,    32,    99,
     100,   108,   116,    33,   118,   131,    34,    35,    36,    50,
      72,    73,    37
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      42,    52,    98,   128,     3,   136,    45,    38,    10,    11,
      12,    56,    57,    39,    47,    48,    51,    69,    41,    70,
      19,    20,    21,    77,    22,    78,    65,    54,    55,    56,
      57,    67,    68,    40,    23,    43,    74,   107,    74,   107,
      24,   109,   110,    44,    65,   122,    80,    81,    82,    83,
      84,    85,    86,    87,    88,    89,    90,    91,    92,    46,
     120,    95,    96,    25,   129,    53,   132,    66,    65,   104,
      71,   105,    15,    16,    17,    18,    97,   137,    54,    55,
      56,    57,    58,    59,    60,    61,    79,   142,   102,   125,
     144,   112,   101,   103,   115,    65,   107,   113,   114,   134,
     117,     4,     5,   119,     6,     7,     8,     9,    10,    11,
      12,    13,   130,   133,   135,    14,    15,    16,    17,    18,
      19,    20,    21,   139,    22,   126,   127,   138,    75,     0,
       0,   141,     0,     0,    23,     0,     0,   123,     0,     0,
      24,     0,     0,     0,    25,     0,   124,     4,     5,     0,
       6,     7,     8,     9,    10,    11,    12,    13,     0,     0,
       0,    14,    15,    16,    17,    18,    19,    20,    21,     0,
      22,    10,    11,    12,    15,    16,    17,    18,   121,     0,
      23,     0,     0,    19,    20,    21,    24,    22,     0,     0,
      25,     0,    26,     0,     0,   111,     0,    23,     0,     0,
       0,     0,     0,    24,    49,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,     0,     0,     0,     0,     0,
       0,     0,    65,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,     0,     0,     0,     0,     0,     0,     0,
      65,   106,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    64,     0,     0,     0,     0,     0,     0,    65,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
       0,     0,    76,     0,     0,     0,     0,    65,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,     0,     0,
      93,     0,     0,     0,     0,    65,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,     0,     0,    94,     0,
       0,     0,     0,    65,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,     0,     0,     0,   107,     0,     0,
       0,    65,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,     0,     0,   140,     0,     0,     0,     0,    65,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
       0,     0,   143,     0,     0,     0,     0,    65,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,     0,     0,
       0,     0,     0,     0,     0,    65
};

static const yytype_int16 yycheck[] =
{
       8,    28,    71,     4,     0,     4,    14,    22,    10,    11,
      12,    27,    28,    36,    22,    23,    24,    14,    22,    16,
      22,    23,    24,    41,    26,    43,    42,    25,    26,    27,
      28,    39,    40,    36,    36,    22,    44,    38,    46,    38,
      42,    94,    95,    36,    42,   114,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    36,
     113,    69,    70,    46,   117,    22,   119,    35,    42,    77,
      36,    79,    18,    19,    20,    21,    22,   130,    25,    26,
      27,    28,    29,    30,    31,    32,    35,   140,    41,   116,
     143,    22,    37,    37,   102,    42,    38,    37,    41,   126,
       5,     3,     4,   111,     6,     7,     8,     9,    10,    11,
      12,    13,     5,    22,    36,    17,    18,    19,    20,    21,
      22,    23,    24,    36,    26,   116,   116,   135,    46,    -1,
      -1,   139,    -1,    -1,    36,    -1,    -1,    39,    -1,    -1,
      42,    -1,    -1,    -1,    46,    -1,    48,     3,     4,    -1,
       6,     7,     8,     9,    10,    11,    12,    13,    -1,    -1,
      -1,    17,    18,    19,    20,    21,    22,    23,    24,    -1,
      26,    10,    11,    12,    18,    19,    20,    21,    22,    -1,
      36,    -1,    -1,    22,    23,    24,    42,    26,    -1,    -1,
      46,    -1,    48,    -1,    -1,    15,    -1,    36,    -1,    -1,
      -1,    -1,    -1,    42,    43,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    42,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      42,    43,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    -1,    -1,    -1,    -1,    -1,    -1,    42,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      -1,    -1,    37,    -1,    -1,    -1,    -1,    42,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    -1,    -1,
      37,    -1,    -1,    -1,    -1,    42,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    -1,    -1,    37,    -1,
      -1,    -1,    -1,    42,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    -1,    -1,    -1,    38,    -1,    -1,
      -1,    42,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    -1,    -1,    37,    -1,    -1,    -1,    -1,    42,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      -1,    -1,    37,    -1,    -1,    -1,    -1,    42,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    42
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    50,    52,     0,     3,     4,     6,     7,     8,     9,
      10,    11,    12,    13,    17,    18,    19,    20,    21,    22,
      23,    24,    26,    36,    42,    46,    48,    51,    53,    54,
      55,    56,    57,    62,    65,    66,    67,    71,    22,    36,
      36,    22,    71,    22,    36,    71,    36,    71,    71,    43,
      68,    71,    51,    22,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    42,    35,    71,    71,    14,
      16,    36,    69,    70,    71,    69,    37,    41,    43,    35,
      71,    71,    71,    71,    71,    71,    71,    71,    71,    71,
      71,    71,    71,    37,    37,    71,    71,    22,    55,    58,
      59,    37,    41,    37,    71,    71,    43,    38,    60,    60,
      60,    15,    22,    37,    41,    71,    61,     5,    63,    71,
      60,    22,    55,    39,    48,    51,    53,    54,     4,    60,
       5,    64,    60,    22,    51,    36,     4,    60,    71,    36,
      37,    71,    60,    37,    60
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    49,    50,    51,    52,    52,    52,    52,    52,    53,
      53,    53,    53,    53,    53,    53,    54,    54,    54,    54,
      55,    55,    55,    55,    56,    56,    57,    58,    58,    59,
      59,    59,    59,    60,    61,    61,    61,    61,    61,    62,
      62,    62,    62,    63,    63,    64,    65,    66,    66,    67,
      67,    68,    68,    69,    69,    70,    70,    71,    71,    71,
      71,    71,    71,    71,    71,    71,    71,    71,    71,    71,
      71,    71,    71,    71,    71,    71,    71,    71
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     0,     3,     2,     2,     2,     1,
       4,     2,     2,     1,     3,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     4,     4,     6,     0,     1,     1,
       2,     3,     4,     3,     0,     3,     2,     2,     2,     5,
       7,     6,     7,     6,     7,     2,     5,     7,     5,     3,
       2,     1,     3,     0,     1,     1,     3,     1,     1,     1,
       1,     1,     1,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     2,     3,     4,     4,     1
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
  case 2: /* program: statement_list  */
#line 88 "parser.y"
                   { 
        ast_root = ast_create(AST_PROGRAM, NULL);
        if ((yyvsp[0].node) != NULL) {
            for (int i = 0; i < (yyvsp[0].node)->child_count; i++) {
                ast_add_child(ast_root, (yyvsp[0].node)->children[i]);
            }
            free((yyvsp[0].node)->children);
            free((yyvsp[0].node));
        }
        (yyval.node) = ast_root;
    }
#line 1312 "parser.tab.c"
    break;

  case 4: /* statement_list: %empty  */
#line 106 "parser.y"
    { (yyval.node) = ast_create(AST_PROGRAM, NULL); }
#line 1318 "parser.tab.c"
    break;

  case 5: /* statement_list: statement_list simple_stmt terminator  */
#line 107 "parser.y"
                                            { 
        if ((yyvsp[-1].node) != NULL) ast_add_child((yyvsp[-2].node), (yyvsp[-1].node));
        (yyval.node) = (yyvsp[-2].node);
    }
#line 1327 "parser.tab.c"
    break;

  case 6: /* statement_list: statement_list compound_stmt  */
#line 111 "parser.y"
                                   { 
        if ((yyvsp[0].node) != NULL) ast_add_child((yyvsp[-1].node), (yyvsp[0].node));
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1336 "parser.tab.c"
    break;

  case 7: /* statement_list: statement_list terminator  */
#line 115 "parser.y"
                                { (yyval.node) = (yyvsp[-1].node); }
#line 1342 "parser.tab.c"
    break;

  case 8: /* statement_list: statement_list TOKEN_COMMENT  */
#line 116 "parser.y"
                                   { (yyval.node) = (yyvsp[-1].node); }
#line 1348 "parser.tab.c"
    break;

  case 9: /* simple_stmt: var_decl  */
#line 120 "parser.y"
             { (yyval.node) = (yyvsp[0].node); }
#line 1354 "parser.tab.c"
    break;

  case 10: /* simple_stmt: TOKEN_PRINT TOKEN_LPAREN arg_list_opt TOKEN_RPAREN  */
#line 122 "parser.y"
                                                         {
        ASTNode* node = ast_create(AST_STMT_PRINT, (yyvsp[-3].token));
        if ((yyvsp[-1].node) != NULL) ast_add_child(node, (yyvsp[-1].node));
        (yyval.node) = node;
    }
#line 1364 "parser.tab.c"
    break;

  case 11: /* simple_stmt: TOKEN_DEMAND expression  */
#line 127 "parser.y"
                              {
        ASTNode* node = ast_create(AST_STMT_DEMAND, (yyvsp[-1].token));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1374 "parser.tab.c"
    break;

  case 12: /* simple_stmt: TOKEN_RETURN expression  */
#line 132 "parser.y"
                              {
        ASTNode* node = ast_create(AST_STMT_RETURN, (yyvsp[-1].token));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1384 "parser.tab.c"
    break;

  case 13: /* simple_stmt: TOKEN_RETURN  */
#line 137 "parser.y"
                   { (yyval.node) = ast_create(AST_STMT_RETURN, (yyvsp[0].token)); }
#line 1390 "parser.tab.c"
    break;

  case 14: /* simple_stmt: expression TOKEN_ASSIGN expression  */
#line 140 "parser.y"
                                         {
        ASTNode* node = ast_create(AST_EXPR_ASSIGN, NULL);
        ast_add_child(node, (yyvsp[-2].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1401 "parser.tab.c"
    break;

  case 15: /* simple_stmt: expression  */
#line 146 "parser.y"
                 {
        ASTNode* node = ast_create(AST_STMT_EXPR, NULL);
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1411 "parser.tab.c"
    break;

  case 16: /* compound_stmt: func_decl  */
#line 154 "parser.y"
              { (yyval.node) = (yyvsp[0].node); }
#line 1417 "parser.tab.c"
    break;

  case 17: /* compound_stmt: if_block_stmt  */
#line 155 "parser.y"
                    { (yyval.node) = (yyvsp[0].node); }
#line 1423 "parser.tab.c"
    break;

  case 18: /* compound_stmt: while_stmt  */
#line 156 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 1429 "parser.tab.c"
    break;

  case 19: /* compound_stmt: for_stmt  */
#line 157 "parser.y"
               { (yyval.node) = (yyvsp[0].node); }
#line 1435 "parser.tab.c"
    break;

  case 20: /* type_specifier: TOKEN_INT  */
#line 161 "parser.y"
              { (yyval.node) = ast_create(AST_EXPR_IDENT, (yyvsp[0].token)); }
#line 1441 "parser.tab.c"
    break;

  case 21: /* type_specifier: TOKEN_STR  */
#line 163 "parser.y"
                { (yyval.node) = ast_create(AST_EXPR_IDENT, (yyvsp[0].token)); }
#line 1447 "parser.tab.c"
    break;

  case 22: /* type_specifier: TOKEN_BOOL  */
#line 164 "parser.y"
                 { (yyval.node) = ast_create(AST_EXPR_IDENT, (yyvsp[0].token)); }
#line 1453 "parser.tab.c"
    break;

  case 23: /* type_specifier: TOKEN_LIST  */
#line 165 "parser.y"
                 { (yyval.node) = ast_create(AST_EXPR_IDENT, (yyvsp[0].token)); }
#line 1459 "parser.tab.c"
    break;

  case 24: /* var_decl: type_specifier TOKEN_IDENTIFIER TOKEN_ASSIGN expression  */
#line 169 "parser.y"
                                                            {
        ASTNode* node = ast_create(AST_DECL_VAR, (yyvsp[-2].token));
        ast_add_child(node, (yyvsp[-3].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1470 "parser.tab.c"
    break;

  case 25: /* var_decl: TOKEN_VAR TOKEN_IDENTIFIER TOKEN_ASSIGN expression  */
#line 175 "parser.y"
                                                         {
        ASTNode* node = ast_create(AST_DECL_VAR, (yyvsp[-2].token));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1480 "parser.tab.c"
    break;

  case 26: /* func_decl: TOKEN_FUNK TOKEN_IDENTIFIER TOKEN_LPAREN param_list_opt TOKEN_RPAREN block  */
#line 183 "parser.y"
                                                                               {
        ASTNode* node = ast_create(AST_DECL_FUNC, (yyvsp[-4].token));
        if ((yyvsp[-2].node) != NULL) ast_add_child(node, (yyvsp[-2].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1491 "parser.tab.c"
    break;

  case 27: /* param_list_opt: %empty  */
#line 192 "parser.y"
    { (yyval.node) = NULL; }
#line 1497 "parser.tab.c"
    break;

  case 28: /* param_list_opt: param_list  */
#line 193 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 1503 "parser.tab.c"
    break;

  case 29: /* param_list: TOKEN_IDENTIFIER  */
#line 197 "parser.y"
                     {
        ASTNode* params = ast_create(AST_AUX_PARAM_LIST, NULL);
        ast_add_child(params, ast_create(AST_EXPR_IDENT, (yyvsp[0].token)));
        (yyval.node) = params;
    }
#line 1513 "parser.tab.c"
    break;

  case 30: /* param_list: type_specifier TOKEN_IDENTIFIER  */
#line 202 "parser.y"
                                      {
        ASTNode* params = ast_create(AST_AUX_PARAM_LIST, NULL);
        ASTNode* param = ast_create(AST_DECL_VAR, (yyvsp[0].token));
        ast_add_child(param, (yyvsp[-1].node));
        ast_add_child(params, param);
        (yyval.node) = params;
    }
#line 1525 "parser.tab.c"
    break;

  case 31: /* param_list: param_list TOKEN_COMMA TOKEN_IDENTIFIER  */
#line 209 "parser.y"
                                              {
        ast_add_child((yyvsp[-2].node), ast_create(AST_EXPR_IDENT, (yyvsp[0].token)));
        (yyval.node) = (yyvsp[-2].node);
    }
#line 1534 "parser.tab.c"
    break;

  case 32: /* param_list: param_list TOKEN_COMMA type_specifier TOKEN_IDENTIFIER  */
#line 213 "parser.y"
                                                             {
        ASTNode* param = ast_create(AST_DECL_VAR, (yyvsp[0].token));
        ast_add_child(param, (yyvsp[-1].node));
        ast_add_child((yyvsp[-3].node), param);
        (yyval.node) = (yyvsp[-3].node);
    }
#line 1545 "parser.tab.c"
    break;

  case 33: /* block: TOKEN_LBRACE statement_block TOKEN_RBRACE  */
#line 222 "parser.y"
                                              { (yyval.node) = (yyvsp[-1].node); }
#line 1551 "parser.tab.c"
    break;

  case 34: /* statement_block: %empty  */
#line 226 "parser.y"
    { (yyval.node) = ast_create(AST_BLOCK, NULL); }
#line 1557 "parser.tab.c"
    break;

  case 35: /* statement_block: statement_block simple_stmt terminator  */
#line 227 "parser.y"
                                             {
        if ((yyvsp[-1].node) != NULL) ast_add_child((yyvsp[-2].node), (yyvsp[-1].node));
        (yyval.node) = (yyvsp[-2].node);
    }
#line 1566 "parser.tab.c"
    break;

  case 36: /* statement_block: statement_block compound_stmt  */
#line 231 "parser.y"
                                    {
        if ((yyvsp[0].node) != NULL) ast_add_child((yyvsp[-1].node), (yyvsp[0].node));
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1575 "parser.tab.c"
    break;

  case 37: /* statement_block: statement_block terminator  */
#line 235 "parser.y"
                                 { (yyval.node) = (yyvsp[-1].node); }
#line 1581 "parser.tab.c"
    break;

  case 38: /* statement_block: statement_block TOKEN_COMMENT  */
#line 236 "parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); }
#line 1587 "parser.tab.c"
    break;

  case 39: /* if_block_stmt: TOKEN_IF TOKEN_LPAREN expression TOKEN_RPAREN block  */
#line 240 "parser.y"
                                                        {
        ASTNode* node = ast_create(AST_CTRL_IF, (yyvsp[-4].token));
        ast_add_child(node, (yyvsp[-2].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1598 "parser.tab.c"
    break;

  case 40: /* if_block_stmt: TOKEN_IF TOKEN_LPAREN expression TOKEN_RPAREN block TOKEN_ELSE block  */
#line 246 "parser.y"
                                                                           {
        ASTNode* node = ast_create(AST_CTRL_IF_ELSE, (yyvsp[-6].token));
        ast_add_child(node, (yyvsp[-4].node));
        ast_add_child(node, (yyvsp[-2].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1610 "parser.tab.c"
    break;

  case 41: /* if_block_stmt: TOKEN_IF TOKEN_LPAREN expression TOKEN_RPAREN block else_if_chain  */
#line 253 "parser.y"
                                                                        {
        ASTNode* node = ast_create(AST_CTRL_IF_ELSE, (yyvsp[-5].token));
        ast_add_child(node, (yyvsp[-3].node));
        ast_add_child(node, (yyvsp[-1].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1622 "parser.tab.c"
    break;

  case 42: /* if_block_stmt: TOKEN_IF TOKEN_LPAREN expression TOKEN_RPAREN block else_if_chain else_clause  */
#line 260 "parser.y"
                                                                                    {
        ASTNode* node = ast_create(AST_CTRL_IF_ELSE, (yyvsp[-6].token));
        ast_add_child(node, (yyvsp[-4].node));
        ast_add_child(node, (yyvsp[-2].node));
        ast_add_child(node, (yyvsp[-1].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1635 "parser.tab.c"
    break;

  case 43: /* else_if_chain: TOKEN_ELSE TOKEN_IF TOKEN_LPAREN expression TOKEN_RPAREN block  */
#line 271 "parser.y"
                                                                   {
        ASTNode* node = ast_create(AST_CTRL_ELIF, NULL);
        ast_add_child(node, (yyvsp[-2].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1646 "parser.tab.c"
    break;

  case 44: /* else_if_chain: else_if_chain TOKEN_ELSE TOKEN_IF TOKEN_LPAREN expression TOKEN_RPAREN block  */
#line 277 "parser.y"
                                                                                   {
        ASTNode* node = ast_create(AST_CTRL_ELIF, NULL);
        ast_add_child(node, (yyvsp[-2].node));
        ast_add_child(node, (yyvsp[0].node));
        ast_add_child((yyvsp[-6].node), node);
        (yyval.node) = (yyvsp[-6].node);
    }
#line 1658 "parser.tab.c"
    break;

  case 45: /* else_clause: TOKEN_ELSE block  */
#line 287 "parser.y"
                     { (yyval.node) = (yyvsp[0].node); }
#line 1664 "parser.tab.c"
    break;

  case 46: /* while_stmt: TOKEN_WHILE TOKEN_LPAREN expression TOKEN_RPAREN block  */
#line 291 "parser.y"
                                                           {
        ASTNode* node = ast_create(AST_CTRL_WHILE, (yyvsp[-4].token));
        ast_add_child(node, (yyvsp[-2].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1675 "parser.tab.c"
    break;

  case 47: /* for_stmt: TOKEN_FOR TOKEN_IDENTIFIER TOKEN_FROM expression TOKEN_TO expression block  */
#line 300 "parser.y"
                                                                               {
        ASTNode* node = ast_create(AST_CTRL_FOR_RANGE, (yyvsp[-6].token));
        ast_add_child(node, ast_create(AST_EXPR_IDENT, (yyvsp[-5].token)));
        ast_add_child(node, (yyvsp[-3].node));
        ast_add_child(node, (yyvsp[-1].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1688 "parser.tab.c"
    break;

  case 48: /* for_stmt: TOKEN_FOR TOKEN_IDENTIFIER TOKEN_IN expression block  */
#line 308 "parser.y"
                                                           {
        ASTNode* node = ast_create(AST_CTRL_FOR_IN, (yyvsp[-4].token));
        ast_add_child(node, ast_create(AST_EXPR_IDENT, (yyvsp[-3].token)));
        ast_add_child(node, (yyvsp[-1].node));
        ast_add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1700 "parser.tab.c"
    break;

  case 49: /* list_literal: TOKEN_LBRACKET list_items TOKEN_RBRACKET  */
#line 318 "parser.y"
                                             { (yyval.node) = (yyvsp[-1].node); }
#line 1706 "parser.tab.c"
    break;

  case 50: /* list_literal: TOKEN_LBRACKET TOKEN_RBRACKET  */
#line 319 "parser.y"
                                    { (yyval.node) = ast_create(AST_LIT_LIST, NULL); }
#line 1712 "parser.tab.c"
    break;

  case 51: /* list_items: expression  */
#line 323 "parser.y"
               {
        ASTNode* list = ast_create(AST_LIT_LIST, NULL);
        ast_add_child(list, (yyvsp[0].node));
        (yyval.node) = list;
    }
#line 1722 "parser.tab.c"
    break;

  case 52: /* list_items: list_items TOKEN_COMMA expression  */
#line 328 "parser.y"
                                        {
        ast_add_child((yyvsp[-2].node), (yyvsp[0].node));
        (yyval.node) = (yyvsp[-2].node);
    }
#line 1731 "parser.tab.c"
    break;

  case 53: /* arg_list_opt: %empty  */
#line 335 "parser.y"
    { (yyval.node) = NULL; }
#line 1737 "parser.tab.c"
    break;

  case 54: /* arg_list_opt: arg_list  */
#line 336 "parser.y"
               { (yyval.node) = (yyvsp[0].node); }
#line 1743 "parser.tab.c"
    break;

  case 55: /* arg_list: expression  */
#line 340 "parser.y"
               {
        ASTNode* args = ast_create(AST_AUX_ARG_LIST, NULL);
        ast_add_child(args, (yyvsp[0].node));
        (yyval.node) = args;
    }
#line 1753 "parser.tab.c"
    break;

  case 56: /* arg_list: arg_list TOKEN_COMMA expression  */
#line 345 "parser.y"
                                      {
        ast_add_child((yyvsp[-2].node), (yyvsp[0].node));
        (yyval.node) = (yyvsp[-2].node);
    }
#line 1762 "parser.tab.c"
    break;

  case 57: /* expression: TOKEN_INT_LITERAL  */
#line 352 "parser.y"
                      { (yyval.node) = ast_create(AST_LIT_INT, (yyvsp[0].token)); }
#line 1768 "parser.tab.c"
    break;

  case 58: /* expression: TOKEN_STR_LITERAL  */
#line 354 "parser.y"
                        { (yyval.node) = ast_create(AST_LIT_STRING, (yyvsp[0].token)); }
#line 1774 "parser.tab.c"
    break;

  case 59: /* expression: TOKEN_TRUE  */
#line 355 "parser.y"
                 { (yyval.node) = ast_create(AST_LIT_BOOL, (yyvsp[0].token)); }
#line 1780 "parser.tab.c"
    break;

  case 60: /* expression: TOKEN_FALSE  */
#line 356 "parser.y"
                  { (yyval.node) = ast_create(AST_LIT_BOOL, (yyvsp[0].token)); }
#line 1786 "parser.tab.c"
    break;

  case 61: /* expression: TOKEN_NULL  */
#line 357 "parser.y"
                 { (yyval.node) = ast_create(AST_LIT_NULL, (yyvsp[0].token)); }
#line 1792 "parser.tab.c"
    break;

  case 62: /* expression: TOKEN_IDENTIFIER  */
#line 358 "parser.y"
                       { (yyval.node) = ast_create(AST_EXPR_IDENT, (yyvsp[0].token)); }
#line 1798 "parser.tab.c"
    break;

  case 63: /* expression: expression TOKEN_PLUS expression  */
#line 360 "parser.y"
                                       {
        ASTNode* op = ast_create(AST_EXPR_BINARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[-2].node));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1809 "parser.tab.c"
    break;

  case 64: /* expression: expression TOKEN_MINUS expression  */
#line 366 "parser.y"
                                        {
        ASTNode* op = ast_create(AST_EXPR_BINARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[-2].node));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1820 "parser.tab.c"
    break;

  case 65: /* expression: expression TOKEN_MUL expression  */
#line 372 "parser.y"
                                      {
        ASTNode* op = ast_create(AST_EXPR_BINARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[-2].node));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1831 "parser.tab.c"
    break;

  case 66: /* expression: expression TOKEN_DIV expression  */
#line 378 "parser.y"
                                      {
        ASTNode* op = ast_create(AST_EXPR_BINARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[-2].node));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1842 "parser.tab.c"
    break;

  case 67: /* expression: expression TOKEN_GT expression  */
#line 385 "parser.y"
                                     {
        ASTNode* op = ast_create(AST_EXPR_BINARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[-2].node));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1853 "parser.tab.c"
    break;

  case 68: /* expression: expression TOKEN_LT expression  */
#line 391 "parser.y"
                                     {
        ASTNode* op = ast_create(AST_EXPR_BINARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[-2].node));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1864 "parser.tab.c"
    break;

  case 69: /* expression: expression TOKEN_GTE expression  */
#line 397 "parser.y"
                                      {
        ASTNode* op = ast_create(AST_EXPR_BINARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[-2].node));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1875 "parser.tab.c"
    break;

  case 70: /* expression: expression TOKEN_LTE expression  */
#line 403 "parser.y"
                                      {
        ASTNode* op = ast_create(AST_EXPR_BINARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[-2].node));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1886 "parser.tab.c"
    break;

  case 71: /* expression: expression TOKEN_EQ expression  */
#line 409 "parser.y"
                                     {
        ASTNode* op = ast_create(AST_EXPR_BINARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[-2].node));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1897 "parser.tab.c"
    break;

  case 72: /* expression: expression TOKEN_NEQ expression  */
#line 415 "parser.y"
                                      {
        ASTNode* op = ast_create(AST_EXPR_BINARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[-2].node));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1908 "parser.tab.c"
    break;

  case 73: /* expression: TOKEN_MINUS expression  */
#line 425 "parser.y"
                                             {
        ASTNode* op = ast_create(AST_EXPR_UNARY, (yyvsp[-1].token));
        ast_add_child(op, (yyvsp[0].node));
        (yyval.node) = op;
    }
#line 1918 "parser.tab.c"
    break;

  case 74: /* expression: TOKEN_LPAREN expression TOKEN_RPAREN  */
#line 430 "parser.y"
                                           { (yyval.node) = (yyvsp[-1].node); }
#line 1924 "parser.tab.c"
    break;

  case 75: /* expression: expression TOKEN_LBRACKET expression TOKEN_RBRACKET  */
#line 433 "parser.y"
                                                          {
        ASTNode* node = ast_create(AST_EXPR_INDEX, NULL);
        ast_add_child(node, (yyvsp[-3].node));
        ast_add_child(node, (yyvsp[-1].node));
        (yyval.node) = node;
    }
#line 1935 "parser.tab.c"
    break;

  case 76: /* expression: TOKEN_IDENTIFIER TOKEN_LPAREN arg_list_opt TOKEN_RPAREN  */
#line 439 "parser.y"
                                                              {
        ASTNode* node = ast_create(AST_EXPR_CALL, (yyvsp[-3].token));
        if ((yyvsp[-1].node) != NULL) ast_add_child(node, (yyvsp[-1].node));
        (yyval.node) = node;
    }
#line 1945 "parser.tab.c"
    break;

  case 77: /* expression: list_literal  */
#line 445 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1951 "parser.tab.c"
    break;


#line 1955 "parser.tab.c"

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

#line 448 "parser.y"


int main(int argc, char *argv[]) {
    int analyze_enabled = 1;
#ifndef SEMANTIC_ONLY
    int compile_enabled = 0;
    int run_enabled = 0;
    int show_bytecode = 0;
#endif
    char* filename = NULL;
    
    /* Parse command line arguments */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--no-analyze") == 0) {
            analyze_enabled = 0;
#ifndef SEMANTIC_ONLY
        } else if (strcmp(argv[i], "--compile") == 0 || strcmp(argv[i], "-c") == 0) {
            compile_enabled = 1;
        } else if (strcmp(argv[i], "--run") == 0 || strcmp(argv[i], "-r") == 0) {
            compile_enabled = 1;
            run_enabled = 1;
        } else if (strcmp(argv[i], "--bytecode") == 0 || strcmp(argv[i], "-b") == 0) {
            compile_enabled = 1;
            show_bytecode = 1;
#endif
        } else if (argv[i][0] != '-') {
            filename = argv[i];
        }
    }
    
    if (filename) {
        FILE* file = fopen(filename, "r");
        if (!file) {
            perror("Error opening file");
            return 1;
        }
        yyin = file;
    }

    if (yyparse() == 0 && ast_root != NULL) {
        printf("Parsing completed successfully.\n\n");
        printf("=== Abstract Syntax Tree ===\n");
        ast_print(ast_root, 0);
        
        /* Semantic analysis phase */
        int sem_errors = 0;
        if (analyze_enabled) {
            printf("\n=== Semantic Analysis ===\n");
            SemanticAnalyzer* sa = analyzer_create();
            sem_errors = analyze_program(sa, ast_root);
            
            if (sem_errors == 0) {
                printf("Semantic analysis completed successfully. No errors found.\n");
            } else {
                printf("Semantic analysis completed with %d error(s).\n", sem_errors);
            }
            
            analyzer_destroy(sa);
        }
        
#ifndef SEMANTIC_ONLY
        /* Code generation phase */
        if (compile_enabled && sem_errors == 0) {
            printf("\n=== Code Generation ===\n");
            CodeGen* cg = codegen_create();
            Chunk* chunk = codegen_compile(cg, ast_root);
            
            if (cg->error_count == 0) {
                printf("Code generation completed successfully.\n");
                
                if (show_bytecode) {
                    printf("\n");
                    chunk_disassemble_asm(chunk, "Bytecode");
                }
                
                /* Execution phase */
                if (run_enabled) {
                    printf("\n=== Execution ===\n");
                    VM* vm = vm_create();
                    int result = vm_run(vm, chunk);
                    
                    if (result == 0) {
                        printf("\nExecution completed successfully.\n");
                    } else {
                        printf("\nExecution failed.\n");
                    }
                    
                    vm_destroy(vm);
                }
            } else {
                printf("Code generation failed with %d error(s).\n", cg->error_count);
            }
            
            chunk_free(chunk);
            free(chunk);
            codegen_destroy(cg);
        }
#endif
        
        ast_free(ast_root);
    } else {
        printf("Parsing failed.\n");
        return 1;
    }

    return 0;
}

