#include "python-objects.h"

int main() {
    PythonObject* python_int_1 = new_python_int(42);
    PythonObject* python_float_1 = new_python_float(25.49);
    PythonObject* python_string_1 = new_python_string("Mahmoud");

    PythonObject* python_int_2 = new_python_int(34);
    PythonObject* python_float_2 = new_python_float(392.49);
    PythonObject* python_string_2 = new_python_string(" Elkholy");

    PythonObject* python_vector_1 = new_python_vector(python_int_1, python_float_1, python_string_1);
    PythonObject* python_vector_2 = new_python_vector(python_int_2, python_float_2, python_string_2);
    PythonObject* python_array_1 = new_python_array(2);
    PythonObject* python_array_2 = new_python_array(2);

    python_array_set(python_array_1, 0, python_int_1);
    python_array_set(python_array_1, 1, python_float_1);
    python_array_set(python_array_2, 0, python_string_1);
    python_array_set(python_array_2, 1, python_vector_1);

    PythonObject* result = add_objects(python_vector_1, python_vector_2);

    // DISPLAY_OBJECT(python_float_1);
    // DISPLAY_OBJECT(python_string_1);
    // DISPLAY_OBJECT(python_vector_1);
    // DISPLAY_OBJECT(python_array_1);
    DISPLAY_OBJECT(result);

    dec_ref_count(python_array_1);
    dec_ref_count(python_array_2);
    dec_ref_count(python_vector_1);
    dec_ref_count(python_vector_2);
    dec_ref_count(python_string_1);
    dec_ref_count(python_string_2);
    dec_ref_count(python_float_1);
    dec_ref_count(python_float_2);
    dec_ref_count(python_int_1);
    dec_ref_count(python_int_2);

    return 0;
}


