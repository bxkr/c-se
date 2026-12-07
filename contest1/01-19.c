#include <assert.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static const unsigned int BITS_IN_UINT32 = 32u;
static const int NUMBERS_COUNT_IN_INPUT = 6;

typedef enum {
    INPUT_SUCCESS,
    INPUT_NULL_PTR,
    INPUT_READ_ERROR,
    INPUT_INVALID_VALUE
} input_outcome;

typedef enum {
    SOLVE_SUCCESS,
    SOLVE_NULL_PTR,
    SOLVE_NO_SOLUTIONS
} solve_outcome;

typedef enum {
    BIT_ZERO = 0,
    BIT_ONE = 1
} bit;

typedef struct {
    uint32_t a11;
    uint32_t a12;
    uint32_t a21;
    uint32_t a22;
    uint32_t b1;
    uint32_t b2;
} initial_data;

typedef struct {
    bit a11;
    bit a12;
    bit a21;
    bit a22;
    bit b1;
    bit b2;
} bit_data;

typedef struct {
    uint32_t x;
    uint32_t y;
} solution;

typedef struct {
    bit x;
    bit y;
} bit_solution;

static bool is_in_uint32_range(int64_t value);

static input_outcome input_initial_data(initial_data *out_initial_data);

static void print_input_error(input_outcome error);

static void print_solve_error(solve_outcome error);

static void swap_rows_in_bit_matrix(bit_data *data_ptr);

static void second_xor_first_in_bit_matrix(bit_data *data_ptr);

static solve_outcome solve_for_bit(bit_data data, bit_solution *out_bit_solution);

static void set_nth_bit(uint32_t *number, unsigned int n, bit new_value);

static bit_data get_nth_bit_data(initial_data data, unsigned int n);

static solve_outcome solve_for_numbers(initial_data data, solution *out_solution);

static void print_no_solutions(void);

static void print_answer(solution answer);

int main(void) {
    initial_data data = {
        .a11 = UINT32_C(0),
        .a12 = UINT32_C(0),
        .a21 = UINT32_C(0),
        .a22 = UINT32_C(0),
        .b1 = UINT32_C(0),
        .b2 = UINT32_C(0)
    };
    const input_outcome initial_data_input_outcome = input_initial_data(&data);
    if (initial_data_input_outcome != INPUT_SUCCESS) {
        print_input_error(initial_data_input_outcome);
        return EXIT_FAILURE;
    }
    solution system_of_equations_solution = {.x = UINT32_C(0), .y = UINT32_C(0)};
    const solve_outcome system_of_equations_solve_outcome = solve_for_numbers(data, &system_of_equations_solution);
    if (system_of_equations_solve_outcome == SOLVE_NO_SOLUTIONS) {
        print_no_solutions();
        return EXIT_SUCCESS;
    }
    if (system_of_equations_solve_outcome != SOLVE_SUCCESS) {
        print_solve_error(system_of_equations_solve_outcome);
        return EXIT_FAILURE;
    }

    print_answer(system_of_equations_solution);
    return EXIT_SUCCESS;
}

static bool is_in_uint32_range(const int64_t value) {
    return value >= 0 && value <= (int64_t) UINT32_MAX;
}

static input_outcome input_initial_data(initial_data *out_initial_data) {
    if (out_initial_data == NULL) {
        return INPUT_NULL_PTR;
    }

    int64_t a11 = 0;
    int64_t a12 = 0;
    int64_t a21 = 0;
    int64_t a22 = 0;
    int64_t b1 = 0;
    int64_t b2 = 0;

    if (
        scanf( // NOLINT(*-err34-c)
            "%" SCNd64 "%" SCNd64 "%" SCNd64 "%" SCNd64 "%" SCNd64 "%" SCNd64,
            &a11, &a12, &a21, &a22, &b1, &b2
        ) != NUMBERS_COUNT_IN_INPUT
    ) {
        return INPUT_READ_ERROR;
    }
    if (
        !is_in_uint32_range(a11)
        || !is_in_uint32_range(a12)
        || !is_in_uint32_range(a21)
        || !is_in_uint32_range(a22)
        || !is_in_uint32_range(b1)
        || !is_in_uint32_range(b2)
    ) {
        return INPUT_INVALID_VALUE;
    }

    *out_initial_data = (initial_data){
        .a11 = (uint32_t) a11,
        .a12 = (uint32_t) a12,
        .a21 = (uint32_t) a21,
        .a22 = (uint32_t) a22,
        .b1 = (uint32_t) b1,
        .b2 = (uint32_t) b2
    };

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

static void print_solve_error(const solve_outcome error) {
    switch (error) {
        case SOLVE_SUCCESS:
            break;
        case SOLVE_NULL_PTR:
            fprintf(stderr, "Null out pointer!\n");
            break;
        case SOLVE_NO_SOLUTIONS:
            break;
        default:
            fprintf(stderr, "Unknown error during solving!\n");
            break;
    }
}

/*
 * (a11 a12 | b1)
 * (a21 a22 | b2) - solving bitwise using Gauss method
 */

static void swap_rows_in_bit_matrix(bit_data *data_ptr) {
    // swap is always 1 <-> 2
    assert(data_ptr != NULL);

    const bit temp_a11 = data_ptr->a11;
    const bit temp_a12 = data_ptr->a12;
    const bit temp_b1 = data_ptr->b1;
    data_ptr->a11 = data_ptr->a21;
    data_ptr->a12 = data_ptr->a22;
    data_ptr->b1 = data_ptr->b2;
    data_ptr->a21 = temp_a11;
    data_ptr->a22 = temp_a12;
    data_ptr->b2 = temp_b1;
}

static void second_xor_first_in_bit_matrix(bit_data *data_ptr) {
    assert(data_ptr != NULL);

    data_ptr->a21 ^= data_ptr->a11;
    data_ptr->a22 ^= data_ptr->a12;
    data_ptr->b2 ^= data_ptr->b1;
}

static solve_outcome solve_for_bit(bit_data data, bit_solution *out_bit_solution) {
    if (out_bit_solution == NULL) {
        return SOLVE_NULL_PTR;
    }

    bit_solution result = {.x = BIT_ZERO, .y = BIT_ZERO};

    if (data.a11 == BIT_ZERO && data.a21 == BIT_ONE) {
        swap_rows_in_bit_matrix(&data);
    }

    if (data.a11 == BIT_ONE && data.a21 == BIT_ONE) {
        second_xor_first_in_bit_matrix(&data);
    }
    // a21 is now 0
    if (data.a11 == BIT_ZERO) {
        // x column is zero, x is free
        if (data.a12 == BIT_ZERO && data.a22 == BIT_ONE) {
            swap_rows_in_bit_matrix(&data);
        }
        if (data.a12 == BIT_ONE && data.a22 == BIT_ONE) {
            second_xor_first_in_bit_matrix(&data);
        }
        // a22 is now 0
    }
    // second row: (0 a22 | b2)
    if (data.a22 == BIT_ONE) {
        result.y = data.b2;
    } else if (data.b2 == BIT_ONE) {
        return SOLVE_NO_SOLUTIONS; // 0 = 1
    }
    // first row: (a11 a12 | b1)
    if (data.a11 == BIT_ONE) {
        result.x = data.b1 ^ (data.a12 & result.y);
    } else if (data.a12 == BIT_ONE) {
        result.y = data.b1; // a22 is 0 here, so y is still free
    } else if (data.b1 == BIT_ONE) {
        return SOLVE_NO_SOLUTIONS; // 0 = 1
    }

    *out_bit_solution = result;
    return SOLVE_SUCCESS;
}

static void set_nth_bit(uint32_t *number, const unsigned int n, const bit new_value) {
    assert(number != NULL);
    assert(n < BITS_IN_UINT32);

    if (new_value == BIT_ZERO) {
        *number &= ~(UINT32_C(1) << n);
    } else {
        *number |= UINT32_C(1) << n;
    }
}

static bit_data get_nth_bit_data(const initial_data data, const unsigned int n) {
    assert(n < BITS_IN_UINT32);

    return (bit_data){
        .a11 = (bit) ((data.a11 >> n) & UINT32_C(1)),
        .a12 = (bit) ((data.a12 >> n) & UINT32_C(1)),
        .a21 = (bit) ((data.a21 >> n) & UINT32_C(1)),
        .a22 = (bit) ((data.a22 >> n) & UINT32_C(1)),
        .b1 = (bit) ((data.b1 >> n) & UINT32_C(1)),
        .b2 = (bit) ((data.b2 >> n) & UINT32_C(1))
    };
}

static solve_outcome solve_for_numbers(const initial_data data, solution *out_solution) {
    if (out_solution == NULL) {
        return SOLVE_NULL_PTR;
    }

    solution result_solution = {.x = UINT32_C(0), .y = UINT32_C(0)};

    for (unsigned int n = 0; n < BITS_IN_UINT32; n++) {
        const bit_data nth_bit_data = get_nth_bit_data(data, n);
        bit_solution nth_bit_solution = {.x = BIT_ZERO, .y = BIT_ZERO};
        const solve_outcome nth_bit_solve_outcome = solve_for_bit(nth_bit_data, &nth_bit_solution);
        if (nth_bit_solve_outcome != SOLVE_SUCCESS) {
            return nth_bit_solve_outcome;
        }
        set_nth_bit(&result_solution.x, n, nth_bit_solution.x);
        set_nth_bit(&result_solution.y, n, nth_bit_solution.y);
    }

    *out_solution = result_solution;
    return SOLVE_SUCCESS;
}

static void print_no_solutions(void) {
    puts("No");
}

static void print_answer(const solution answer) {
    puts("Yes");
    printf("%" PRIu32 " %" PRIu32 "\n", answer.x, answer.y);
}
