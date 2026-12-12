#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#define EXIT_IF_ERROR(outcome)            \
    do {                                  \
        if ((outcome) != INPUT_SUCCESS) { \
            print_input_error((outcome)); \
            return EXIT_FAILURE;          \
        }                                 \
    } while (0)

static const double MAX_SEGMENT_DISTANCE = 100.0;
static const double MIN_ACCELERATION = -10.0;
static const double MAX_ACCELERATION = 10.0;
static const double STARTING_VELOCITY = 0.0;
static const double EPS = 1e-6;

enum {
    MIN_SEGMENT_COUNT = 1,
    MAX_SEGMENT_COUNT = 100,
};

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_INVALID_VALUE = 3,
} input_outcome;

static input_outcome input_segment_count(int *out_segment_count);

static input_outcome input_distance(double *out_distance);

static input_outcome input_acceleration(double *out_acceleration);

static void print_input_error(input_outcome error);

static input_outcome input_segment_distances(int segment_count, double distances_array[MAX_SEGMENT_COUNT]);

static input_outcome input_accelerations_and_solve(int segment_count, const double distances_array[MAX_SEGMENT_COUNT],
                                                   double *out_time);

static void print_answer(double time);

int main(void) {
    static double distances[MAX_SEGMENT_COUNT];
    int segment_count = 0;
    const input_outcome segment_count_input_outcome = input_segment_count(&segment_count);
    EXIT_IF_ERROR(segment_count_input_outcome);
    const input_outcome distances_input_outcome = input_segment_distances(segment_count, distances);
    EXIT_IF_ERROR(distances_input_outcome);
    double time = 0.0;
    const input_outcome accelerations_input_outcome = input_accelerations_and_solve(segment_count, distances, &time);
    EXIT_IF_ERROR(accelerations_input_outcome);
    print_answer(time);
    return EXIT_SUCCESS;
}

static input_outcome input_segment_count(int *out_segment_count) {
    if (out_segment_count == NULL) {
        return INPUT_NULL_PTR;
    }
    int temp_number = 0;
    if (scanf("%d", &temp_number) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (temp_number < MIN_SEGMENT_COUNT || temp_number > MAX_SEGMENT_COUNT) {
        return INPUT_INVALID_VALUE;
    }
    *out_segment_count = temp_number;
    return INPUT_SUCCESS;
}

static input_outcome input_distance(double *out_distance) {
    if (out_distance == NULL) {
        return INPUT_NULL_PTR;
    }
    double temp_number = 0.0;
    if (scanf("%lf", &temp_number) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    const bool is_valid = temp_number > 0.0 && temp_number <= MAX_SEGMENT_DISTANCE; // !is_valid to reject NaN
    if (!is_valid) {
        return INPUT_INVALID_VALUE;
    }
    *out_distance = temp_number;
    return INPUT_SUCCESS;
}

static input_outcome input_acceleration(double *out_acceleration) {
    if (out_acceleration == NULL) {
        return INPUT_NULL_PTR;
    }
    double temp_number = 0.0;
    if (scanf("%lf", &temp_number) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (!(temp_number >= MIN_ACCELERATION && temp_number <= MAX_ACCELERATION)) { // !(...) to reject NaN
        return INPUT_INVALID_VALUE;
    }
    *out_acceleration = temp_number;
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

static input_outcome input_segment_distances(const int segment_count, double distances_array[MAX_SEGMENT_COUNT]) {
    if (distances_array == NULL) {
        return INPUT_NULL_PTR;
    }
    for (int i = 0; i < segment_count; i++) {
        const input_outcome distance_input_outcome = input_distance(&distances_array[i]);
        if (distance_input_outcome != INPUT_SUCCESS) {
            return distance_input_outcome;
        }
    }
    return INPUT_SUCCESS;
}

static input_outcome input_accelerations_and_solve(const int segment_count,
                                                   const double distances_array[MAX_SEGMENT_COUNT], double *out_time) {
    if (distances_array == NULL || out_time == NULL) {
        return INPUT_NULL_PTR;
    }
    double sum_time = 0.0;
    double current_velocity = STARTING_VELOCITY;
    double current_acceleration = 0.0;
    for (int i = 0; i < segment_count; i++) {
        const input_outcome acceleration_input_outcome = input_acceleration(&current_acceleration);
        if (acceleration_input_outcome != INPUT_SUCCESS) {
            return acceleration_input_outcome;
        }
        const double new_velocity_squared = current_velocity * current_velocity +
                                            2.0 * current_acceleration * distances_array[i];
        if (new_velocity_squared < -EPS) { // vasya stopped
            return INPUT_INVALID_VALUE;
        }
        const double new_velocity = new_velocity_squared >= 0.0 ? sqrt(new_velocity_squared) : 0.0; // treat [-EPS; 0) as 0.0
        if (current_velocity < EPS && new_velocity < EPS) { // division by zero
            return INPUT_INVALID_VALUE;
        }
        sum_time += 2.0 * distances_array[i] / (current_velocity + new_velocity);
        current_velocity = new_velocity;
    }
    *out_time = sum_time;
    return INPUT_SUCCESS;
}

static void print_answer(const double time) {
    printf("%.4f\n", time);
}
