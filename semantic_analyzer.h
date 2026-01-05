#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "ast.h"

/* Symbol table entry for variables and functions */
typedef struct Symbol {
    char* name;              /* Symbol name */
    int is_function;         /* 1 if function, 0 if variable */
    int param_count;         /* Number of parameters (for functions) */
    int line;                /* Line where symbol was declared */
    struct Symbol* next;     /* Next symbol in hash chain */
} Symbol;

/* Scope for nested symbol tables */
typedef struct Scope {
    Symbol** symbols;        /* Hash table of symbols */
    int table_size;          /* Size of hash table */
    struct Scope* parent;    /* Parent scope (for nested scopes) */
} Scope;

/* Semantic analyzer context */
typedef struct SemanticAnalyzer {
    Scope* current_scope;    /* Current scope */
    Scope* global_scope;     /* Global scope */
    int error_count;         /* Number of errors found */
} SemanticAnalyzer;

/* Analyzer lifecycle */
SemanticAnalyzer* analyzer_create(void);
void analyzer_destroy(SemanticAnalyzer* sa);

/* Main analysis entry point */
int analyze_program(SemanticAnalyzer* sa, ASTNode* ast);

/* Scope management */
void analyzer_enter_scope(SemanticAnalyzer* sa);
void analyzer_exit_scope(SemanticAnalyzer* sa);

/* Symbol table operations */
Symbol* analyzer_lookup(SemanticAnalyzer* sa, const char* name);
int analyzer_declare_variable(SemanticAnalyzer* sa, const char* name, int line);
int analyzer_declare_function(SemanticAnalyzer* sa, const char* name, int param_count, int line);

/* Error reporting */
void semantic_error(SemanticAnalyzer* sa, int line, const char* format, ...);

#endif /* SEMANTIC_ANALYZER_H */
