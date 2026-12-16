#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#define EXIT_IF_ERROR(outcome)            \
    do {                                  \
        if ((outcome) != INPUT_SUCCESS) { \
            print_input_error(outcome);   \
            return EXIT_FAILURE;          \
        }                                 \
    } while (0)

enum {
    MIN_NUMBER_COUNT = 1,
    MAX_NUMBER_COUNT = 1000,
    MIN_NUMBER_VALUE = 0,
    MAX_NUMBER_VALUE = 1000000,
};

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_INVALID_VALUE = 3,
} input_outcome;

static input_outcome input_number_count(int *out_number_count);

static input_outcome input_number(int *out_number);

static input_outcome input_sequence(int number_count, int array[MAX_NUMBER_COUNT]);

static void print_input_error(input_outcome error);

static int get_median(int a, int b, int c);

static input_outcome find_iterated_median(int number_count, int array[MAX_NUMBER_COUNT], int *out_median);

static void print_answer(int median);

int main(void) {
    static int array[MAX_NUMBER_COUNT];
    int number_count = 0;
    const input_outcome number_count_input_outcome = input_number_count(&number_count);
    EXIT_IF_ERROR(number_count_input_outcome);
    const input_outcome sequence_input_outcome = input_sequence(number_count, array);
    EXIT_IF_ERROR(sequence_input_outcome);
    int median = 0;
    const input_outcome solve_outcome = find_iterated_median(number_count, array, &median);
    EXIT_IF_ERROR(solve_outcome);
    print_answer(median);
    return EXIT_SUCCESS;
}

static input_outcome input_number_count(int *out_number_count) {
    if (out_number_count == NULL) {
        return INPUT_NULL_PTR;
    }
    int temp_count = 0;
    if (scanf("%d", &temp_count) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    const bool is_in_range = temp_count >= MIN_NUMBER_COUNT && temp_count <= MAX_NUMBER_COUNT;
    const bool is_odd = temp_count % 2 != 0;
    const bool is_count_valid = is_in_range && is_odd;
    if (!is_count_valid) {
        return INPUT_INVALID_VALUE;
    }
    *out_number_count = temp_count;
    return INPUT_SUCCESS;
}

static input_outcome input_number(int *out_number) {
    if (out_number == NULL) {
        return INPUT_NULL_PTR;
    }
    int temp_number = 0;
    if (scanf("%d", &temp_number) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (temp_number < MIN_NUMBER_VALUE || temp_number > MAX_NUMBER_VALUE) {
        return INPUT_INVALID_VALUE;
    }
    *out_number = temp_number;
    return INPUT_SUCCESS;
}

static input_outcome input_sequence(const int number_count, int array[MAX_NUMBER_COUNT]) {
    if (array == NULL) {
        return INPUT_NULL_PTR;
    }
    for (int i = 0; i < number_count; i++) {
        const input_outcome number_input_outcome = input_number(&array[i]);
        if (number_input_outcome != INPUT_SUCCESS) {
            return number_input_outcome;
        }
    }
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
        default:
            fprintf(stderr, "Unknown error during input!\n");
            break;
    }
}

static int get_median(const int a, const int b, const int c) {
    if ((a <= b && b <= c) || (c <= b && b <= a)) {
        return b;
    }
    if ((b <= a && a <= c) || (c <= a && a <= b)) {
        return a;
    }
    return c;
}

static input_outcome find_iterated_median(const int number_count, int array[MAX_NUMBER_COUNT], int *out_median) {
    if (array == NULL || out_median == NULL) {
        return INPUT_NULL_PTR;
    }
    if (number_count == 1) {
        *out_median = array[0];
        return INPUT_SUCCESS;
    }
    const int new_number_count = number_count - 2;
    for (int i = 0; i < new_number_count; i++) {
        array[i] = get_median(array[i], array[i + 1], array[i + 2]);
    }
    return find_iterated_median(new_number_count, array, out_median);
}

static void print_answer(const int median) {
    printf("%d\n", median);
}
