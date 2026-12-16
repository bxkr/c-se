#include <stdio.h>
#include <stdlib.h>

typedef enum {
    INPUT_SUCCESS = 0,
    INPUT_READ_ERROR = 1
} input_outcome;

static input_outcome solve(void);

static void print_input_error(input_outcome error);

int main(void) {
    const input_outcome solve_outcome = solve();
    if (solve_outcome != INPUT_SUCCESS) {
        print_input_error(solve_outcome);
        return EXIT_FAILURE;
    }
    putchar('\n');
    return EXIT_SUCCESS;
}

static input_outcome solve(void) {
    int odd_element = 0;
    if (scanf("%d", &odd_element) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (odd_element == 0) {
        return INPUT_SUCCESS;
    }
    printf("%d ", odd_element);
    int even_element = 0;
    if (scanf("%d", &even_element) != 1) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (even_element == 0) {
        return INPUT_SUCCESS;
    }
    const input_outcome solve_outcome = solve();
    if (solve_outcome != INPUT_SUCCESS) {
        return solve_outcome;
    }
    printf("%d ", even_element);
    return INPUT_SUCCESS;
}

static void print_input_error(const input_outcome error) {
    switch (error) {
        case INPUT_SUCCESS:
            break;
        case INPUT_READ_ERROR:
            fprintf(stderr, "Input error!\n");
            break;
        default:
            fprintf(stderr, "Unknown error during input!\n");
            break;
    }
}
