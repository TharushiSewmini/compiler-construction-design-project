#ifndef AST_H
#define AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>



// Forward declarations
typedef struct ASTNode ASTNode;
typedef struct SymbolTable SymbolTable;
typedef struct SemanticError SemanticError;

#define MAX_SYMBOLS 1000


// Node types for AST
typedef enum {
    // Program structure
    NODE_PROGRAM,
    NODE_CLASS_LIST,
    NODE_CLASS_DEF,
    NODE_CLASS_BODY,
    
    // Declarations
    NODE_VAR_DECL,
    NODE_FUNC_DECL,
    NODE_PARAM_LIST,
    NODE_PARAM,
    
    // Statements
    NODE_STATEMENT_LIST,
    NODE_ASSIGN,
    NODE_IF,
    NODE_WHILE,
    NODE_READ,
    NODE_WRITE,
    NODE_RETURN,
    NODE_LIST,
    
    // Expressions
    NODE_BINARY_OP,
    NODE_UNARY_OP,
    NODE_IDENTIFIER,
    NODE_INT_LITERAL,
    NODE_FLOAT_LITERAL,
    NODE_STRING_LITERAL, 
    
    // Types
    NODE_TYPE_INT,
    NODE_TYPE_FLOAT,
    NODE_TYPE_VOID
} NodeType;

// Operator types
typedef enum {
    OP_ADD, OP_SUB, OP_MUL, OP_DIV,
    OP_EQ, OP_NE, OP_LT, OP_GT, OP_LE, OP_GE,
    OP_AND, OP_OR, OP_NOT,
    OP_ASSIGN
} OperatorType;

typedef struct SymbolEntry {
    char *name;           // Identifier name
    int type;             // Token type or data type
    int offset;           // Stack offset for variables
    int size;             // Memory size (e.g., 4 for int)
    int is_param;         // 1 if function parameter, 0 otherwise
    struct SymbolEntry *next; // Linked list for symbol table
} SymbolEntry;

// Data types in the language
typedef enum {
    TYPE_INTEGER,
    TYPE_FLOAT,
    TYPE_VOID,
    TYPE_ERROR,
    TYPE_STRING,    
    TYPE_UNKNOWN
} DataType;

// Symbol kinds
typedef enum {
    SYMBOL_VARIABLE,
    SYMBOL_PARAMETER,
    SYMBOL_FUNCTION,
    SYMBOL_CLASS
} SymbolKind;

// Location information for error reporting
typedef struct {
    int line;
    int column;
} Location;

// AST Node structure
struct ASTNode {
    NodeType type;
    Location loc;
    DataType dataType;
    int result_reg;   // For type checking
    
    union {
        // Literals
        struct {
            int value;
        } intVal;
        
        struct {
            double value;
        } floatVal;
        
          struct {    // ADD THIS STRUCT
            char *value;
        } stringVal;

        // Identifier
        struct {
            char *name;
            struct SymbolEntry *symbol;  // Link to symbol table
        } identifier;
        
        // Binary operation
        struct {
            OperatorType op;
            ASTNode *left;
            ASTNode *right;
        } binaryOp;
        
        // Unary operation
        struct {
            OperatorType op;
            ASTNode *operand;
        } unaryOp;
        
        // Variable declaration
        struct {
            DataType varType;
            char *name;
            ASTNode *initExpr;  // NULL if no initialization
        } varDecl;
        
        // Function declaration
        struct {
            DataType returnType;
            char *name;
            ASTNode *params;
            ASTNode *body;
        } funcDecl;
        
        // Class definition
        struct {
            char *name;
            ASTNode *members;  // List of attributes and methods
        } classDef;
        
        // Assignment
        struct {
            char *varName;
            ASTNode *expr;
        } assign;
        
        // If statement
        struct {
            ASTNode *condition;
            ASTNode *thenBlock;
            ASTNode *elseBlock;  // NULL if no else
        } ifStmt;
        
        // While statement
        struct {
            ASTNode *condition;
            ASTNode *body;
        } whileStmt;
        
        // Read/Write
        struct {
            char *varName;  // For read
            ASTNode *expr;  // For write
        } ioStmt;
        
        // Return statement
        struct {
            ASTNode *expr;  // NULL for void return
        } returnStmt;
        
        // List node (for statements, parameters, etc.)
        struct {
            ASTNode *item;
            ASTNode *next;
        } list;
    } data;
};

// Symbol Table Entry
typedef struct SymbolTableEntry {
    char *name;
    SymbolKind kind;
    DataType dataType;
    Location declLocation;
    int scopeLevel;
    
    // For functions
    struct {
        int paramCount;
        DataType *paramTypes;
        DataType returnType;
    } funcInfo;
    
    // For classes
    struct {
        SymbolTable *memberTable;
    } classInfo;
    
    struct SymbolTableEntry *next;
} SymbolTableEntry;

// Symbol Table
struct SymbolTable {
    char *scopeName;
    int level;
    SymbolTableEntry *entries;
    SymbolTable *parent;
    SymbolTable *next;  
};

// Semantic Error structure
struct SemanticError {
    Location loc;
    char *message;
    int errorCode;
    SemanticError *next;
};

// Error codes
typedef enum {
    ERR_UNDECLARED_VARIABLE = 1,
    ERR_REDECLARED_VARIABLE,
    ERR_TYPE_MISMATCH,
    ERR_INVALID_OPERATION,
    ERR_UNDECLARED_FUNCTION,
    ERR_WRONG_PARAM_COUNT,
    ERR_WRONG_PARAM_TYPE,
    ERR_VOID_VARIABLE,
    ERR_RETURN_TYPE_MISMATCH,
    ERR_MISSING_RETURN,
    ERR_DIVIDE_BY_ZERO,
    WARN_UNUSED_VARIABLE,
    WARN_IMPLICIT_CONVERSION
} ErrorCode;

// Global variables
extern SymbolTable *globalSymbolTable;
extern SymbolTable *currentSymbolTable;
extern SemanticError *errorList;
extern int errorCount;
extern int warningCount;
extern FILE *semanticErrorFile;
extern FILE *symbolTableFile;
extern SymbolEntry symbolTable[MAX_SYMBOLS];
extern int nextSymbolIndex;
// --- Function Prototypes ---
SymbolEntry* install(const char *name, int type);
SymbolEntry* lookup(const char *name);


// AST creation functions
ASTNode* createNode(NodeType type, Location loc);
ASTNode* createIntLiteral(int value, Location loc);
ASTNode* createFloatLiteral(double value, Location loc);
ASTNode* createIdentifier(char *name, Location loc);
ASTNode* createBinaryOp(OperatorType op, ASTNode *left, ASTNode *right, Location loc);
ASTNode* createUnaryOp(OperatorType op, ASTNode *operand, Location loc);
ASTNode* createVarDecl(DataType type, char *name, ASTNode *initExpr, Location loc);
ASTNode* createFuncDecl(DataType returnType, char *name, ASTNode *params, ASTNode *body, Location loc);
ASTNode* createClassDef(char *name, ASTNode *members, Location loc);
ASTNode* createAssign(char *varName, ASTNode *expr, Location loc);
ASTNode* createIfStmt(ASTNode *condition, ASTNode *thenBlock, ASTNode *elseBlock, Location loc);
ASTNode* createWhileStmt(ASTNode *condition, ASTNode *body, Location loc);
ASTNode* createReadStmt(char *varName, Location loc);
ASTNode* createWriteStmt(ASTNode *expr, Location loc);
ASTNode* createReturnStmt(ASTNode *expr, Location loc);
ASTNode* createListNode(ASTNode *item, ASTNode *next);
ASTNode* createStringLiteral(char *value, Location loc);



void printAllSymbolTables(FILE *fp);

// Semantic analysis functions
void buildSymbolTables(ASTNode *root);
void performTypeChecking(ASTNode *root);
void semanticAnalysis(ASTNode *root);


void printSemanticErrors(FILE *fp);



DataType getPromotedType(DataType t1, DataType t2);
const char* typeToString(DataType type);
const char* operatorToString(OperatorType op);


void printAST(ASTNode *node, FILE *fp, int indent);



void freeAST(ASTNode *node);


#endif // AST_H