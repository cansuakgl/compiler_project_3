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
/* "%code requires" blocks.  */
#line 16 "parser.y"

    typedef struct Token {
        int type;
        char* value;
        int line;
        int column;
    } Token;

    typedef struct ASTNode ASTNode;

#line 60 "parser.tab.h"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    TOKEN_VAR = 258,               /* TOKEN_VAR  */
    TOKEN_IF = 259,                /* TOKEN_IF  */
    TOKEN_ELSE = 260,              /* TOKEN_ELSE  */
    TOKEN_WHILE = 261,             /* TOKEN_WHILE  */
    TOKEN_FOR = 262,               /* TOKEN_FOR  */
    TOKEN_RETURN = 263,            /* TOKEN_RETURN  */
    TOKEN_FUNK = 264,              /* TOKEN_FUNK  */
    TOKEN_TRUE = 265,              /* TOKEN_TRUE  */
    TOKEN_FALSE = 266,             /* TOKEN_FALSE  */
    TOKEN_NULL = 267,              /* TOKEN_NULL  */
    TOKEN_PRINT = 268,             /* TOKEN_PRINT  */
    TOKEN_IN = 269,                /* TOKEN_IN  */
    TOKEN_TO = 270,                /* TOKEN_TO  */
    TOKEN_FROM = 271,              /* TOKEN_FROM  */
    TOKEN_DEMAND = 272,            /* TOKEN_DEMAND  */
    TOKEN_INT = 273,               /* TOKEN_INT  */
    TOKEN_STR = 274,               /* TOKEN_STR  */
    TOKEN_BOOL = 275,              /* TOKEN_BOOL  */
    TOKEN_LIST = 276,              /* TOKEN_LIST  */
    TOKEN_IDENTIFIER = 277,        /* TOKEN_IDENTIFIER  */
    TOKEN_INT_LITERAL = 278,       /* TOKEN_INT_LITERAL  */
    TOKEN_STR_LITERAL = 279,       /* TOKEN_STR_LITERAL  */
    TOKEN_PLUS = 280,              /* TOKEN_PLUS  */
    TOKEN_MINUS = 281,             /* TOKEN_MINUS  */
    TOKEN_MUL = 282,               /* TOKEN_MUL  */
    TOKEN_DIV = 283,               /* TOKEN_DIV  */
    TOKEN_GT = 284,                /* TOKEN_GT  */
    TOKEN_LT = 285,                /* TOKEN_LT  */
    TOKEN_GTE = 286,               /* TOKEN_GTE  */
    TOKEN_LTE = 287,               /* TOKEN_LTE  */
    TOKEN_EQ = 288,                /* TOKEN_EQ  */
    TOKEN_NEQ = 289,               /* TOKEN_NEQ  */
    TOKEN_ASSIGN = 290,            /* TOKEN_ASSIGN  */
    TOKEN_LPAREN = 291,            /* TOKEN_LPAREN  */
    TOKEN_RPAREN = 292,            /* TOKEN_RPAREN  */
    TOKEN_LBRACE = 293,            /* TOKEN_LBRACE  */
    TOKEN_RBRACE = 294,            /* TOKEN_RBRACE  */
    TOKEN_SEMICOLON = 295,         /* TOKEN_SEMICOLON  */
    TOKEN_COMMA = 296,             /* TOKEN_COMMA  */
    TOKEN_LBRACKET = 297,          /* TOKEN_LBRACKET  */
    TOKEN_RBRACKET = 298,          /* TOKEN_RBRACKET  */
    TOKEN_COLON = 299,             /* TOKEN_COLON  */
    TOKEN_EOF = 300,               /* TOKEN_EOF  */
    TOKEN_NEWLINE = 301,           /* TOKEN_NEWLINE  */
    TOKEN_ERROR = 302,             /* TOKEN_ERROR  */
    TOKEN_COMMENT = 303            /* TOKEN_COMMENT  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 37 "parser.y"

    Token* token;
    ASTNode* node;

#line 130 "parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
