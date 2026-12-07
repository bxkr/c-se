#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum {
    MATRIX_ORDER = 4,
    MATRIX_SIZE = MATRIX_ORDER * MATRIX_ORDER
};

typedef enum {
    INPUT_SUCCESS,
    INPUT_NULL_PTR,
    INPUT_READ_ERROR,
    INPUT_INVALID_VALUE
} input_outcome;

typedef enum {
    BIT_ZERO = 0,
    BIT_ONE = 1
} bit;

typedef struct {
    unsigned int row;
    unsigned int col;
} matrix_index;

static input_outcome input_hex_number(uint16_t *out_number);

static void print_input_error(input_outcome error);

static matrix_index get_transposed_index(matrix_index initial_index);

static unsigned int get_bit_number(matrix_index index);

static bit get_nth_bit(uint16_t number, unsigned int n);

static bit get_matrix_bit(uint16_t number, matrix_index index);

static void set_nth_bit(uint16_t *number, unsigned int n, bit new_bit);

static uint16_t get_transposed_matrix_number(uint16_t initial_number);

static void print_answer(uint16_t answer);

int main(void) {
    uint16_t input_number = 0u;
    const input_outcome number_input_outcome = input_hex_number(&input_number);
    if (number_input_outcome != INPUT_SUCCESS) {
        print_input_error(number_input_outcome);
        return EXIT_FAILURE;
    }

    const uint16_t result_number = get_transposed_matrix_number(input_number);
    print_answer(result_number);
    return EXIT_SUCCESS;
}

static input_outcome input_hex_number(uint16_t *out_number) {
    if (out_number == NULL) {
        return INPUT_NULL_PTR;
    }
    unsigned int temp_number = 0u;
    if (scanf("%x", &temp_number) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (temp_number > UINT16_MAX) {
        return INPUT_INVALID_VALUE;
    }
    *out_number = (uint16_t) temp_number;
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

static matrix_index get_transposed_index(const matrix_index initial_index) {
    return (matrix_index){.row = initial_index.col, .col = initial_index.row};
}

static unsigned int get_bit_number(const matrix_index index) {
    return MATRIX_ORDER * index.row + index.col;
}

static bit get_nth_bit(const uint16_t number, const unsigned int n) {
    assert(n < MATRIX_SIZE);

    return (number >> n) & BIT_ONE;
}

static bit get_matrix_bit(const uint16_t number, const matrix_index index) {
    return get_nth_bit(number, get_bit_number(index));
}

static void set_nth_bit(uint16_t *number, const unsigned int n, const bit new_bit) {
    assert(number != NULL);
    assert(n < MATRIX_SIZE);

    if (new_bit == BIT_ZERO) {
        *number &= ~(1u << n);
    } else {
        *number |= 1u << n;
    }
}

static uint16_t get_transposed_matrix_number(const uint16_t initial_number) {
    uint16_t new_number = 0u;

    for (unsigned int row = 0u; row < MATRIX_ORDER; row++) {
        for (unsigned int col = 0u; col < MATRIX_ORDER; col++) {
            const matrix_index current_index = {.row = row, .col = col};
            set_nth_bit(
                &new_number,
                get_bit_number(current_index),
                get_matrix_bit(initial_number, get_transposed_index(current_index))
            );
        }
    }

    return new_number;
}

static void print_answer(const uint16_t answer) {
    printf("%04x\n", (unsigned int) answer);
}
