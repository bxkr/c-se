#include <stdio.h>
#include <stdlib.h>

static const unsigned long long MIN_NUMBER_VALUE = 1ULL;
static const unsigned long long MAX_NUMBER_VALUE = 100000ULL; // may overflow enum's int

enum { MAX_NUMBER_COUNT = 4000 }; // const int is not const expression in C99

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_INVALID_VALUE = 3,
    INPUT_INVALID_ARGUMENT = 4,
} input_outcome;

static input_outcome input_number(unsigned long long *out_number);

static input_outcome input_number_count(unsigned long *out_number_count);

static void print_input_error(input_outcome error);

static input_outcome input_sequence(unsigned long number_count, unsigned long long array[MAX_NUMBER_COUNT]);

static unsigned long count_triplets(unsigned long number_count, const unsigned long long array[MAX_NUMBER_COUNT]);

int main(void) {
    static unsigned long long array[MAX_NUMBER_COUNT];
    unsigned long number_count = 0UL;
    const input_outcome number_count_input_outcome = input_number_count(&number_count);
    if (number_count_input_outcome != INPUT_SUCCESS) {
        print_input_error(number_count_input_outcome);
        return EXIT_FAILURE;
    }
    const input_outcome sequence_input_outcome = input_sequence(number_count, array);
    if (sequence_input_outcome != INPUT_SUCCESS) {
        print_input_error(sequence_input_outcome);
        return EXIT_FAILURE;
    }
    printf("%lu\n", count_triplets(number_count, array));

    return EXIT_SUCCESS;
}

static input_outcome input_number(unsigned long long *out_number) {
    if (out_number == NULL) {
        return INPUT_NULL_PTR;
    }
    if (scanf("%llu", out_number) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (*out_number < MIN_NUMBER_VALUE || *out_number > MAX_NUMBER_VALUE) {
        return INPUT_INVALID_VALUE;
    }
    return INPUT_SUCCESS;
}

static input_outcome input_number_count(unsigned long *out_number_count) {
    if (out_number_count == NULL) {
        return INPUT_NULL_PTR;
    }
    unsigned long long temp_number = 0ULL;
    const input_outcome number_input_outcome = input_number(&temp_number);
    if (number_input_outcome != INPUT_SUCCESS) {
        return number_input_outcome;
    }
    if (temp_number > MAX_NUMBER_COUNT) {
        return INPUT_INVALID_VALUE;
    }
    *out_number_count = (unsigned long) temp_number;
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
        default:
            fprintf(stderr, "Unknown error during input!\n");
            break;
    }
}

static input_outcome input_sequence(const unsigned long number_count, unsigned long long array[MAX_NUMBER_COUNT]) {
    if (array == NULL) {
        return INPUT_NULL_PTR;
    }
    if (number_count > MAX_NUMBER_COUNT) {
        return INPUT_INVALID_ARGUMENT;
    }

    unsigned long long temp_number = 0ULL;
    for (unsigned long i = 0UL; i < number_count; i++) {
        const input_outcome number_input_outcome = input_number(&temp_number);
        if (number_input_outcome != INPUT_SUCCESS) {
            return number_input_outcome;
        }
        array[i] = temp_number;
    }
    return INPUT_SUCCESS;
}

static unsigned long count_triplets(const unsigned long number_count, const unsigned long long array[MAX_NUMBER_COUNT]) {
    unsigned long triplets_count = 0UL;
    if (array == NULL || number_count < 3UL) {
        return triplets_count;
    }

    for (unsigned long k = 1UL; k < number_count - 1UL; k++) {
        const unsigned long long array_k = array[k];
        const unsigned long right_room = number_count - 1UL - k;
        const unsigned long max_delta = k < right_room ? k : right_room;
        for (unsigned long delta = 1UL; delta <= max_delta; delta++) {
            if (array[k - delta] + array[k + delta] == 2ULL * array_k) {
                triplets_count++;
            }
        }
    }
    return triplets_count;
}
