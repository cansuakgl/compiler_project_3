#ifndef OPCODES_H
#define OPCODES_H

/*
 * Stack-based bytecode opcodes
 * 
 * Stack operations push/pop values. For binary ops:
 * - Pop right operand, pop left operand, push result
 */

typedef enum {
    /* Stack manipulation */
    OP_NOP,             /* No operation */
    OP_POP,             /* Pop and discard top of stack */
    OP_DUP,             /* Duplicate top of stack */
    
    /* Constants */
    OP_CONST,           /* Push constant: OP_CONST <index> */
    OP_NULL,            /* Push null */
    OP_TRUE,            /* Push true */
    OP_FALSE,           /* Push false */
    
    /* Arithmetic (pop 2, push 1) */
    OP_ADD,             /* a + b */
    OP_SUB,             /* a - b */
    OP_MUL,             /* a * b */
    OP_DIV,             /* a / b */
    OP_NEG,             /* -a (unary, pop 1 push 1) */
    
    /* Comparison (pop 2, push bool) */
    OP_EQ,              /* a == b */
    OP_NEQ,             /* a != b */
    OP_LT,              /* a < b */
    OP_GT,              /* a > b */
    OP_LTE,             /* a <= b */
    OP_GTE,             /* a >= b */
    
    /* Variables */
    OP_GET_LOCAL,       /* Push local variable: OP_GET_LOCAL <slot> */
    OP_SET_LOCAL,       /* Set local variable: OP_SET_LOCAL <slot> */
    OP_GET_GLOBAL,      /* Push global variable: OP_GET_GLOBAL <name_index> */
    OP_SET_GLOBAL,      /* Set global variable: OP_SET_GLOBAL <name_index> */
    
    /* Control flow */
    OP_JUMP,            /* Unconditional jump: OP_JUMP <offset_hi> <offset_lo> */
    OP_JUMP_IF_FALSE,   /* Jump if top is false: OP_JUMP_IF_FALSE <offset_hi> <offset_lo> */
    OP_LOOP,            /* Jump backward: OP_LOOP <offset_hi> <offset_lo> */
    
    /* Functions */
    OP_CALL,            /* Call function: OP_CALL <arg_count> */
    OP_RETURN,          /* Return from function */
    
    /* Built-ins */
    OP_PRINT,           /* Print top of stack: OP_PRINT <arg_count> */
    
    /* Lists */
    OP_LIST,            /* Create list: OP_LIST <element_count> */
    OP_INDEX,           /* Index into list/string: pop index, pop list, push result */
    OP_SET_INDEX,       /* Set list element: pop value, pop index, pop list */
    
    /* Special */
    OP_HALT,            /* Stop execution */
    
} OpCode;

/* Get human-readable name for opcode */
const char* opcode_name(OpCode op);

/* Get number of operand bytes for opcode */
int opcode_operand_bytes(OpCode op);

#endif /* OPCODES_H */
