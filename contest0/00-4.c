#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>

static const int N_MIN = 2;
static const int N_MAX = 100000;
static const unsigned long ELEMENT_MIN = 1L;
static const unsigned long ELEMENT_MAX = 1000000000L;

typedef enum {
    SUCCESSFUL_INPUT,
    INPUT_ERROR,
    INVALID_VALUE
} input_outcome;

static input_outcome input_data(int* N_ptr, unsigned long** array_ptr);
static void print_input_error(input_outcome error);
static int find_min_index(const unsigned long* array, int count);
static int find_max_index(const unsigned long* array, int count);
static void swap_two_elements(unsigned long* array, int idx1, int idx2);
static void print_result_array(const unsigned long* array, int count);

int main(void) {
    int N = 0;
    unsigned long* array = NULL;
    const input_outcome outcome = input_data(&N, &array);
    if (outcome != SUCCESSFUL_INPUT) {
        print_input_error(outcome);
        return 1;
    }
    const int min_idx = find_min_index(array, N);
    const int max_idx = find_max_index(array, N);
    const int delta = abs(min_idx-max_idx)+1;
    const int start = (min_idx < max_idx ? min_idx : max_idx);
    for (int i = 0; i < delta/2; i++) {
        // indices: 0  1  2  3  4  5  6  7
        // initial: 2  2 99  2  3  4  1  2
        // result:  2  2  1  4  3  2 99  2
        swap_two_elements(array, start+i, start+delta-i-1);
    }

    print_result_array(array, N);
    free(array);
}

static input_outcome input_data(int* N_ptr, unsigned long** array_ptr) {
    if (scanf("%d", N_ptr) != 1) {
        return INPUT_ERROR;
    }
    if (*N_ptr < N_MIN || *N_ptr > N_MAX) {
        return INVALID_VALUE;
    }
    *array_ptr = (unsigned long*)calloc((size_t)*N_ptr, sizeof(unsigned long));
    for (int i = 0; i < *N_ptr; i++) {
        if (scanf("%lu", &(*array_ptr)[i]) != 1) {
            return INPUT_ERROR;
            free(*array_ptr);
        }
        if ((*array_ptr)[i] < ELEMENT_MIN || (*array_ptr)[i] > ELEMENT_MAX) {
            return INVALID_VALUE;
            free(*array_ptr);
        }
    }
    return SUCCESSFUL_INPUT;
}

static void print_input_error(const input_outcome error) {
    switch (error) {
        case INPUT_ERROR:
            printf("Input error!\n");
            break;
        case INVALID_VALUE:
            printf("Invalid value entered!\n");
            break;
        default:
            printf("Unknown error during input!\n");
            break;
    }
}

static int find_min_index(const unsigned long* array, const int count) {
    int current_min_index = 0;
    for (int i = 0; i < count; i++) {
        if (array[current_min_index] > array[i]) {
            current_min_index = i;
        }
    }
    return current_min_index;
}

static int find_max_index(const unsigned long* array, const int count) {
    int current_max_index = 0;
    for (int i = 0; i < count; i++) {
        if (array[current_max_index] < array[i]) {
            current_max_index = i;
        }
    }
    return current_max_index;
}

static void swap_two_elements(unsigned long* array, const int idx1, const int idx2) {
    const unsigned long temporary = array[idx1];
    array[idx1] = array[idx2];
    array[idx2] = temporary;
}

static void print_result_array(const unsigned long* array, const int count) {
    for (int i = 0; i < count; i++) {
        printf("%lu", array[i]);
        printf(" ");
    }
}

static void va_test(int count, ...) {
    va_list ap;
    
}
