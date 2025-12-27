#include "ast.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int reg_in_use[16] = {0};
static int next_temp_reg = 2;
static int spill_count = 0;

#define REG_ZERO    0
#define REG_ACC     1
#define REG_MIN     2
#define REG_MAX     12
#define REG_FP      13
#define REG_RA      14
#define REG_SP      15

void init_register_allocator(void) {
    printf("Initializing register allocator...\n");
    
    reg_in_use[REG_ZERO] = 1;
    reg_in_use[REG_FP] = 1;
    reg_in_use[REG_RA] = 1;
    reg_in_use[REG_SP] = 1;
    reg_in_use[REG_ACC] = 0;
    
    for (int i = REG_MIN; i <= REG_MAX; i++) {
        reg_in_use[i] = 0;
    }
    
    next_temp_reg = REG_MIN;
    spill_count = 0;
}

int get_temp_reg(void) {
    for (int i = REG_MIN; i <= REG_MAX; i++) {
        if (!reg_in_use[i]) {
            reg_in_use[i] = 1;
            return i;
        }
    }
    
    fprintf(stderr, "Warning: Out of registers, using R1\n");
    return REG_ACC;
}

void free_temp_reg(int reg) {
    if (reg >= REG_MIN && reg <= REG_MAX) {
        reg_in_use[reg] = 0;
    }
}

int is_reg_in_use(int reg) {
    return reg_in_use[reg];
}

int get_accumulator_reg(void) {
    return REG_ACC;
}

void save_caller_registers(FILE *out) {
    fprintf(out, "    ; Save caller-saved registers\n");
    for (int i = REG_MIN; i <= REG_MAX; i++) {
        if (reg_in_use[i]) {
            fprintf(out, "    PUSH R%d\n", i);
        }
    }
}

void restore_caller_registers(FILE *out) {
    fprintf(out, "    ; Restore caller-saved registers\n");
    for (int i = REG_MAX; i >= REG_MIN; i--) {
        if (reg_in_use[i]) {
            fprintf(out, "    POP  R%d\n", i);
        }
    }
}

void print_register_status(void) {
    printf("Register Status:\n");
    for (int i = 0; i < 16; i++) {
        if (reg_in_use[i]) {
            printf("  R%d: IN USE\n", i);
        }
    }
}

int generate_load_var(FILE *out, const char *var_name) {
    int reg = get_temp_reg();
    fprintf(out, "    LDW  R%d, %s\n", reg, var_name);
    return reg;
}

int generate_load_const(FILE *out, int value) {
    int reg = get_temp_reg();
    fprintf(out, "    LDI  R%d, %d\n", reg, value);
    return reg;
}

void generate_store_var(FILE *out, int reg, const char *var_name) {
    fprintf(out, "    STW  R%d, %s\n", reg, var_name);
}

int generate_binary_op(FILE *out, const char *op, int reg1, int reg2) {
    int result_reg = get_temp_reg();
    
    if (strcmp(op, "+") == 0 || strcmp(op, "add") == 0) {
        fprintf(out, "    ADD  R%d, R%d, R%d\n", result_reg, reg1, reg2);
    } else if (strcmp(op, "-") == 0 || strcmp(op, "sub") == 0) {
        fprintf(out, "    SUB  R%d, R%d, R%d\n", result_reg, reg1, reg2);
    } else if (strcmp(op, "*") == 0 || strcmp(op, "mul") == 0) {
        fprintf(out, "    MUL  R%d, R%d, R%d\n", result_reg, reg1, reg2);
    } else if (strcmp(op, "/") == 0 || strcmp(op, "div") == 0) {
        fprintf(out, "    DIV  R%d, R%d, R%d\n", result_reg, reg1, reg2);
    } else if (strcmp(op, "%") == 0 || strcmp(op, "mod") == 0) {
        fprintf(out, "    MOD  R%d, R%d, R%d\n", result_reg, reg1, reg2);
    }
    
    free_temp_reg(reg1);
    free_temp_reg(reg2);
    
    return result_reg;
}

static const char* op_to_str(OperatorType op) {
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

static const char* node_type_str(NodeType type) {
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
        case NODE_STRING_LITERAL: return "NODE_STRING_LITERAL";
        case NODE_TYPE_INT: return "NODE_TYPE_INT";
        case NODE_TYPE_FLOAT: return "NODE_TYPE_FLOAT";
        case NODE_TYPE_VOID: return "NODE_TYPE_VOID";
        default: return "UNKNOWN_NODE";
    }
}

int generate_code_from_ast(FILE *out, ASTNode *node);

int generate_code_from_ast(FILE *out, ASTNode *node) {
    if (!node) {
        return -1;
    }
    
    int reg, reg1, reg2;
    const char *op_str;
    static int label_count = 0;
    static int loop_count = 0;
    
    switch (node->type) {
        case NODE_INT_LITERAL:
            return generate_load_const(out, node->data.intVal.value);
            
        case NODE_FLOAT_LITERAL:
            return generate_load_const(out, (int)node->data.floatVal.value);
            
        case NODE_STRING_LITERAL:
            fprintf(out, "    ; String literal: \"%s\" (not fully implemented)\n", 
                    node->data.stringVal.value);
            return generate_load_const(out, 0);
            
        case NODE_IDENTIFIER:
            return generate_load_var(out, node->data.identifier.name);
            
        case NODE_BINARY_OP:
            reg1 = generate_code_from_ast(out, node->data.binaryOp.left);
            reg2 = generate_code_from_ast(out, node->data.binaryOp.right);
            op_str = op_to_str(node->data.binaryOp.op);
            return generate_binary_op(out, op_str, reg1, reg2);
            
        case NODE_ASSIGN:
            reg = generate_code_from_ast(out, node->data.assign.expr);
            generate_store_var(out, reg, node->data.assign.varName);
            free_temp_reg(reg);
            return reg;
            
        case NODE_VAR_DECL:
            if (node->data.varDecl.initExpr) {
                reg = generate_code_from_ast(out, node->data.varDecl.initExpr);
                generate_store_var(out, reg, node->data.varDecl.name);
                free_temp_reg(reg);
            }
            return -1;
            
        case NODE_STATEMENT_LIST:
            {
                ASTNode *current = node;
                while (current && current->type == NODE_LIST) {
                    if (current->data.list.item) {
                        generate_code_from_ast(out, current->data.list.item);
                        fprintf(out, "\n");
                    }
                    current = current->data.list.next;
                }
            }
            return -1;
            
        case NODE_LIST:
            if (node->data.list.item) {
                generate_code_from_ast(out, node->data.list.item);
            }
            if (node->data.list.next) {
                generate_code_from_ast(out, node->data.list.next);
            }
            return -1;
            
        case NODE_WRITE:
            reg = generate_code_from_ast(out, node->data.ioStmt.expr);
            fprintf(out, "    MOV  R1, R%d\n", reg);
            fprintf(out, "    CALL _write\n");
            free_temp_reg(reg);
            return -1;
            
        case NODE_READ:
            fprintf(out, "    CALL _read\n");
            fprintf(out, "    STW  R1, %s\n", node->data.ioStmt.varName);
            return -1;
            
        case NODE_IF:
            {
                int current_label = label_count++;
                
                reg = generate_code_from_ast(out, node->data.ifStmt.condition);
                fprintf(out, "    CMP  R%d, R0\n", reg);
                fprintf(out, "    BEQ  else_%d\n", current_label);
                free_temp_reg(reg);
                
                if (node->data.ifStmt.thenBlock) {
                    generate_code_from_ast(out, node->data.ifStmt.thenBlock);
                }
                fprintf(out, "    JMP  endif_%d\n", current_label);
                
                fprintf(out, "else_%d:\n", current_label);
                if (node->data.ifStmt.elseBlock) {
                    generate_code_from_ast(out, node->data.ifStmt.elseBlock);
                }
                fprintf(out, "endif_%d:\n", current_label);
            }
            return -1;
            
        case NODE_WHILE:
            {
                int current_loop = loop_count++;
                
                fprintf(out, "while_start_%d:\n", current_loop);
                
                reg = generate_code_from_ast(out, node->data.whileStmt.condition);
                fprintf(out, "    CMP  R%d, R0\n", reg);
                fprintf(out, "    BEQ  while_end_%d\n", current_loop);
                free_temp_reg(reg);
                
                if (node->data.whileStmt.body) {
                    generate_code_from_ast(out, node->data.whileStmt.body);
                }
                fprintf(out, "    JMP  while_start_%d\n", current_loop);
                fprintf(out, "while_end_%d:\n", current_loop);
            }
            return -1;
            
        case NODE_RETURN:
            if (node->data.returnStmt.expr) {
                reg = generate_code_from_ast(out, node->data.returnStmt.expr);
                fprintf(out, "    MOV  R1, R%d\n", reg);
                free_temp_reg(reg);
            }
            return -1;
            
        case NODE_FUNC_DECL:
            if (node->data.funcDecl.body) {
                generate_code_from_ast(out, node->data.funcDecl.body);
            }
            return -1;
            
        case NODE_PROGRAM:
        case NODE_CLASS_LIST:
        case NODE_CLASS_BODY:
            if (node->data.list.item) {
                generate_code_from_ast(out, node->data.list.item);
            }
            if (node->data.list.next) {
                generate_code_from_ast(out, node->data.list.next);
            }
            return -1;
            
        default:
            fprintf(stderr, "Warning: Unhandled AST node type: %s\n", 
                    node_type_str(node->type));
            return -1;
    }
}

void generate_code_with_regalloc(FILE *out) {
    extern ASTNode *astRoot;
    
    if (!out) {
        fprintf(stderr, "Error: Output file is NULL\n");
        return;
    }
    
    if (!astRoot) {
        fprintf(stderr, "Error: AST root is NULL\n");
        return;
    }

    init_register_allocator();

    fprintf(out, "; Generated Assembly Code\n");
    fprintf(out, "; Compiler: MyCompiler with Register Allocation\n\n");

    fprintf(out, ".data\n");
    
    int declared[MAX_SYMBOLS] = {0};
    for (int i = 0; i < nextSymbolIndex; i++) {
        SymbolEntry *entry = &symbolTable[i];
        if (declared[i]) continue;
        
        fprintf(out, "    %-15s .word 0\n", entry->name);
        
        for (int j = i + 1; j < nextSymbolIndex; j++) {
            if (strcmp(symbolTable[j].name, entry->name) == 0) {
                declared[j] = 1;
            }
        }
    }
    fprintf(out, "\n");

    fprintf(out, ".text\n");
    fprintf(out, ".globl main\n\n");
    
    fprintf(out, "main:\n");
    fprintf(out, "    PUSH RA\n");
    fprintf(out, "    PUSH FP\n");
    fprintf(out, "    MOV  FP, SP\n");
    fprintf(out, "    ADDI SP, SP, -16\n\n");
    
    generate_code_from_ast(out, astRoot);
    
    fprintf(out, "\n");
    fprintf(out, "    MOV  SP, FP\n");
    fprintf(out, "    POP  FP\n");
    fprintf(out, "    POP  RA\n");
    fprintf(out, "    LDI  R1, 0\n");
    fprintf(out, "    RET\n\n");
    
    fprintf(out, "_write:\n");
    fprintf(out, "    SYSCALL 1\n");
    fprintf(out, "    RET\n\n");
    
    fprintf(out, "_read:\n");
    fprintf(out, "    SYSCALL 2\n");
    fprintf(out, "    RET\n\n");
    
    printf("Code generation completed successfully!\n");
}