# Custom Language Parser

This project implements a parser for a custom programming language. The parser reads source code, breaks it into tokens using a lexer, and builds an Abstract Syntax Tree (AST) that represents the structure of the program.

## Project Files

### Core Files

**lexer.l** - The lexer specification written for Flex. It defines how the source code is broken into tokens like keywords, identifiers, numbers, strings, and operators. The lexer tracks line and column numbers for error reporting.

**parser.y** - The parser specification written for Bison. It defines the grammar rules that describe how tokens can be combined to form valid programs. When the parser recognizes a pattern, it builds the corresponding AST node.

**ast.h** - Defines the AST node types and the ASTNode structure. Each node has a type (like AST_DECL_VAR or AST_EXPR_BINARY), an optional token for storing values, and a list of child nodes.

**ast.c** - Implements the AST functions: creating nodes, adding children, printing the tree for debugging, and freeing memory.

**typechecker.h** - Defines the type checker interface, including the Type enum, Symbol table structures, and type checking functions.

**typechecker.c** - Implements the type checker with symbol table management, scope handling, type inference, and error reporting.


## Usage

Run bison to generate the parser, flex to generate the lexer, then compile everything together:

```
bison -d parser.y
flex lexer.l
gcc -o parser parser.tab.c lex.yy.c ast.c typechecker.c
```

Or use the Makefile if you have make installed:

```
make
```

## Running

Pass a source file as an argument:

```
./parser test.script
```

The parser will print whether parsing succeeded, display the AST, and run the type checker.

To disable type checking:

```
./parser --no-typecheck test.script
```

## Type Checker

The type checker performs semantic analysis on the AST after parsing. It catches errors that aren't detectable by the grammar alone.

### Features

- **Type checking for variables**: Ensures values match declared types
- **Function type checking**: Validates argument count and types
- **Expression type inference**: Infers types for operations
- **Scope management**: Tracks variable declarations across nested scopes
- **Control flow validation**: Checks conditions are boolean
- **Error reporting**: Reports errors with line numbers

### Errors Detected

- **Undefined variables**: Using a variable before declaration
- **Redeclaration**: Declaring a variable twice in the same scope
- **Type mismatch**: Assigning incompatible types (e.g., `int x = "hello"`)
- **Invalid operations**: Arithmetic on non-numeric types
- **Function errors**: Wrong argument count or types
- **Return outside function**: Return statement at top level
- **Invalid iteration**: For-in on non-iterable types

### Type Compatibility

| Type | Compatible With |
|------|-----------------|
| int | int, null |
| str | str, null |
| bool | bool, null |
| list | list, null |
| null | any type |

### Operator Type Rules

| Operator | Left Type | Right Type | Result Type |
|----------|-----------|------------|-------------|
| +, -, *, / | int | int | int |
| + | str | str | str (concatenation) |
| + | list | list | list (concatenation) |
| >, <, >=, <= | int | int | bool |
| ==, != | any | same type | bool |
| - (unary) | - | int | int |

## Language Grammar

The language uses newlines as statement terminators instead of semicolons. Blocks use curly braces.

### Types

The language supports these built-in types: `int`, `float`, `str`, `bool`, `list`. You can also use `var` for untyped declarations.

### Variables

Variables are declared with a type followed by the name and initial value:

```
int x = 42
float pi = 3.14
str name = "hello"
var anything = 100
```

### Functions

Functions are declared with the `funk` keyword:

```
funk add(a, b) {
    return a + b
}

funk greet(name) {
    print(name)
}
```

Parameters can optionally have types:

```
funk multiply(int x, int y) {
    return x * y
}
```


### Control Flow

If statements use parentheses and braces:



```
if (x > 10) {
    print("big")
} else if (x > 5) {
    print("medium")
} else {
    print("small")
}
```

While loops:

```
while (condition) {
    // body


}
```

For loops support two styles. Range-based iteration:

```
for i from 0 to 10 {
    print(i)
}
```

Collection iteration:

```
for item in myList {
    print(item)
}
```

### Data Structures

Lists use square brackets:

```
list numbers = [1, 2, 3, 4, 5]
var first = numbers[0]
```

### Other Features

Print outputs values:

```
print("hello", x, y)
```

Demand is an assertion that the condition must be true:

```
demand x > 0
```

### Operators

Arithmetic: `+`, `-`, `*`, `/`

Comparison: `>`, `<`, `>=`, `<=`, `==`, `!=`

Assignment: `=`

Index access: `[]` (e.g., `arr[0]`)

## AST Node Types

The AST uses a naming convention where the prefix indicates the category:

- `AST_LIT_*` - Literal values (int, string, bool, null, list)
- `AST_EXPR_*` - Expressions (binary operations, function calls)
- `AST_DECL_*` - Declarations (variables, functions)
- `AST_STMT_*` - Statements (return, print)
- `AST_CTRL_*` - Control flow (if, while, for)
- `AST_AUX_*` - Auxiliary nodes (parameter lists, argument lists)

This naming makes it easy to understand what each node represents when reading the code or debugging the AST output.
