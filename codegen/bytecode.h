#ifndef BYTECODE_H
#define BYTECODE_H

#include "opcodes.h"
#include "value.h"
#include <stdint.h>

/*
 * Bytecode chunk - contains code and constants
 */

typedef struct {
    uint8_t* code;          /* Bytecode array */
    int count;              /* Number of bytes */
    int capacity;           /* Allocated capacity */
    
    int* lines;             /* Source line for each byte (for errors) */
    
    ValueArray constants;   /* Constant pool */
} Chunk;

/* Chunk lifecycle */
void chunk_init(Chunk* chunk);
void chunk_free(Chunk* chunk);

/* Write bytecode */
void chunk_write(Chunk* chunk, uint8_t byte, int line);
void chunk_write_op(Chunk* chunk, OpCode op, int line);

/* Add constant, returns index */
int chunk_add_constant(Chunk* chunk, Value value);

/* Patch jump offsets (for control flow) */
void chunk_patch_jump(Chunk* chunk, int offset);

/* Get current code offset */
int chunk_current_offset(Chunk* chunk);

/* Disassemble for debugging (compact format) */
void chunk_disassemble(Chunk* chunk, const char* name);
int chunk_disassemble_instruction(Chunk* chunk, int offset);

/* Text-based assembly output (readable format) */
void chunk_disassemble_asm(Chunk* chunk, const char* name);

#endif /* BYTECODE_H */
