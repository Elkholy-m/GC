#include "Objects/python_new.h"
#include "VM/vm.h"
#include <stdio.h>

int main() {
    VM* vm = new_vm();
    Frame* frame = new_frame(vm);

    PythonObject* python_int_1 = new_python_int(vm, 42);
    PythonObject* python_float_1 = new_python_float(vm, 25.49);
    PythonObject* python_string_1 = new_python_string(vm, "Mahmoud");

    PythonObject* python_int_2 = new_python_int(vm, 34);
    PythonObject* python_float_2 = new_python_float(vm, 392.49);
    PythonObject* python_string_2 = new_python_string(vm, " Elkholy");

    PythonObject* python_vector_1 = new_python_vector(vm, python_int_1, python_float_1, python_string_1);
    PythonObject* python_vector_2 = new_python_vector(vm, python_int_2, python_float_2, python_string_2);
    PythonObject* python_array_1 = new_python_array(vm, 4);
    PythonObject* python_array_2 = new_python_array(vm, 4);

    track_object(vm, python_int_1);
    track_object(vm, python_int_2);
    track_object(vm, python_float_1);
    track_object(vm, python_float_2);
    track_object(vm, python_string_1);
    track_object(vm, python_string_2);
    track_object(vm, python_vector_1);
    track_object(vm, python_vector_2);
    track_object(vm, python_array_1);
    track_object(vm, python_array_2);

    frame_reference_obj(frame, python_int_1);
    frame_reference_obj(frame, python_int_2);
    frame_reference_obj(frame, python_float_1);
    frame_reference_obj(frame, python_float_2);
    frame_reference_obj(frame, python_string_1);
    frame_reference_obj(frame, python_string_2);
    frame_reference_obj(frame, python_vector_1);
    frame_reference_obj(frame, python_vector_2);
    frame_reference_obj(frame, python_array_1);
    frame_reference_obj(frame, python_array_2);

    python_array_set(python_array_1, 0, python_int_1);
    python_array_set(python_array_1, 1, python_float_1);
    python_array_set(python_array_1, 2, python_string_1);
    python_array_set(python_array_1, 3, python_vector_1);

    python_array_set(python_array_2, 0, python_int_2);
    python_array_set(python_array_2, 1, python_float_2);
    python_array_set(python_array_2, 2, python_string_2);
    python_array_set(python_array_2, 3, python_vector_2);

    // THIS WILL CAUSE A CYCLE THAT RC GC CAN'T HANDLE IT
    // python_array_set(python_array_2, 2, python_array_1);
    // python_array_set(python_array_1, 2, python_array_2);

    PythonObject* result = add_objects(vm, python_array_1, python_array_2);
    track_object(vm, result);
    frame_reference_obj(frame, result);

    DISPLAY_OBJECT(python_int_1);
    DISPLAY_OBJECT(python_int_2);
    DISPLAY_OBJECT(python_float_1);
    DISPLAY_OBJECT(python_float_2);
    DISPLAY_OBJECT(python_string_1);
    DISPLAY_OBJECT(python_string_2);
    DISPLAY_OBJECT(python_vector_1);
    DISPLAY_OBJECT(python_vector_2);
    DISPLAY_OBJECT(python_array_1);
    DISPLAY_OBJECT(python_array_2);
    DISPLAY_OBJECT(result);
    printf("\n");

    /* THIS IS THE LOGIC IF YOU WANT TO FREE WITH MARK AND SWEEP */

    do_garpage_collection(vm);

    /* THIS IS THE LOGIC IF YOU WANT TO FREE WITH REFERNCE COUNTING */

    // dec_ref_count(python_array_1);
    // dec_ref_count(python_array_2);
    // dec_ref_count(python_vector_1);
    // dec_ref_count(python_vector_2);
    // dec_ref_count(python_string_1);
    // dec_ref_count(python_string_2);
    // dec_ref_count(python_float_1);
    // dec_ref_count(python_float_2);
    // dec_ref_count(python_int_1);
    // dec_ref_count(python_int_2);
    // dec_ref_count(result);

    return 0;
}


