#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

int main() {
    Stack* stack_of_int = new_stack(10);
    int int_1 = 10;
    int int_2 = 20;
    int int_3 = 30;
    int int_4 = 40;
    int int_5 = 50;

    stack_push(stack_of_int, (void *)&int_1);
    stack_push(stack_of_int, (void *)&int_2);
    stack_push(stack_of_int, (void *)&int_3);
    stack_push(stack_of_int, (void *)&int_4);
    stack_push(stack_of_int, (void *)&int_5);

    while (stack_of_int->size > 0) {
        void* element = stack_pop(stack_of_int);
        printf("%d\n", *(int*)element);
    }


    free_stack(stack_of_int);
    return 0;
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
