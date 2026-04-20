#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void stack_remove_nulls(Stack *s) {
    if (s == NULL) { return; }

    size_t new_count = 0;
    for (size_t i = 0; i < s->size; i++) {
        if (s->data[i] != NULL) {
            s->data[new_count++] = s->data[i];
        }
    }

    s->size = new_count;
}

Stack *new_stack(size_t capacity) {
    Stack *stack = malloc(sizeof(Stack));
    if (stack == NULL) { return NULL; }

    stack->capacity = capacity;
    stack->size = 0;
    stack->data = malloc(sizeof(void*) * capacity);

    if (stack->data == NULL) {
        free(stack);
        return NULL;
    }

    return stack;
}

void *stack_pop(Stack *s) {
    if (s == NULL || s->size <= 0) { return NULL; }

    s->size--;
    return s->data[s->size];
}

void stack_push(Stack *s, void* element) {
    if (s == NULL) { return; }

    if (s->capacity <= s->size) {
        s->capacity *= 2;
        void** new_data = realloc(s->data, sizeof(void*) * s->capacity);
        if (new_data == NULL) {
            s->capacity /= 2;
            exit(1);
        } 

        s->data = new_data;
    }

    s->data[s->size] = element;
    s->size++;
}
void display_stack(Stack *s) {
    for (int i = 0; i < s->size; i++) {
        printf("%d\n", *(int*)s->data[i]);
    }
}

void free_stack(Stack *s) {
    if (s == NULL) { return; }

    if (s->data) { free(s->data); }
    free(s);
}
