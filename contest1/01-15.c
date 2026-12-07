#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static const unsigned long long MIN_VERTICES_COUNT = 3ULL;
static const long long MAX_COORDINATE_ABSOLUTE = 32000;

typedef enum {
    INPUT_SUCCESS,
    INPUT_NULL_PTR,
    INPUT_READ_ERROR,
    INPUT_INVALID_VALUE
} input_outcome;

typedef enum {
    SOLVE_SUCCESS,
    SOLVE_NULL_PTR,
    SOLVE_INPUT_FAILED,
    SOLVE_THREE_POINTS_ON_A_STRAIGHT_LINE
} solve_outcome;

typedef enum {
    SIGN_MINUS = -1,
    SIGN_NOT_SET = 0,
    SIGN_PLUS = 1
} sign;

typedef struct {
    long long x;
    long long y;
} point;

typedef struct {
    long long x;
    long long y;
} vector;

static input_outcome input_vertices_count(unsigned long long *out_vertices_count);

static input_outcome input_point_by_coordinates(point *out_point);

static void print_input_error(input_outcome error);

static vector vector_of_two_points(point start, point end);

static long long pseudoscalar_product(vector vector1, vector vector2);

static solve_outcome is_convex(unsigned long long vertices_count, bool *out_is_convex);

static void print_answer(bool answer);

int main(void) {
    unsigned long long vertices_count = 0;
    const input_outcome vertices_count_input_outcome = input_vertices_count(&vertices_count);
    if (vertices_count_input_outcome != INPUT_SUCCESS) {
        print_input_error(vertices_count_input_outcome);
        return EXIT_FAILURE;
    }
    bool answer_is_convex = false;
    const solve_outcome is_convex_outcome = is_convex(vertices_count, &answer_is_convex);
    if (is_convex_outcome != SOLVE_SUCCESS) {
        return EXIT_FAILURE;
    }

    print_answer(answer_is_convex);

    return EXIT_SUCCESS;
}

static input_outcome input_vertices_count(unsigned long long *out_vertices_count) {
    if (out_vertices_count == NULL) {
        return INPUT_NULL_PTR;
    }
    if (scanf("%llu", out_vertices_count) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (*out_vertices_count < MIN_VERTICES_COUNT) {
        return INPUT_INVALID_VALUE;
    }
    return INPUT_SUCCESS;
}

static input_outcome input_point_by_coordinates(point *out_point) {
    if (out_point == NULL) {
        return INPUT_NULL_PTR;
    }
    point new_point = {.x = 0, .y = 0};
    if (scanf("%lld%lld", &new_point.x, &new_point.y) != 2) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (
        new_point.x > MAX_COORDINATE_ABSOLUTE
        || new_point.x < -MAX_COORDINATE_ABSOLUTE
        || new_point.y > MAX_COORDINATE_ABSOLUTE
        || new_point.y < -MAX_COORDINATE_ABSOLUTE
    ) {
        return INPUT_INVALID_VALUE;
    }
    *out_point = new_point;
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

static vector vector_of_two_points(const point start, const point end) {
    return (vector){.x = end.x - start.x, .y = end.y - start.y};
}

static long long pseudoscalar_product(const vector vector1, const vector vector2) {
    return vector1.x * vector2.y - vector1.y * vector2.x;
}

static solve_outcome is_convex(const unsigned long long vertices_count, bool *out_is_convex) {
    if (out_is_convex == NULL) {
        fprintf(stderr, "Null out pointer!\n");
        return SOLVE_NULL_PTR;
    }

    point p0 = {.x = 0, .y = 0};
    point p1 = {.x = 0, .y = 0};
    const input_outcome p0_input_outcome = input_point_by_coordinates(&p0);
    if (p0_input_outcome != INPUT_SUCCESS) {
        print_input_error(p0_input_outcome);
        return SOLVE_INPUT_FAILED;
    }
    const input_outcome p1_input_outcome = input_point_by_coordinates(&p1);
    if (p1_input_outcome != INPUT_SUCCESS) {
        print_input_error(p1_input_outcome);
        return SOLVE_INPUT_FAILED;
    }

    point p_n_minus_2 = p0;
    point p_n_minus_1 = p1;
    point p_n = {.x = 0, .y = 0};
    sign current_sign = SIGN_NOT_SET;
    for (unsigned long long i = 0; i < vertices_count; i++) {
        if (i < vertices_count - 2) {
            const input_outcome p_n_input_outcome = input_point_by_coordinates(&p_n);
            if (p_n_input_outcome != INPUT_SUCCESS) {
                print_input_error(p_n_input_outcome);
                return SOLVE_INPUT_FAILED;
            }
        } else if (i == vertices_count - 2) {
            p_n = p0;
        } else {
            // i == vertices_count - 1
            p_n = p1;
        }

        const vector vector1 = vector_of_two_points(p_n_minus_2, p_n_minus_1);
        const vector vector2 = vector_of_two_points(p_n_minus_1, p_n);
        const long long product = pseudoscalar_product(vector1, vector2);
        if (product == 0) {
            fprintf(stderr, "Three points on a straight line found!\n");
            return SOLVE_THREE_POINTS_ON_A_STRAIGHT_LINE;
        }
        const sign product_sign = product < 0 ? SIGN_MINUS : SIGN_PLUS;
        if (current_sign == SIGN_NOT_SET) {
            current_sign = product_sign;
        } else if (current_sign != product_sign) {
            *out_is_convex = false;
            return SOLVE_SUCCESS;
        }

        p_n_minus_2 = p_n_minus_1;
        p_n_minus_1 = p_n;
    }

    *out_is_convex = true;
    return SOLVE_SUCCESS;
}

static void print_answer(const bool answer) {
    puts(answer ? "Yes" : "No");
}
