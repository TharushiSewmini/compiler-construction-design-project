#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// =====================
// Global variables
// =====================
SymbolEntry symbolTable[MAX_SYMBOLS];
int nextSymbolIndex = 0; 
FILE *symbolTableFile = NULL;
FILE *semanticErrorFile = NULL;
int errorCount = 0;


SymbolEntry* install(const char *name, int type) {
    SymbolEntry *existing = lookup(name);
    if (existing != NULL) {
        return existing;
    }
    
    if (nextSymbolIndex >= MAX_SYMBOLS) return NULL;

    SymbolEntry *newEntry = &symbolTable[nextSymbolIndex++];
    newEntry->name = strdup(name);
    newEntry->type = type;
    newEntry->offset = 0;
    newEntry->size = 4;  
    newEntry->is_param = 0;
    newEntry->next = NULL;

    return newEntry;
}

// Lookup 
SymbolEntry* lookup(const char *name) {
    for (int i = 0; i < nextSymbolIndex; i++) {
        if (strcmp(symbolTable[i].name, name) == 0) {
            return &symbolTable[i];
        }
    }
    return NULL;
}


void analyzeNode(ASTNode *node) {
    if (!node) return;

    switch (node->type) {
        case NODE_VAR_DECL: {
            SymbolEntry *existing = lookup(node->data.varDecl.name);
            if (existing) {
                fprintf(stderr, "Error: Variable '%s' already declared\n", node->data.varDecl.name);
                errorCount++;
            } else {
                install(node->data.varDecl.name, node->data.varDecl.varType);
            }

            if (node->data.varDecl.initExpr) {
                analyzeNode(node->data.varDecl.initExpr);
                if (node->data.varDecl.initExpr->dataType != TYPE_UNKNOWN &&
                    node->data.varDecl.initExpr->dataType != node->data.varDecl.varType) {
                    fprintf(stderr, "Error: Type mismatch in initialization of variable '%s'\n",
                            node->data.varDecl.name);
                    errorCount++;
                }
            }
            break;
        }

        case NODE_ASSIGN: {
            SymbolEntry *entry = lookup(node->data.assign.varName);
            if (!entry) {
                fprintf(stderr, "Error: Variable '%s' used before declaration\n", node->data.assign.varName);
                errorCount++;
            } else {
                analyzeNode(node->data.assign.expr);
              
                if (node->data.assign.expr->dataType != TYPE_UNKNOWN &&
                    node->data.assign.expr->dataType != (DataType)entry->type) {
                    fprintf(stderr, "Error: Type mismatch in assignment to variable '%s'\n",
                            node->data.assign.varName);
                    errorCount++;
                }
            }
            break;
        }

        case NODE_IDENTIFIER: {
            SymbolEntry *entry = lookup(node->data.identifier.name);
            if (!entry) {
                fprintf(stderr, "Error: Variable '%s' used before declaration\n", node->data.identifier.name);
                errorCount++;
            } else {
                node->data.identifier.symbol = entry;
                node->dataType = (DataType)entry->type;
            }
            break;
        }

        case NODE_READ: {
            SymbolEntry *entry = lookup(node->data.ioStmt.varName);
            if (!entry) {
                fprintf(stderr, "Error: Variable '%s' used before declaration\n", node->data.ioStmt.varName);
                errorCount++;
            }
            break;
        }

        case NODE_WRITE:
            if (node->data.ioStmt.expr) analyzeNode(node->data.ioStmt.expr);
            break;

        case NODE_FUNC_DECL:
            if (lookup(node->data.funcDecl.name)) {
                fprintf(stderr, "Error: Function '%s' already declared\n", node->data.funcDecl.name);
                errorCount++;
            } else {
                install(node->data.funcDecl.name, node->data.funcDecl.returnType);
            }
            if (node->data.funcDecl.params) analyzeNode(node->data.funcDecl.params);
            if (node->data.funcDecl.body) analyzeNode(node->data.funcDecl.body);
            break;

        case NODE_CLASS_DEF:
            if (lookup(node->data.classDef.name)) {
                fprintf(stderr, "Error: Class '%s' already declared\n", node->data.classDef.name);
                errorCount++;
            } else {
                install(node->data.classDef.name, TYPE_UNKNOWN);
            }
            if (node->data.classDef.members) analyzeNode(node->data.classDef.members);
            break;

        case NODE_BINARY_OP:
            analyzeNode(node->data.binaryOp.left);
            analyzeNode(node->data.binaryOp.right);
            if (node->data.binaryOp.left->dataType != TYPE_UNKNOWN &&
                node->data.binaryOp.right->dataType != TYPE_UNKNOWN) {
                if (node->data.binaryOp.op == OP_ADD || node->data.binaryOp.op == OP_SUB ||
                    node->data.binaryOp.op == OP_MUL || node->data.binaryOp.op == OP_DIV) {
                    node->dataType = (node->data.binaryOp.left->dataType == node->data.binaryOp.right->dataType) 
                                     ? node->data.binaryOp.left->dataType : TYPE_FLOAT;
                } else if (node->data.binaryOp.op == OP_EQ || node->data.binaryOp.op == OP_NE ||
                           node->data.binaryOp.op == OP_LT || node->data.binaryOp.op == OP_LE ||
                           node->data.binaryOp.op == OP_GT || node->data.binaryOp.op == OP_GE) {
                    node->dataType = TYPE_INTEGER;
                }
            }
            break;

        case NODE_UNARY_OP:
            analyzeNode(node->data.unaryOp.operand);
            node->dataType = node->data.unaryOp.operand->dataType;
            break;

        case NODE_IF:
            analyzeNode(node->data.ifStmt.condition);
            analyzeNode(node->data.ifStmt.thenBlock);
            if (node->data.ifStmt.elseBlock) analyzeNode(node->data.ifStmt.elseBlock);
            break;

        case NODE_WHILE:
            analyzeNode(node->data.whileStmt.condition);
            analyzeNode(node->data.whileStmt.body);
            break;

        case NODE_RETURN:
            if (node->data.returnStmt.expr) analyzeNode(node->data.returnStmt.expr);
            break;

        case NODE_LIST:
            analyzeNode(node->data.list.item);
            analyzeNode(node->data.list.next);
            break;

        case NODE_INT_LITERAL:
            node->dataType = TYPE_INTEGER;
            break;

        case NODE_FLOAT_LITERAL:
            node->dataType = TYPE_FLOAT;
            break;
         case NODE_STRING_LITERAL:  
            node->dataType = TYPE_STRING;
            break;

        default:
            break;
    }
}

void semanticAnalysis(ASTNode *root) {
    if (!root) return;
    analyzeNode(root);
}
DataType getPromotedType(DataType t1, DataType t2) {
    if (t1 == TYPE_FLOAT || t2 == TYPE_FLOAT) return TYPE_FLOAT;
    if (t1 == TYPE_INTEGER && t2 == TYPE_INTEGER) return TYPE_INTEGER;
    return TYPE_ERROR;
}

ASTNode* createNode(NodeType type, Location loc) {
    ASTNode *node = malloc(sizeof(ASTNode));
    if (!node) {
        perror("malloc failed");
        exit(1);
    }

    memset(node, 0, sizeof(ASTNode));  // ⭐ VERY IMPORTANT
    node->type = type;                 // ⭐ MUST be set
    node->loc = loc;
    node->dataType = TYPE_UNKNOWN;

    return node;
}

const char* nodeTypeToString(NodeType type) {
    switch (type) {
        case NODE_PROGRAM: return "NODE_PROGRAM";
        case NODE_CLASS_LIST: return "NODE_CLASS_LIST";
        case NODE_CLASS_DEF: return "NODE_CLASS_DEF";
        case NODE_CLASS_BODY: return "NODE_CLASS_BODY";

        case NODE_VAR_DECL: return "NODE_VAR_DECL";
        case NODE_FUNC_DECL: return "NODE_FUNC_DECL";
        case NODE_PARAM_LIST: return "NODE_PARAM_LIST";
        case NODE_PARAM: return "NODE_PARAM";

        case NODE_STATEMENT_LIST: return "NODE_STATEMENT_LIST";
        case NODE_ASSIGN: return "NODE_ASSIGN";
        case NODE_IF: return "NODE_IF";
        case NODE_WHILE: return "NODE_WHILE";
        case NODE_READ: return "NODE_READ";
        case NODE_WRITE: return "NODE_WRITE";
        case NODE_RETURN: return "NODE_RETURN";
        case NODE_LIST: return "NODE_LIST";

        case NODE_BINARY_OP: return "NODE_BINARY_OP";
        case NODE_UNARY_OP: return "NODE_UNARY_OP";
        case NODE_IDENTIFIER: return "NODE_IDENTIFIER";
        case NODE_INT_LITERAL: return "NODE_INT_LITERAL";
        case NODE_FLOAT_LITERAL: return "NODE_FLOAT_LITERAL";

        case NODE_TYPE_INT: return "NODE_TYPE_INT";
        case NODE_TYPE_FLOAT: return "NODE_TYPE_FLOAT";
        case NODE_TYPE_VOID: return "NODE_TYPE_VOID";
        case NODE_STRING_LITERAL: return "NODE_STRING_LITERAL"; 

        default: return "UNKNOWN_NODE";
    }
}

ASTNode* createStringLiteral(char *value, Location loc) {
    ASTNode *node = createNode(NODE_STRING_LITERAL, loc);
    node->data.stringVal.value = strdup(value);
    node->dataType = TYPE_STRING;
    return node;
}

ASTNode* createIntLiteral(int value, Location loc) {
    ASTNode *node = createNode(NODE_INT_LITERAL, loc);
    node->data.intVal.value = value;
    node->dataType = TYPE_INTEGER;
    return node;
}

ASTNode* createFloatLiteral(double value, Location loc) {
    ASTNode *node = createNode(NODE_FLOAT_LITERAL, loc);
    node->data.floatVal.value = value;
    node->dataType = TYPE_FLOAT;
    return node;
}

ASTNode* createIdentifier(char *name, Location loc) {
    ASTNode *node = createNode(NODE_IDENTIFIER, loc);
    node->data.identifier.name = strdup(name);
    node->data.identifier.symbol = NULL;
    return node;
}

ASTNode* createVarDecl(DataType type, char *name, ASTNode *initExpr, Location loc) {
    ASTNode *node = createNode(NODE_VAR_DECL, loc);
    node->data.varDecl.varType = type;
    node->data.varDecl.name = strdup(name);
    node->data.varDecl.initExpr = initExpr;
    return node;
}

ASTNode* createFuncDecl(DataType returnType, char *name, ASTNode *params, ASTNode *body, Location loc) {
    ASTNode *node = createNode(NODE_FUNC_DECL, loc);
    node->data.funcDecl.returnType = returnType;
    node->data.funcDecl.name = strdup(name);
    node->data.funcDecl.params = params;
    node->data.funcDecl.body = body;
    return node;
}

ASTNode* createClassDef(char *name, ASTNode *members, Location loc) {
    ASTNode *node = createNode(NODE_CLASS_DEF, loc);
    node->data.classDef.name = strdup(name);
    node->data.classDef.members = members;
    return node;
}

ASTNode* createAssign(char *varName, ASTNode *expr, Location loc) {
    ASTNode *node = createNode(NODE_ASSIGN, loc);
    node->data.assign.varName = strdup(varName);
    node->data.assign.expr = expr;
    return node;
}

ASTNode* createListNode(ASTNode *item, ASTNode *next) {
    ASTNode *node = createNode(NODE_LIST, (Location){0,0});
    node->data.list.item = item;
    node->data.list.next = next;
    return node;
}

ASTNode* createIfStmt(ASTNode *condition, ASTNode *thenBlock, ASTNode *elseBlock, Location loc) {
    ASTNode *node = createNode(NODE_IF, loc);
    node->data.ifStmt.condition = condition;
    node->data.ifStmt.thenBlock = thenBlock;
    node->data.ifStmt.elseBlock = elseBlock;
    return node;
}

ASTNode* createWhileStmt(ASTNode *condition, ASTNode *body, Location loc) {
    ASTNode *node = createNode(NODE_WHILE, loc);
    node->data.whileStmt.condition = condition;
    node->data.whileStmt.body = body;
    return node;
}

ASTNode* createReadStmt(char *varName, Location loc) {
    ASTNode *node = createNode(NODE_READ, loc);
    node->data.ioStmt.varName = strdup(varName);
    return node;
}

ASTNode* createWriteStmt(ASTNode *expr, Location loc) {
    ASTNode *node = createNode(NODE_WRITE, loc);
    node->data.ioStmt.expr = expr;
    return node;
}

ASTNode* createReturnStmt(ASTNode *expr, Location loc) {
    ASTNode *node = createNode(NODE_RETURN, loc);
    node->data.returnStmt.expr = expr;
    return node;
}

ASTNode* createBinaryOp(OperatorType op, ASTNode *left, ASTNode *right, Location loc) {
    ASTNode *node = createNode(NODE_BINARY_OP, loc);
    node->data.binaryOp.op = op;
    node->data.binaryOp.left = left;
    node->data.binaryOp.right = right;
    return node;
}

ASTNode* createUnaryOp(OperatorType op, ASTNode *operand, Location loc) {
    ASTNode *node = createNode(NODE_UNARY_OP, loc);
    node->data.unaryOp.op = op;
    node->data.unaryOp.operand = operand;
    return node;
}
const char* typeToString(DataType type) {
    switch(type) {
        case TYPE_INTEGER: return "integer";
        case TYPE_FLOAT:   return "float";
        case TYPE_STRING:  return "string"; 
        case TYPE_VOID:    return "void";
        case TYPE_ERROR:   return "error";
        case TYPE_UNKNOWN: return "unknown";
        default:           return "invalid";
    }
}

const char* opToString(OperatorType op) {
    switch(op) {
        case OP_ADD: return "+";
        case OP_SUB: return "-";
        case OP_MUL: return "*";
        case OP_DIV: return "/";
        case OP_EQ:  return "==";
        case OP_NE:  return "<>";
        case OP_LT:  return "<";
        case OP_GT:  return ">";
        case OP_LE:  return "<=";
        case OP_GE:  return ">=";
        case OP_AND: return "and";
        case OP_OR:  return "or";
        case OP_NOT: return "not";
        case OP_ASSIGN: return ":=";
        default: return "unknown_op";
    }
}
void printAST(ASTNode *node, FILE *fp, int indent) {
    if (!node) return;

    
    for (int i = 0; i < indent; i++) fprintf(fp, "  ");

 
    fprintf(fp, "Node type: %s\n", nodeTypeToString(node->type));

    
    switch(node->type) {
        case NODE_INT_LITERAL:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "Value: %d\n", node->data.intVal.value);
            break;
        case NODE_FLOAT_LITERAL:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "Value: %f\n", node->data.floatVal.value);
            break;
         case NODE_STRING_LITERAL:  
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "Value: \"%s\"\n", node->data.stringVal.value);
            break;
        case NODE_IDENTIFIER:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "Name: %s\n", node->data.identifier.name);
            break;
        case NODE_VAR_DECL:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "VarDecl: %s, type: %s\n",
                    node->data.varDecl.name,
                    typeToString(node->data.varDecl.varType));
            if (node->data.varDecl.initExpr)
                printAST(node->data.varDecl.initExpr, fp, indent+2);
            break;
        case NODE_ASSIGN:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "Assign to: %s\n", node->data.assign.varName);
            printAST(node->data.assign.expr, fp, indent+2);
            break;
        case NODE_BINARY_OP:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "BinaryOp: %s\n", opToString(node->data.binaryOp.op));
            printAST(node->data.binaryOp.left, fp, indent+2);
            printAST(node->data.binaryOp.right, fp, indent+2);
            break;
        case NODE_UNARY_OP:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "UnaryOp: %s\n", opToString(node->data.unaryOp.op));
            printAST(node->data.unaryOp.operand, fp, indent+2);
            break;
        case NODE_IF:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "If Statement:\n");
            printAST(node->data.ifStmt.condition, fp, indent+2);
            printAST(node->data.ifStmt.thenBlock, fp, indent+2);
            if (node->data.ifStmt.elseBlock)
                printAST(node->data.ifStmt.elseBlock, fp, indent+2);
            break;
        case NODE_WHILE:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "While Loop:\n");
            printAST(node->data.whileStmt.condition, fp, indent+2);
            printAST(node->data.whileStmt.body, fp, indent+2);
            break;
        case NODE_READ:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "Read: %s\n", node->data.ioStmt.varName);
            break;
        case NODE_WRITE:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "Write:\n");
            printAST(node->data.ioStmt.expr, fp, indent+2);
            break;
        case NODE_RETURN:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "Return:\n");
            if (node->data.returnStmt.expr)
                printAST(node->data.returnStmt.expr, fp, indent+2);
            break;
        case NODE_FUNC_DECL:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "Function: %s, return type: %s\n",
                    node->data.funcDecl.name,
                    typeToString(node->data.funcDecl.returnType));
            printAST(node->data.funcDecl.params, fp, indent+2);
            printAST(node->data.funcDecl.body, fp, indent+2);
            break;
        case NODE_CLASS_DEF:
            for (int i = 0; i < indent+1; i++) fprintf(fp,"  ");
            fprintf(fp, "Class: %s\n", node->data.classDef.name);
            printAST(node->data.classDef.members, fp, indent+2);
            break;
        case NODE_LIST:
            printAST(node->data.list.item, fp, indent+1);
            printAST(node->data.list.next, fp, indent+1);
            break;
        default:
            break;
    }
}


void printAllSymbolTables(FILE *fp) {
    if (!fp) fp = stdout;
    
    fprintf(fp, "=== SYMBOL TABLE ===\n\n");
    fprintf(fp, "%-20s %-15s %-10s\n", "Name", "Type", "Scope");
    fprintf(fp, "%-20s %-15s %-10s\n", "----", "----", "-----");
    
    for (int i = 0; i < nextSymbolIndex; i++) {
        const char *typeStr = "UNKNOWN";
        switch(symbolTable[i].type) {
            case TYPE_INTEGER: typeStr = "INTEGER"; break;
            case TYPE_FLOAT: typeStr = "FLOAT"; break;
            case TYPE_VOID: typeStr = "VOID"; break;
            default: typeStr = "UNKNOWN"; break;
        }
        fprintf(fp, "%-20s %-15s %-10s\n", 
                symbolTable[i].name, 
                typeStr,
                "global");
    }
    
    if (nextSymbolIndex == 0) {
        fprintf(fp, "(Symbol table is empty)\n");
    }
    fprintf(fp, "\nTotal symbols: %d\n", nextSymbolIndex);
}

void printSemanticErrors(FILE *fp) {
    if (!fp) fp = stdout;
    
    if (errorCount == 0) {
        fprintf(fp, "No semantic errors found.\n");
    } else {
        fprintf(fp, "Total semantic errors: %d\n", errorCount);
    }
}


void freeAST(ASTNode *node) {
    if (!node) return;
    switch(node->type) {
        case NODE_IDENTIFIER: free(node->data.identifier.name); break;
        case NODE_STRING_LITERAL: 
            free(node->data.stringVal.value);
            break;
        case NODE_VAR_DECL: free(node->data.varDecl.name); freeAST(node->data.varDecl.initExpr); break;
        case NODE_FUNC_DECL: free(node->data.funcDecl.name); freeAST(node->data.funcDecl.params); freeAST(node->data.funcDecl.body); break;
        case NODE_CLASS_DEF: free(node->data.classDef.name); freeAST(node->data.classDef.members); break;
        case NODE_ASSIGN: free(node->data.assign.varName); freeAST(node->data.assign.expr); break;
        case NODE_IF: freeAST(node->data.ifStmt.condition); freeAST(node->data.ifStmt.thenBlock); freeAST(node->data.ifStmt.elseBlock); break;
        case NODE_WHILE: freeAST(node->data.whileStmt.condition); freeAST(node->data.whileStmt.body); break;
        case NODE_WRITE: freeAST(node->data.ioStmt.expr); break;
        case NODE_RETURN: freeAST(node->data.returnStmt.expr); break;
        case NODE_LIST: freeAST(node->data.list.item); freeAST(node->data.list.next); break;
        case NODE_BINARY_OP: freeAST(node->data.binaryOp.left); freeAST(node->data.binaryOp.right); break;
        case NODE_UNARY_OP: freeAST(node->data.unaryOp.operand); break;
        default: break;
    }
    free(node);
}
