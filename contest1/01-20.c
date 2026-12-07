#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static const int INPUT_NUMBERS_COUNT = 4;
static const double MAX_EDGE_LENGTH = 10000.0;
static const double EPS = 1e-9;

typedef enum {
    INPUT_SUCCESS,
    INPUT_NULL_PTR,
    INPUT_READ_ERROR,
    INPUT_INVALID_VALUE
} input_outcome;

typedef struct {
    double long_side;
    double short_side;
} rectangle;

typedef struct {
    rectangle outer;
    rectangle inner;
} initial_data;

static bool is_in_task_range(double number);

static rectangle make_rectangle(double first_side, double second_side);

static input_outcome input_initial_data(initial_data *out_data);

static void print_input_error(input_outcome error);

static bool solve_with_rotation(const rectangle *outer, const rectangle *inner);

static bool can_fit(const rectangle *outer, const rectangle *inner);

static void print_answer(bool is_fitting);

int main(void) {
    initial_data data = {
        .outer = {.long_side = 0.0, .short_side = 0.0},
        .inner = {.long_side = 0.0, .short_side = 0.0}
    };
    const input_outcome input_data_outcome = input_initial_data(&data);
    if (input_data_outcome != INPUT_SUCCESS) {
        print_input_error(input_data_outcome);
        return EXIT_FAILURE;
    }

    print_answer(can_fit(&data.outer, &data.inner));
    return EXIT_SUCCESS;
}

static bool is_in_task_range(const double number) {
    return number > 0.0 && number <= MAX_EDGE_LENGTH;
}

static rectangle make_rectangle(const double first_side, const double second_side) {
    rectangle result = {.long_side = first_side, .short_side = second_side};
    if (second_side > first_side) {
        result.long_side = second_side;
        result.short_side = first_side;
    }
    return result;
}

static input_outcome input_initial_data(initial_data *out_data) {
    if (out_data == NULL) {
        return INPUT_NULL_PTR;
    }

    double outer_first = 0.0;
    double outer_second = 0.0;
    double inner_first = 0.0;
    double inner_second = 0.0;
    if (
        scanf( // NOLINT(*-err34-c)
            "%lf%lf%lf%lf",
            &outer_first,
            &outer_second,
            &inner_first,
            &inner_second
        ) != INPUT_NUMBERS_COUNT
    ) {
        return INPUT_READ_ERROR;
    }

    if (
        !is_in_task_range(outer_first)
        || !is_in_task_range(outer_second)
        || !is_in_task_range(inner_first)
        || !is_in_task_range(inner_second)
    ) {
        return INPUT_INVALID_VALUE;
    }

    out_data->outer = make_rectangle(outer_first, outer_second);
    out_data->inner = make_rectangle(inner_first, inner_second);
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

static bool solve_with_rotation(const rectangle *outer, const rectangle *inner) {
    const double a = outer->long_side;
    const double b = outer->short_side;
    const double c = inner->long_side;
    const double d = inner->short_side;

    const double outer_sq_sum = a * a + b * b;
    const double inner_sq_sum = c * c + d * d;
    const double inner_sq_diff = c * c - d * d;

    const double lhs = outer_sq_sum * inner_sq_sum - 4.0 * a * b * c * d;
    const double rhs = inner_sq_diff * inner_sq_diff;
    const double scale = (outer_sq_sum + inner_sq_sum) * inner_sq_sum; //  >= |each term| of lhs and rhs

    return lhs - rhs >= -EPS * scale;
}

static bool can_fit(const rectangle *outer, const rectangle *inner) {
    if (inner->short_side > outer->short_side) {
        return false;
    }

    if (inner->long_side <= outer->long_side) {
        return true;
    }

    return solve_with_rotation(outer, inner);
}

static void print_answer(const bool is_fitting) {
    puts(is_fitting ? "YES" : "NO");
}
