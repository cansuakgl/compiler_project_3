#include "codegen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void emit_op(CodeGen* cg, OpCode op, int line) {
    chunk_write_op(cg->chunk, op, line);
}

static void emit_byte(CodeGen* cg, uint8_t byte, int line) {
    chunk_write(cg->chunk, byte, line);
}

static void emit_op_byte(CodeGen* cg, OpCode op, uint8_t operand, int line) {
    emit_op(cg, op, line);
    emit_byte(cg, operand, line);
}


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

/* Compile a block without creating scope (caller manages scope) */
static void compile_block(CodeGen* cg, ASTNode* node) {
    for (int i = 0; i < node->child_count; i++) {
        codegen_statement(cg, node->children[i]);
    }
}

/*
 * if (condition) { then_block }
 * 
 * Bytecode:
 *   <condition>
 *   JUMP_IF_FALSE -> end
 *   POP
 *   <then_block>
 *   end:
 */
void codegen_if(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    
    /* Compile condition */
    if (node->child_count > 0) {
        codegen_expression(cg, node->children[0]);
    }
    
    /* Jump over then-block if false */
    int then_jump = codegen_emit_jump(cg, OP_JUMP_IF_FALSE, line);
    emit_op(cg, OP_POP, line);  /* Pop condition */
    
    /* Compile then block */
    if (node->child_count > 1) {
        codegen_begin_scope(cg);
        compile_block(cg, node->children[1]);
        codegen_end_scope(cg);
    }
    
    /* Check if we have else */
    if (node->type == AST_CTRL_IF_ELSE && node->child_count > 2) {
        /* Jump over else block */
        int else_jump = codegen_emit_jump(cg, OP_JUMP, line);
        
        /* Patch then-jump to here (start of else) */
        codegen_patch_jump(cg, then_jump);
        emit_op(cg, OP_POP, line);  /* Pop condition */
        
        /* Compile else block(s) - could be elif or else */
        for (int i = 2; i < node->child_count; i++) {
            ASTNode* else_part = node->children[i];
            if (else_part->type == AST_CTRL_ELIF) {
                /* Elif chain - compile as nested if */
                codegen_if(cg, else_part);
            } else if (else_part->type == AST_BLOCK) {
                codegen_begin_scope(cg);
                compile_block(cg, else_part);
                codegen_end_scope(cg);
            }
        }
        
        codegen_patch_jump(cg, else_jump);
    } else {
        /* No else - patch jump to here */
        codegen_patch_jump(cg, then_jump);
        emit_op(cg, OP_POP, line);  /* Pop condition */
    }
}

/*
 * while (condition) { body }
 * 
 * Bytecode:
 *   loop_start:
 *   <condition>
 *   JUMP_IF_FALSE -> end
 *   POP
 *   <body>
 *   LOOP -> loop_start
 *   end:
 *   POP
 */
void codegen_while(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    
    int loop_start = cg->chunk->count;
    
    /* Compile condition */
    if (node->child_count > 0) {
        codegen_expression(cg, node->children[0]);
    }
    
    /* Exit loop if false */
    int exit_jump = codegen_emit_jump(cg, OP_JUMP_IF_FALSE, line);
    emit_op(cg, OP_POP, line);  /* Pop condition */
    
    /* Compile body */
    if (node->child_count > 1) {
        codegen_begin_scope(cg);
        compile_block(cg, node->children[1]);
        codegen_end_scope(cg);
    }
    
    /* Loop back to start */
    codegen_emit_loop(cg, loop_start, line);
    
    /* Patch exit jump */
    codegen_patch_jump(cg, exit_jump);
    emit_op(cg, OP_POP, line);  /* Pop condition */
}

/*
 * for i from start to end { body }
 * 
 * Bytecode:
 *   <start>
 *   SET i
 *   loop_start:
 *   GET i
 *   <end>
 *   LT
 *   JUMP_IF_FALSE -> end
 *   POP
 *   <body>
 *   GET i
 *   CONST 1
 *   ADD
 *   SET i
 *   POP
 *   LOOP -> loop_start
 *   end:
 *   POP
 */
void codegen_for_range(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    
    codegen_begin_scope(cg);
    
    /* Get loop variable name */
    const char* loop_var = "";
    if (node->child_count > 0) {
        loop_var = get_name(node->children[0]);
    }
    
    /* Compile start value */
    if (node->child_count > 1) {
        codegen_expression(cg, node->children[1]);
    } else {
        emit_op(cg, OP_NULL, line);
    }
    
    /* Create loop variable */
    int slot = codegen_add_local(cg, loop_var);
    
    int loop_start = cg->chunk->count;
    
    /* Check condition: i < end */
    emit_op_byte(cg, OP_GET_LOCAL, (uint8_t)slot, line);
    if (node->child_count > 2) {
        codegen_expression(cg, node->children[2]);
    } else {
        emit_op(cg, OP_NULL, line);
    }
    emit_op(cg, OP_LT, line);
    
    /* Exit if false */
    int exit_jump = codegen_emit_jump(cg, OP_JUMP_IF_FALSE, line);
    emit_op(cg, OP_POP, line);
    
    /* Compile body */
    if (node->child_count > 3) {
        compile_block(cg, node->children[3]);
    }
    
    /* Increment: i = i + 1 */
    emit_op_byte(cg, OP_GET_LOCAL, (uint8_t)slot, line);
    int idx = chunk_add_constant(cg->chunk, INT_VAL(1));
    emit_op_byte(cg, OP_CONST, (uint8_t)idx, line);
    emit_op(cg, OP_ADD, line);
    emit_op_byte(cg, OP_SET_LOCAL, (uint8_t)slot, line);
    emit_op(cg, OP_POP, line);  /* Pop assignment result */
    
    /* Loop back */
    codegen_emit_loop(cg, loop_start, line);
    
    /* Exit point */
    codegen_patch_jump(cg, exit_jump);
    emit_op(cg, OP_POP, line);
    
    codegen_end_scope(cg);
}

/*
 * for item in list { body }
 * 
 * Bytecode:
 *   <list>
 *   CONST 0        ; index
 *   loop_start:
 *   DUP            ; duplicate index
 *   GET list.length
 *   LT
 *   JUMP_IF_FALSE -> end
 *   POP
 *   GET list[index] -> item
 *   <body>
 *   POP item
 *   CONST 1
 *   ADD            ; increment index
 *   LOOP -> loop_start
 *   end:
 *   POP            ; pop condition
 *   POP            ; pop index
 *   POP            ; pop list
 */
void codegen_for_in(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    
    codegen_begin_scope(cg);
    
    /* Get loop variable name */
    const char* loop_var = "";
    if (node->child_count > 0) {
        loop_var = get_name(node->children[0]);
    }
    
    /* Compile iterable (list) - stays on stack */
    if (node->child_count > 1) {
        codegen_expression(cg, node->children[1]);
    } else {
        emit_op(cg, OP_NULL, line);
    }
    int list_slot = codegen_add_local(cg, "__list");
    
    /* Initialize index to 0 */
    int idx_const = chunk_add_constant(cg->chunk, INT_VAL(0));
    emit_op_byte(cg, OP_CONST, (uint8_t)idx_const, line);
    int idx_slot = codegen_add_local(cg, "__idx");
    
    int loop_start = cg->chunk->count;
    
    /* TODO: Proper list length check. For now, simplified version */
    /* Get list[index] and check if valid */
    emit_op_byte(cg, OP_GET_LOCAL, (uint8_t)list_slot, line);
    emit_op_byte(cg, OP_GET_LOCAL, (uint8_t)idx_slot, line);
    emit_op(cg, OP_INDEX, line);  /* This will need error handling for out of bounds */
    
    /* Create loop variable with the indexed value */
    int item_slot = codegen_add_local(cg, loop_var);
    
    /* Compile body */
    if (node->child_count > 2) {
        compile_block(cg, node->children[2]);
    }
    
    /* Pop the item (end of iteration scope) */
    emit_op(cg, OP_POP, line);
    cg->local_count--;  /* Remove item from locals */
    
    /* Increment index */
    emit_op_byte(cg, OP_GET_LOCAL, (uint8_t)idx_slot, line);
    int one_const = chunk_add_constant(cg->chunk, INT_VAL(1));
    emit_op_byte(cg, OP_CONST, (uint8_t)one_const, line);
    emit_op(cg, OP_ADD, line);
    emit_op_byte(cg, OP_SET_LOCAL, (uint8_t)idx_slot, line);
    emit_op(cg, OP_POP, line);
    
    /* Loop back */
    codegen_emit_loop(cg, loop_start, line);
    
    codegen_end_scope(cg);
}
