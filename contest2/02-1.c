#include <stdio.h>
#include <stdlib.h>

enum { MAX_NUMBERS_COUNT = 10000 }; // const int is not const expression in C99

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_TOO_MANY_NUMBERS = 3,
    INPUT_UNABLE_TO_ALLOCATE = 4,
} input_outcome;

static input_outcome input_sequence(long long **out_array, int *out_count);

static void print_input_error(input_outcome error);

static void print_reversed_sequence(const long long *array, int count);

int main(void) {
    long long *array = NULL;
    int count = 0;
    const input_outcome sequence_input_outcome = input_sequence(&array, &count);
    if (sequence_input_outcome != INPUT_SUCCESS) {
        print_input_error(sequence_input_outcome);
        return EXIT_FAILURE;
    }
    print_reversed_sequence(array, count);
    free(array);
    return EXIT_SUCCESS;
}

static input_outcome input_sequence(long long **out_array, int *out_count) {
    if (out_array == NULL || out_count == NULL) {
        return INPUT_NULL_PTR;
    }
    *out_array = calloc(MAX_NUMBERS_COUNT, sizeof **out_array);
    if (*out_array == NULL) {
        return INPUT_UNABLE_TO_ALLOCATE;
    }

    long long current = 0;
    int count = 0;
    while (scanf("%lld", &current) == 1) { // NOLINT(*-err34-c)
        if (current == 0LL) {
            *out_count = count;
            return INPUT_SUCCESS;
        }
        if (count == MAX_NUMBERS_COUNT) {
            free(*out_array);
            *out_array = NULL;
            return INPUT_TOO_MANY_NUMBERS;
        }
        (*out_array)[count] = current;
        count++;
    }

    free(*out_array);
    *out_array = NULL;
    return INPUT_READ_ERROR;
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
        case INPUT_TOO_MANY_NUMBERS:
            fprintf(stderr, "Too many numbers entered!\n");
            break;
        case INPUT_UNABLE_TO_ALLOCATE:
            fprintf(stderr, "Cannot allocate enough memory!\n");
            break;
        default:
            fprintf(stderr, "Unknown error during input!\n");
            break;
    }
}

static void print_reversed_sequence(const long long *array, const int count) {
    for (int i = count - 1; i >= 0; i--) {
        printf("%lld ", array[i]);
    }
    putchar('\n');
}
