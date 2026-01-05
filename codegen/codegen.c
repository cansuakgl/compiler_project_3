#include "codegen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * codegen.c - Main code generator + expression compilation
 */

CodeGen* codegen_create(void) {
    CodeGen* cg = malloc(sizeof(CodeGen));
    cg->chunk = NULL;
    cg->locals = NULL;
    cg->local_count = 0;
    cg->local_capacity = 0;
    cg->scope_depth = 0;
    cg->error_count = 0;
    return cg;
}

void codegen_destroy(CodeGen* cg) {
    if (!cg) return;
    for (int i = 0; i < cg->local_count; i++) {
        free(cg->locals[i].name);
    }
    free(cg->locals);
    free(cg);
}

void codegen_error(CodeGen* cg, int line, const char* message) {
    cg->error_count++;
    fprintf(stderr, "Codegen error at line %d: %s\n", line, message);
}

/* Get line from AST node */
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
    return "";
}

/* Emit a byte */
static void emit_byte(CodeGen* cg, uint8_t byte, int line) {
    chunk_write(cg->chunk, byte, line);
}

/* Emit an opcode */
static void emit_op(CodeGen* cg, OpCode op, int line) {
    chunk_write_op(cg->chunk, op, line);
}

/* Emit opcode with one byte operand */
static void emit_op_byte(CodeGen* cg, OpCode op, uint8_t operand, int line) {
    emit_op(cg, op, line);
    emit_byte(cg, operand, line);
}

/* Add a constant and emit CONST instruction */
static void emit_constant(CodeGen* cg, Value value, int line) {
    int idx = chunk_add_constant(cg->chunk, value);
    if (idx > 255) {
        codegen_error(cg, line, "Too many constants in one chunk");
        return;
    }
    emit_op_byte(cg, OP_CONST, (uint8_t)idx, line);
}

/* Scope management */
void codegen_begin_scope(CodeGen* cg) {
    cg->scope_depth++;
}

void codegen_end_scope(CodeGen* cg) {
    cg->scope_depth--;
    
    /* Pop all locals in this scope */
    while (cg->local_count > 0 && 
           cg->locals[cg->local_count - 1].depth > cg->scope_depth) {
        emit_op(cg, OP_POP, 0);
        free(cg->locals[cg->local_count - 1].name);
        cg->local_count--;
    }
}

/* Add a local variable */
int codegen_add_local(CodeGen* cg, const char* name) {
    if (cg->local_count >= 256) {
        codegen_error(cg, 0, "Too many local variables");
        return -1;
    }
    
    if (cg->local_capacity < cg->local_count + 1) {
        cg->local_capacity = cg->local_capacity < 8 ? 8 : cg->local_capacity * 2;
        cg->locals = realloc(cg->locals, sizeof(Local) * cg->local_capacity);
    }
    
    Local* local = &cg->locals[cg->local_count];
    local->name = strdup(name);
    local->depth = cg->scope_depth;
    cg->local_count++;
    
    return cg->local_count - 1;
}

/* Resolve a local variable, returns slot or -1 if not found */
int codegen_resolve_local(CodeGen* cg, const char* name) {
    for (int i = cg->local_count - 1; i >= 0; i--) {
        if (strcmp(cg->locals[i].name, name) == 0) {
            return i;
        }
    }
    return -1;  /* Not found - must be global */
}

/* Jump helpers */
int codegen_emit_jump(CodeGen* cg, OpCode op, int line) {
    emit_op(cg, op, line);
    emit_byte(cg, 0xff, line);  /* Placeholder */
    emit_byte(cg, 0xff, line);
    return cg->chunk->count - 2;
}

void codegen_patch_jump(CodeGen* cg, int offset) {
    chunk_patch_jump(cg->chunk, offset);
}

void codegen_emit_loop(CodeGen* cg, int loop_start, int line) {
    emit_op(cg, OP_LOOP, line);
    
    int offset = cg->chunk->count - loop_start + 2;
    if (offset > 65535) {
        codegen_error(cg, line, "Loop body too large");
        return;
    }
    
    emit_byte(cg, (offset >> 8) & 0xff, line);
    emit_byte(cg, offset & 0xff, line);
}

/* Parse integer from string */
static int64_t parse_int(const char* str) {
    return strtoll(str, NULL, 10);
}

/* Compile a binary expression */
static void codegen_binary(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    const char* op = get_name(node);
    
    /* Compile left operand */
    codegen_expression(cg, node->children[0]);
    
    /* Compile right operand */
    codegen_expression(cg, node->children[1]);
    
    /* Emit operator */
    if (strcmp(op, "+") == 0)       emit_op(cg, OP_ADD, line);
    else if (strcmp(op, "-") == 0)  emit_op(cg, OP_SUB, line);
    else if (strcmp(op, "*") == 0)  emit_op(cg, OP_MUL, line);
    else if (strcmp(op, "/") == 0)  emit_op(cg, OP_DIV, line);
    else if (strcmp(op, ">") == 0)  emit_op(cg, OP_GT, line);
    else if (strcmp(op, "<") == 0)  emit_op(cg, OP_LT, line);
    else if (strcmp(op, ">=") == 0) emit_op(cg, OP_GTE, line);
    else if (strcmp(op, "<=") == 0) emit_op(cg, OP_LTE, line);
    else if (strcmp(op, "==") == 0) emit_op(cg, OP_EQ, line);
    else if (strcmp(op, "!=") == 0) emit_op(cg, OP_NEQ, line);
    else {
        codegen_error(cg, line, "Unknown binary operator");
    }
}

/* Compile a unary expression */
static void codegen_unary(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    const char* op = get_name(node);
    
    codegen_expression(cg, node->children[0]);
    
    if (strcmp(op, "-") == 0) {
        emit_op(cg, OP_NEG, line);
    } else {
        codegen_error(cg, line, "Unknown unary operator");
    }
}

/* Compile a function call */
static void codegen_call(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    const char* func_name = get_name(node);
    
    /* Push function onto stack */
    int slot = codegen_resolve_local(cg, func_name);
    if (slot != -1) {
        emit_op_byte(cg, OP_GET_LOCAL, (uint8_t)slot, line);
    } else {
        int idx = chunk_add_constant(cg->chunk, STRING_VAL(strdup(func_name)));
        emit_op_byte(cg, OP_GET_GLOBAL, (uint8_t)idx, line);
    }
    
    /* Push arguments */
    int arg_count = 0;
    if (node->child_count > 0 && node->children[0] && 
        node->children[0]->type == AST_AUX_ARG_LIST) {
        ASTNode* args = node->children[0];
        arg_count = args->child_count;
        for (int i = 0; i < arg_count; i++) {
            codegen_expression(cg, args->children[i]);
        }
    }
    
    emit_op_byte(cg, OP_CALL, (uint8_t)arg_count, line);
}

/* Compile list indexing */
static void codegen_index(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    
    codegen_expression(cg, node->children[0]);  /* List/string */
    codegen_expression(cg, node->children[1]);  /* Index */
    emit_op(cg, OP_INDEX, line);
}

/* Compile a list literal */
static void codegen_list(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    
    /* Push all elements onto stack */
    for (int i = 0; i < node->child_count; i++) {
        codegen_expression(cg, node->children[i]);
    }
    
    /* Create list from stack elements */
    emit_op_byte(cg, OP_LIST, (uint8_t)node->child_count, line);
}

/* Compile identifier (variable read) */
static void codegen_identifier(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    const char* name = get_name(node);
    
    int slot = codegen_resolve_local(cg, name);
    if (slot != -1) {
        emit_op_byte(cg, OP_GET_LOCAL, (uint8_t)slot, line);
    } else {
        int idx = chunk_add_constant(cg->chunk, STRING_VAL(strdup(name)));
        emit_op_byte(cg, OP_GET_GLOBAL, (uint8_t)idx, line);
    }
}

/* Compile an expression */
void codegen_expression(CodeGen* cg, ASTNode* node) {
    if (!node) return;
    
    int line = get_line(node);
    
    switch (node->type) {
        case AST_LIT_INT: {
            int64_t value = parse_int(get_name(node));
            emit_constant(cg, INT_VAL(value), line);
            break;
        }
        
        case AST_LIT_STRING: {
            const char* str = get_name(node);
            /* Remove quotes from string literal */
            int len = strlen(str);
            char* value = malloc(len - 1);
            strncpy(value, str + 1, len - 2);
            value[len - 2] = '\0';
            emit_constant(cg, STRING_VAL(value), line);
            break;
        }
        
        case AST_LIT_BOOL:
            if (strcmp(get_name(node), "true") == 0) {
                emit_op(cg, OP_TRUE, line);
            } else {
                emit_op(cg, OP_FALSE, line);
            }
            break;
            
        case AST_LIT_NULL:
            emit_op(cg, OP_NULL, line);
            break;
            
        case AST_LIT_LIST:
            codegen_list(cg, node);
            break;
            
        case AST_EXPR_IDENT:
            codegen_identifier(cg, node);
            break;
            
        case AST_EXPR_BINARY:
            codegen_binary(cg, node);
            break;
            
        case AST_EXPR_UNARY:
            codegen_unary(cg, node);
            break;
            
        case AST_EXPR_CALL:
            codegen_call(cg, node);
            break;
            
        case AST_EXPR_INDEX:
            codegen_index(cg, node);
            break;
            
        default:
            codegen_error(cg, line, "Unknown expression type");
            break;
    }
}

/* Compile the entire program */
Chunk* codegen_compile(CodeGen* cg, ASTNode* ast) {
    if (!ast || ast->type != AST_PROGRAM) {
        return NULL;
    }
    
    cg->chunk = malloc(sizeof(Chunk));
    chunk_init(cg->chunk);
    
    /* Compile all statements */
    for (int i = 0; i < ast->child_count; i++) {
        codegen_statement(cg, ast->children[i]);
    }
    
    /* End with HALT */
    emit_op(cg, OP_HALT, 0);
    
    return cg->chunk;
}
