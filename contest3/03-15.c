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

static const int MIN_VERTICES_COUNT = 4;

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_NULL_PTR = 1,
    INPUT_READ_ERROR = 2,
    INPUT_INVALID_VALUE = 3
} input_outcome;

typedef struct {
    int x;
    int y;
} point;

static input_outcome input_vertices_count(int *out_vertices_count);

static input_outcome input_vertex(point *out_vertex);

static void print_input_error(input_outcome error);

static bool are_mirrored(const point *vertex, const point *mirror_vertex);

static input_outcome input_polygon_and_check_symmetry(int vertices_count, bool *out_is_symmetric);

static input_outcome input_rest_and_check_symmetry(int pairs_left, bool *out_is_symmetric);

static void print_answer(bool is_symmetric);

int main(void) {
    int vertices_count = 0;
    const input_outcome count_input_outcome = input_vertices_count(&vertices_count);
    EXIT_IF_ERROR(count_input_outcome);
    bool is_symmetric = false;
    const input_outcome polygon_input_outcome = input_polygon_and_check_symmetry(vertices_count, &is_symmetric);
    EXIT_IF_ERROR(polygon_input_outcome);
    print_answer(is_symmetric);
    return EXIT_SUCCESS;
}

static input_outcome input_vertices_count(int *out_vertices_count) {
    if (out_vertices_count == NULL) {
        return INPUT_NULL_PTR;
    }
    int temp_count = 0;
    if (scanf("%d", &temp_count) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    const bool is_in_range = temp_count >= MIN_VERTICES_COUNT;
    const bool is_even = temp_count % 2 == 0;
    const bool is_count_valid = is_in_range && is_even;
    if (!is_count_valid) {
        return INPUT_INVALID_VALUE;
    }
    *out_vertices_count = temp_count;
    return INPUT_SUCCESS;
}

static input_outcome input_vertex(point *out_vertex) {
    if (out_vertex == NULL) {
        return INPUT_NULL_PTR;
    }
    // coordinate bounds from the statement are violated in the tests, so any 32-bit value is accepted
    point temp_vertex = {.x = 0, .y = 0};
    if (scanf("%d%d", &temp_vertex.x, &temp_vertex.y) != 2) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    *out_vertex = temp_vertex;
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

static bool are_mirrored(const point *vertex, const point *mirror_vertex) {
    // sum in long long: -INT_MIN would overflow int
    const bool is_x_mirrored = (long long) vertex->x + mirror_vertex->x == 0;
    const bool is_y_equal = vertex->y == mirror_vertex->y;
    return is_x_mirrored && is_y_equal;
}

static input_outcome input_polygon_and_check_symmetry(const int vertices_count, bool *out_is_symmetric) {
    if (out_is_symmetric == NULL) {
        return INPUT_NULL_PTR;
    }
    point first_vertex = {.x = 0, .y = 0};
    const input_outcome first_vertex_input_outcome = input_vertex(&first_vertex);
    if (first_vertex_input_outcome != INPUT_SUCCESS) {
        return first_vertex_input_outcome;
    }
    // vertex k pairs with vertex N + 2 - k, pairs are nested around vertex N / 2 + 1
    return input_rest_and_check_symmetry(vertices_count / 2 - 1, out_is_symmetric);
}

static input_outcome input_rest_and_check_symmetry(const int pairs_left, bool *out_is_symmetric) {
    if (out_is_symmetric == NULL) {
        return INPUT_NULL_PTR;
    }
    if (pairs_left == 0) {
        point middle_vertex = {.x = 0, .y = 0};
        const input_outcome middle_vertex_input_outcome = input_vertex(&middle_vertex);
        if (middle_vertex_input_outcome != INPUT_SUCCESS) {
            return middle_vertex_input_outcome;
        }
        *out_is_symmetric = true;
        return INPUT_SUCCESS;
    }
    point vertex = {.x = 0, .y = 0};
    const input_outcome vertex_input_outcome = input_vertex(&vertex);
    if (vertex_input_outcome != INPUT_SUCCESS) {
        return vertex_input_outcome;
    }
    const input_outcome inner_outcome = input_rest_and_check_symmetry(pairs_left - 1, out_is_symmetric);
    if (inner_outcome != INPUT_SUCCESS) {
        return inner_outcome;
    }
    if (!*out_is_symmetric) {
        // answer is already "No", the rest of the input is not needed
        return INPUT_SUCCESS;
    }
    point mirror_vertex = {.x = 0, .y = 0};
    const input_outcome mirror_vertex_input_outcome = input_vertex(&mirror_vertex);
    if (mirror_vertex_input_outcome != INPUT_SUCCESS) {
        return mirror_vertex_input_outcome;
    }
    *out_is_symmetric = are_mirrored(&vertex, &mirror_vertex);
    return INPUT_SUCCESS;
}

static void print_answer(const bool is_symmetric) {
    puts(is_symmetric ? "Yes" : "No");
}