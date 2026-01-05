#include "value.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void value_array_init(ValueArray* array) {
    array->values = NULL;
    array->count = 0;
    array->capacity = 0;
}

void value_array_write(ValueArray* array, Value value) {
    if (array->capacity < array->count + 1) {
        int old_capacity = array->capacity;
        array->capacity = old_capacity < 8 ? 8 : old_capacity * 2;
        array->values = realloc(array->values, sizeof(Value) * array->capacity);
    }
    array->values[array->count] = value;
    array->count++;
}

void value_array_free(ValueArray* array) {
    for (int i = 0; i < array->count; i++) {
        value_free(array->values[i]);
    }
    free(array->values);
    value_array_init(array);
}

void value_print(Value value) {
    switch (value.type) {
        case VAL_NULL:
            printf("null");
            break;
        case VAL_BOOL:
            printf("%s", AS_BOOL(value) ? "true" : "false");
            break;
        case VAL_INT:
            printf("%lld", (long long)AS_INT(value));
            break;
        case VAL_STRING:
            printf("%s", AS_STRING(value));
            break;
        case VAL_LIST: {
            printf("[");
            ValueArray* list = AS_LIST(value);
            for (int i = 0; i < list->count; i++) {
                if (i > 0) printf(", ");
                value_print(list->values[i]);
            }
            printf("]");
            break;
        }
        case VAL_FUNCTION:
            printf("<fn %s>", AS_FUNCTION(value)->name);
            break;
    }
}

const char* value_type_name(ValueType type) {
    switch (type) {
        case VAL_NULL:      return "null";
        case VAL_BOOL:      return "bool";
        case VAL_INT:       return "int";
        case VAL_STRING:    return "string";
        case VAL_LIST:      return "list";
        case VAL_FUNCTION:  return "function";
        default:            return "unknown";
    }
}

int value_is_truthy(Value value) {
    switch (value.type) {
        case VAL_NULL:      return 0;
        case VAL_BOOL:      return AS_BOOL(value);
        case VAL_INT:       return AS_INT(value) != 0;
        case VAL_STRING:    return AS_STRING(value)[0] != '\0';
        case VAL_LIST:      return AS_LIST(value)->count > 0;
        case VAL_FUNCTION:  return 1;
        default:            return 0;
    }
}

int value_equals(Value a, Value b) {
    if (a.type != b.type) return 0;
    
    switch (a.type) {
        case VAL_NULL:      return 1;
        case VAL_BOOL:      return AS_BOOL(a) == AS_BOOL(b);
        case VAL_INT:       return AS_INT(a) == AS_INT(b);
        case VAL_STRING:    return strcmp(AS_STRING(a), AS_STRING(b)) == 0;
        case VAL_LIST: {
            ValueArray* la = AS_LIST(a);
            ValueArray* lb = AS_LIST(b);
            if (la->count != lb->count) return 0;
            for (int i = 0; i < la->count; i++) {
                if (!value_equals(la->values[i], lb->values[i])) return 0;
            }
            return 1;
        }
        case VAL_FUNCTION:  return AS_FUNCTION(a) == AS_FUNCTION(b);
        default:            return 0;
    }
}

Value value_copy(Value value) {
    switch (value.type) {
        case VAL_STRING: {
            char* copy = strdup(AS_STRING(value));
            return STRING_VAL(copy);
        }
        case VAL_LIST: {
            ValueArray* old = AS_LIST(value);
            ValueArray* new = malloc(sizeof(ValueArray));
            value_array_init(new);
            for (int i = 0; i < old->count; i++) {
                value_array_write(new, value_copy(old->values[i]));
            }
            return LIST_VAL(new);
        }
        default:
            return value;  /* Primitives are copied by value */
    }
}

void value_free(Value value) {
    switch (value.type) {
        case VAL_STRING:
            free(AS_STRING(value));
            break;
        case VAL_LIST:
            value_array_free(AS_LIST(value));
            free(AS_LIST(value));
            break;
        case VAL_FUNCTION:
            free(AS_FUNCTION(value)->name);
            free(AS_FUNCTION(value));
            break;
        default:
            break;
    }
}
