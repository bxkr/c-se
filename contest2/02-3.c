#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_INVALID_VALUE = 3,
    INPUT_UNABLE_TO_ALLOCATE = 4,
} input_outcome;

static input_outcome input_array(long long **out_array, size_t *out_count);

static void print_input_error(input_outcome error);

static void print_interleaved_array(const long long *array_a, size_t count_a, const long long *array_b, size_t count_b);

int main(void) {
    long long *array_a = NULL;
    long long *array_b = NULL;
    size_t count_a = 0;
    size_t count_b = 0;
    const input_outcome array_a_input_outcome = input_array(&array_a, &count_a);
    if (array_a_input_outcome != INPUT_SUCCESS) {
        print_input_error(array_a_input_outcome);
        return EXIT_FAILURE;
    }
    const input_outcome array_b_input_outcome = input_array(&array_b, &count_b);
    if (array_b_input_outcome != INPUT_SUCCESS) {
        print_input_error(array_b_input_outcome);
        free(array_a);
        return EXIT_FAILURE;
    }
    print_interleaved_array(array_a, count_a, array_b, count_b);
    free(array_a);
    free(array_b);
    return EXIT_SUCCESS;
}

static input_outcome input_array(long long **out_array, size_t *out_count) {
    if (out_array == NULL || out_count == NULL) {
        return INPUT_NULL_PTR;
    }
    size_t temp_count = 0;
    if (scanf("%zu", &temp_count) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (temp_count == SIZE_MAX) {
        return INPUT_INVALID_VALUE;
    }
    if (temp_count == 0) {
        *out_count = 0;
        *out_array = NULL;
        return INPUT_SUCCESS; // free(NULL) is safe
    }
    long long *temp_array = calloc(temp_count, sizeof *temp_array);
    if (temp_array == NULL) {
        return INPUT_UNABLE_TO_ALLOCATE;
    }
    for (size_t i = 0; i < temp_count; i++) {
        if (scanf("%lld", &temp_array[i]) != 1) { // NOLINT(*-err34-c)
            free(temp_array);
            return INPUT_READ_ERROR;
        }
    }
    *out_count = temp_count;
    *out_array = temp_array;
    return INPUT_SUCCESS;
}

static void print_input_error(const input_outcome error) {
    switch (error) {
        case INPUT_SUCCESS:
            break;
        case INPUT_NULL_PTR:
            fprintf(stderr, "Null out pointer!\n");
            break;
        case INPUT_READ_ERROR:
            fprintf(stderr, "Input error!\n");
            break;
        case INPUT_INVALID_VALUE:
            fprintf(stderr, "Invalid value entered!\n");
            break;
        case INPUT_UNABLE_TO_ALLOCATE:
            fprintf(stderr, "Cannot allocate enough memory!\n");
            break;
        default:
            fprintf(stderr, "Unknown error during input!\n");
            break;
    }
}

static void print_interleaved_array(
    const long long *array_a,
    const size_t count_a,
    const long long *array_b,
    const size_t count_b
) {
    const size_t min_count = count_a > count_b ? count_b : count_a;
    for (size_t i = 0; i < min_count; i++) {
        printf("%lld %lld ", array_a[i], array_b[i]);
    }
    for (size_t i = min_count; i < count_b; i++) {
        printf("%lld ", array_b[i]);
    }
    for (size_t i = min_count; i < count_a; i++) {
        printf("%lld ", array_a[i]);
    }
    putchar('\n');
}
