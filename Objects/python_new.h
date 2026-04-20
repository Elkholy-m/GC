#pragma once
#include "python-objects.h"
#include "../VM/vm.h"

PythonObject *new_python_object(VM* vm);
PythonObject *new_python_int(VM* vm, int value);
PythonObject *new_python_float(VM* vm, float value);
PythonObject *new_python_string(VM* vm, char *value);
PythonObject *new_python_vector(VM* vm, PythonObject *x, PythonObject *y,  PythonObject *z);
PythonObject *new_python_array(VM* vm, size_t size);
PythonObject* add_objects(VM* vm, PythonObject *a, PythonObject *b);
PythonObject *python_array_get(PythonObject *obj, size_t idx);
bool python_array_set(PythonObject *obj, size_t idx, PythonObject *value);
size_t get_length(PythonObject* obj);
void inc_ref_count(PythonObject* obj);
void dec_ref_count(PythonObject* obj);
void free_python_obj(PythonObject* obj);
void free_python_obj_vm(PythonObject* obj);
void display_python_objects(PythonObject* obj, int level);
