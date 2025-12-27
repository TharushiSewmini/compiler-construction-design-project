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
#line 1 "testparser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"


#define YY_NO_MAIN

void yyerror(const char *s);
int yylex(void);

// Global variables
extern int yylex_errors;
ASTNode *astRoot = NULL;
int syntax_errors = 0;

FILE *deriv = NULL;
FILE *errorFile = NULL;

#line 92 "testparser.tab.c"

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

#include "testparser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ERROR_TOKEN = 3,                /* ERROR_TOKEN  */
  YYSYMBOL_INTEGER_CONSTANT = 4,           /* INTEGER_CONSTANT  */
  YYSYMBOL_FLOATING_POINT_CONSTANT = 5,    /* FLOATING_POINT_CONSTANT  */
  YYSYMBOL_IDENTIFIER = 6,                 /* IDENTIFIER  */
  YYSYMBOL_STRING_TOKEN = 7,               /* STRING_TOKEN  */
  YYSYMBOL_STRING_CONSTANT = 8,            /* STRING_CONSTANT  */
  YYSYMBOL_ELSE_TOKEN = 9,                 /* ELSE_TOKEN  */
  YYSYMBOL_INTEGER_TOKEN = 10,             /* INTEGER_TOKEN  */
  YYSYMBOL_SELF_TOKEN = 11,                /* SELF_TOKEN  */
  YYSYMBOL_FLOAT_TOKEN = 12,               /* FLOAT_TOKEN  */
  YYSYMBOL_ISA_TOKEN = 13,                 /* ISA_TOKEN  */
  YYSYMBOL_CONSTRUCT_TOKEN = 14,           /* CONSTRUCT_TOKEN  */
  YYSYMBOL_FUNC_TOKEN = 15,                /* FUNC_TOKEN  */
  YYSYMBOL_PRIVATE_TOKEN = 16,             /* PRIVATE_TOKEN  */
  YYSYMBOL_THEN_TOKEN = 17,                /* THEN_TOKEN  */
  YYSYMBOL_IF_TOKEN = 18,                  /* IF_TOKEN  */
  YYSYMBOL_PUBLIC_TOKEN = 19,              /* PUBLIC_TOKEN  */
  YYSYMBOL_LOCAL_TOKEN = 20,               /* LOCAL_TOKEN  */
  YYSYMBOL_IMPLEMENT_TOKEN = 21,           /* IMPLEMENT_TOKEN  */
  YYSYMBOL_READ_TOKEN = 22,                /* READ_TOKEN  */
  YYSYMBOL_VOID_TOKEN = 23,                /* VOID_TOKEN  */
  YYSYMBOL_AND_TOKEN = 24,                 /* AND_TOKEN  */
  YYSYMBOL_CLASS_TOKEN = 25,               /* CLASS_TOKEN  */
  YYSYMBOL_OR_TOKEN = 26,                  /* OR_TOKEN  */
  YYSYMBOL_RETURN_TOKEN = 27,              /* RETURN_TOKEN  */
  YYSYMBOL_WHILE_TOKEN = 28,               /* WHILE_TOKEN  */
  YYSYMBOL_ATTRIBUTE_TOKEN = 29,           /* ATTRIBUTE_TOKEN  */
  YYSYMBOL_WRITE_TOKEN = 30,               /* WRITE_TOKEN  */
  YYSYMBOL_NOT_TOKEN = 31,                 /* NOT_TOKEN  */
  YYSYMBOL_ASSIGN_OP = 32,                 /* ASSIGN_OP  */
  YYSYMBOL_EQ_OP = 33,                     /* EQ_OP  */
  YYSYMBOL_NE_OP = 34,                     /* NE_OP  */
  YYSYMBOL_LE_OP = 35,                     /* LE_OP  */
  YYSYMBOL_GE_OP = 36,                     /* GE_OP  */
  YYSYMBOL_ARROW = 37,                     /* ARROW  */
  YYSYMBOL_PLUS_OP = 38,                   /* PLUS_OP  */
  YYSYMBOL_MINUS_OP = 39,                  /* MINUS_OP  */
  YYSYMBOL_MUL_OP = 40,                    /* MUL_OP  */
  YYSYMBOL_DIV_OP = 41,                    /* DIV_OP  */
  YYSYMBOL_LPAREN = 42,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 43,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 44,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 45,                    /* RBRACE  */
  YYSYMBOL_LBRACKET = 46,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 47,                  /* RBRACKET  */
  YYSYMBOL_SEMICOLON = 48,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 49,                     /* COMMA  */
  YYSYMBOL_DOT = 50,                       /* DOT  */
  YYSYMBOL_COLON = 51,                     /* COLON  */
  YYSYMBOL_LT_OP = 52,                     /* LT_OP  */
  YYSYMBOL_GT_OP = 53,                     /* GT_OP  */
  YYSYMBOL_YYACCEPT = 54,                  /* $accept  */
  YYSYMBOL_program = 55,                   /* program  */
  YYSYMBOL_program_elements = 56,          /* program_elements  */
  YYSYMBOL_program_element = 57,           /* program_element  */
  YYSYMBOL_class_def = 58,                 /* class_def  */
  YYSYMBOL_class_body = 59,                /* class_body  */
  YYSYMBOL_class_member = 60,              /* class_member  */
  YYSYMBOL_attribute_declaration = 61,     /* attribute_declaration  */
  YYSYMBOL_method_definition = 62,         /* method_definition  */
  YYSYMBOL_parameter_list = 63,            /* parameter_list  */
  YYSYMBOL_parameter = 64,                 /* parameter  */
  YYSYMBOL_statement_list = 65,            /* statement_list  */
  YYSYMBOL_statement = 66,                 /* statement  */
  YYSYMBOL_declaration_statement = 67,     /* declaration_statement  */
  YYSYMBOL_assignment_statement = 68,      /* assignment_statement  */
  YYSYMBOL_if_statement = 69,              /* if_statement  */
  YYSYMBOL_while_statement = 70,           /* while_statement  */
  YYSYMBOL_read_statement = 71,            /* read_statement  */
  YYSYMBOL_write_statement = 72,           /* write_statement  */
  YYSYMBOL_return_statement = 73,          /* return_statement  */
  YYSYMBOL_expression_statement = 74,      /* expression_statement  */
  YYSYMBOL_empty_statement = 75,           /* empty_statement  */
  YYSYMBOL_declaration = 76,               /* declaration  */
  YYSYMBOL_expression = 77,                /* expression  */
  YYSYMBOL_logical_or_expr = 78,           /* logical_or_expr  */
  YYSYMBOL_logical_and_expr = 79,          /* logical_and_expr  */
  YYSYMBOL_relational_expr = 80,           /* relational_expr  */
  YYSYMBOL_relop = 81,                     /* relop  */
  YYSYMBOL_additive_expr = 82,             /* additive_expr  */
  YYSYMBOL_addop = 83,                     /* addop  */
  YYSYMBOL_multiplicative_expr = 84,       /* multiplicative_expr  */
  YYSYMBOL_mulop = 85,                     /* mulop  */
  YYSYMBOL_unary_expr = 86,                /* unary_expr  */
  YYSYMBOL_postfix_expr = 87,              /* postfix_expr  */
  YYSYMBOL_primary_expr = 88               /* primary_expr  */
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
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  61
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   181

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  54
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  35
/* YYNRULES -- Number of rules.  */
#define YYNRULES  82
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  148

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   308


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
      45,    46,    47,    48,    49,    50,    51,    52,    53
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    68,    68,    75,    83,    88,    96,   101,   112,   122,
     126,   134,   139,   147,   153,   159,   168,   178,   182,   187,
     195,   201,   207,   220,   224,   232,   237,   242,   247,   252,
     257,   262,   267,   272,   277,   287,   295,   304,   310,   319,
     328,   337,   346,   352,   361,   369,   380,   386,   392,   398,
     404,   410,   422,   430,   435,   444,   449,   458,   463,   472,
     477,   482,   487,   492,   497,   505,   510,   519,   524,   532,
     537,   546,   551,   559,   564,   570,   576,   585,   592,   598,
     604,   610,   616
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
  "\"end of file\"", "error", "\"invalid token\"", "ERROR_TOKEN",
  "INTEGER_CONSTANT", "FLOATING_POINT_CONSTANT", "IDENTIFIER",
  "STRING_TOKEN", "STRING_CONSTANT", "ELSE_TOKEN", "INTEGER_TOKEN",
  "SELF_TOKEN", "FLOAT_TOKEN", "ISA_TOKEN", "CONSTRUCT_TOKEN",
  "FUNC_TOKEN", "PRIVATE_TOKEN", "THEN_TOKEN", "IF_TOKEN", "PUBLIC_TOKEN",
  "LOCAL_TOKEN", "IMPLEMENT_TOKEN", "READ_TOKEN", "VOID_TOKEN",
  "AND_TOKEN", "CLASS_TOKEN", "OR_TOKEN", "RETURN_TOKEN", "WHILE_TOKEN",
  "ATTRIBUTE_TOKEN", "WRITE_TOKEN", "NOT_TOKEN", "ASSIGN_OP", "EQ_OP",
  "NE_OP", "LE_OP", "GE_OP", "ARROW", "PLUS_OP", "MINUS_OP", "MUL_OP",
  "DIV_OP", "LPAREN", "RPAREN", "LBRACE", "RBRACE", "LBRACKET", "RBRACKET",
  "SEMICOLON", "COMMA", "DOT", "COLON", "LT_OP", "GT_OP", "$accept",
  "program", "program_elements", "program_element", "class_def",
  "class_body", "class_member", "attribute_declaration",
  "method_definition", "parameter_list", "parameter", "statement_list",
  "statement", "declaration_statement", "assignment_statement",
  "if_statement", "while_statement", "read_statement", "write_statement",
  "return_statement", "expression_statement", "empty_statement",
  "declaration", "expression", "logical_or_expr", "logical_and_expr",
  "relational_expr", "relop", "additive_expr", "addop",
  "multiplicative_expr", "mulop", "unary_expr", "postfix_expr",
  "primary_expr", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-108)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-24)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      20,   -44,  -108,  -108,   -23,    12,  -108,    13,    16,   -19,
     -11,    34,   126,     4,    10,   139,   139,   139,   139,  -108,
      49,  -108,    72,  -108,  -108,  -108,  -108,  -108,  -108,  -108,
    -108,  -108,  -108,  -108,     5,     6,    30,    31,    52,   -27,
     -25,  -108,  -108,  -108,  -108,   139,    25,    28,    32,   139,
      55,    19,  -108,  -108,    18,   139,   139,  -108,  -108,  -108,
      24,  -108,  -108,  -108,  -108,   139,   139,  -108,  -108,  -108,
    -108,  -108,  -108,   139,  -108,  -108,   139,  -108,  -108,   139,
      26,   139,   139,   139,    38,    40,    -2,  -108,    46,    48,
    -108,    31,    52,   -27,   -25,  -108,  -108,  -108,  -108,  -108,
      51,    27,    86,    87,    90,    92,    56,    -2,    58,  -108,
      63,    60,   111,  -108,  -108,  -108,  -108,    67,  -108,  -108,
    -108,   111,  -108,    68,   111,    29,    77,   115,  -108,   119,
     120,   121,    85,    88,  -108,    91,  -108,  -108,  -108,    96,
      29,   111,   111,  -108,   101,   103,  -108,  -108
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,    78,    79,    81,     0,    80,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    45,
       0,     2,     0,     6,     7,    25,    26,    27,    28,    29,
      30,    31,    32,    33,     0,     0,    52,    53,    55,    57,
      65,    69,    73,    77,    34,     0,    50,    46,    48,     0,
       0,     0,    81,    43,     0,     0,     0,    76,    75,    74,
       0,     1,     5,    35,    44,     0,     0,    59,    60,    61,
      62,    63,    64,     0,    67,    68,     0,    71,    72,     0,
       0,     0,     0,     0,     0,     0,     9,    42,     0,     0,
      82,    54,    56,    58,    66,    70,    36,    51,    47,    49,
       0,     0,     0,     0,     0,     0,     0,     9,     0,    12,
       0,     0,     0,    40,    15,    13,    14,     0,     8,    10,
      11,     0,    41,     0,     0,    17,     0,    37,    24,     0,
       0,     0,     0,    18,    39,     0,    22,    20,    21,     0,
      17,     0,     0,    19,     0,     0,    38,    16
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
    -108,  -108,   114,  -108,  -108,    44,  -108,  -108,  -108,    14,
    -108,  -107,     7,  -108,  -108,  -108,  -108,  -108,  -108,  -108,
    -108,  -108,  -108,   -12,  -108,    93,    89,  -108,    79,  -108,
      84,  -108,   -14,  -108,  -108
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,    20,    21,    22,    23,   106,   107,   108,   109,   132,
     133,   123,   124,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    73,    39,    76,
      40,    79,    41,    42,    43
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      54,    57,    58,    59,    44,   102,    60,    24,   103,    45,
     104,    74,    75,   105,   126,    77,    78,   128,    46,    47,
      -3,     1,    48,    49,     2,     3,     4,     5,     6,    24,
       7,    50,     8,    80,   144,   145,   129,    84,     9,   130,
      51,   131,    10,    88,    89,    11,    55,    12,    13,    61,
      14,    15,    56,    63,    64,    66,    65,    81,    16,    17,
      82,    85,    18,    86,    83,    95,    87,    90,    19,    97,
      98,    99,    -4,     1,    96,   113,     2,     3,     4,     5,
       6,   100,     7,   101,     8,    67,    68,    69,    70,   110,
       9,   111,   114,   115,    10,   112,   116,    11,   117,    12,
      13,   118,    14,    15,    71,    72,   120,   121,   122,   125,
      16,    17,     1,   127,    18,     2,     3,     4,     5,     6,
      19,     7,   134,     8,   135,   136,   137,   138,   139,     9,
       2,     3,    52,    10,     6,   141,    62,   140,    12,    13,
     142,    14,    15,     2,     3,    52,   146,     6,   147,    16,
      17,   119,    93,    18,   143,    92,   -23,    15,    91,    19,
      94,     0,     0,     0,    16,    17,     0,     0,    18,     0,
      15,     0,     0,     0,    53,     0,     0,    16,    17,     0,
       0,    18
};

static const yytype_int16 yycheck[] =
{
      12,    15,    16,    17,    48,     7,    18,     0,    10,    32,
      12,    38,    39,    15,   121,    40,    41,   124,     6,     6,
       0,     1,     6,    42,     4,     5,     6,     7,     8,    22,
      10,    42,    12,    45,   141,   142,     7,    49,    18,    10,
       6,    12,    22,    55,    56,    25,    42,    27,    28,     0,
      30,    31,    42,    48,    48,    24,    26,    32,    38,    39,
      32,     6,    42,    44,    32,    79,    48,    43,    48,    81,
      82,    83,     0,     1,    48,    48,     4,     5,     6,     7,
       8,    43,    10,    43,    12,    33,    34,    35,    36,    43,
      18,    43,     6,     6,    22,    44,     6,    25,     6,    27,
      28,    45,    30,    31,    52,    53,    48,    44,    48,    42,
      38,    39,     1,    45,    42,     4,     5,     6,     7,     8,
      48,    10,    45,    12,     9,     6,     6,     6,    43,    18,
       4,     5,     6,    22,     8,    44,    22,    49,    27,    28,
      44,    30,    31,     4,     5,     6,    45,     8,    45,    38,
      39,   107,    73,    42,   140,    66,    45,    31,    65,    48,
      76,    -1,    -1,    -1,    38,    39,    -1,    -1,    42,    -1,
      31,    -1,    -1,    -1,    48,    -1,    -1,    38,    39,    -1,
      -1,    42
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,     4,     5,     6,     7,     8,    10,    12,    18,
      22,    25,    27,    28,    30,    31,    38,    39,    42,    48,
      55,    56,    57,    58,    66,    67,    68,    69,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    82,
      84,    86,    87,    88,    48,    32,     6,     6,     6,    42,
      42,     6,     6,    48,    77,    42,    42,    86,    86,    86,
      77,     0,    56,    48,    48,    26,    24,    33,    34,    35,
      36,    52,    53,    81,    38,    39,    83,    40,    41,    85,
      77,    32,    32,    32,    77,     6,    44,    48,    77,    77,
      43,    79,    80,    82,    84,    86,    48,    77,    77,    77,
      43,    43,     7,    10,    12,    15,    59,    60,    61,    62,
      43,    43,    44,    48,     6,     6,     6,     6,    45,    59,
      48,    44,    48,    65,    66,    42,    65,    45,    65,     7,
      10,    12,    63,    64,    45,     9,     6,     6,     6,    43,
      49,    44,    44,    63,    65,    65,    45,    45
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    54,    55,    55,    56,    56,    57,    57,    58,    59,
      59,    60,    60,    61,    61,    61,    62,    63,    63,    63,
      64,    64,    64,    65,    65,    66,    66,    66,    66,    66,
      66,    66,    66,    66,    66,    67,    68,    69,    69,    70,
      71,    72,    73,    73,    74,    75,    76,    76,    76,    76,
      76,    76,    77,    78,    78,    79,    79,    80,    80,    81,
      81,    81,    81,    81,    81,    82,    82,    83,    83,    84,
      84,    85,    85,    86,    86,    86,    86,    87,    88,    88,
      88,    88,    88
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     1,     2,     1,     1,     5,     0,
       2,     2,     1,     2,     2,     2,     8,     0,     1,     3,
       2,     2,     2,     0,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     2,     4,     7,    11,     7,
       5,     5,     3,     2,     2,     1,     2,     4,     2,     4,
       2,     4,     1,     1,     3,     1,     3,     1,     3,     1,
       1,     1,     1,     1,     1,     1,     3,     1,     1,     1,
       3,     1,     1,     1,     2,     2,     2,     1,     1,     1,
       1,     1,     3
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

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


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


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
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
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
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
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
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

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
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
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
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
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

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
      yyerror_range[1] = yylloc;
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
  *++yylsp = yylloc;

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

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: program_elements  */
#line 69 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          astRoot = (yyval.node);  // SET THE GLOBAL AST ROOT HERE!
          if (deriv) fprintf(deriv, "program -> program_elements\n");
      }
#line 1405 "testparser.tab.c"
    break;

  case 3: /* program: %empty  */
#line 75 "testparser.y"
      { 
          (yyval.node) = NULL;
          astRoot = NULL;
          if (deriv) fprintf(deriv, "program -> empty\n");
      }
#line 1415 "testparser.tab.c"
    break;

  case 4: /* program_elements: program_element  */
#line 84 "testparser.y"
      { 
          (yyval.node) = createListNode((yyvsp[0].node), NULL);
          if (deriv) fprintf(deriv, "program_elements -> program_element\n");
      }
#line 1424 "testparser.tab.c"
    break;

  case 5: /* program_elements: program_element program_elements  */
#line 89 "testparser.y"
      { 
          (yyval.node) = createListNode((yyvsp[-1].node), (yyvsp[0].node));
          if (deriv) fprintf(deriv, "program_elements -> program_element program_elements\n");
      }
#line 1433 "testparser.tab.c"
    break;

  case 6: /* program_element: class_def  */
#line 97 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "program_element -> class_def\n");
      }
#line 1442 "testparser.tab.c"
    break;

  case 7: /* program_element: statement  */
#line 102 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "program_element -> statement\n");
      }
#line 1451 "testparser.tab.c"
    break;

  case 8: /* class_def: CLASS_TOKEN IDENTIFIER LBRACE class_body RBRACE  */
#line 113 "testparser.y"
      {
          Location loc = {.line = (yylsp[-4]).first_line, .column = (yylsp[-4]).first_column};
          (yyval.node) = createClassDef((yyvsp[-3].sValue), (yyvsp[-1].node), loc);
          if (deriv) fprintf(deriv, "class_def -> CLASS_TOKEN IDENTIFIER LBRACE class_body RBRACE\n");
      }
#line 1461 "testparser.tab.c"
    break;

  case 9: /* class_body: %empty  */
#line 122 "testparser.y"
      { 
          (yyval.node) = NULL;
          if (deriv) fprintf(deriv, "class_body -> empty\n");
      }
#line 1470 "testparser.tab.c"
    break;

  case 10: /* class_body: class_member class_body  */
#line 127 "testparser.y"
      { 
          (yyval.node) = createListNode((yyvsp[-1].node), (yyvsp[0].node));
          if (deriv) fprintf(deriv, "class_body -> class_member class_body\n");
      }
#line 1479 "testparser.tab.c"
    break;

  case 11: /* class_member: attribute_declaration SEMICOLON  */
#line 135 "testparser.y"
      { 
          (yyval.node) = (yyvsp[-1].node);
          if (deriv) fprintf(deriv, "class_member -> attribute_declaration SEMICOLON\n");
      }
#line 1488 "testparser.tab.c"
    break;

  case 12: /* class_member: method_definition  */
#line 140 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "class_member -> method_definition\n");
      }
#line 1497 "testparser.tab.c"
    break;

  case 13: /* attribute_declaration: INTEGER_TOKEN IDENTIFIER  */
#line 148 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createVarDecl(TYPE_INTEGER, (yyvsp[0].sValue), NULL, loc);
          if (deriv) fprintf(deriv, "attribute_declaration -> INTEGER_TOKEN IDENTIFIER\n");
      }
#line 1507 "testparser.tab.c"
    break;

  case 14: /* attribute_declaration: FLOAT_TOKEN IDENTIFIER  */
#line 154 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createVarDecl(TYPE_FLOAT, (yyvsp[0].sValue), NULL, loc);
          if (deriv) fprintf(deriv, "attribute_declaration -> FLOAT_TOKEN IDENTIFIER\n");
      }
#line 1517 "testparser.tab.c"
    break;

  case 15: /* attribute_declaration: STRING_TOKEN IDENTIFIER  */
#line 160 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createVarDecl(TYPE_STRING, (yyvsp[0].sValue), NULL, loc);
          if (deriv) fprintf(deriv, "attribute_declaration -> STRING_TOKEN IDENTIFIER\n");
      }
#line 1527 "testparser.tab.c"
    break;

  case 16: /* method_definition: FUNC_TOKEN IDENTIFIER LPAREN parameter_list RPAREN LBRACE statement_list RBRACE  */
#line 169 "testparser.y"
      {
          Location loc = {.line = (yylsp[-7]).first_line, .column = (yylsp[-7]).first_column};
          (yyval.node) = createFuncDecl(TYPE_UNKNOWN, (yyvsp[-6].sValue), (yyvsp[-4].node), (yyvsp[-1].node), loc);
          if (deriv) fprintf(deriv, "method_definition -> FUNC_TOKEN IDENTIFIER LPAREN parameter_list RPAREN LBRACE statement_list RBRACE\n");
      }
#line 1537 "testparser.tab.c"
    break;

  case 17: /* parameter_list: %empty  */
#line 178 "testparser.y"
      { 
          (yyval.node) = NULL;
          if (deriv) fprintf(deriv, "parameter_list -> empty\n");
      }
#line 1546 "testparser.tab.c"
    break;

  case 18: /* parameter_list: parameter  */
#line 183 "testparser.y"
      { 
          (yyval.node) = createListNode((yyvsp[0].node), NULL);
          if (deriv) fprintf(deriv, "parameter_list -> parameter\n");
      }
#line 1555 "testparser.tab.c"
    break;

  case 19: /* parameter_list: parameter COMMA parameter_list  */
#line 188 "testparser.y"
      { 
          (yyval.node) = createListNode((yyvsp[-2].node), (yyvsp[0].node));
          if (deriv) fprintf(deriv, "parameter_list -> parameter COMMA parameter_list\n");
      }
#line 1564 "testparser.tab.c"
    break;

  case 20: /* parameter: INTEGER_TOKEN IDENTIFIER  */
#line 196 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createVarDecl(TYPE_INTEGER, (yyvsp[0].sValue), NULL, loc);
          if (deriv) fprintf(deriv, "parameter -> INTEGER_TOKEN IDENTIFIER\n");
      }
#line 1574 "testparser.tab.c"
    break;

  case 21: /* parameter: FLOAT_TOKEN IDENTIFIER  */
#line 202 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createVarDecl(TYPE_FLOAT, (yyvsp[0].sValue), NULL, loc);
          if (deriv) fprintf(deriv, "parameter -> FLOAT_TOKEN IDENTIFIER\n");
      }
#line 1584 "testparser.tab.c"
    break;

  case 22: /* parameter: STRING_TOKEN IDENTIFIER  */
#line 208 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createVarDecl(TYPE_STRING, (yyvsp[0].sValue), NULL, loc);
          if (deriv) fprintf(deriv, "parameter -> STRING_TOKEN IDENTIFIER\n");
      }
#line 1594 "testparser.tab.c"
    break;

  case 23: /* statement_list: %empty  */
#line 220 "testparser.y"
      { 
          (yyval.node) = NULL;
          if (deriv) fprintf(deriv, "statement_list -> empty\n");
      }
#line 1603 "testparser.tab.c"
    break;

  case 24: /* statement_list: statement statement_list  */
#line 225 "testparser.y"
      { 
          (yyval.node) = createListNode((yyvsp[-1].node), (yyvsp[0].node));
          if (deriv) fprintf(deriv, "statement_list -> statement statement_list\n");
      }
#line 1612 "testparser.tab.c"
    break;

  case 25: /* statement: declaration_statement  */
#line 233 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "statement -> declaration_statement\n");
      }
#line 1621 "testparser.tab.c"
    break;

  case 26: /* statement: assignment_statement  */
#line 238 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "statement -> assignment_statement\n");
      }
#line 1630 "testparser.tab.c"
    break;

  case 27: /* statement: if_statement  */
#line 243 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "statement -> if_statement\n");
      }
#line 1639 "testparser.tab.c"
    break;

  case 28: /* statement: while_statement  */
#line 248 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "statement -> while_statement\n");
      }
#line 1648 "testparser.tab.c"
    break;

  case 29: /* statement: read_statement  */
#line 253 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "statement -> read_statement\n");
      }
#line 1657 "testparser.tab.c"
    break;

  case 30: /* statement: write_statement  */
#line 258 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "statement -> write_statement\n");
      }
#line 1666 "testparser.tab.c"
    break;

  case 31: /* statement: return_statement  */
#line 263 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "statement -> return_statement\n");
      }
#line 1675 "testparser.tab.c"
    break;

  case 32: /* statement: expression_statement  */
#line 268 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "statement -> expression_statement\n");
      }
#line 1684 "testparser.tab.c"
    break;

  case 33: /* statement: empty_statement  */
#line 273 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "statement -> empty_statement\n");
      }
#line 1693 "testparser.tab.c"
    break;

  case 34: /* statement: error SEMICOLON  */
#line 278 "testparser.y"
      { 
          yyerror("Syntax error, skipping statement"); 
          (yyval.node) = NULL; 
          yyerrok;
          if (deriv) fprintf(deriv, "statement -> error SEMICOLON\n");
      }
#line 1704 "testparser.tab.c"
    break;

  case 35: /* declaration_statement: declaration SEMICOLON  */
#line 288 "testparser.y"
      { 
          (yyval.node) = (yyvsp[-1].node);
          if (deriv) fprintf(deriv, "declaration_statement -> declaration SEMICOLON\n");
      }
#line 1713 "testparser.tab.c"
    break;

  case 36: /* assignment_statement: IDENTIFIER ASSIGN_OP expression SEMICOLON  */
#line 296 "testparser.y"
      {
          Location loc = {.line = (yylsp[-2]).first_line, .column = (yylsp[-2]).first_column};
          (yyval.node) = createAssign((yyvsp[-3].sValue), (yyvsp[-1].node), loc);
          if (deriv) fprintf(deriv, "assignment_statement -> IDENTIFIER ASSIGN_OP expression SEMICOLON\n");
      }
#line 1723 "testparser.tab.c"
    break;

  case 37: /* if_statement: IF_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE  */
#line 305 "testparser.y"
      {
          Location loc = {.line = (yylsp[-6]).first_line, .column = (yylsp[-6]).first_column};
          (yyval.node) = createIfStmt((yyvsp[-4].node), (yyvsp[-1].node), NULL, loc);
          if (deriv) fprintf(deriv, "if_statement -> IF_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE\n");
      }
#line 1733 "testparser.tab.c"
    break;

  case 38: /* if_statement: IF_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE ELSE_TOKEN LBRACE statement_list RBRACE  */
#line 311 "testparser.y"
      {
          Location loc = {.line = (yylsp[-10]).first_line, .column = (yylsp[-10]).first_column};
          (yyval.node) = createIfStmt((yyvsp[-8].node), (yyvsp[-5].node), (yyvsp[-1].node), loc);
          if (deriv) fprintf(deriv, "if_statement -> IF_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE ELSE_TOKEN LBRACE statement_list RBRACE\n");
      }
#line 1743 "testparser.tab.c"
    break;

  case 39: /* while_statement: WHILE_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE  */
#line 320 "testparser.y"
      {
          Location loc = {.line = (yylsp[-6]).first_line, .column = (yylsp[-6]).first_column};
          (yyval.node) = createWhileStmt((yyvsp[-4].node), (yyvsp[-1].node), loc);
          if (deriv) fprintf(deriv, "while_statement -> WHILE_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE\n");
      }
#line 1753 "testparser.tab.c"
    break;

  case 40: /* read_statement: READ_TOKEN LPAREN IDENTIFIER RPAREN SEMICOLON  */
#line 329 "testparser.y"
      {
          Location loc = {.line = (yylsp[-4]).first_line, .column = (yylsp[-4]).first_column};
          (yyval.node) = createReadStmt((yyvsp[-2].sValue), loc);
          if (deriv) fprintf(deriv, "read_statement -> READ_TOKEN LPAREN IDENTIFIER RPAREN SEMICOLON\n");
      }
#line 1763 "testparser.tab.c"
    break;

  case 41: /* write_statement: WRITE_TOKEN LPAREN expression RPAREN SEMICOLON  */
#line 338 "testparser.y"
      {
          Location loc = {.line = (yylsp[-4]).first_line, .column = (yylsp[-4]).first_column};
          (yyval.node) = createWriteStmt((yyvsp[-2].node), loc);
          if (deriv) fprintf(deriv, "write_statement -> WRITE_TOKEN LPAREN expression RPAREN SEMICOLON\n");
      }
#line 1773 "testparser.tab.c"
    break;

  case 42: /* return_statement: RETURN_TOKEN expression SEMICOLON  */
#line 347 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-2]).first_line, .column = (yylsp[-2]).first_column};
          (yyval.node) = createReturnStmt((yyvsp[-1].node), loc);
          if (deriv) fprintf(deriv, "return_statement -> RETURN_TOKEN expression SEMICOLON\n");
      }
#line 1783 "testparser.tab.c"
    break;

  case 43: /* return_statement: RETURN_TOKEN SEMICOLON  */
#line 353 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createReturnStmt(NULL, loc);
          if (deriv) fprintf(deriv, "return_statement -> RETURN_TOKEN SEMICOLON\n");
      }
#line 1793 "testparser.tab.c"
    break;

  case 44: /* expression_statement: expression SEMICOLON  */
#line 362 "testparser.y"
      { 
          (yyval.node) = (yyvsp[-1].node);
          if (deriv) fprintf(deriv, "expression_statement -> expression SEMICOLON\n");
      }
#line 1802 "testparser.tab.c"
    break;

  case 45: /* empty_statement: SEMICOLON  */
#line 370 "testparser.y"
      { 
          (yyval.node) = NULL;
          if (deriv) fprintf(deriv, "empty_statement -> SEMICOLON\n");
      }
#line 1811 "testparser.tab.c"
    break;

  case 46: /* declaration: INTEGER_TOKEN IDENTIFIER  */
#line 381 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createVarDecl(TYPE_INTEGER, (yyvsp[0].sValue), NULL, loc);
          if (deriv) fprintf(deriv, "declaration -> INTEGER_TOKEN IDENTIFIER\n");
      }
#line 1821 "testparser.tab.c"
    break;

  case 47: /* declaration: INTEGER_TOKEN IDENTIFIER ASSIGN_OP expression  */
#line 387 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-3]).first_line, .column = (yylsp[-3]).first_column};
          (yyval.node) = createVarDecl(TYPE_INTEGER, (yyvsp[-2].sValue), (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "declaration -> INTEGER_TOKEN IDENTIFIER ASSIGN_OP expression\n");
      }
#line 1831 "testparser.tab.c"
    break;

  case 48: /* declaration: FLOAT_TOKEN IDENTIFIER  */
#line 393 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createVarDecl(TYPE_FLOAT, (yyvsp[0].sValue), NULL, loc);
          if (deriv) fprintf(deriv, "declaration -> FLOAT_TOKEN IDENTIFIER\n");
      }
#line 1841 "testparser.tab.c"
    break;

  case 49: /* declaration: FLOAT_TOKEN IDENTIFIER ASSIGN_OP expression  */
#line 399 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-3]).first_line, .column = (yylsp[-3]).first_column};
          (yyval.node) = createVarDecl(TYPE_FLOAT, (yyvsp[-2].sValue), (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "declaration -> FLOAT_TOKEN IDENTIFIER ASSIGN_OP expression\n");
      }
#line 1851 "testparser.tab.c"
    break;

  case 50: /* declaration: STRING_TOKEN IDENTIFIER  */
#line 405 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createVarDecl(TYPE_STRING, (yyvsp[0].sValue), NULL, loc);
          if (deriv) fprintf(deriv, "declaration -> STRING_TOKEN IDENTIFIER\n");
      }
#line 1861 "testparser.tab.c"
    break;

  case 51: /* declaration: STRING_TOKEN IDENTIFIER ASSIGN_OP expression  */
#line 411 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-3]).first_line, .column = (yylsp[-3]).first_column};
          (yyval.node) = createVarDecl(TYPE_STRING, (yyvsp[-2].sValue), (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "declaration -> STRING_TOKEN IDENTIFIER ASSIGN_OP expression\n");
      }
#line 1871 "testparser.tab.c"
    break;

  case 52: /* expression: logical_or_expr  */
#line 423 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "expression -> logical_or_expr\n");
      }
#line 1880 "testparser.tab.c"
    break;

  case 53: /* logical_or_expr: logical_and_expr  */
#line 431 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "logical_or_expr -> logical_and_expr\n");
      }
#line 1889 "testparser.tab.c"
    break;

  case 54: /* logical_or_expr: logical_or_expr OR_TOKEN logical_and_expr  */
#line 436 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createBinaryOp(OP_OR, (yyvsp[-2].node), (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "logical_or_expr -> logical_or_expr OR_TOKEN logical_and_expr\n");
      }
#line 1899 "testparser.tab.c"
    break;

  case 55: /* logical_and_expr: relational_expr  */
#line 445 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "logical_and_expr -> relational_expr\n");
      }
#line 1908 "testparser.tab.c"
    break;

  case 56: /* logical_and_expr: logical_and_expr AND_TOKEN relational_expr  */
#line 450 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createBinaryOp(OP_AND, (yyvsp[-2].node), (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "logical_and_expr -> logical_and_expr AND_TOKEN relational_expr\n");
      }
#line 1918 "testparser.tab.c"
    break;

  case 57: /* relational_expr: additive_expr  */
#line 459 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "relational_expr -> additive_expr\n");
      }
#line 1927 "testparser.tab.c"
    break;

  case 58: /* relational_expr: relational_expr relop additive_expr  */
#line 464 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createBinaryOp((yyvsp[-1].opType), (yyvsp[-2].node), (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "relational_expr -> relational_expr relop additive_expr\n");
      }
#line 1937 "testparser.tab.c"
    break;

  case 59: /* relop: EQ_OP  */
#line 473 "testparser.y"
      { 
          (yyval.opType) = OP_EQ;
          if (deriv) fprintf(deriv, "relop -> EQ_OP\n");
      }
#line 1946 "testparser.tab.c"
    break;

  case 60: /* relop: NE_OP  */
#line 478 "testparser.y"
      { 
          (yyval.opType) = OP_NE;
          if (deriv) fprintf(deriv, "relop -> NE_OP\n");
      }
#line 1955 "testparser.tab.c"
    break;

  case 61: /* relop: LE_OP  */
#line 483 "testparser.y"
      { 
          (yyval.opType) = OP_LE;
          if (deriv) fprintf(deriv, "relop -> LE_OP\n");
      }
#line 1964 "testparser.tab.c"
    break;

  case 62: /* relop: GE_OP  */
#line 488 "testparser.y"
      { 
          (yyval.opType) = OP_GE;
          if (deriv) fprintf(deriv, "relop -> GE_OP\n");
      }
#line 1973 "testparser.tab.c"
    break;

  case 63: /* relop: LT_OP  */
#line 493 "testparser.y"
      { 
          (yyval.opType) = OP_LT;
          if (deriv) fprintf(deriv, "relop -> LT_OP\n");
      }
#line 1982 "testparser.tab.c"
    break;

  case 64: /* relop: GT_OP  */
#line 498 "testparser.y"
      { 
          (yyval.opType) = OP_GT;
          if (deriv) fprintf(deriv, "relop -> GT_OP\n");
      }
#line 1991 "testparser.tab.c"
    break;

  case 65: /* additive_expr: multiplicative_expr  */
#line 506 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "additive_expr -> multiplicative_expr\n");
      }
#line 2000 "testparser.tab.c"
    break;

  case 66: /* additive_expr: additive_expr addop multiplicative_expr  */
#line 511 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createBinaryOp((yyvsp[-1].opType), (yyvsp[-2].node), (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "additive_expr -> additive_expr addop multiplicative_expr\n");
      }
#line 2010 "testparser.tab.c"
    break;

  case 67: /* addop: PLUS_OP  */
#line 520 "testparser.y"
      { 
          (yyval.opType) = OP_ADD;
          if (deriv) fprintf(deriv, "addop -> PLUS_OP\n");
      }
#line 2019 "testparser.tab.c"
    break;

  case 68: /* addop: MINUS_OP  */
#line 525 "testparser.y"
      { 
          (yyval.opType) = OP_SUB;
          if (deriv) fprintf(deriv, "addop -> MINUS_OP\n");
      }
#line 2028 "testparser.tab.c"
    break;

  case 69: /* multiplicative_expr: unary_expr  */
#line 533 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "multiplicative_expr -> unary_expr\n");
      }
#line 2037 "testparser.tab.c"
    break;

  case 70: /* multiplicative_expr: multiplicative_expr mulop unary_expr  */
#line 538 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createBinaryOp((yyvsp[-1].opType), (yyvsp[-2].node), (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "multiplicative_expr -> multiplicative_expr mulop unary_expr\n");
      }
#line 2047 "testparser.tab.c"
    break;

  case 71: /* mulop: MUL_OP  */
#line 547 "testparser.y"
      { 
          (yyval.opType) = OP_MUL;
          if (deriv) fprintf(deriv, "mulop -> MUL_OP\n");
      }
#line 2056 "testparser.tab.c"
    break;

  case 72: /* mulop: DIV_OP  */
#line 552 "testparser.y"
      { 
          (yyval.opType) = OP_DIV;
          if (deriv) fprintf(deriv, "mulop -> DIV_OP\n");
      }
#line 2065 "testparser.tab.c"
    break;

  case 73: /* unary_expr: postfix_expr  */
#line 560 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "unary_expr -> postfix_expr\n");
      }
#line 2074 "testparser.tab.c"
    break;

  case 74: /* unary_expr: MINUS_OP unary_expr  */
#line 565 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createUnaryOp(OP_SUB, (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "unary_expr -> MINUS_OP unary_expr\n");
      }
#line 2084 "testparser.tab.c"
    break;

  case 75: /* unary_expr: PLUS_OP unary_expr  */
#line 571 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createUnaryOp(OP_ADD, (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "unary_expr -> PLUS_OP unary_expr\n");
      }
#line 2094 "testparser.tab.c"
    break;

  case 76: /* unary_expr: NOT_TOKEN unary_expr  */
#line 577 "testparser.y"
      { 
          Location loc = {.line = (yylsp[-1]).first_line, .column = (yylsp[-1]).first_column};
          (yyval.node) = createUnaryOp(OP_NOT, (yyvsp[0].node), loc);
          if (deriv) fprintf(deriv, "unary_expr -> NOT_TOKEN unary_expr\n");
      }
#line 2104 "testparser.tab.c"
    break;

  case 77: /* postfix_expr: primary_expr  */
#line 586 "testparser.y"
      { 
          (yyval.node) = (yyvsp[0].node);
          if (deriv) fprintf(deriv, "postfix_expr -> primary_expr\n");
      }
#line 2113 "testparser.tab.c"
    break;

  case 78: /* primary_expr: INTEGER_CONSTANT  */
#line 593 "testparser.y"
      { 
          Location loc = {.line = (yylsp[0]).first_line, .column = (yylsp[0]).first_column};
          (yyval.node) = createIntLiteral((yyvsp[0].iValue), loc);
          if (deriv) fprintf(deriv, "primary_expr -> INTEGER_CONSTANT\n");
      }
#line 2123 "testparser.tab.c"
    break;

  case 79: /* primary_expr: FLOATING_POINT_CONSTANT  */
#line 599 "testparser.y"
      { 
          Location loc = {.line = (yylsp[0]).first_line, .column = (yylsp[0]).first_column};
          (yyval.node) = createFloatLiteral((yyvsp[0].fValue), loc);
          if (deriv) fprintf(deriv, "primary_expr -> FLOATING_POINT_CONSTANT\n");
      }
#line 2133 "testparser.tab.c"
    break;

  case 80: /* primary_expr: STRING_CONSTANT  */
#line 605 "testparser.y"
      { 
          Location loc = {.line = (yylsp[0]).first_line, .column = (yylsp[0]).first_column};
          (yyval.node) = createStringLiteral((yyvsp[0].sValue), loc);
          if (deriv) fprintf(deriv, "primary_expr -> STRING_CONSTANT\n");
      }
#line 2143 "testparser.tab.c"
    break;

  case 81: /* primary_expr: IDENTIFIER  */
#line 611 "testparser.y"
      { 
          Location loc = {.line = (yylsp[0]).first_line, .column = (yylsp[0]).first_column};
          (yyval.node) = createIdentifier((yyvsp[0].sValue), loc);
          if (deriv) fprintf(deriv, "primary_expr -> IDENTIFIER\n");
      }
#line 2153 "testparser.tab.c"
    break;

  case 82: /* primary_expr: LPAREN expression RPAREN  */
#line 617 "testparser.y"
      { 
          (yyval.node) = (yyvsp[-1].node);
          if (deriv) fprintf(deriv, "primary_expr -> LPAREN expression RPAREN\n");
      }
#line 2162 "testparser.tab.c"
    break;


#line 2166 "testparser.tab.c"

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
  *++yylsp = yyloc;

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

  yyerror_range[1] = yylloc;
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
                      yytoken, &yylval, &yylloc);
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

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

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
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 623 "testparser.y"


// Error handling
void yyerror(const char *s) {
    syntax_errors++;
    if (errorFile) {
        fprintf(errorFile, "Syntax error at line %d: %s\n", yylloc.first_line, s);
    }
    fprintf(stderr, "Syntax error at line %d: %s\n", yylloc.first_line, s);
}
