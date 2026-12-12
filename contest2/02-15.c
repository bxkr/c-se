#include <inttypes.h>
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

static const uint32_t MIN_NUMBER_COUNT = 2U; // exactly two unique numbers, N >= 2
static const uint32_t MAX_NUMBER_COUNT = 1500000U;
static const uint32_t MAX_NUMBER_VALUE = 1500000000U;

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_INVALID_VALUE = 3,
    INPUT_INVALID_ARGUMENT = 4,
    INPUT_UNABLE_TO_ALLOCATE = 5,
} input_outcome;

static input_outcome input_number_count(uint32_t *out_number_count);

static input_outcome input_number(uint32_t *out_number);

static input_outcome input_sequence(uint32_t number_count, uint32_t **out_array);

static void print_input_error(input_outcome error);

static input_outcome find_unpaired_numbers(const uint32_t *array, uint32_t number_count, uint32_t *out_first,
                                           uint32_t *out_second);

static void print_answer(uint32_t first, uint32_t second);

int main(void) {
    uint32_t number_count = 0U;
    const input_outcome number_count_input_outcome = input_number_count(&number_count);
    EXIT_IF_ERROR(number_count_input_outcome);
    uint32_t *array = NULL;
    const input_outcome sequence_input_outcome = input_sequence(number_count, &array);
    EXIT_IF_ERROR(sequence_input_outcome);
    uint32_t first = 0U;
    uint32_t second = 0U;
    const input_outcome solve_outcome = find_unpaired_numbers(array, number_count, &first, &second);
    free(array);
    EXIT_IF_ERROR(solve_outcome);
    print_answer(first, second);
    return EXIT_SUCCESS;
}

static input_outcome input_number_count(uint32_t *out_number_count) {
    if (out_number_count == NULL) {
        return INPUT_NULL_PTR;
    }
    uint32_t temp_count = 0U;
    if (scanf("%" SCNu32, &temp_count) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    const bool is_in_range = temp_count >= MIN_NUMBER_COUNT && temp_count <= MAX_NUMBER_COUNT;
    const bool is_even = temp_count % 2U == 0U; // two unique + pairs
    const bool is_count_valid = is_in_range && is_even;
    if (!is_count_valid) {
        return INPUT_INVALID_VALUE;
    }
    *out_number_count = temp_count;
    return INPUT_SUCCESS;
}

static input_outcome input_number(uint32_t *out_number) {
    if (out_number == NULL) {
        return INPUT_NULL_PTR;
    }
    uint32_t temp_number = 0U;
    if (scanf("%" SCNu32, &temp_number) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (temp_number > MAX_NUMBER_VALUE) {
        return INPUT_INVALID_VALUE;
    }
    *out_number = temp_number;
    return INPUT_SUCCESS;
}

static input_outcome input_sequence(const uint32_t number_count, uint32_t **out_array) {
    if (out_array == NULL) {
        return INPUT_NULL_PTR;
    }
    if (number_count < MIN_NUMBER_COUNT || number_count > MAX_NUMBER_COUNT) {
        return INPUT_INVALID_ARGUMENT;
    }
    uint32_t *temp_array = calloc((size_t) number_count, sizeof *temp_array);
    if (temp_array == NULL) {
        return INPUT_UNABLE_TO_ALLOCATE;
    }
    for (uint32_t i = 0U; i < number_count; i++) {
        const input_outcome number_input_outcome = input_number(&temp_array[i]);
        if (number_input_outcome != INPUT_SUCCESS) {
            free(temp_array);
            return number_input_outcome;
        }
    }
    *out_array = temp_array;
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
        case INPUT_INVALID_ARGUMENT:
            fprintf(stderr, "Invalid input argument!\n");
            break;
        case INPUT_UNABLE_TO_ALLOCATE:
            fprintf(stderr, "Cannot allocate enough memory!\n");
            break;
        default:
            fprintf(stderr, "Unknown error during input!\n");
            break;
    }
}

static input_outcome find_unpaired_numbers(const uint32_t *array, const uint32_t number_count, uint32_t *out_first,
                                           uint32_t *out_second) {
    const bool has_null_ptr = array == NULL || out_first == NULL || out_second == NULL;
    if (has_null_ptr) {
        return INPUT_NULL_PTR;
    }
    uint32_t xor_all = 0U;
    for (uint32_t i = 0U; i < number_count; i++) {
        xor_all ^= array[i];
    }
    if (xor_all == 0U) {
        return INPUT_INVALID_VALUE;
    }
    uint32_t bit_x = 0U; // choosing any distinguishing bit
    while (((xor_all >> bit_x) & 1U) == 0U) {
        bit_x++;
    }
    uint32_t first_group_xor = 0U; // dividing all numbers into two groups and solving one for one unpaired
    for (uint32_t i = 0U; i < number_count; i++) {
        const uint32_t number = array[i];
        const uint32_t number_bit_x = (number >> bit_x) & 1U;
        if (number_bit_x == 0U) {
            first_group_xor ^= number;
        }
    }
    *out_first = first_group_xor;
    *out_second = xor_all ^ first_group_xor;
    return INPUT_SUCCESS;
}

static void print_answer(const uint32_t first, const uint32_t second) {
    const uint32_t lower = first < second ? first : second;
    const uint32_t higher = first < second ? second : first;
    printf("%" PRIu32 " %" PRIu32 "\n", lower, higher);
}
