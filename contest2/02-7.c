#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum { MAX_ABSOLUTE_VALUE = 10000 };

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_INVALID_VALUE = 3,
} input_outcome;

static input_outcome input_number(int *out_number);

static input_outcome input_number_count(int *out_number_count);

static void print_input_error(input_outcome error);

static input_outcome input_sequence_and_solve(int number_count, bool *out_is_permutation);

static void print_answer(bool is_permutation);

int main(void) {
    int number_count = 0;
    const input_outcome number_count_input_outcome = input_number_count(&number_count);
    if (number_count_input_outcome != INPUT_SUCCESS) {
        print_input_error(number_count_input_outcome);
        return EXIT_FAILURE;
    }
    bool is_permutation = false;
    const input_outcome solve_input_outcome = input_sequence_and_solve(number_count, &is_permutation);
    if (solve_input_outcome != INPUT_SUCCESS) {
        print_input_error(solve_input_outcome);
        return EXIT_FAILURE;
    }
    print_answer(is_permutation);
    return EXIT_SUCCESS;
}

static input_outcome input_number(int *out_number) {
    if (out_number == NULL) {
        return INPUT_NULL_PTR;
    }
    int temp_number = 0;
    if (scanf("%d", &temp_number) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (temp_number < -MAX_ABSOLUTE_VALUE || temp_number > MAX_ABSOLUTE_VALUE) {
        return INPUT_INVALID_VALUE;
    }
    *out_number = temp_number;
    return INPUT_SUCCESS;
}

static input_outcome input_number_count(int *out_number_count) {
    const input_outcome number_input_outcome = input_number(out_number_count);
    if (number_input_outcome == INPUT_SUCCESS && *out_number_count <= 0) {
        return INPUT_INVALID_VALUE;
    }
    return number_input_outcome;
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

static input_outcome input_sequence_and_solve(const int number_count, bool *out_is_permutation) {
    if (out_is_permutation == NULL) {
        return INPUT_NULL_PTR;
    }

    static bool seen[MAX_ABSOLUTE_VALUE + 1];
    int current = 0;
    for (int i = 0; i < number_count; i++) {
        const input_outcome number_input_outcome = input_number(&current);
        if (number_input_outcome != INPUT_SUCCESS) {
            return number_input_outcome;
        }
        if (current < 1 || current > number_count || seen[current]) {
            *out_is_permutation = false;
            return INPUT_SUCCESS;
        }
        seen[current] = true;
    }

    *out_is_permutation = true;
    return INPUT_SUCCESS;
}

static void print_answer(const bool is_permutation) {
    puts(is_permutation ? "Yes" : "No");
}
