#include <stdio.h>
#include <stdlib.h>

static const unsigned long long N_MIN = 1ULL;

typedef enum {
    INPUT_SUCCESS,
    INPUT_NULL_PTR,
    INPUT_READ_ERROR,
    INPUT_INVALID_VALUE
} input_outcome;

typedef enum {
    SOLVE_SUCCESS,
    SOLVE_NULL_PTR,
    SOLVE_INPUT_FAILED
} solve_outcome;

static input_outcome input_N(unsigned long long *out_N);

static input_outcome input_number(long long *out_num);

static void print_input_error(input_outcome error);

static unsigned long long max_ull(unsigned long long num1, unsigned long long num2);

static solve_outcome find_longest_ascending(unsigned long long N, unsigned long long *result_length);

static void print_answer(unsigned long long answer);

int main(void) {
    unsigned long long N = 0;
    const input_outcome N_input_outcome = input_N(&N);
    if (N_input_outcome != INPUT_SUCCESS) {
        print_input_error(N_input_outcome);
        return EXIT_FAILURE;
    }
    unsigned long long longest_ascending_length = 0;
    const solve_outcome solve_result = find_longest_ascending(N, &longest_ascending_length);
    if (solve_result != SOLVE_SUCCESS) {
        return EXIT_FAILURE;
    }
    print_answer(longest_ascending_length);
    return EXIT_SUCCESS;
}

static input_outcome input_N(unsigned long long *out_N) {
    if (out_N == NULL) {
        return INPUT_NULL_PTR;
    }
    if (scanf("%llu", out_N) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (*out_N < N_MIN) {
        return INPUT_INVALID_VALUE;
    }
    return INPUT_SUCCESS;
}

static input_outcome input_number(long long *out_num) {
    if (out_num == NULL) {
        return INPUT_NULL_PTR;
    }
    if (scanf("%lld", out_num) != 1) { // NOLINT(*-err34-c)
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
        case INPUT_INVALID_VALUE:
            fprintf(stderr, "Invalid value entered!\n");
            break;
        default:
            fprintf(stderr, "Unknown error during input!\n");
            break;
    }
}

static unsigned long long max_ull(const unsigned long long num1, const unsigned long long num2) {
    return num1 > num2 ? num1 : num2;
}

static solve_outcome find_longest_ascending(const unsigned long long N, unsigned long long *result_length) {
    if (result_length == NULL) {
        fprintf(stderr, "Null out pointer!\n");
        return SOLVE_NULL_PTR;
    }

    unsigned long long candidate_result = 0;
    unsigned long long current_length = 1;
    long long previous_number = 0;
    long long current_number = 0;

    const input_outcome first_number_input_outcome = input_number(&previous_number);
    if (first_number_input_outcome != INPUT_SUCCESS) {
        print_input_error(first_number_input_outcome);
        return SOLVE_INPUT_FAILED;
    }
    for (unsigned long long i = 1; i < N; i++) {
        const input_outcome current_input_outcome = input_number(&current_number);
        if (current_input_outcome != INPUT_SUCCESS) {
            print_input_error(current_input_outcome);
            return SOLVE_INPUT_FAILED;
        }

        if (current_number > previous_number) {
            current_length += 1;
        } else {
            candidate_result = max_ull(candidate_result, current_length);
            current_length = 1;
        }

        previous_number = current_number;
    }
    candidate_result = max_ull(candidate_result, current_length);
    *result_length = candidate_result;
    return SOLVE_SUCCESS;
}

static void print_answer(const unsigned long long answer) {
    printf("%llu\n", answer);
}
