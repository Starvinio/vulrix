#include "value.h"
#include "bytecode.h"

void value_array_init(ValueArray *array) {
	array->length = 0;
	array->capacity = 0;
	array->data = NULL;
}

void value_array_write(ValueArray *array, Value value) {
    if (array->length + 1 > array->capacity) {
        size_t old_capacity = array->capacity;
        array->capacity = GROW_CAPACITY(array->capacity);

        array->data = GROW_ARRAY(Value, array->data, old_capacity, array->capacity);
    }

    array->data[array->length++] = value;
    return;
}

void value_array_free(ValueArray *array) {
    FREE_ARRAY(uint8_t, array->data, array->capacity);
    value_array_init(array);
}

size_t value_array_add(ValueArray *array, Value value) {
	value_array_write(array, value);
	return (array->length)-1;
}
