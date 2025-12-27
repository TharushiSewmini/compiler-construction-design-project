#ifndef REGALLOC_H
#define REGALLOC_H

#include <stdio.h>

// Register allocation functions
void init_register_allocator(void);
int get_temp_reg(void);
void free_temp_reg(int reg);
int is_reg_in_use(int reg);
int get_accumulator_reg(void);

// Code generation with register allocation
int generate_load_var(FILE *out, const char *var_name);
int generate_load_const(FILE *out, int value);
void generate_store_var(FILE *out, int reg, const char *var_name);
int generate_binary_op(FILE *out, const char *op, int reg1, int reg2);


void generate_assignment_with_regalloc(FILE *out, const char *var, int value);
void generate_add_expression(FILE *out, const char *result, 
                             const char *var1, const char *var2);

// Register save/restore
void save_caller_registers(FILE *out);
void restore_caller_registers(FILE *out);

// Debugging
void print_register_status(void);

#endif // REGALLOC_H