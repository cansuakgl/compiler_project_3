#ifndef VM_H
#define VM_H

#include "bytecode.h"
#include "value.h"

/*
 * Stack-based Virtual Machine
 */

#define STACK_MAX 256
#define FRAMES_MAX 64

/* Call frame for function calls */
typedef struct {
    int return_address;     /* Where to return after call */
    int base_slot;          /* First slot of this frame's locals */
} CallFrame;

/* Global variable entry */
typedef struct GlobalEntry {
    char* name;
    Value value;
    struct GlobalEntry* next;
} GlobalEntry;

/* Virtual Machine state */
typedef struct {
    Chunk* chunk;
    uint8_t* ip;            /* Instruction pointer */
    
    Value stack[STACK_MAX];
    Value* stack_top;
    
    CallFrame frames[FRAMES_MAX];
    int frame_count;
    
    GlobalEntry** globals;  /* Hash table of globals */
    int globals_size;
    
    int halted;
    int error;
    char* error_message;
} VM;

/* VM lifecycle */
VM* vm_create(void);
void vm_destroy(VM* vm);

/* Execution */
int vm_run(VM* vm, Chunk* chunk);

/* Stack operations */
void vm_push(VM* vm, Value value);
Value vm_pop(VM* vm);
Value vm_peek(VM* vm, int distance);

/* Global variables */
void vm_set_global(VM* vm, const char* name, Value value);
Value* vm_get_global(VM* vm, const char* name);

/* Error handling */
void vm_runtime_error(VM* vm, const char* format, ...);

#endif /* VM_H */
