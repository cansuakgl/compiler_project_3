#ifndef CODEGEN_H
#define CODEGEN_H

#include "bytecode.h"
#include "../ast.h"

/*
 * Code generator - compiles AST to bytecode
 */

/* Local variable in current scope */
typedef struct {
    char* name;
    int depth;      /* Scope depth (0 = global) */
} Local;

/* Code generator state */
typedef struct {
    Chunk* chunk;           /* Current chunk being written to */
    
    Local* locals;          /* Local variables */
    int local_count;
    int local_capacity;
    int scope_depth;        /* Current scope depth */
    
    int error_count;
} CodeGen;

/* Lifecycle */
CodeGen* codegen_create(void);
void codegen_destroy(CodeGen* cg);

/* Main entry point */
Chunk* codegen_compile(CodeGen* cg, ASTNode* ast);

/* Scope management */
void codegen_begin_scope(CodeGen* cg);
void codegen_end_scope(CodeGen* cg);

/* Variable management */
int codegen_add_local(CodeGen* cg, const char* name);
int codegen_resolve_local(CodeGen* cg, const char* name);

/* Error reporting */
void codegen_error(CodeGen* cg, int line, const char* message);

/* Expression compilation (codegen_expr.c) */
void codegen_expression(CodeGen* cg, ASTNode* node);

/* Statement compilation (codegen_stmt.c) */
void codegen_statement(CodeGen* cg, ASTNode* node);

/* Control flow compilation (codegen_ctrl.c) */
void codegen_if(CodeGen* cg, ASTNode* node);
void codegen_while(CodeGen* cg, ASTNode* node);
void codegen_for_range(CodeGen* cg, ASTNode* node);
void codegen_for_in(CodeGen* cg, ASTNode* node);

/* Jump helpers */
int codegen_emit_jump(CodeGen* cg, OpCode op, int line);
void codegen_patch_jump(CodeGen* cg, int offset);
void codegen_emit_loop(CodeGen* cg, int loop_start, int line);

#endif /* CODEGEN_H */
