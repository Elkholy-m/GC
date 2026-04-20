#pragma once
#include <stdlib.h>
#include <stdbool.h>

#define DISPLAY_OBJECT(obj) display_python_objects(obj, 0);

typedef struct python_object PythonObject;

typedef struct {
    PythonObject *x;
    PythonObject *y;
    PythonObject *z;
} Vector;

typedef struct {
    size_t size;
    PythonObject **elements;
} Array;

typedef enum {
    INTEGER,
    FLOAT,
    STRING,
    VECTOR,
    ARRAY,
} DataType;


typedef union {
    int v_int;
    float v_float;
    char *v_string;
    Vector v_vector;
    Array v_array;
} Data;

typedef struct python_object{
    bool is_marked;
    int ref_count;
    DataType kind;
    Data data;
} PythonObject;
