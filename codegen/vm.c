#include "vm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

/*
 * vm.c - Stack-based Virtual Machine implementation
 */

#define GLOBALS_SIZE 101

/* Hash function for globals */
static unsigned int hash_string(const char* str) {
    unsigned int h = 0;
    while (*str) {
        h = h * 31 + (unsigned char)(*str++);
    }
    return h % GLOBALS_SIZE;
}

VM* vm_create(void) {
    VM* vm = malloc(sizeof(VM));
    vm->chunk = NULL;
    vm->ip = NULL;
    vm->stack_top = vm->stack;
    vm->frame_count = 0;
    vm->halted = 0;
    vm->error = 0;
    vm->error_message = NULL;
    
    vm->globals_size = GLOBALS_SIZE;
    vm->globals = calloc(GLOBALS_SIZE, sizeof(GlobalEntry*));
    
    return vm;
}

void vm_destroy(VM* vm) {
    if (!vm) return;
    
    /* Free globals */
    for (int i = 0; i < vm->globals_size; i++) {
        GlobalEntry* entry = vm->globals[i];
        while (entry) {
            GlobalEntry* next = entry->next;
            free(entry->name);
            value_free(entry->value);
            free(entry);
            entry = next;
        }
    }
    free(vm->globals);
    
    if (vm->error_message) {
        free(vm->error_message);
    }
    
    free(vm);
}

void vm_push(VM* vm, Value value) {
    if (vm->stack_top - vm->stack >= STACK_MAX) {
        vm_runtime_error(vm, "Stack overflow");
        return;
    }
    *vm->stack_top = value;
    vm->stack_top++;
}

Value vm_pop(VM* vm) {
    if (vm->stack_top == vm->stack) {
        vm_runtime_error(vm, "Stack underflow");
        return NULL_VAL;
    }
    vm->stack_top--;
    return *vm->stack_top;
}

Value vm_peek(VM* vm, int distance) {
    return vm->stack_top[-1 - distance];
}

void vm_set_global(VM* vm, const char* name, Value value) {
    unsigned int h = hash_string(name);
    GlobalEntry* entry = vm->globals[h];
    
    /* Look for existing entry */
    while (entry) {
        if (strcmp(entry->name, name) == 0) {
            value_free(entry->value);
            entry->value = value;
            return;
        }
        entry = entry->next;
    }
    
    /* Create new entry */
    GlobalEntry* new_entry = malloc(sizeof(GlobalEntry));
    new_entry->name = strdup(name);
    new_entry->value = value;
    new_entry->next = vm->globals[h];
    vm->globals[h] = new_entry;
}

Value* vm_get_global(VM* vm, const char* name) {
    unsigned int h = hash_string(name);
    GlobalEntry* entry = vm->globals[h];
    
    while (entry) {
        if (strcmp(entry->name, name) == 0) {
            return &entry->value;
        }
        entry = entry->next;
    }
    
    return NULL;
}

void vm_runtime_error(VM* vm, const char* format, ...) {
    vm->error = 1;
    vm->halted = 1;
    
    va_list args;
    va_start(args, format);
    
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);
    
    va_end(args);
    
    /* Get current line from chunk */
    int offset = (int)(vm->ip - vm->chunk->code - 1);
    int line = vm->chunk->lines[offset];
    
    fprintf(stderr, "Runtime error at line %d: %s\n", line, buffer);
    vm->error_message = strdup(buffer);
}

/* Read next byte from bytecode */
static uint8_t read_byte(VM* vm) {
    return *vm->ip++;
}

/* Read 16-bit value from bytecode */
static uint16_t read_short(VM* vm) {
    vm->ip += 2;
    return (uint16_t)((vm->ip[-2] << 8) | vm->ip[-1]);
}

/* Read constant from constant pool */
static Value read_constant(VM* vm) {
    return vm->chunk->constants.values[read_byte(vm)];
}

/* Binary arithmetic operation */
static void binary_op(VM* vm, OpCode op) {
    Value b = vm_pop(vm);
    Value a = vm_pop(vm);
    
    if (op == OP_ADD) {
        /* Handle string concatenation */
        if (IS_STRING(a) && IS_STRING(b)) {
            char* sa = AS_STRING(a);
            char* sb = AS_STRING(b);
            int len = strlen(sa) + strlen(sb) + 1;
            char* result = malloc(len);
            strcpy(result, sa);
            strcat(result, sb);
            vm_push(vm, STRING_VAL(result));
            return;
        }
    }
    
    /* Numeric operations */
    if (!IS_INT(a) || !IS_INT(b)) {
        vm_runtime_error(vm, "Operands must be numbers");
        return;
    }
    
    int64_t ia = AS_INT(a);
    int64_t ib = AS_INT(b);
    
    switch (op) {
        case OP_ADD: vm_push(vm, INT_VAL(ia + ib)); break;
        case OP_SUB: vm_push(vm, INT_VAL(ia - ib)); break;
        case OP_MUL: vm_push(vm, INT_VAL(ia * ib)); break;
        case OP_DIV:
            if (ib == 0) {
                vm_runtime_error(vm, "Division by zero");
                return;
            }
            vm_push(vm, INT_VAL(ia / ib));
            break;
        default: break;
    }
}

/* Comparison operation */
static void comparison_op(VM* vm, OpCode op) {
    Value b = vm_pop(vm);
    Value a = vm_pop(vm);
    
    if (op == OP_EQ) {
        vm_push(vm, BOOL_VAL(value_equals(a, b)));
        return;
    }
    if (op == OP_NEQ) {
        vm_push(vm, BOOL_VAL(!value_equals(a, b)));
        return;
    }
    
    /* Numeric comparisons */
    if (!IS_INT(a) || !IS_INT(b)) {
        vm_runtime_error(vm, "Operands must be numbers for comparison");
        return;
    }
    
    int64_t ia = AS_INT(a);
    int64_t ib = AS_INT(b);
    
    switch (op) {
        case OP_LT:  vm_push(vm, BOOL_VAL(ia < ib)); break;
        case OP_GT:  vm_push(vm, BOOL_VAL(ia > ib)); break;
        case OP_LTE: vm_push(vm, BOOL_VAL(ia <= ib)); break;
        case OP_GTE: vm_push(vm, BOOL_VAL(ia >= ib)); break;
        default: break;
    }
}

int vm_run(VM* vm, Chunk* chunk) {
    vm->chunk = chunk;
    vm->ip = chunk->code;
    vm->halted = 0;
    vm->error = 0;
    
    while (!vm->halted) {
        uint8_t instruction = read_byte(vm);
        
        switch (instruction) {
            case OP_NOP:
                break;
                
            case OP_POP:
                vm_pop(vm);
                break;
                
            case OP_DUP:
                vm_push(vm, vm_peek(vm, 0));
                break;
                
            case OP_CONST:
                vm_push(vm, read_constant(vm));
                break;
                
            case OP_NULL:
                vm_push(vm, NULL_VAL);
                break;
                
            case OP_TRUE:
                vm_push(vm, BOOL_VAL(1));
                break;
                
            case OP_FALSE:
                vm_push(vm, BOOL_VAL(0));
                break;
                
            case OP_ADD:
            case OP_SUB:
            case OP_MUL:
            case OP_DIV:
                binary_op(vm, instruction);
                break;
                
            case OP_NEG: {
                Value val = vm_pop(vm);
                if (!IS_INT(val)) {
                    vm_runtime_error(vm, "Operand must be a number");
                    break;
                }
                vm_push(vm, INT_VAL(-AS_INT(val)));
                break;
            }
                
            case OP_EQ:
            case OP_NEQ:
            case OP_LT:
            case OP_GT:
            case OP_LTE:
            case OP_GTE:
                comparison_op(vm, instruction);
                break;
                
            case OP_GET_LOCAL: {
                uint8_t slot = read_byte(vm);
                int base = vm->frame_count > 0 ? 
                    vm->frames[vm->frame_count - 1].base_slot : 0;
                vm_push(vm, vm->stack[base + slot]);
                break;
            }
                
            case OP_SET_LOCAL: {
                uint8_t slot = read_byte(vm);
                int base = vm->frame_count > 0 ? 
                    vm->frames[vm->frame_count - 1].base_slot : 0;
                vm->stack[base + slot] = vm_peek(vm, 0);
                break;
            }
                
            case OP_GET_GLOBAL: {
                Value name_val = read_constant(vm);
                if (!IS_STRING(name_val)) {
                    vm_runtime_error(vm, "Global name must be string");
                    break;
                }
                Value* val = vm_get_global(vm, AS_STRING(name_val));
                if (!val) {
                    vm_runtime_error(vm, "Undefined variable '%s'", 
                                    AS_STRING(name_val));
                    break;
                }
                vm_push(vm, *val);
                break;
            }
                
            case OP_SET_GLOBAL: {
                Value name_val = read_constant(vm);
                if (!IS_STRING(name_val)) {
                    vm_runtime_error(vm, "Global name must be string");
                    break;
                }
                vm_set_global(vm, AS_STRING(name_val), vm_peek(vm, 0));
                break;
            }
                
            case OP_JUMP: {
                uint16_t offset = read_short(vm);
                vm->ip += offset;
                break;
            }
                
            case OP_JUMP_IF_FALSE: {
                uint16_t offset = read_short(vm);
                if (!value_is_truthy(vm_peek(vm, 0))) {
                    vm->ip += offset;
                }
                break;
            }
                
            case OP_LOOP: {
                uint16_t offset = read_short(vm);
                vm->ip -= offset;
                break;
            }
                
            case OP_CALL: {
                uint8_t arg_count = read_byte(vm);
                Value callee = vm_peek(vm, arg_count);
                
                if (!IS_FUNCTION(callee)) {
                    vm_runtime_error(vm, "Can only call functions");
                    break;
                }
                
                Function* func = AS_FUNCTION(callee);
                if (arg_count != func->arity) {
                    vm_runtime_error(vm, "Expected %d arguments but got %d",
                                    func->arity, arg_count);
                    break;
                }
                
                if (vm->frame_count >= FRAMES_MAX) {
                    vm_runtime_error(vm, "Stack overflow (too many calls)");
                    break;
                }
                
                /* Save return address and set up frame */
                CallFrame* frame = &vm->frames[vm->frame_count++];
                frame->return_address = (int)(vm->ip - vm->chunk->code);
                /* base_slot points to first argument (slot 0 = first param) */
                frame->base_slot = (int)(vm->stack_top - vm->stack) - arg_count;
                
                /* Jump to function */
                vm->ip = vm->chunk->code + func->code_offset;
                break;
            }
                
            case OP_RETURN: {
                Value result = vm_pop(vm);
                
                if (vm->frame_count == 0) {
                    /* Return from top-level */
                    vm->halted = 1;
                    break;
                }
                
                CallFrame* frame = &vm->frames[--vm->frame_count];
                
                /* Pop all locals, arguments, and the function object */
                vm->stack_top = vm->stack + frame->base_slot - 1;
                
                /* Push return value */
                vm_push(vm, result);
                
                /* Jump back to caller */
                vm->ip = vm->chunk->code + frame->return_address;
                break;
            }
                
            case OP_PRINT: {
                uint8_t arg_count = read_byte(vm);
                
                /* Print all arguments (they're on stack in order) */
                Value* start = vm->stack_top - arg_count;
                for (int i = 0; i < arg_count; i++) {
                    if (i > 0) printf(" ");
                    value_print(start[i]);
                }
                printf("\n");
                
                /* Pop all arguments */
                for (int i = 0; i < arg_count; i++) {
                    vm_pop(vm);
                }
                break;
            }
                
            case OP_LIST: {
                uint8_t count = read_byte(vm);
                ValueArray* list = malloc(sizeof(ValueArray));
                value_array_init(list);
                
                /* Pop elements in reverse order */
                Value* elements = malloc(sizeof(Value) * count);
                for (int i = count - 1; i >= 0; i--) {
                    elements[i] = vm_pop(vm);
                }
                
                /* Add to list in correct order */
                for (int i = 0; i < count; i++) {
                    value_array_write(list, elements[i]);
                }
                free(elements);
                
                vm_push(vm, LIST_VAL(list));
                break;
            }
                
            case OP_INDEX: {
                Value index = vm_pop(vm);
                Value container = vm_pop(vm);
                
                if (!IS_INT(index)) {
                    vm_runtime_error(vm, "Index must be an integer");
                    break;
                }
                
                int idx = (int)AS_INT(index);
                
                if (IS_LIST(container)) {
                    ValueArray* list = AS_LIST(container);
                    if (idx < 0 || idx >= list->count) {
                        vm_runtime_error(vm, "Index %d out of bounds", idx);
                        break;
                    }
                    vm_push(vm, list->values[idx]);
                } else if (IS_STRING(container)) {
                    char* str = AS_STRING(container);
                    int len = strlen(str);
                    if (idx < 0 || idx >= len) {
                        vm_runtime_error(vm, "Index %d out of bounds", idx);
                        break;
                    }
                    char* ch = malloc(2);
                    ch[0] = str[idx];
                    ch[1] = '\0';
                    vm_push(vm, STRING_VAL(ch));
                } else {
                    vm_runtime_error(vm, "Can only index lists and strings");
                }
                break;
            }
                
            case OP_SET_INDEX: {
                Value value = vm_pop(vm);
                Value index = vm_pop(vm);
                Value container = vm_pop(vm);
                
                if (!IS_INT(index)) {
                    vm_runtime_error(vm, "Index must be an integer");
                    break;
                }
                
                if (!IS_LIST(container)) {
                    vm_runtime_error(vm, "Can only set index on lists");
                    break;
                }
                
                int idx = (int)AS_INT(index);
                ValueArray* list = AS_LIST(container);
                
                if (idx < 0 || idx >= list->count) {
                    vm_runtime_error(vm, "Index %d out of bounds", idx);
                    break;
                }
                
                list->values[idx] = value;
                break;
            }
                
            case OP_HALT:
                vm->halted = 1;
                break;
                
            default:
                vm_runtime_error(vm, "Unknown opcode %d", instruction);
                break;
        }
        
        if (vm->error) break;
    }
    
    return vm->error ? 1 : 0;
}
