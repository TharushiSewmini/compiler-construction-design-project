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

#ifndef YY_YY_TESTPARSER_TAB_H_INCLUDED
# define YY_YY_TESTPARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 22 "testparser.y"

    #include "ast.h"

#line 53 "testparser.tab.h"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    ERROR_TOKEN = 258,             /* ERROR_TOKEN  */
    INTEGER_CONSTANT = 259,        /* INTEGER_CONSTANT  */
    FLOATING_POINT_CONSTANT = 260, /* FLOATING_POINT_CONSTANT  */
    IDENTIFIER = 261,              /* IDENTIFIER  */
    STRING_TOKEN = 262,            /* STRING_TOKEN  */
    STRING_CONSTANT = 263,         /* STRING_CONSTANT  */
    ELSE_TOKEN = 264,              /* ELSE_TOKEN  */
    INTEGER_TOKEN = 265,           /* INTEGER_TOKEN  */
    SELF_TOKEN = 266,              /* SELF_TOKEN  */
    FLOAT_TOKEN = 267,             /* FLOAT_TOKEN  */
    ISA_TOKEN = 268,               /* ISA_TOKEN  */
    CONSTRUCT_TOKEN = 269,         /* CONSTRUCT_TOKEN  */
    FUNC_TOKEN = 270,              /* FUNC_TOKEN  */
    PRIVATE_TOKEN = 271,           /* PRIVATE_TOKEN  */
    THEN_TOKEN = 272,              /* THEN_TOKEN  */
    IF_TOKEN = 273,                /* IF_TOKEN  */
    PUBLIC_TOKEN = 274,            /* PUBLIC_TOKEN  */
    LOCAL_TOKEN = 275,             /* LOCAL_TOKEN  */
    IMPLEMENT_TOKEN = 276,         /* IMPLEMENT_TOKEN  */
    READ_TOKEN = 277,              /* READ_TOKEN  */
    VOID_TOKEN = 278,              /* VOID_TOKEN  */
    AND_TOKEN = 279,               /* AND_TOKEN  */
    CLASS_TOKEN = 280,             /* CLASS_TOKEN  */
    OR_TOKEN = 281,                /* OR_TOKEN  */
    RETURN_TOKEN = 282,            /* RETURN_TOKEN  */
    WHILE_TOKEN = 283,             /* WHILE_TOKEN  */
    ATTRIBUTE_TOKEN = 284,         /* ATTRIBUTE_TOKEN  */
    WRITE_TOKEN = 285,             /* WRITE_TOKEN  */
    NOT_TOKEN = 286,               /* NOT_TOKEN  */
    ASSIGN_OP = 287,               /* ASSIGN_OP  */
    EQ_OP = 288,                   /* EQ_OP  */
    NE_OP = 289,                   /* NE_OP  */
    LE_OP = 290,                   /* LE_OP  */
    GE_OP = 291,                   /* GE_OP  */
    ARROW = 292,                   /* ARROW  */
    PLUS_OP = 293,                 /* PLUS_OP  */
    MINUS_OP = 294,                /* MINUS_OP  */
    MUL_OP = 295,                  /* MUL_OP  */
    DIV_OP = 296,                  /* DIV_OP  */
    LPAREN = 297,                  /* LPAREN  */
    RPAREN = 298,                  /* RPAREN  */
    LBRACE = 299,                  /* LBRACE  */
    RBRACE = 300,                  /* RBRACE  */
    LBRACKET = 301,                /* LBRACKET  */
    RBRACKET = 302,                /* RBRACKET  */
    SEMICOLON = 303,               /* SEMICOLON  */
    COMMA = 304,                   /* COMMA  */
    DOT = 305,                     /* DOT  */
    COLON = 306,                   /* COLON  */
    LT_OP = 307,                   /* LT_OP  */
    GT_OP = 308                    /* GT_OP  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 26 "testparser.y"

    int iValue;
    double fValue;
    char *sValue;
    SymbolEntry *sEntry;
    ASTNode *node;
    OperatorType opType;

#line 132 "testparser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (void);


#endif /* !YY_YY_TESTPARSER_TAB_H_INCLUDED  */
