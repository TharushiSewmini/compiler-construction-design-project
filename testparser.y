%{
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
%}

%code requires {
    #include "ast.h"
}

%union {
    int iValue;
    double fValue;
    char *sValue;
    SymbolEntry *sEntry;
    ASTNode *node;
    OperatorType opType;
}

%token YYEOF ERROR_TOKEN
%token <iValue> INTEGER_CONSTANT
%token <fValue> FLOATING_POINT_CONSTANT
%token <sValue> IDENTIFIER
%token STRING_TOKEN
%token <sValue> STRING_CONSTANT

%token ELSE_TOKEN INTEGER_TOKEN SELF_TOKEN FLOAT_TOKEN ISA_TOKEN CONSTRUCT_TOKEN FUNC_TOKEN
%token PRIVATE_TOKEN THEN_TOKEN IF_TOKEN PUBLIC_TOKEN LOCAL_TOKEN IMPLEMENT_TOKEN READ_TOKEN
%token VOID_TOKEN AND_TOKEN CLASS_TOKEN OR_TOKEN RETURN_TOKEN WHILE_TOKEN ATTRIBUTE_TOKEN
%token WRITE_TOKEN NOT_TOKEN

%token ASSIGN_OP EQ_OP NE_OP LE_OP GE_OP ARROW
%token PLUS_OP MINUS_OP MUL_OP DIV_OP
%token LPAREN RPAREN LBRACE RBRACE LBRACKET RBRACKET SEMICOLON COMMA DOT COLON LT_OP GT_OP

%locations

%type <node> program program_elements program_element class_def class_body class_member
%type <node> attribute_declaration method_definition parameter_list parameter statement_list statement
%type <node> declaration_statement assignment_statement if_statement while_statement
%type <node> read_statement write_statement return_statement expression_statement
%type <node> empty_statement declaration expression logical_or_expr logical_and_expr
%type <node> relational_expr additive_expr multiplicative_expr unary_expr postfix_expr primary_expr

%type <opType> relop addop mulop

%%

// =====================
// Program Rules
// =====================
program:
      program_elements 
      { 
          $$ = $1;
          astRoot = $$;  // SET THE GLOBAL AST ROOT HERE!
          if (deriv) fprintf(deriv, "program -> program_elements\n");
      }
    | /* empty */
      { 
          $$ = NULL;
          astRoot = NULL;
          if (deriv) fprintf(deriv, "program -> empty\n");
      }
    ;

program_elements:
      program_element 
      { 
          $$ = createListNode($1, NULL);
          if (deriv) fprintf(deriv, "program_elements -> program_element\n");
      }
    | program_element program_elements 
      { 
          $$ = createListNode($1, $2);
          if (deriv) fprintf(deriv, "program_elements -> program_element program_elements\n");
      }
    ;

program_element:
      class_def 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "program_element -> class_def\n");
      }
    | statement 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "program_element -> statement\n");
      }
    ;

// =====================
// Class Rules
// =====================
class_def:
      CLASS_TOKEN IDENTIFIER LBRACE class_body RBRACE
      {
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createClassDef($2, $4, loc);
          if (deriv) fprintf(deriv, "class_def -> CLASS_TOKEN IDENTIFIER LBRACE class_body RBRACE\n");
      }
    ;

class_body:
      /* empty */ 
      { 
          $$ = NULL;
          if (deriv) fprintf(deriv, "class_body -> empty\n");
      }
    | class_member class_body 
      { 
          $$ = createListNode($1, $2);
          if (deriv) fprintf(deriv, "class_body -> class_member class_body\n");
      }
    ;

class_member:
      attribute_declaration SEMICOLON 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "class_member -> attribute_declaration SEMICOLON\n");
      }
    | method_definition 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "class_member -> method_definition\n");
      }
    ;

attribute_declaration:
      INTEGER_TOKEN IDENTIFIER 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_INTEGER, $2, NULL, loc);
          if (deriv) fprintf(deriv, "attribute_declaration -> INTEGER_TOKEN IDENTIFIER\n");
      }
    | FLOAT_TOKEN IDENTIFIER 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_FLOAT, $2, NULL, loc);
          if (deriv) fprintf(deriv, "attribute_declaration -> FLOAT_TOKEN IDENTIFIER\n");
      }
    | STRING_TOKEN IDENTIFIER 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_STRING, $2, NULL, loc);
          if (deriv) fprintf(deriv, "attribute_declaration -> STRING_TOKEN IDENTIFIER\n");
      }
    ;

method_definition:
      FUNC_TOKEN IDENTIFIER LPAREN parameter_list RPAREN LBRACE statement_list RBRACE
      {
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createFuncDecl(TYPE_UNKNOWN, $2, $4, $7, loc);
          if (deriv) fprintf(deriv, "method_definition -> FUNC_TOKEN IDENTIFIER LPAREN parameter_list RPAREN LBRACE statement_list RBRACE\n");
      }
    ;

parameter_list:
      /* empty */ 
      { 
          $$ = NULL;
          if (deriv) fprintf(deriv, "parameter_list -> empty\n");
      }
    | parameter 
      { 
          $$ = createListNode($1, NULL);
          if (deriv) fprintf(deriv, "parameter_list -> parameter\n");
      }
    | parameter COMMA parameter_list 
      { 
          $$ = createListNode($1, $3);
          if (deriv) fprintf(deriv, "parameter_list -> parameter COMMA parameter_list\n");
      }
    ;

parameter:
      INTEGER_TOKEN IDENTIFIER 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_INTEGER, $2, NULL, loc);
          if (deriv) fprintf(deriv, "parameter -> INTEGER_TOKEN IDENTIFIER\n");
      }
    | FLOAT_TOKEN IDENTIFIER 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_FLOAT, $2, NULL, loc);
          if (deriv) fprintf(deriv, "parameter -> FLOAT_TOKEN IDENTIFIER\n");
      }
    | STRING_TOKEN IDENTIFIER 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_STRING, $2, NULL, loc);
          if (deriv) fprintf(deriv, "parameter -> STRING_TOKEN IDENTIFIER\n");
      }
    ;

// =====================
// Statements
// =====================
statement_list:
      /* empty */ 
      { 
          $$ = NULL;
          if (deriv) fprintf(deriv, "statement_list -> empty\n");
      }
    | statement statement_list 
      { 
          $$ = createListNode($1, $2);
          if (deriv) fprintf(deriv, "statement_list -> statement statement_list\n");
      }
    ;

statement:
      declaration_statement 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "statement -> declaration_statement\n");
      }
    | assignment_statement 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "statement -> assignment_statement\n");
      }
    | if_statement 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "statement -> if_statement\n");
      }
    | while_statement 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "statement -> while_statement\n");
      }
    | read_statement 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "statement -> read_statement\n");
      }
    | write_statement 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "statement -> write_statement\n");
      }
    | return_statement 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "statement -> return_statement\n");
      }
    | expression_statement 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "statement -> expression_statement\n");
      }
    | empty_statement 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "statement -> empty_statement\n");
      }
    | error SEMICOLON 
      { 
          yyerror("Syntax error, skipping statement"); 
          $$ = NULL; 
          yyerrok;
          if (deriv) fprintf(deriv, "statement -> error SEMICOLON\n");
      }
    ;

declaration_statement:
      declaration SEMICOLON 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "declaration_statement -> declaration SEMICOLON\n");
      }
    ;

assignment_statement:
      IDENTIFIER ASSIGN_OP expression SEMICOLON
      {
          Location loc = {.line = @2.first_line, .column = @2.first_column};
          $$ = createAssign($1, $3, loc);
          if (deriv) fprintf(deriv, "assignment_statement -> IDENTIFIER ASSIGN_OP expression SEMICOLON\n");
      }
    ;

if_statement:
      IF_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE
      {
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createIfStmt($3, $6, NULL, loc);
          if (deriv) fprintf(deriv, "if_statement -> IF_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE\n");
      }
    | IF_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE ELSE_TOKEN LBRACE statement_list RBRACE
      {
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createIfStmt($3, $6, $10, loc);
          if (deriv) fprintf(deriv, "if_statement -> IF_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE ELSE_TOKEN LBRACE statement_list RBRACE\n");
      }
    ;

while_statement:
      WHILE_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE
      {
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createWhileStmt($3, $6, loc);
          if (deriv) fprintf(deriv, "while_statement -> WHILE_TOKEN LPAREN expression RPAREN LBRACE statement_list RBRACE\n");
      }
    ;

read_statement:
      READ_TOKEN LPAREN IDENTIFIER RPAREN SEMICOLON
      {
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createReadStmt($3, loc);
          if (deriv) fprintf(deriv, "read_statement -> READ_TOKEN LPAREN IDENTIFIER RPAREN SEMICOLON\n");
      }
    ;

write_statement:
      WRITE_TOKEN LPAREN expression RPAREN SEMICOLON
      {
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createWriteStmt($3, loc);
          if (deriv) fprintf(deriv, "write_statement -> WRITE_TOKEN LPAREN expression RPAREN SEMICOLON\n");
      }
    ;

return_statement:
      RETURN_TOKEN expression SEMICOLON 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createReturnStmt($2, loc);
          if (deriv) fprintf(deriv, "return_statement -> RETURN_TOKEN expression SEMICOLON\n");
      }
    | RETURN_TOKEN SEMICOLON 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createReturnStmt(NULL, loc);
          if (deriv) fprintf(deriv, "return_statement -> RETURN_TOKEN SEMICOLON\n");
      }
    ;

expression_statement:
      expression SEMICOLON 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "expression_statement -> expression SEMICOLON\n");
      }
    ;

empty_statement:
      SEMICOLON 
      { 
          $$ = NULL;
          if (deriv) fprintf(deriv, "empty_statement -> SEMICOLON\n");
      }
    ;

// =====================
// Declarations
// =====================
declaration:
      INTEGER_TOKEN IDENTIFIER 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_INTEGER, $2, NULL, loc);
          if (deriv) fprintf(deriv, "declaration -> INTEGER_TOKEN IDENTIFIER\n");
      }
    | INTEGER_TOKEN IDENTIFIER ASSIGN_OP expression 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_INTEGER, $2, $4, loc);
          if (deriv) fprintf(deriv, "declaration -> INTEGER_TOKEN IDENTIFIER ASSIGN_OP expression\n");
      }
    | FLOAT_TOKEN IDENTIFIER 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_FLOAT, $2, NULL, loc);
          if (deriv) fprintf(deriv, "declaration -> FLOAT_TOKEN IDENTIFIER\n");
      }
    | FLOAT_TOKEN IDENTIFIER ASSIGN_OP expression 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_FLOAT, $2, $4, loc);
          if (deriv) fprintf(deriv, "declaration -> FLOAT_TOKEN IDENTIFIER ASSIGN_OP expression\n");
      }
    | STRING_TOKEN IDENTIFIER 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_STRING, $2, NULL, loc);
          if (deriv) fprintf(deriv, "declaration -> STRING_TOKEN IDENTIFIER\n");
      }
    | STRING_TOKEN IDENTIFIER ASSIGN_OP expression 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createVarDecl(TYPE_STRING, $2, $4, loc);
          if (deriv) fprintf(deriv, "declaration -> STRING_TOKEN IDENTIFIER ASSIGN_OP expression\n");
      }
    ;

// =====================
// Expressions
// =====================
expression: 
      logical_or_expr 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "expression -> logical_or_expr\n");
      }
    ;

logical_or_expr:
      logical_and_expr 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "logical_or_expr -> logical_and_expr\n");
      }
    | logical_or_expr OR_TOKEN logical_and_expr
      { 
          Location loc = {.line = @2.first_line, .column = @2.first_column};
          $$ = createBinaryOp(OP_OR, $1, $3, loc);
          if (deriv) fprintf(deriv, "logical_or_expr -> logical_or_expr OR_TOKEN logical_and_expr\n");
      }
    ;

logical_and_expr:
      relational_expr 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "logical_and_expr -> relational_expr\n");
      }
    | logical_and_expr AND_TOKEN relational_expr
      { 
          Location loc = {.line = @2.first_line, .column = @2.first_column};
          $$ = createBinaryOp(OP_AND, $1, $3, loc);
          if (deriv) fprintf(deriv, "logical_and_expr -> logical_and_expr AND_TOKEN relational_expr\n");
      }
    ;

relational_expr:
      additive_expr 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "relational_expr -> additive_expr\n");
      }
    | relational_expr relop additive_expr 
      { 
          Location loc = {.line = @2.first_line, .column = @2.first_column};
          $$ = createBinaryOp($2, $1, $3, loc);
          if (deriv) fprintf(deriv, "relational_expr -> relational_expr relop additive_expr\n");
      }
    ;

relop:
      EQ_OP 
      { 
          $$ = OP_EQ;
          if (deriv) fprintf(deriv, "relop -> EQ_OP\n");
      }
    | NE_OP 
      { 
          $$ = OP_NE;
          if (deriv) fprintf(deriv, "relop -> NE_OP\n");
      }
    | LE_OP 
      { 
          $$ = OP_LE;
          if (deriv) fprintf(deriv, "relop -> LE_OP\n");
      }
    | GE_OP 
      { 
          $$ = OP_GE;
          if (deriv) fprintf(deriv, "relop -> GE_OP\n");
      }
    | LT_OP 
      { 
          $$ = OP_LT;
          if (deriv) fprintf(deriv, "relop -> LT_OP\n");
      }
    | GT_OP 
      { 
          $$ = OP_GT;
          if (deriv) fprintf(deriv, "relop -> GT_OP\n");
      }
    ;

additive_expr:
      multiplicative_expr 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "additive_expr -> multiplicative_expr\n");
      }
    | additive_expr addop multiplicative_expr 
      { 
          Location loc = {.line = @2.first_line, .column = @2.first_column};
          $$ = createBinaryOp($2, $1, $3, loc);
          if (deriv) fprintf(deriv, "additive_expr -> additive_expr addop multiplicative_expr\n");
      }
    ;

addop:
      PLUS_OP 
      { 
          $$ = OP_ADD;
          if (deriv) fprintf(deriv, "addop -> PLUS_OP\n");
      }
    | MINUS_OP 
      { 
          $$ = OP_SUB;
          if (deriv) fprintf(deriv, "addop -> MINUS_OP\n");
      }
    ;

multiplicative_expr:
      unary_expr 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "multiplicative_expr -> unary_expr\n");
      }
    | multiplicative_expr mulop unary_expr 
      { 
          Location loc = {.line = @2.first_line, .column = @2.first_column};
          $$ = createBinaryOp($2, $1, $3, loc);
          if (deriv) fprintf(deriv, "multiplicative_expr -> multiplicative_expr mulop unary_expr\n");
      }
    ;

mulop:
      MUL_OP 
      { 
          $$ = OP_MUL;
          if (deriv) fprintf(deriv, "mulop -> MUL_OP\n");
      }
    | DIV_OP 
      { 
          $$ = OP_DIV;
          if (deriv) fprintf(deriv, "mulop -> DIV_OP\n");
      }
    ;

unary_expr:
      postfix_expr 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "unary_expr -> postfix_expr\n");
      }
    | MINUS_OP unary_expr 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createUnaryOp(OP_SUB, $2, loc);
          if (deriv) fprintf(deriv, "unary_expr -> MINUS_OP unary_expr\n");
      }
    | PLUS_OP unary_expr 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createUnaryOp(OP_ADD, $2, loc);
          if (deriv) fprintf(deriv, "unary_expr -> PLUS_OP unary_expr\n");
      }
    | NOT_TOKEN unary_expr 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createUnaryOp(OP_NOT, $2, loc);
          if (deriv) fprintf(deriv, "unary_expr -> NOT_TOKEN unary_expr\n");
      }
    ;

postfix_expr:
      primary_expr 
      { 
          $$ = $1;
          if (deriv) fprintf(deriv, "postfix_expr -> primary_expr\n");
      }
    ;
primary_expr:
      INTEGER_CONSTANT 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createIntLiteral($1, loc);
          if (deriv) fprintf(deriv, "primary_expr -> INTEGER_CONSTANT\n");
      }
    | FLOATING_POINT_CONSTANT 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createFloatLiteral($1, loc);
          if (deriv) fprintf(deriv, "primary_expr -> FLOATING_POINT_CONSTANT\n");
      }
    | STRING_CONSTANT 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createStringLiteral($1, loc);
          if (deriv) fprintf(deriv, "primary_expr -> STRING_CONSTANT\n");
      }
    | IDENTIFIER 
      { 
          Location loc = {.line = @1.first_line, .column = @1.first_column};
          $$ = createIdentifier($1, loc);
          if (deriv) fprintf(deriv, "primary_expr -> IDENTIFIER\n");
      }
    | LPAREN expression RPAREN 
      { 
          $$ = $2;
          if (deriv) fprintf(deriv, "primary_expr -> LPAREN expression RPAREN\n");
      }
    ;

%%

// Error handling
void yyerror(const char *s) {
    syntax_errors++;
    if (errorFile) {
        fprintf(errorFile, "Syntax error at line %d: %s\n", yylloc.first_line, s);
    }
    fprintf(stderr, "Syntax error at line %d: %s\n", yylloc.first_line, s);
}