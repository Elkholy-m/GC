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
    int ref_count;
    DataType kind;
    Data data;
} PythonObject;

PythonObject *new_python_object();
PythonObject *new_python_int(int value);
PythonObject *new_python_float(float value);
PythonObject *new_python_string(char *value);
PythonObject *new_python_vector(PythonObject *x, PythonObject *y,  PythonObject *z);
PythonObject *new_python_array(size_t size);
PythonObject* add_objects(PythonObject *a, PythonObject *b);
PythonObject *python_array_get(PythonObject *obj, size_t idx);
bool python_array_set(PythonObject *obj, size_t idx, PythonObject *value);
size_t get_length(PythonObject* obj);
void inc_ref_count(PythonObject* obj);
void dec_ref_count(PythonObject* obj);
void free_python_obj(PythonObject* obj);
void display_python_objects(PythonObject* obj, int level);
