# Compiler and flags
CC = gcc
CFLAGS = -Wall -g
BISON = bison
FLEX = flex

# Target executable
TARGET = parser

# Source files
SOURCES = parser.tab.c lex.yy.c ast.c semantic_analyzer.c \
          codegen/codegen.c codegen/codegen_ctrl.c codegen/codegen_stmt.c \
          codegen/bytecode.c codegen/opcodes.c codegen/value.c codegen/vm.c

HEADERS = ast.h parser.tab.h semantic_analyzer.h \
          codegen/codegen.h codegen/bytecode.h codegen/opcodes.h \
          codegen/value.h codegen/vm.h

# Default target
all: $(TARGET)

# Generate parser from Bison
parser.tab.c parser.tab.h: parser.y
	$(BISON) -d parser.y

# Generate lexer from Flex
lex.yy.c: lexer.l parser.tab.h
	$(FLEX) lexer.l

# Compile the parser
$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

# Clean generated files
clean:
	rm -f $(TARGET) parser.tab.c parser.tab.h lex.yy.c

# Run tests
test: $(TARGET)
	./$(TARGET) tests/calculator.script
	./$(TARGET) tests/func_test.script
	./$(TARGET) tests/valid_test.script

.PHONY: all clean test
