#include "python-objects.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "python_new.h"
#include <stdbool.h>


const char* map_enum[] = {
    [INTEGER] = "INTEGER",
    [FLOAT]   = "FLOAT",
    [STRING]  = "STRING",
    [VECTOR]  = "VECTOR",
    [ARRAY]   = "ARRAY",
};

void free_python_obj_vm(PythonObject* obj) {
    if (obj == NULL) { return; }

    switch (obj->kind) {
        case INTEGER:
        case FLOAT: {
            break;
        }

        case STRING: {
            free(obj->data.v_string);
            break;
        }

        case VECTOR: {
            break;
        }

        case ARRAY: {
            free(obj->data.v_array.elements);
            break;
        }

        default:
            assert(false);
            return;
    }

    printf("[MARK && SWEEP] object kind: %s got free successfully\n", map_enum[obj->kind]);
    free(obj);
}

void free_python_obj(PythonObject* obj) {
    if (obj == NULL) { return; }

    switch (obj->kind) {
        case INTEGER:
        case FLOAT: {
            break;
        }

        case STRING: {
            free(obj->data.v_string);
            break;
        }

        case VECTOR: {
            dec_ref_count(obj->data.v_vector.x);
            dec_ref_count(obj->data.v_vector.y);
            dec_ref_count(obj->data.v_vector.z);
            break;
        }

        case ARRAY: {
            for (int i = 0; i < obj->data.v_array.size; ++i) {
                dec_ref_count(obj->data.v_array.elements[i]);
            }
            free(obj->data.v_array.elements);
            break;
        }

        default:
            assert(false);
            return;
    }

    printf("[REFERENCE COUNTING] object kind: %s got free successfully\n", map_enum[obj->kind]);
    free(obj);
}

void inc_ref_count(PythonObject* obj) {
    if (obj == NULL) { return; }
    obj->ref_count++;
}

void dec_ref_count(PythonObject* obj) {
    if (obj == NULL) { return; }

    obj->ref_count--;
    if (obj->ref_count == 0) {
        free_python_obj(obj);
    }
}

PythonObject *new_python_object(VM* vm) {
    PythonObject * obj = calloc(sizeof(PythonObject) , 1);
    if (obj == NULL) { return NULL; }

    obj->ref_count = 1;
    obj->is_marked = false;

    track_object(vm, obj);
    return obj;
}

PythonObject *new_python_int(VM* vm, int value) {
    PythonObject * obj = new_python_object(vm);
    obj->kind = INTEGER;
    obj->data.v_int = value;

    return obj;
}

PythonObject *new_python_float(VM* vm, float value) {
    PythonObject * obj = new_python_object(vm);
    obj->kind = FLOAT;
    obj->data.v_float = value;

    return obj;
}

PythonObject *new_python_string(VM* vm, char *value) {
    PythonObject * obj = new_python_object(vm)    ;
    char* str_in_heap = malloc(sizeof(char) * strlen(value) + 1);
    if (str_in_heap == NULL) {
        free(obj);
        return  NULL;
    }

    strcpy(str_in_heap, value);

    obj->kind = STRING;
    obj->data.v_string = str_in_heap;

    return obj;
}

PythonObject *new_python_vector(VM* vm, PythonObject *x, PythonObject *y,  PythonObject *z) {
    if (!x || !y || !z) { return NULL; }
    
    PythonObject *obj = new_python_object(vm);
    obj->kind = VECTOR;
    obj->data.v_vector =  (Vector) { .x = x, .y = y, .z = z };

    // INCREMENT THE REF COUNT OF VECTOR (STATIC COLLECTION)
    inc_ref_count(obj->data.v_vector.x);
    inc_ref_count(obj->data.v_vector.y);
    inc_ref_count(obj->data.v_vector.z);

    return obj;
}

PythonObject *new_python_array(VM* vm, size_t size) {
    PythonObject *obj = new_python_object(vm);    
    PythonObject **arr_elemnets = calloc(size, sizeof(PythonObject*));
    if (!arr_elemnets) {
        free(obj);
        return NULL;
    }

    obj->kind = ARRAY;
    obj->data.v_array = (Array) { 
        .size = size,
        .elements = arr_elemnets
    };

    return obj;
}

bool python_array_set(PythonObject *obj, size_t idx, PythonObject *value) {
    if (!obj || !value) { return false; }
    if (obj->kind != ARRAY ) { return false; }
    if (idx >= obj->data.v_array.size) { return false; }

    // DECREMENT THE PREVIOUS OBJECT
    if (python_array_get(obj, idx)) {
        dec_ref_count(obj->data.v_array.elements[idx]);
    }

    // INCREMENT THE NEW OBJECT
    inc_ref_count(value);
    obj->data.v_array.elements[idx] = value;

    return true;
}

PythonObject *python_array_get(PythonObject *obj, size_t idx) {
    if (!obj) { return NULL; }
    if (obj->kind != ARRAY || idx >= obj->data.v_array.size) { return NULL; }

    return obj->data.v_array.elements[idx];
}

size_t get_length(PythonObject* obj) {
    if (obj == NULL) {
        return -1;
    }

    switch (obj->kind) {
        case INTEGER: 
        case FLOAT: 
            return 1;
        case STRING: 
            return strlen(obj->data.v_string);
        case VECTOR: 
            return 3;
        case ARRAY:  {
            return obj->data.v_array.size;
        }
        default: 
            return -1;
        break;
    }
}

void display_python_objects(PythonObject* obj, int level) {
    if (obj == NULL) { return; }

    for (int i = 0; i < level; i++) {
        printf("\t");
    }

    switch (obj->kind) {
        case INTEGER: {
            printf("Object Kind = %s, Object Value = %d\n", map_enum[obj->kind], obj->data.v_int);
            break;
        }

        case FLOAT: {
            printf("Object Kind = %s, Object Value = %.2lf\n", map_enum[obj->kind], obj->data.v_float);
            break;
        }

        case STRING: {
            printf("Object Kind = %s, Object Value = %s\n", map_enum[obj->kind], obj->data.v_string);
            break;
        }

        case VECTOR: {
            printf("Object Kind = %s, Object Value : \n", map_enum[obj->kind]);
            display_python_objects(obj->data.v_vector.x, level + 1);
            display_python_objects(obj->data.v_vector.y, level + 1);
            display_python_objects(obj->data.v_vector.z, level + 1);
            break;
        }

        case ARRAY: {
            printf("Object Kind = %s, Object Value : \n", map_enum[obj->kind]);
            for (int i = 0; i < obj->data.v_array.size; i++) {
                display_python_objects(obj->data.v_array.elements[i], level + 1);
            }
        }
    }
}


PythonObject* add_objects(VM* vm, PythonObject *a, PythonObject *b) {
    if (!a || !b) { return NULL; }

    switch (a->kind) {
        case INTEGER: {
            switch (b->kind) {
                case INTEGER: {
                    return new_python_int(vm, a->data.v_int + b->data.v_int);
                }
                case FLOAT: {
                    return new_python_float(vm, (float) a->data.v_int + b->data.v_float);
                }
                default: {
                    return NULL;
                }
            }
        }

        case FLOAT: {
            switch (b->kind) {
                case FLOAT: {
                    return new_python_float(vm, a->data.v_float + b->data.v_float);
                }
                default: {
                    return add_objects(vm, b, a);
                }
            }
        }

        case STRING: {
            switch (b->kind) {
                case STRING: {
                    size_t total_length = strlen(a->data.v_string) + strlen(b->data.v_string) + 1;
                    char *dest_str = calloc(sizeof(char) , total_length);
                    strcat(dest_str, a->data.v_string);
                    strcat(dest_str, b->data.v_string);

                    PythonObject* obj = new_python_string(vm, dest_str);
                    free(dest_str);
                    return obj;
                }
                default: {
                    return NULL;
                }
            }
        }

        case VECTOR: {
            switch (b->kind) {
                case VECTOR: {
                    return new_python_vector(vm,
                        add_objects(vm, a->data.v_vector.x, b->data.v_vector.x),
                        add_objects(vm, a->data.v_vector.y, b->data.v_vector.y),
                        add_objects(vm, a->data.v_vector.z, b->data.v_vector.z)
                    );
                }
                default: {
                    return NULL;
                }
            }
        }

        case ARRAY: {
            switch (b->kind) {
                case ARRAY: {
                    size_t a_size = a->data.v_array.size;
                    size_t b_size = b->data.v_array.size;
                    size_t total_array_len = a_size + b_size;
                    PythonObject* obj = new_python_array(vm, total_array_len);
                    for (int i = 0; i < a_size; i++) {
                        python_array_set(obj, i, python_array_get(a, i));
                    }

                    for (int j = 0; j < b_size; j++) {
                        python_array_set(obj, j + a_size, python_array_get(b, j));
                    }

                    return obj;
                }

                default: {
                    return NULL;
                }
            }
        }

        default: {
            return NULL;
        }
    }
}
