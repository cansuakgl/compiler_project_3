#include "semantic_analyzer.h"
#include <string.h>
#include <stdarg.h>

#define HASH_SIZE 101

/* Hash function for symbol table */
static unsigned int hash(const char* str) {
    unsigned int h = 0;
    while (*str) {
        h = h * 31 + (unsigned char)(*str++);
    }
    return h % HASH_SIZE;
}

/* Create a new scope */
static Scope* scope_create(Scope* parent) {
    Scope* scope = malloc(sizeof(Scope));
    scope->table_size = HASH_SIZE;
    scope->symbols = calloc(HASH_SIZE, sizeof(Symbol*));
    scope->parent = parent;
    return scope;
}

/* Destroy a scope and its symbols */
static void scope_destroy(Scope* scope) {
    if (!scope) return;
    
    for (int i = 0; i < scope->table_size; i++) {
        Symbol* sym = scope->symbols[i];
        while (sym) {
            Symbol* next = sym->next;
            free(sym->name);
            free(sym);
            sym = next;
        }
    }
    free(scope->symbols);
    free(scope);
}

/* Create a new semantic analyzer */
SemanticAnalyzer* analyzer_create(void) {
    SemanticAnalyzer* sa = malloc(sizeof(SemanticAnalyzer));
    sa->global_scope = scope_create(NULL);
    sa->current_scope = sa->global_scope;
    sa->error_count = 0;
    return sa;
}

/* Destroy the semantic analyzer */
void analyzer_destroy(SemanticAnalyzer* sa) {
    if (!sa) return;
    
    Scope* scope = sa->current_scope;
    while (scope) {
        Scope* parent = scope->parent;
        scope_destroy(scope);
        scope = parent;
    }
    free(sa);
}

/* Enter a new scope */
void analyzer_enter_scope(SemanticAnalyzer* sa) {
    sa->current_scope = scope_create(sa->current_scope);
}

/* Exit the current scope */
void analyzer_exit_scope(SemanticAnalyzer* sa) {
    if (sa->current_scope->parent) {
        Scope* old = sa->current_scope;
        sa->current_scope = sa->current_scope->parent;
        scope_destroy(old);
    }
}

/* Look up a symbol in all visible scopes */
Symbol* analyzer_lookup(SemanticAnalyzer* sa, const char* name) {
    Scope* scope = sa->current_scope;
    while (scope) {
        unsigned int h = hash(name);
        Symbol* sym = scope->symbols[h];
        while (sym) {
            if (strcmp(sym->name, name) == 0) {
                return sym;
            }
            sym = sym->next;
        }
        scope = scope->parent;
    }
    return NULL;
}

/* Declare a variable in the current scope */
int analyzer_declare_variable(SemanticAnalyzer* sa, const char* name, int line) {
    Symbol* sym = malloc(sizeof(Symbol));
    sym->name = strdup(name);
    sym->is_function = 0;
    sym->param_count = 0;
    sym->line = line;
    
    unsigned int h = hash(name);
    sym->next = sa->current_scope->symbols[h];
    sa->current_scope->symbols[h] = sym;
    
    return 1;
}

/* Declare a function in the current scope */
int analyzer_declare_function(SemanticAnalyzer* sa, const char* name, int param_count, int line) {
    Symbol* sym = malloc(sizeof(Symbol));
    sym->name = strdup(name);
    sym->is_function = 1;
    sym->param_count = param_count;
    sym->line = line;
    
    unsigned int h = hash(name);
    sym->next = sa->current_scope->symbols[h];
    sa->current_scope->symbols[h] = sym;
    
    return 1;
}

/* Report a semantic error */
void semantic_error(SemanticAnalyzer* sa, int line, const char* format, ...) {
    sa->error_count++;
    fprintf(stderr, "Semantic error at line %d: ", line);
    
    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    
    fprintf(stderr, "\n");
}

/* Get line number from AST node */
static int get_line(ASTNode* node) {
    if (node && node->token) {
        return node->token->line;
    }
    return 0;
}

/* Get name from AST node */
static const char* get_name(ASTNode* node) {
    if (node && node->token && node->token->value) {
        return node->token->value;
    }
    return "<unknown>";
}

/* Forward declarations */
static void analyze_expression(SemanticAnalyzer* sa, ASTNode* node);
static void analyze_statement(SemanticAnalyzer* sa, ASTNode* node);
static void analyze_block(SemanticAnalyzer* sa, ASTNode* node);

/* Analyze an expression - check for undefined variables and function calls */
static void analyze_expression(SemanticAnalyzer* sa, ASTNode* node) {
    if (!node) return;
    
    switch (node->type) {
        case AST_EXPR_IDENT: {
            const char* name = get_name(node);
            Symbol* sym = analyzer_lookup(sa, name);
            if (!sym) {
                semantic_error(sa, get_line(node), "Undefined variable '%s'", name);
            }
            break;
        }
        
        case AST_EXPR_CALL: {
            const char* func_name = get_name(node);
            Symbol* func = analyzer_lookup(sa, func_name);
            
            if (!func) {
                semantic_error(sa, get_line(node), "Undefined function '%s'", func_name);
            }
            
            /* Analyze arguments */
            if (node->child_count > 0 && node->children[0]) {
                ASTNode* args = node->children[0];
                for (int i = 0; i < args->child_count; i++) {
                    analyze_expression(sa, args->children[i]);
                }
            }
            break;
        }
        
        case AST_EXPR_BINARY:
        case AST_EXPR_UNARY:
        case AST_EXPR_INDEX:
        case AST_LIT_LIST:
            /* All recursively analyze all children */
            for (int i = 0; i < node->child_count; i++) {
                analyze_expression(sa, node->children[i]);
            }
            break;
            
        case AST_EXPR_ASSIGN: {
            if (node->child_count < 2) break;
            
            ASTNode* target = node->children[0];
            if (target->type == AST_EXPR_IDENT) {
                const char* name = get_name(target);
                Symbol* sym = analyzer_lookup(sa, name);
                if (!sym) {
                    semantic_error(sa, get_line(node), "Undefined variable '%s'", name);
                }
            } else {
                analyze_expression(sa, target);
            }
            analyze_expression(sa, node->children[1]);
            break;
        }
            
        default:
            /* Literals don't need checking */
            break;
    }
}

/* Analyze a variable declaration */
static void analyze_var_decl(SemanticAnalyzer* sa, ASTNode* node) {
    const char* var_name = get_name(node);
    int line = get_line(node);
    
    /* Analyze initializer first (before declaring, to catch self-reference) */
    for (int i = 0; i < node->child_count; i++) {
        ASTNode* child = node->children[i];
        /* Skip type specifier nodes */
        if (child && child->type != AST_EXPR_IDENT) {
            analyze_expression(sa, child);
        } else if (child && child->type == AST_EXPR_IDENT) {
            /* Check if it's a type keyword or a variable reference */
            const char* name = get_name(child);
            if (strcmp(name, "int") != 0 && strcmp(name, "str") != 0 &&
                strcmp(name, "bool") != 0 && strcmp(name, "list") != 0) {
                analyze_expression(sa, child);
            }
        }
    }
    
    /* Declare the variable */
    analyzer_declare_variable(sa, var_name, line);
}

/* Analyze a function declaration */
static void analyze_func_decl(SemanticAnalyzer* sa, ASTNode* node) {
    const char* func_name = get_name(node);
    int line = get_line(node);
    
    /* Count parameters */
    int param_count = 0;
    ASTNode* param_list = NULL;
    ASTNode* body = NULL;
    
    for (int i = 0; i < node->child_count; i++) {
        if (node->children[i]->type == AST_AUX_PARAM_LIST) {
            param_list = node->children[i];
            param_count = param_list->child_count;
        } else if (node->children[i]->type == AST_BLOCK) {
            body = node->children[i];
        }
    }
    
    /* Declare the function */
    analyzer_declare_function(sa, func_name, param_count, line);
    
    /* Enter function scope */
    analyzer_enter_scope(sa);
    
    /* Declare parameters in function scope */
    if (param_list) {
        for (int i = 0; i < param_count; i++) {
            ASTNode* param = param_list->children[i];
            const char* param_name;
            
            if (param->type == AST_DECL_VAR) {
                param_name = param->token->value;
            } else {
                param_name = param->token->value;
            }
            
            analyzer_declare_variable(sa, param_name, get_line(param));
        }
    }
    
    /* Analyze function body */
    if (body) {
        analyze_block(sa, body);
    }
    
    analyzer_exit_scope(sa);
}

/* Analyze a block */
static void analyze_block(SemanticAnalyzer* sa, ASTNode* node) {
    if (!node) return;
    
    for (int i = 0; i < node->child_count; i++) {
        analyze_statement(sa, node->children[i]);
    }
}

/* Analyze a statement */
static void analyze_statement(SemanticAnalyzer* sa, ASTNode* node) {
    if (!node) return;
    
    switch (node->type) {
        case AST_DECL_VAR:
            analyze_var_decl(sa, node);
            break;
            
        case AST_DECL_FUNC:
            analyze_func_decl(sa, node);
            break;
            
        case AST_STMT_EXPR:
        case AST_STMT_RETURN:
        case AST_STMT_DEMAND:
            /* All analyze first child expression */
            if (node->child_count > 0) {
                analyze_expression(sa, node->children[0]);
            }
            break;
            
        case AST_STMT_PRINT:
            if (node->child_count > 0) {
                ASTNode* arg_list = node->children[0];
                if (arg_list) {
                    for (int i = 0; i < arg_list->child_count; i++) {
                        analyze_expression(sa, arg_list->children[i]);
                    }
                }
            }
            break;
            
        case AST_EXPR_ASSIGN:
            analyze_expression(sa, node);
            break;
            
        case AST_CTRL_IF:
        case AST_CTRL_IF_ELSE:
            /* Analyze condition */
            if (node->child_count > 0) {
                analyze_expression(sa, node->children[0]);
            }
            /* Analyze then block */
            if (node->child_count > 1) {
                analyzer_enter_scope(sa);
                analyze_block(sa, node->children[1]);
                analyzer_exit_scope(sa);
            }
            /* Analyze else/elif */
            for (int i = 2; i < node->child_count; i++) {
                if (node->children[i]->type == AST_CTRL_ELIF) {
                    analyze_statement(sa, node->children[i]);
                } else if (node->children[i]->type == AST_BLOCK) {
                    analyzer_enter_scope(sa);
                    analyze_block(sa, node->children[i]);
                    analyzer_exit_scope(sa);
                }
            }
            break;
            
        case AST_CTRL_ELIF:
        case AST_CTRL_WHILE:
            /* Both analyze condition then scoped block */
            if (node->child_count > 0) {
                analyze_expression(sa, node->children[0]);
            }
            if (node->child_count > 1) {
                analyzer_enter_scope(sa);
                analyze_block(sa, node->children[1]);
                analyzer_exit_scope(sa);
            }
            break;
            
        case AST_CTRL_FOR_RANGE:
            analyzer_enter_scope(sa);
            
            /* Declare loop variable */
            if (node->child_count > 0) {
                const char* loop_var = get_name(node->children[0]);
                analyzer_declare_variable(sa, loop_var, get_line(node));
            }
            /* Analyze start expression */
            if (node->child_count > 1) {
                analyze_expression(sa, node->children[1]);
            }
            /* Analyze end expression */
            if (node->child_count > 2) {
                analyze_expression(sa, node->children[2]);
            }
            /* Analyze body */
            if (node->child_count > 3) {
                analyze_block(sa, node->children[3]);
            }
            
            analyzer_exit_scope(sa);
            break;
            
        case AST_CTRL_FOR_IN:
            analyzer_enter_scope(sa);
            
            /* Analyze iterable first */
            if (node->child_count > 1) {
                analyze_expression(sa, node->children[1]);
            }
            /* Declare loop variable */
            if (node->child_count > 0) {
                const char* loop_var = get_name(node->children[0]);
                analyzer_declare_variable(sa, loop_var, get_line(node));
            }
            /* Analyze body */
            if (node->child_count > 2) {
                analyze_block(sa, node->children[2]);
            }
            
            analyzer_exit_scope(sa);
            break;
            
        case AST_BLOCK:
            analyzer_enter_scope(sa);
            analyze_block(sa, node);
            analyzer_exit_scope(sa);
            break;
            
        default:
            break;
    }
}

/* Main analysis entry point */
int analyze_program(SemanticAnalyzer* sa, ASTNode* ast) {
    if (!ast || ast->type != AST_PROGRAM) {
        return 0;
    }
    
    for (int i = 0; i < ast->child_count; i++) {
        analyze_statement(sa, ast->children[i]);
    }
    
    return sa->error_count;
}
