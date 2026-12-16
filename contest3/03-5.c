#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
} input_outcome;

typedef enum {
    SOLVE_SUCCESS = 0,
    SOLVE_NO = 1,
    SOLVE_NULL_PTR = 2,
} solve_outcome;

static input_outcome input_uint32(uint32_t *out_number);

static void print_input_error(input_outcome error);

static solve_outcome get_reversed_decimal(uint32_t number, uint32_t *out_result_number);

static solve_outcome can_get_palindrome(uint32_t current_number, uint32_t iteration_count, uint32_t *out_result_number);

static void print_solve_result(solve_outcome outcome, uint32_t result_number);

int main(void) {
    uint32_t initial_number = 0U;
    const input_outcome initial_number_input_outcome = input_uint32(&initial_number);
    if (initial_number_input_outcome != INPUT_SUCCESS) {
        print_input_error(initial_number_input_outcome);
        return EXIT_FAILURE;
    }
    uint32_t iteration_count = 0U;
    const input_outcome iteration_count_input_outcome = input_uint32(&iteration_count);
    if (iteration_count_input_outcome != INPUT_SUCCESS) {
        print_input_error(iteration_count_input_outcome);
        return EXIT_FAILURE;
    }
    uint32_t result_number = 0U;
    const solve_outcome outcome = can_get_palindrome(initial_number, iteration_count, &result_number);
    print_solve_result(outcome, result_number);
    return outcome == SOLVE_SUCCESS || outcome == SOLVE_NO ? EXIT_SUCCESS : EXIT_FAILURE;
}

static input_outcome input_uint32(uint32_t *out_number) {
    if (out_number == NULL) {
        return INPUT_NULL_PTR;
    }
    if (scanf("%" SCNu32, out_number) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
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
        default:
            fprintf(stderr, "Unknown error during input!\n");
            break;
    }
}

static solve_outcome get_reversed_decimal(uint32_t number, uint32_t *out_result_number) {
    if (out_result_number == NULL) {
        return SOLVE_NULL_PTR;
    }
    uint32_t reversed = 0U;
    while (number != 0U) {
        const uint32_t quotient = number / 10U;
        const uint32_t remainder = number % 10U;
        reversed = 10U * reversed + remainder;
        number = quotient;
    }
    *out_result_number = reversed;
    return SOLVE_SUCCESS;
}

static solve_outcome can_get_palindrome(const uint32_t current_number, const uint32_t iteration_count,
                                        uint32_t *out_result_number) {
    if (out_result_number == NULL) {
        return SOLVE_NULL_PTR;
    }
    if (current_number == 0U) {
        // to avoid recursion depth error when answer is obvious
        *out_result_number = current_number;
        return SOLVE_SUCCESS;
    }
    uint32_t reversed_number = 0U;
    const solve_outcome number_reversion_outcome = get_reversed_decimal(current_number, &reversed_number);
    if (number_reversion_outcome != SOLVE_SUCCESS) {
        return number_reversion_outcome;
    }
    if (iteration_count == 0U) {
        if (current_number == reversed_number) {
            *out_result_number = reversed_number;
            return SOLVE_SUCCESS;
        }
        return SOLVE_NO;
    }
    return can_get_palindrome(current_number + reversed_number, iteration_count - 1U, out_result_number);
}

static void print_solve_result(const solve_outcome outcome, const uint32_t result_number) {
    switch (outcome) {
        case SOLVE_SUCCESS:
            printf("Yes\n%" PRIu32 "\n", result_number);
            break;
        case SOLVE_NO:
            puts("No");
            break;
        case SOLVE_NULL_PTR:
            fprintf(stderr, "Null out pointer!\n");
            break;
        default:
            fprintf(stderr, "Unknown error during solve!\n");
            break;
    }
}
