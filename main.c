#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "testparser.tab.h"
#include "token_names.h"  


#define TOKEN_COL_WIDTH 20
#define LEXEME_COL_WIDTH 25
#define LINE_COL_WIDTH 8

int yyparse(void);
int yylex(void);
extern FILE *yyin;
extern int yylineno;
extern char *yytext;


extern int yylex_errors;
extern int syntax_errors;
extern FILE *deriv;
extern FILE *errorFile;


extern ASTNode *astRoot;


FILE *lexical_log = NULL;
FILE *syntax_log = NULL;
FILE *semantic_log = NULL;
FILE *codegen_log = NULL;
FILE *symbol_table_file = NULL;

// Forward declarations
void generate_code_with_regalloc(FILE *out);
const char* get_token_name(int token); 


void print_token_row_simple(FILE *output, int line, const char *token_type, const char *lexeme) {
    char truncated_lexeme[LEXEME_COL_WIDTH + 1];
    if (strlen(lexeme) > LEXEME_COL_WIDTH) {
        strncpy(truncated_lexeme, lexeme, LEXEME_COL_WIDTH - 3);
        truncated_lexeme[LEXEME_COL_WIDTH - 3] = '\0';
        strcat(truncated_lexeme, "...");
    } else {
        strcpy(truncated_lexeme, lexeme);
    }
    
    fprintf(output, "%-*d %-*s %-*s\n", 
            LINE_COL_WIDTH, line,
            TOKEN_COL_WIDTH, token_type,
            LEXEME_COL_WIDTH, truncated_lexeme);
}

void print_phase_header(const char *phase_name, int phase_num) {
    printf("\n");
    printf("========================================\n");
    printf("PHASE %d: %s\n", phase_num, phase_name);
    printf("========================================\n");
}

void print_phase_result(const char *phase_name, int error_count, const char *output_file) {
    if (error_count == 0) {
        printf(" %s completed successfully\n", phase_name);
    } else {
        printf("%s completed with %d error(s)\n", phase_name, error_count);
    }
    printf("Output saved to: %s\n", output_file);
}

int main(int argc, char *argv[]) {
    FILE *sourceFile;
    FILE *outputFile = NULL;
    char *output_filename = NULL;
    char *source_filename = NULL;
    char base_filename[256];
    
    // File names for each phase
    char lexical_errors_file[512];
    char syntax_errors_file[512];
    char semantic_errors_file[512];
    char codegen_errors_file[512];
    char symbol_table_filename[512];
    char ast_output_file[512];
    
    int lexical_errors_count = 0;
    int syntax_errors_count = 0;
    int semantic_errors_count = 0;
    int codegen_errors_count = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source_file> [-o output_file]\n", argv[0]);
        return 1;
    }

   
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            output_filename = argv[i + 1];
            i++;
        } else if (argv[i][0] != '-') {
            source_filename = argv[i];
        }
    }

    if (!source_filename) {
        fprintf(stderr, "Error: No source file specified\n");
        return 1;
    }

    
    strcpy(base_filename, source_filename);
    char *dot = strrchr(base_filename, '.');
    if (dot) *dot = '\0';
    char *slash = strrchr(base_filename, '/');
    if (slash) {
        memmove(base_filename, slash + 1, strlen(slash));
    }
    char *backslash = strrchr(base_filename, '\\');
    if (backslash) {
        memmove(base_filename, backslash + 1, strlen(backslash));
    }

    // Create output filenames
    snprintf(lexical_errors_file, sizeof(lexical_errors_file), "%s_lexical_errors.txt", base_filename);
    snprintf(syntax_errors_file, sizeof(syntax_errors_file), "%s_syntax_errors.txt", base_filename);
    snprintf(semantic_errors_file, sizeof(semantic_errors_file), "%s_semantic_errors.txt", base_filename);
    snprintf(codegen_errors_file, sizeof(codegen_errors_file), "%s_codegen_errors.txt", base_filename);
    snprintf(symbol_table_filename, sizeof(symbol_table_filename), "%s_symbol_table.txt", base_filename);
    snprintf(ast_output_file, sizeof(ast_output_file), "%s_ast.txt", base_filename);

    
    if (!output_filename) {
        static char default_output[512];
        snprintf(default_output, sizeof(default_output), "%s.asm", base_filename);
        output_filename = default_output;
    }

    printf("\n");
    printf("\n");
    printf("     COMPILER EXECUTION STARTED\n");
    printf("\n");
    printf("Source file: %s\n", source_filename);

    // ========================================
    // PHASE 1: LEXICAL ANALYSIS
    // ========================================
    print_phase_header("LEXICAL ANALYSIS", 1);
    
    lexical_log = fopen(lexical_errors_file, "w");
    if (!lexical_log) {
        perror("Cannot create lexical errors file");
        return 1;
    }

    sourceFile = fopen(source_filename, "r");
    if (!sourceFile) {
        perror("Cannot open source file");
        fclose(lexical_log);
        return 1;
    }

    yyin = sourceFile;

    fprintf(lexical_log, "=== LEXICAL ANALYSIS LOG ===\n");
    fprintf(lexical_log, "Source: %s\n\n", source_filename);

   
    printf("Tokenizing source file...\n");
    printf("\n=== TOKEN STREAM === \n");


    int token;
    int token_count = 0;
    while ((token = yylex()) != 0) {
        token_count++;

        const char *token_name = get_token_name(token);
        print_token_row_simple(stdout, yylineno, token_name, yytext);
        
       
        fprintf(lexical_log, "Line %d: %s ('%s')\n", yylineno, token_name, yytext);
    }

    printf("\nTotal tokens: %d\n", token_count);
    fclose(sourceFile);

 
    lexical_errors_count = yylex_errors;

    if (lexical_errors_count == 0) {
        fprintf(lexical_log, "\nNo lexical errors found.\n");
    } else {
        fprintf(lexical_log, "\nTotal lexical errors: %d\n", lexical_errors_count);
    }
    fclose(lexical_log);
    print_phase_result("Lexical Analysis", lexical_errors_count, lexical_errors_file);

    // Stop if lexical errors
    if (lexical_errors_count > 0) {
        printf("\nCompilation stopped due to lexical errors.\n");
        return 1;
    }

    // ========================================
    // PHASE 2: SYNTAX ANALYSIS
    // ========================================
    print_phase_header("SYNTAX ANALYSIS", 2);
    
    syntax_log = fopen(syntax_errors_file, "w");
    if (!syntax_log) {
        perror("Cannot create syntax errors file");
        return 1;
    }
    
    fprintf(syntax_log, "=== SYNTAX ANALYSIS LOG ===\n");
    fprintf(syntax_log, "Source: %s\n\n", source_filename);
    
    errorFile = syntax_log;
        deriv = fopen("derivation.txt", "w");
    if (!deriv) {
        fprintf(stderr, "Warning: Cannot create derivation file\n");
    }

    // Reopen source file for parsing
    sourceFile = fopen(source_filename, "r");
    if (!sourceFile) {
        perror("Cannot reopen source file for parsing");
        fclose(syntax_log);
        if (deriv) fclose(deriv);
        return 1;
    }
    yyin = sourceFile;

    printf("Parsing in progress...\n");
     yyparse();

    if (deriv) {
        fclose(deriv);
    }
    fclose(sourceFile);

    syntax_errors_count = syntax_errors;

    if (syntax_errors_count == 0) {
        fprintf(syntax_log, "No syntax errors found.\n");
        fprintf(syntax_log, "Parse tree generated successfully.\n");
    } else {
        fprintf(syntax_log, "Total syntax errors: %d\n", syntax_errors_count);
    }
    fclose(syntax_log);
    print_phase_result("Syntax Analysis", syntax_errors_count, syntax_errors_file);

    // Stop if there are syntax errors
    if (syntax_errors_count > 0) {
        printf("\nCompilation stopped due to errors in earlier phases.\n");
        return 1;
    }

    // Print AST for debugging
    if (astRoot) {
        FILE *ast_file = fopen(ast_output_file, "w");
        if (ast_file) {
            fprintf(ast_file, "=== ABSTRACT SYNTAX TREE ===\n\n");
            printAST(astRoot, ast_file, 0);
            fclose(ast_file);
            printf("AST saved to: %s\n", ast_output_file);
        }
    } else {
        printf("Warning: AST not generated\n");
    }

    // ========================================
    // PHASE 3: SEMANTIC ANALYSIS
    // ========================================
    print_phase_header("SEMANTIC ANALYSIS", 3);
    
    semantic_log = fopen(semantic_errors_file, "w");
    symbol_table_file = fopen(symbol_table_filename, "w");
    
    if (!semantic_log || !symbol_table_file) {
        perror("Cannot create semantic analysis files");
        if (semantic_log) fclose(semantic_log);
        if (symbol_table_file) fclose(symbol_table_file);
        return 1;
    }

    fprintf(semantic_log, "=== SEMANTIC ANALYSIS LOG ===\n");
    fprintf(semantic_log, "Source: %s\n\n", source_filename);

 
    semanticErrorFile = semantic_log;
    symbolTableFile = symbol_table_file;

    printf("Performing semantic analysis...\n");
    printf("Building symbol table...\n");
    
    if (astRoot) {
        printf("AST Root available\n");
        // Perform semantic analysis on the AST
        semanticAnalysis(astRoot);
        
        semantic_errors_count = errorCount;
        
        fprintf(symbol_table_file, "=== SYMBOL TABLE ===\n\n");
        printAllSymbolTables(symbol_table_file);
        
 
        if (semantic_errors_count > 0) {
            fprintf(semantic_log, "\n=== SEMANTIC ERRORS ===\n");
            printSemanticErrors(semantic_log);
        }
    } else {
        fprintf(semantic_log, "ERROR: No AST generated. Cannot perform semantic analysis.\n");
        semantic_errors_count = 1;
    }
    
    fclose(symbol_table_file);

    if (semantic_errors_count == 0) {
        fprintf(semantic_log, "\nNo semantic errors found.\n");
    } else {
        fprintf(semantic_log, "\nTotal semantic errors: %d\n", semantic_errors_count);
    }
    fclose(semantic_log);
    
    print_phase_result("Semantic Analysis", semantic_errors_count, semantic_errors_file);
    printf("Symbol table saved to: %s\n", symbol_table_filename);

   
    if (semantic_errors_count != 0) {
        printf("\nCompilation stopped due to semantic errors.\n");
        
        // Clean up AST
        if (astRoot) {
            freeAST(astRoot);
        }
        return 1;
    }

    // ========================================
    // PHASE 4: CODE GENERATION
    // ========================================
    print_phase_header("CODE GENERATION", 4);
    
    codegen_log = fopen(codegen_errors_file, "w");
    if (!codegen_log) {
        perror("Cannot create code generation errors file");
        return 1;
    }

    fprintf(codegen_log, "=== CODE GENERATION LOG ===\n");
    fprintf(codegen_log, "Source: %s\n", source_filename);
    fprintf(codegen_log, "Target: %s\n\n", output_filename);

    printf("Generating assembly code...\n");
    
    outputFile = fopen(output_filename, "w");
    if (!outputFile) {
        perror("Cannot create output assembly file");
        fprintf(codegen_log, "ERROR: Cannot create output file\n");
        codegen_errors_count++;
    } else {
        generate_code_with_regalloc(outputFile);
        fclose(outputFile);
        fprintf(codegen_log, "Assembly code generated successfully.\n");
    }

    fclose(codegen_log);
    print_phase_result("Code Generation", codegen_errors_count, codegen_errors_file);
    
    if (codegen_errors_count == 0) {
        printf("Assembly code saved to: %s\n", output_filename);
    }

    // ========================================
    // COMPILATION SUMMARY
    // ========================================
    printf("\n");
    printf("\n");
    printf("       COMPILATION SUMMARY\n");
    printf("\n");
    printf("Lexical errors:     %d\n", lexical_errors_count);
    printf("Syntax errors:      %d\n", syntax_errors_count);
    printf("Semantic errors:    %d\n", semantic_errors_count);
    printf("Code gen errors:    %d\n", codegen_errors_count);
    printf("\n");
    
    int total_errors = lexical_errors_count + syntax_errors_count + 
                       semantic_errors_count + codegen_errors_count;
    
    if (total_errors == 0) {
        printf("\n COMPILATION SUCCESSFUL\n\n");
        printf("Generated files:\n");
        printf("   Assembly code:    %s\n", output_filename);
        printf("   Symbol table:     %s\n", symbol_table_filename);
        printf("   AST:              %s\n", ast_output_file);
        printf("   Lexical log:      %s\n", lexical_errors_file);
        printf("   Syntax log:       %s\n", syntax_errors_file);
        printf("   Semantic log:     %s\n", semantic_errors_file);
        printf("   Codegen log:      %s\n", codegen_errors_file);
    } else {
        printf("\n COMPILATION FAILED WITH %d ERROR(S)\n", total_errors);
    }
    printf("\n");

    // Clean up AST
    if (astRoot) {
        freeAST(astRoot);
    }

    return total_errors > 0 ? 1 : 0;
}