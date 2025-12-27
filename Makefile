# Makefile for Complete Compiler Implementation
# Integrates Lexer, Parser, Semantic Analysis, and Code Generation

CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11
YACC = bison
YFLAGS = -d -v
LEX = flex
LFLAGS = 

# Target architecture
TARGET = generic_risc

# Source files
PARSER_SRC = testparser.y
LEXER_SRC = testlexer.l
MAIN_SRC = main.c

# Generated files
PARSER_C = testparser.tab.c
PARSER_H = testparser.tab.h
LEXER_C = lex.yy.c


# Add to OBJS line:
OBJS = testparser.tab.o lex.yy.o main.o regalloc.o ast.o token_names.o


# Add compilation rule:
regalloc.o: regalloc.c regalloc.h
	$(CC) $(CFLAGS) -c regalloc.c

# Executable
COMPILER = mycompiler

# Test files
TEST_DIR = tests
TEST_FILES = $(wildcard $(TEST_DIR)/*.src)
TEST_OUTPUTS = $(TEST_FILES:.src=.asm)

.PHONY: all clean test run_tests

all: $(COMPILER)

# Build the compiler
$(COMPILER): $(OBJS)
	@echo "Linking compiler..."
	$(CC) $(CFLAGS) -o $@ $(OBJS)
	@echo "Build complete: $(COMPILER)"

# Generate parser from Yacc/Bison file
$(PARSER_C) $(PARSER_H): $(PARSER_SRC)
	@echo "Generating parser..."
	$(YACC) $(YFLAGS) -o $(PARSER_C) $(PARSER_SRC)

# Generate lexer from Flex file
$(LEXER_C): $(LEXER_SRC) $(PARSER_H)
	@echo "Generating lexer..."
	$(LEX) $(LFLAGS) -o $(LEXER_C) $(LEXER_SRC)

# Compile object files
%.o: %.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@


main.o: main.c $(PARSER_H) regalloc.h
	$(CC) $(CFLAGS) -c main.c
ast.o: ast.c ast.h
	$(CC) $(CFLAGS) -c ast.c
token_names.o: token_names.c token_names.h
	$(CC) $(CFLAGS) -c token_names.c
# Run all tests
test: $(COMPILER) $(TEST_OUTPUTS)
	@echo "==================================="
	@echo "Running Complete Test Suite"
	@echo "==================================="
	@python3 run_tests.py

# Individual test compilation
$(TEST_DIR)/%.asm: $(TEST_DIR)/%.src $(COMPILER)
	@echo "Compiling $<..."
	./$(COMPILER) $< -o $@

# Run specific test
run_test_%: $(COMPILER)
	@echo "Running test $*..."
	./$(COMPILER) $(TEST_DIR)/test$*.src -o $(TEST_DIR)/test$*.asm
	@echo "Generated: $(TEST_DIR)/test$*.asm"
	@echo "Checking derivation.txt and errors.txt..."
	@cat derivation.txt
	@if [ -s errors.txt ]; then cat errors.txt; fi

# Create test directory and sample tests
setup_tests:
	@mkdir -p $(TEST_DIR)
	@echo "Creating sample test files..."
	@echo 'integer x;\nx := 10;\nwrite(x);' > $(TEST_DIR)/test1.src
	@echo 'integer n;\nread(n);\nif (n > 0) {\n    write(1);\n}' > $(TEST_DIR)/test2.src
	@echo 'integer i;\ni := 0;\nwhile (i < 5) {\n    write(i);\n    i := i + 1;\n}' > $(TEST_DIR)/test3.src
	@echo 'func add(integer a, integer b) {\n    return a + b;\n}' > $(TEST_DIR)/test4.src
	@echo 'float x;\nx := 3.14;\nwrite(x);' > $(TEST_DIR)/test5.src
	@echo 'class Point {\n    integer x;\n    integer y;\n}' > $(TEST_DIR)/test6.src
	@echo "Test files created in $(TEST_DIR)/"

# Validate against TMA rules
validate_tma1:
	@echo "==================================="
	@echo "TMA 1 Validation: Lexical Analysis"
	@echo "==================================="
	@./$(COMPILER) --lex-only $(TEST_DIR)/test1.src
	@echo "Checking token recognition..."
	@grep -q "INTEGER_TOKEN" tokens.txt && echo "✓ Keywords recognized"
	@grep -q "IDENTIFIER" tokens.txt && echo "✓ Identifiers recognized"
	@grep -q "INTEGER_CONSTANT" tokens.txt && echo "✓ Constants recognized"
	@grep -q "ASSIGN_OP" tokens.txt && echo "✓ Operators recognized"

validate_tma2:
	@echo "==================================="
	@echo "TMA 2 Validation: Syntax Analysis"
	@echo "==================================="
	@./$(COMPILER) --parse-only $(TEST_DIR)/test1.src
	@echo "Checking parse tree..."
	@grep -q "program -> program_elements" derivation.txt && echo "✓ Program structure valid"
	@grep -q "statement -> declaration_statement" derivation.txt && echo "✓ Declarations parsed"
	@grep -q "expression -> " derivation.txt && echo "✓ Expressions parsed"

validate_tma3:
	@echo "==================================="
	@echo "TMA 3 Validation: Semantic Analysis"
	@echo "==================================="
	@./$(COMPILER) --semantic-only $(TEST_DIR)/test1.src
	@echo "Checking symbol table..."
	@grep -q "Symbol Table" symtab.txt && echo "✓ Symbol table created"
	@echo "Checking type checking..."
	@grep -q "Type: " symtab.txt && echo "✓ Types assigned"

validate_all_tma: validate_tma1 validate_tma2 validate_tma3
	@echo "==================================="
	@echo "All TMA Rules Validated Successfully"
	@echo "==================================="

# Documentation
docs:
	@echo "Generating documentation..."
	@doxygen Doxyfile
	@echo "Documentation generated in docs/"

# Memory check with Valgrind
memcheck: $(COMPILER)
	@echo "Running memory leak detection..."
	valgrind --leak-check=full --show-leak-kinds=all ./$(COMPILER) $(TEST_DIR)/test1.src

# Code coverage
coverage: CFLAGS += -fprofile-arcs -ftest-coverage
coverage: clean all test
	@echo "Generating coverage report..."
	gcov $(OBJS)
	@echo "Coverage report generated"

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(COMPILER) $(OBJS)
	rm -f $(PARSER_C) $(PARSER_H) $(LEXER_C)
	rm -f testparser.output
	rm -f *.o *.gcno *.gcda *.gcov
	rm -f derivation.txt errors.txt tokens.txt symtab.txt
	rm -f $(TEST_DIR)/*.asm
	@echo "Clean complete"

# Deep clean (including test outputs)
distclean: clean
	rm -rf $(TEST_DIR)
	rm -rf docs/
	@echo "Distribution clean complete"

# Help
help:
	@echo "Available targets:"
	@echo "  all            - Build the compiler"
	@echo "  test           - Run all tests"
	@echo "  run_test_N     - Run specific test N"
	@echo "  setup_tests    - Create sample test files"
	@echo "  validate_tma1  - Validate TMA 1 (Lexical Analysis)"
	@echo "  validate_tma2  - Validate TMA 2 (Syntax Analysis)"
	@echo "  validate_tma3  - Validate TMA 3 (Semantic Analysis)"
	@echo "  validate_all_tma - Validate all TMA rules"
	@echo "  docs           - Generate documentation"
	@echo "  memcheck       - Run memory leak detection"
	@echo "  coverage       - Generate code coverage report"
	@echo "  clean          - Remove build artifacts"
	@echo "  distclean      - Remove all generated files"
	@echo "  help           - Show this help message"