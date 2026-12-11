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
    VIEW_SIZE = 8,
    MIN_HEIGHT = 0,
    MAX_HEIGHT = 100,
    VASYA_MISTAKE = -1,
};

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_INVALID_VALUE = 3,
} input_outcome;

static input_outcome input_height(int *out_height);

static input_outcome input_view(int heights[VIEW_SIZE]);

static void print_input_error(input_outcome error);

static int count_max_cubes(const int front_heights[VIEW_SIZE], const int right_heights[VIEW_SIZE]);

static void print_answer(int cubes_count);

int main(void) {
    static int front_heights[VIEW_SIZE];
    static int right_heights[VIEW_SIZE];
    const input_outcome front_input_outcome = input_view(front_heights);
    EXIT_IF_ERROR(front_input_outcome);
    const input_outcome right_input_outcome = input_view(right_heights);
    EXIT_IF_ERROR(right_input_outcome);
    print_answer(count_max_cubes(front_heights, right_heights));
    return EXIT_SUCCESS;
}

static input_outcome input_height(int *out_height) {
    if (out_height == NULL) {
        return INPUT_NULL_PTR;
    }
    int temp_height = 0;
    if (scanf("%d", &temp_height) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (temp_height < MIN_HEIGHT || temp_height > MAX_HEIGHT) {
        return INPUT_INVALID_VALUE;
    }
    *out_height = temp_height;
    return INPUT_SUCCESS;
}

static input_outcome input_view(int heights[VIEW_SIZE]) {
    if (heights == NULL) {
        return INPUT_NULL_PTR;
    }
    for (int i = 0; i < VIEW_SIZE; i++) {
        const input_outcome height_input_outcome = input_height(&heights[i]);
        if (height_input_outcome != INPUT_SUCCESS) {
            return height_input_outcome;
        }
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

static int count_max_cubes(const int front_heights[VIEW_SIZE], const int right_heights[VIEW_SIZE]) {
    if (front_heights == NULL || right_heights == NULL) {
        return VASYA_MISTAKE;
    }
    int max_front = 0;
    int max_right = 0;
    for (int i = 0; i < VIEW_SIZE; i++) {
        const int front = front_heights[i];
        const int right = right_heights[i];
        max_front = front > max_front ? front : max_front;
        max_right = right > max_right ? right : max_right;
    }
    if (max_front != max_right) {
        return VASYA_MISTAKE;
    }
    int cubes_count = 0;
    for (int i = 0; i < VIEW_SIZE; i++) {
        const int front = front_heights[i];
        for (int j = 0; j < VIEW_SIZE; j++) {
            const int right = right_heights[j];
            cubes_count += front < right ? front : right;
        }
    }
    return cubes_count;
}

static void print_answer(const int cubes_count) {
    printf("%d\n", cubes_count);
}
