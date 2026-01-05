#include "codegen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * codegen_stmt.c - Statement compilation
 */

/* Helper to emit bytes */
static void emit_byte(CodeGen* cg, uint8_t byte, int line) {
    chunk_write(cg->chunk, byte, line);
}

static void emit_op(CodeGen* cg, OpCode op, int line) {
    chunk_write_op(cg->chunk, op, line);
}

static void emit_op_byte(CodeGen* cg, OpCode op, uint8_t operand, int line) {
    emit_op(cg, op, line);
    emit_byte(cg, operand, line);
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

/* Compile variable declaration */
static void codegen_var_decl(CodeGen* cg, ASTNode* node) {
    const char* var_name = get_name(node);
    int line = get_line(node);
    
    /* Find initializer (skip type specifier if present) */
    ASTNode* init = NULL;
    for (int i = 0; i < node->child_count; i++) {
        ASTNode* child = node->children[i];
        if (child && child->type != AST_EXPR_IDENT) {
            init = child;
            break;
        } else if (child && child->type == AST_EXPR_IDENT) {
            /* Check if it's a type keyword or expression */
            const char* name = get_name(child);
            if (strcmp(name, "int") != 0 && strcmp(name, "str") != 0 &&
                strcmp(name, "bool") != 0 && strcmp(name, "list") != 0) {
                init = child;
                break;
            }
        }
    }
    
    /* Compile initializer or push null */
    if (init) {
        codegen_expression(cg, init);
    } else {
        emit_op(cg, OP_NULL, line);
    }
    
    if (cg->scope_depth > 0) {
        /* Local variable - just leave value on stack */
        codegen_add_local(cg, var_name);
    } else {
        /* Global variable */
        int idx = chunk_add_constant(cg->chunk, STRING_VAL(strdup(var_name)));
        emit_op_byte(cg, OP_SET_GLOBAL, (uint8_t)idx, line);
    }
}

/* Compile assignment */
static void codegen_assign(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    
    if (node->child_count < 2) return;
    
    ASTNode* target = node->children[0];
    ASTNode* value = node->children[1];
    
    if (target->type == AST_EXPR_IDENT) {
        const char* name = get_name(target);
        
        /* Compile value */
        codegen_expression(cg, value);
        
        /* Assign to variable */
        int slot = codegen_resolve_local(cg, name);
        if (slot != -1) {
            emit_op_byte(cg, OP_SET_LOCAL, (uint8_t)slot, line);
        } else {
            int idx = chunk_add_constant(cg->chunk, STRING_VAL(strdup(name)));
            emit_op_byte(cg, OP_SET_GLOBAL, (uint8_t)idx, line);
        }
    } else if (target->type == AST_EXPR_INDEX) {
        /* list[index] = value */
        codegen_expression(cg, target->children[0]);  /* List */
        codegen_expression(cg, target->children[1]);  /* Index */
        codegen_expression(cg, value);                 /* Value */
        emit_op(cg, OP_SET_INDEX, line);
    }
}

/* Compile print statement */
static void codegen_print(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    int arg_count = 0;
    
    if (node->child_count > 0 && node->children[0]) {
        ASTNode* args = node->children[0];
        arg_count = args->child_count;
        for (int i = 0; i < arg_count; i++) {
            codegen_expression(cg, args->children[i]);
        }
    }
    
    emit_op_byte(cg, OP_PRINT, (uint8_t)arg_count, line);
}

/* Compile return statement */
static void codegen_return(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    
    if (node->child_count > 0) {
        codegen_expression(cg, node->children[0]);
    } else {
        emit_op(cg, OP_NULL, line);
    }
    
    emit_op(cg, OP_RETURN, line);
}

/* Compile demand (assertion) */
static void codegen_demand(CodeGen* cg, ASTNode* node) {
    int line = get_line(node);
    
    if (node->child_count > 0) {
        codegen_expression(cg, node->children[0]);
        
        /* If false, halt with error */
        int jump = codegen_emit_jump(cg, OP_JUMP_IF_FALSE, line);
        
        /* Condition was true, pop and continue */
        emit_op(cg, OP_POP, line);
        int end_jump = codegen_emit_jump(cg, OP_JUMP, line);
        
        /* Condition was false, halt */
        codegen_patch_jump(cg, jump);
        emit_op(cg, OP_POP, line);
        emit_op(cg, OP_HALT, line);  /* Could be a special error opcode */
        
        codegen_patch_jump(cg, end_jump);
    }
}

/* Compile function declaration */
static void codegen_func_decl(CodeGen* cg, ASTNode* node) {
    const char* func_name = get_name(node);
    int line = get_line(node);
    
    /* For now, we'll use a simple approach:
     * - Jump over function body
     * - Store function's code offset as constant
     * - When called, jump to that offset
     */
    
    /* Jump over the function body */
    int jump = codegen_emit_jump(cg, OP_JUMP, line);
    
    int func_start = cg->chunk->count;
    
    /* Create function scope */
    codegen_begin_scope(cg);
    
    /* Find and add parameters */
    ASTNode* param_list = NULL;
    ASTNode* body = NULL;
    
    for (int i = 0; i < node->child_count; i++) {
        if (node->children[i]->type == AST_AUX_PARAM_LIST) {
            param_list = node->children[i];
        } else if (node->children[i]->type == AST_BLOCK) {
            body = node->children[i];
        }
    }
    
    int arity = 0;
    if (param_list) {
        arity = param_list->child_count;
        for (int i = 0; i < arity; i++) {
            ASTNode* param = param_list->children[i];
            const char* param_name;
            if (param->type == AST_DECL_VAR) {
                param_name = param->token->value;
            } else {
                param_name = param->token->value;
            }
            codegen_add_local(cg, param_name);
        }
    }
    
    /* Compile function body */
    if (body) {
        for (int i = 0; i < body->child_count; i++) {
            codegen_statement(cg, body->children[i]);
        }
    }
    
    /* End scope BEFORE return - just update tracking, don't emit POPs
     * because RETURN handles stack cleanup */
    cg->scope_depth--;
    while (cg->local_count > 0 && 
           cg->locals[cg->local_count - 1].depth > cg->scope_depth) {
        free(cg->locals[cg->local_count - 1].name);
        cg->local_count--;
    }
    
    /* Implicit return null if no explicit return */
    emit_op(cg, OP_NULL, line);
    emit_op(cg, OP_RETURN, line);
    
    /* Patch the jump over function body */
    codegen_patch_jump(cg, jump);
    
    /* Create function object and store as global */
    Function* func = malloc(sizeof(Function));
    func->name = strdup(func_name);
    func->arity = arity;
    func->code_offset = func_start;
    
    int idx = chunk_add_constant(cg->chunk, FUNC_VAL(func));
    emit_op_byte(cg, OP_CONST, (uint8_t)idx, line);
    
    int name_idx = chunk_add_constant(cg->chunk, STRING_VAL(strdup(func_name)));
    emit_op_byte(cg, OP_SET_GLOBAL, (uint8_t)name_idx, line);
}

/* Compile a block */
static void codegen_block(CodeGen* cg, ASTNode* node) {
    for (int i = 0; i < node->child_count; i++) {
        codegen_statement(cg, node->children[i]);
    }
}

/* Compile a statement */
void codegen_statement(CodeGen* cg, ASTNode* node) {
    if (!node) return;
    
    switch (node->type) {
        case AST_DECL_VAR:
            codegen_var_decl(cg, node);
            break;
            
        case AST_DECL_FUNC:
            codegen_func_decl(cg, node);
            break;
            
        case AST_STMT_EXPR:
            if (node->child_count > 0) {
                codegen_expression(cg, node->children[0]);
                emit_op(cg, OP_POP, get_line(node));
            }
            break;
            
        case AST_STMT_PRINT:
            codegen_print(cg, node);
            break;
            
        case AST_STMT_RETURN:
            codegen_return(cg, node);
            break;
            
        case AST_STMT_DEMAND:
            codegen_demand(cg, node);
            break;
            
        case AST_EXPR_ASSIGN:
            codegen_assign(cg, node);
            break;
            
        case AST_CTRL_IF:
        case AST_CTRL_IF_ELSE:
            codegen_if(cg, node);
            break;
            
        case AST_CTRL_WHILE:
            codegen_while(cg, node);
            break;
            
        case AST_CTRL_FOR_RANGE:
            codegen_for_range(cg, node);
            break;
            
        case AST_CTRL_FOR_IN:
            codegen_for_in(cg, node);
            break;
            
        case AST_BLOCK:
            codegen_begin_scope(cg);
            codegen_block(cg, node);
            codegen_end_scope(cg);
            break;
            
        default:
            break;
    }
}
