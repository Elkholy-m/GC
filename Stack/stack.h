#pragma once
#include <stdio.h>

typedef struct {
    int size;
    int capacity;
    void **data;
} Stack;

Stack *new_stack(size_t capacity);
void free_stack(Stack *s);
void *stack_pop(Stack *s);
void stack_push(Stack *s, void* element);
void display_stack(Stack *s);
void stack_remove_nulls(Stack *s);
