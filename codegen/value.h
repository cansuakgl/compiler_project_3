#ifndef VALUE_H
#define VALUE_H

#include <stdint.h>

/*
 * Runtime value representation
 * Uses tagged union for dynamic typing
 */

typedef enum {
    VAL_NULL,
    VAL_BOOL,
    VAL_INT,
    VAL_STRING,
    VAL_LIST,
    VAL_FUNCTION,
} ValueType;

/* Forward declaration for list */
typedef struct ValueArray ValueArray;

/* Function object */
typedef struct {
    char* name;
    int arity;              /* Number of parameters */
    int code_offset;        /* Offset into bytecode where function starts */
} Function;

/* Runtime value */
typedef struct {
    ValueType type;
    union {
        int boolean;
        int64_t integer;
        char* string;
        ValueArray* list;
        Function* function;
    } as;
} Value;

/* Array of values (used for constants and lists) */
struct ValueArray {
    Value* values;
    int count;
    int capacity;
};

/* Value constructors */
#define NULL_VAL        ((Value){VAL_NULL, {.integer = 0}})
#define BOOL_VAL(b)     ((Value){VAL_BOOL, {.boolean = (b)}})
#define INT_VAL(n)      ((Value){VAL_INT, {.integer = (n)}})
#define STRING_VAL(s)   ((Value){VAL_STRING, {.string = (s)}})
#define LIST_VAL(l)     ((Value){VAL_LIST, {.list = (l)}})
#define FUNC_VAL(f)     ((Value){VAL_FUNCTION, {.function = (f)}})

/* Value type checks */
#define IS_NULL(v)      ((v).type == VAL_NULL)
#define IS_BOOL(v)      ((v).type == VAL_BOOL)
#define IS_INT(v)       ((v).type == VAL_INT)
#define IS_STRING(v)    ((v).type == VAL_STRING)
#define IS_LIST(v)      ((v).type == VAL_LIST)
#define IS_FUNCTION(v)  ((v).type == VAL_FUNCTION)

/* Value accessors */
#define AS_BOOL(v)      ((v).as.boolean)
#define AS_INT(v)       ((v).as.integer)
#define AS_STRING(v)    ((v).as.string)
#define AS_LIST(v)      ((v).as.list)
#define AS_FUNCTION(v)  ((v).as.function)

/* Value array operations */
void value_array_init(ValueArray* array);
void value_array_write(ValueArray* array, Value value);
void value_array_free(ValueArray* array);

/* Value utilities */
void value_print(Value value);
const char* value_type_name(ValueType type);
int value_is_truthy(Value value);
int value_equals(Value a, Value b);
Value value_copy(Value value);
void value_free(Value value);

#endif /* VALUE_H */
