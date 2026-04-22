#pragma once
#include "../Stack/stack.h"
#include "../Objects/python-objects.h"

typedef struct {
    Stack* frames;
    Stack* objects;
} VM;

typedef struct {
    Stack* references;
} Frame;

VM* new_vm();
void free_vm(VM* vm);

Frame* new_frame(VM* vm);
void free_frame(Frame* frame);
void stack_frame_push(VM* vm, Frame* frame);
void track_object(VM* vm, PythonObject* obj);
void frame_reference_obj(Frame* frame, PythonObject* obj);
void mark(VM* vm);
void trace(VM* vm);
void trace_blacken_objects(PythonObject* obj, Stack* grey_objects);
void mark_inside_object(PythonObject* obj, Stack* grey_objects);
void sweep(VM* vm);
void do_garpage_collection(VM* vm);
