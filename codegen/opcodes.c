#include "opcodes.h"

const char* opcode_name(OpCode op) {
    switch (op) {
        case OP_NOP:            return "NOP";
        case OP_POP:            return "POP";
        case OP_DUP:            return "DUP";
        case OP_CONST:          return "CONST";
        case OP_NULL:           return "NULL";
        case OP_TRUE:           return "TRUE";
        case OP_FALSE:          return "FALSE";
        case OP_ADD:            return "ADD";
        case OP_SUB:            return "SUB";
        case OP_MUL:            return "MUL";
        case OP_DIV:            return "DIV";
        case OP_NEG:            return "NEG";
        case OP_EQ:             return "EQ";
        case OP_NEQ:            return "NEQ";
        case OP_LT:             return "LT";
        case OP_GT:             return "GT";
        case OP_LTE:            return "LTE";
        case OP_GTE:            return "GTE";
        case OP_GET_LOCAL:      return "GET_LOCAL";
        case OP_SET_LOCAL:      return "SET_LOCAL";
        case OP_GET_GLOBAL:     return "GET_GLOBAL";
        case OP_SET_GLOBAL:     return "SET_GLOBAL";
        case OP_JUMP:           return "JUMP";
        case OP_JUMP_IF_FALSE:  return "JUMP_IF_FALSE";
        case OP_LOOP:           return "LOOP";
        case OP_CALL:           return "CALL";
        case OP_RETURN:         return "RETURN";
        case OP_PRINT:          return "PRINT";
        case OP_LIST:           return "LIST";
        case OP_INDEX:          return "INDEX";
        case OP_SET_INDEX:      return "SET_INDEX";
        case OP_HALT:           return "HALT";
        default:                return "UNKNOWN";
    }
}

int opcode_operand_bytes(OpCode op) {
    switch (op) {
        case OP_CONST:
        case OP_GET_LOCAL:
        case OP_SET_LOCAL:
        case OP_GET_GLOBAL:
        case OP_SET_GLOBAL:
        case OP_CALL:
        case OP_PRINT:
        case OP_LIST:
            return 1;  /* Single byte operand */
            
        case OP_JUMP:
        case OP_JUMP_IF_FALSE:
        case OP_LOOP:
            return 2;  /* Two byte offset */
            
        default:
            return 0;  /* No operands */
    }
}
