#include <stdio.h>
#include <stdlib.h>

#define EXIT_IF_ERROR(outcome)            \
    do {                                  \
        if ((outcome) != INPUT_SUCCESS) { \
            print_input_error(outcome);   \
            return EXIT_FAILURE;          \
        }                                 \
    } while (0)

static const int MIN_PAIR_COUNT = 2;
static const int MAX_PAIR_COUNT = 5;
static const int MIN_NUMERATOR = 0;
static const int MAX_NUMERATOR = 49;
static const int MIN_DENOMINATOR = 1;
static const int MAX_DENOMINATOR = 50;

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_INVALID_VALUE = 3
} input_outcome;

typedef struct {
    int integer_part;
    int remainder;
    int denominator;
} mixed_fraction;

static input_outcome input_bounded_int(int *out_number, int min, int max);

static void print_input_error(input_outcome error);

static int gcd(int a, int b);

static int lcm(int a, int b);

static input_outcome input_fractions_and_solve(int fraction_count, int current_integer_part, int current_remainder,
                                               int current_denominator, mixed_fraction *out_result);

static void print_answer(const mixed_fraction *answer);

int main(void) {
    int pair_count = 0;
    const input_outcome pair_count_input_outcome = input_bounded_int(&pair_count, MIN_PAIR_COUNT, MAX_PAIR_COUNT);
    EXIT_IF_ERROR(pair_count_input_outcome);
    mixed_fraction solution = {.integer_part = 0, .remainder = 0, .denominator = 1};
    const input_outcome solve_input_outcome = input_fractions_and_solve(pair_count, 0, 0, 1, &solution);
    EXIT_IF_ERROR(solve_input_outcome);
    print_answer(&solution);
    return EXIT_SUCCESS;
}

static input_outcome input_bounded_int(int *out_number, const int min, const int max) {
    if (out_number == NULL) {
        return INPUT_NULL_PTR;
    }
    int temp_number = 0;
    if (scanf("%d", &temp_number) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (temp_number < min || temp_number > max) {
        return INPUT_INVALID_VALUE;
    }
    *out_number = temp_number;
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

static int gcd(int a, int b) {
    a = abs(a);
    b = abs(b);
    while (b != 0) {
        const int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

static int lcm(const int a, const int b) {
    if (a == 0 || b == 0) {
        return 0;
    }
    return (int) ((long long) abs(a) / gcd(a, b) * abs(b));
}

static input_outcome input_fractions_and_solve(const int fraction_count, const int current_integer_part,
                                               const int current_remainder, const int current_denominator,
                                               mixed_fraction *out_result) {
    if (out_result == NULL) {
        return INPUT_NULL_PTR;
    }
    if (fraction_count == 0) {
        const int divide_by = gcd(current_remainder, current_denominator);
        *out_result = (mixed_fraction){
            .integer_part = current_integer_part,
            .remainder = current_remainder / divide_by,
            .denominator = current_denominator / divide_by
        };
        return INPUT_SUCCESS;
    }
    int next_numerator = 0;
    const input_outcome numerator_input_outcome = input_bounded_int(&next_numerator, MIN_NUMERATOR, MAX_NUMERATOR);
    if (numerator_input_outcome != INPUT_SUCCESS) {
        return numerator_input_outcome;
    }
    int next_denominator = 0;
    const input_outcome denominator_input_outcome =
            input_bounded_int(&next_denominator, MIN_DENOMINATOR, MAX_DENOMINATOR);
    if (denominator_input_outcome != INPUT_SUCCESS) {
        return denominator_input_outcome;
    }
    if (next_numerator >= next_denominator) {
        // forbidden in statement
        return INPUT_INVALID_VALUE;
    }
    const int common_denominator = lcm(current_denominator, next_denominator);
    // divide first to avoid overflow
    const int scaled_current_numerator = current_remainder * (common_denominator / current_denominator);
    const int scaled_next_numerator = next_numerator * (common_denominator / next_denominator);
    const div_t division_result = div(scaled_current_numerator + scaled_next_numerator, common_denominator);
    return input_fractions_and_solve(fraction_count - 1, current_integer_part + division_result.quot,
                                     division_result.rem, common_denominator, out_result);
}

static void print_answer(const mixed_fraction *answer) {
    printf("%d %d %d\n", answer->integer_part, answer->remainder, answer->denominator);
}
