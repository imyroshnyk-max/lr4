#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
static void print_array(const int *array, size_t size) {
    printf("\nВміст масиву в купі:\n");
    for (size_t i = 0; i < size; i++) {
        printf("  heap_array[%zu] = %-5d (адреса елемента: %p)\n",
               i, array[i], (const void *)&array[i]);
    }
}

int main(void) {
    SetConsoleOutputCP(65001);
    int stack_var = 100;
    size_t size = 3;
    size_t new_size = 5;

   
    int *heap_array = calloc(size, sizeof *heap_array);
    if (heap_array == NULL) {
        perror("calloc");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < size; i++) {
        heap_array[i] = (int)(i + 1) * 10;
    }

    printf("=== 1. Дослідження адрес (Stack vs Heap) ===\n");
    printf("[STACK] Адреса змінної stack_var:     %p\n", (void *)&stack_var);
    printf("[STACK] Адреса вказівника heap_array: %p\n", (void *)&heap_array);
    printf("[HEAP]  Адреса динамічного масиву:    %p\n", (void *)heap_array);
    print_array(heap_array, size);

   
    int *tmp = realloc(heap_array, new_size * sizeof *heap_array);
    if (tmp == NULL) {
        perror("realloc");
        free(heap_array);
        return EXIT_FAILURE;
    }
    heap_array = tmp;

    for (size_t i = size; i < new_size; i++) {
        heap_array[i] = (int)(i + 1) * 10;
    }
    size = new_size;

    printf("\n=== 2. Стан масиву після realloc ===\n");
    printf("[HEAP]  Адреса масиву після realloc:  %p\n", (void *)heap_array);
    print_array(heap_array, size);

    free(heap_array);
    heap_array = NULL;
    printf("\nПам'ять звільнено.\n");

    return EXIT_SUCCESS;
}