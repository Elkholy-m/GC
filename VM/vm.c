#include <assert.h>
#include <stdlib.h>
#include "vm.h"
#include "../Objects/python_new.h"


void do_garpage_collection(VM* vm) {
    mark(vm);
    trace(vm);
    sweep(vm);
}

void sweep(VM* vm) {
    if (!vm) { return; }

    for (int i = 0; i < vm->objects->size; i++) {
        PythonObject* obj = vm->objects->data[i];
        if (obj->is_marked) {
            obj->is_marked = false;
        } else {
            free_python_obj(obj);

            // ENSURE THE POINTER NOT POIT TO DATA THAT IS GOT FREED;
            vm->objects->data[i] = NULL;
        }
    }

    stack_remove_nulls(vm->objects);
}

void trace(VM* vm) {
    if (vm == NULL) { return; }

    Stack* grey_objects = new_stack(8);
    if (grey_objects == NULL) {
        return;
    }

    for (int i = 0; i < vm->objects->size; ++i) {
        PythonObject* obj = vm->objects->data[i];
        stack_push(grey_objects, (void *)obj);
    }

    while (grey_objects->size > 0) {
        PythonObject* obj = stack_pop(grey_objects);
        trace_blacken_objects(obj, grey_objects);
    }

    free_stack(grey_objects);
}

void trace_blacken_objects(PythonObject* obj, Stack* grey_objects) {
    if (obj == NULL) { return; }

    switch (obj->kind) {
        case INTEGER: 
        case FLOAT:
        case STRING: {
            return;
        }

        case VECTOR: {
            mark_inside_object(obj->data.v_vector.x, grey_objects);
            mark_inside_object(obj->data.v_vector.y, grey_objects);
            mark_inside_object(obj->data.v_vector.z, grey_objects);
            break;
        }

        case ARRAY: {
            for (int i = 0; i < obj->data.v_array.size; i++) {
                mark_inside_object(obj->data.v_array.elements[i], grey_objects);
            }
            break;
        }

        default: {
            assert(false);
            return;
        }
    }
}

void mark_inside_object(PythonObject* obj, Stack* grey_objects) {
    if (obj == NULL || obj->is_marked == true) {
        return; 
    } else {
        obj->is_marked = true;
        stack_push(grey_objects, (void *)obj);
    }
}

void mark(VM* vm) {
    if (vm == NULL) { return; }

    // ITERATE OVER ALL THE FRAMES TO MARK OBJECTS
    for (int i = 0; i < vm->frames->size; i++) {
        Frame* frame = vm->frames->data[i];

        // THIS IS MARK THE ROOT OBJECT IN A SPECIFIC FRAME
        for (int j = 0; j < frame->references->size; j++) {
            PythonObject* obj = frame->references->data[j];
            obj->is_marked = true;
        }
    }
}

void frame_reference_obj(Frame* frame, PythonObject* obj) {
    if (!frame || !obj) { return; }

    stack_push(frame->references, (void *) obj);
    return;
};

void track_object(VM* vm, PythonObject* obj) {
    if (!vm || !obj) { return; }

    stack_push(vm->objects, (void *)obj);
    return;
}

Frame* new_frame(VM* vm) {
    if (vm == NULL) { return NULL; }

    Frame* frame = malloc(sizeof(Frame));
    if (frame == NULL) { return NULL; }

    frame->references = new_stack(8);
    if (!frame->references) {
        free(frame);
        return NULL;
    }

    stack_frame_push(vm, frame);
    return frame;
}

void free_frame(Frame* frame) {
    if (!frame) { return; }

    if (frame->references) {
        free_stack(frame->references);
    }

    free(frame);
    return;
}

void stack_frame_push(VM* vm, Frame* frame) {
    if (!vm || !frame) { return; }

    stack_push(vm->frames, (void *)frame);
    return;
}

VM* new_vm() {
    VM* vm = malloc(sizeof(VM));
    if (vm == NULL) { return NULL; }

    vm->frames = new_stack(8);
    if (vm->frames == NULL) { 
        free(vm);
        return NULL; 
    }

    vm->objects = new_stack(8);
    if (vm->objects == NULL) { 
        free(vm);
        return NULL; 
    }

    return vm;
}

void free_vm(VM *vm) {
    if (vm == NULL) { return; }

    if (vm->frames) {
        for (int i = 0; i < vm->frames->size; i++) {
            Frame* frame = stack_pop(vm->frames);
            free_frame(frame);
        }
        free_stack(vm->frames);
    }

    if (vm->objects) {
        for (int i = 0; i < vm->objects->size; i++) {
            PythonObject* obj = stack_pop(vm->objects);
            free_python_obj_vm(obj);
        }
        free_stack(vm->objects);
    }

    free(vm);
    return;
}
