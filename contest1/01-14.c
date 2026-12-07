#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

static const unsigned long long N_MIN = 2ULL;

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

static input_outcome input_number(int32_t *out_num);

static void print_input_error(input_outcome error);

static solve_outcome find_max_product(unsigned long long N, int32_t *out_factor1, int32_t *out_factor2);

static void print_answer(int32_t answer1, int32_t answer2);

int main(void) {
    unsigned long long N = 0;
    const input_outcome N_input_outcome = input_N(&N);
    if (N_input_outcome != INPUT_SUCCESS) {
        print_input_error(N_input_outcome);
        return EXIT_FAILURE;
    }
    int32_t answer1 = 0;
    int32_t answer2 = 0;
    const solve_outcome solve_result = find_max_product(N, &answer1, &answer2);
    if (solve_result != SOLVE_SUCCESS) {
        return EXIT_FAILURE;
    }

    print_answer(answer1, answer2);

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

static input_outcome input_number(int32_t *out_num) {
    if (out_num == NULL) {
        return INPUT_NULL_PTR;
    }
    if (scanf("%" SCNd32, out_num) != 1) { // NOLINT(*-err34-c)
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

static solve_outcome find_max_product(const unsigned long long N, int32_t *out_factor1, int32_t *out_factor2) {
    if (out_factor1 == NULL || out_factor2 == NULL) {
        fprintf(stderr, "Null out pointer!\n");
        return SOLVE_NULL_PTR;
    }

    if (N == N_MIN) {
        int32_t number1 = 0;
        int32_t number2 = 0;
        const input_outcome number1_input_outcome = input_number(&number1);
        if (number1_input_outcome != INPUT_SUCCESS) {
            print_input_error(number1_input_outcome);
            return SOLVE_INPUT_FAILED;
        }
        const input_outcome number2_input_outcome = input_number(&number2);
        if (number2_input_outcome != INPUT_SUCCESS) {
            print_input_error(number2_input_outcome);
            return SOLVE_INPUT_FAILED;
        }
        *out_factor1 = number1 < number2 ? number1 : number2;
        *out_factor2 = number1 < number2 ? number2 : number1;
        return SOLVE_SUCCESS;
    }

    int32_t min_negative1 = 0; // the smallest
    int32_t min_negative2 = 0; // not the smallest
    int32_t max_positive1 = 0; // not the largest
    int32_t max_positive2 = 0; // the largest (as output format requires)

    int32_t current_number = 0;

    for (unsigned long long i = 0; i < N; i++) {
        const input_outcome current_input_outcome = input_number(&current_number);
        if (current_input_outcome != INPUT_SUCCESS) {
            print_input_error(current_input_outcome);
            return SOLVE_INPUT_FAILED;
        }

        if (current_number < 0) {
            if (current_number < min_negative1) {
                min_negative2 = min_negative1;
                min_negative1 = current_number;
            } else if (current_number < min_negative2) {
                min_negative2 = current_number;
            }
        } else if (current_number > 0) {
            if (current_number > max_positive2) {
                max_positive1 = max_positive2;
                max_positive2 = current_number;
            } else if (current_number > max_positive1) {
                max_positive1 = current_number;
            }
        }
    }

    if ((int64_t) min_negative1*min_negative2 >= (int64_t) max_positive1*max_positive2) { // negative pair always give smaller sum
        *out_factor1 = min_negative1;
        *out_factor2 = min_negative2;
    } else {
        *out_factor1 = max_positive1;
        *out_factor2 = max_positive2;
    }

    return SOLVE_SUCCESS;
}

static void print_answer(const int32_t answer1, const int32_t answer2) {
    printf("%" PRId32 " %" PRId32 "\n", answer1, answer2);
}
