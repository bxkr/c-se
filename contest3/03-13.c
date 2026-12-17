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

enum {
    MIN_NUMBER_LIMIT = 1,
    MAX_NUMBER_LIMIT = 14,
    MIN_SEQUENCE_LENGTH = 1
};

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_INVALID_VALUE = 3
} input_outcome;

static input_outcome input_bounded_int(int *out_number, int min, int max);

static void print_input_error(input_outcome error);

static void print_sequence(const int sequence[MAX_NUMBER_LIMIT], int sequence_length);

static bool advance_sequence(int sequence[MAX_NUMBER_LIMIT], int number_limit, int sequence_length);

static void print_ascending_sequences(int number_limit, int sequence_length);

int main(void) {
    int number_limit = 0;
    const input_outcome limit_input_outcome = input_bounded_int(&number_limit, MIN_NUMBER_LIMIT, MAX_NUMBER_LIMIT);
    EXIT_IF_ERROR(limit_input_outcome);
    int sequence_length = 0;
    const input_outcome length_input_outcome = input_bounded_int(&sequence_length, MIN_SEQUENCE_LENGTH, number_limit);
    EXIT_IF_ERROR(length_input_outcome);
    print_ascending_sequences(number_limit, sequence_length);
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

static void print_sequence(const int sequence[MAX_NUMBER_LIMIT], const int sequence_length) {
    for (int i = 0; i < sequence_length - 1; i++) {
        printf("%d ", sequence[i]);
    }
    printf("%d\n", sequence[sequence_length - 1]);
}

static bool advance_sequence(int sequence[MAX_NUMBER_LIMIT], const int number_limit, const int sequence_length) {
    const int max_first_element = number_limit - sequence_length;
    int position = sequence_length - 1;
    while (position >= 0 && sequence[position] == max_first_element + position) {
        position--;
    }
    if (position < 0) {
        return false;
    }
    sequence[position]++;
    for (int i = position + 1; i < sequence_length; i++) {
        sequence[i] = sequence[i - 1] + 1;
    }
    return true;
}

static void print_ascending_sequences(const int number_limit, const int sequence_length) {
    int current_sequence[MAX_NUMBER_LIMIT] = {0};
    for (int i = 0; i < sequence_length; i++) {
        current_sequence[i] = i;
    }
    do {
        print_sequence(current_sequence, sequence_length);
    } while (advance_sequence(current_sequence, number_limit, sequence_length));
}