#include <limits.h>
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

#define MODULUS ((unsigned long long) UINT_MAX + 1ULL)

static const unsigned int MAX_ROOT = 65535; // sqrt(2^32) - 1

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2
} input_outcome;

static input_outcome input_unsigned(unsigned *out_value);

static void print_input_error(input_outcome error);

static unsigned g(unsigned y);

static bool find_offset(unsigned long long product, unsigned root, unsigned *out_offset);

int main(void) {
    unsigned value = 0U;
    const input_outcome read_outcome = input_unsigned(&value);
    EXIT_IF_ERROR(read_outcome);
    printf("%u\n", g(value));
    return EXIT_SUCCESS;
}

static input_outcome input_unsigned(unsigned *out_value) {
    if (out_value == NULL) {
        return INPUT_NULL_PTR;
    }
    unsigned temp_value = 0U;
    if (scanf("%u", &temp_value) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    *out_value = temp_value;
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

// f(x) = (x * floor(sqrt(x))) mod 2^32 - because unsigned int is 32-bit here
// in other words, f(x) = ((root^2+offset) * (floor(sqrt(root^2+offset)))) mod 2^32
// where root is the [sqrt(x)], and x is root^2+offset;
// so f(x) = ((root^2+offset) * root) mod 2^32;
// f(x) = (root^3 + offset*root) mod 2^32.
static unsigned g(const unsigned y) {
    if (y == 0U) {
        return 0U;
    }
    for (unsigned root = 1U; root <= MAX_ROOT; root++) {
        // root^2 <= x <= (root+1)^2 - 1 = root^2 + 2*root
        // x = root^2 + offset => 0 <= offset <= 2*root
        const unsigned segment_start = root * root;
        const unsigned difference = y - segment_start * root; // (f(x) - root^3) mod 2^32 (automatically in unsigned)
        unsigned offset = 0U;
        const bool is_found_without_wrap = find_offset(difference, root, &offset);
        if (is_found_without_wrap) {
            return segment_start + offset;
        }
        // offset*root is either difference or difference + 2^32,
        // because offset <= 2*root, so offset*root <= 2*root^2 < 2^33
        const bool is_found_with_wrap = find_offset(difference + MODULUS, root, &offset);
        if (is_found_with_wrap) {
            return segment_start + offset;
        }
    }
    return 0U; // y is not in range of f
}

static bool find_offset(const unsigned long long product, const unsigned root, unsigned *out_offset) {
    if (out_offset == NULL) {
        return false;
    }
    if (product % root != 0ULL) {
        return false;
    }
    const unsigned long long offset = product / root;
    if (offset > 2ULL * root) {
        return false;
    }
    *out_offset = (unsigned) offset;
    return true;
}
