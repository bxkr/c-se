#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

static const int K_MIN = 1;
static const int K_MAX = 31;
static const unsigned int BITS_IN_UINT32 = 32u; // to avoid magic number

typedef enum {
    INPUT_SUCCESS,
    INPUT_NULL_PTR,
    INPUT_READ_ERROR,
    INPUT_INVALID_VALUE
} input_outcome;

static input_outcome input_data(uint32_t *out_N, unsigned int *out_k);

static void print_input_error(input_outcome error);

static uint32_t ror32(uint32_t N, unsigned int k);

static void print_answer(uint32_t answer);

int main(void) {
    uint32_t N = 0;
    unsigned int k = 0;
    const input_outcome data_input_outcome = input_data(&N, &k);
    if (data_input_outcome != INPUT_SUCCESS) {
        print_input_error(data_input_outcome);
        return EXIT_FAILURE;
    }

    const uint32_t result = ror32(N, k);
    print_answer(result);
    return EXIT_SUCCESS;
}

static input_outcome input_data(uint32_t *out_N, unsigned int *out_k) {
    if (out_N == NULL || out_k == NULL) {
        return INPUT_NULL_PTR;
    }
    int64_t temp_n = 0;
    int temp_k = 0;
    if (scanf("%" SCNd64 "%d", &temp_n, &temp_k) != 2) { // NOLINT(*-err34-c)
        return INPUT_READ_ERROR;
    }
    if (temp_n < 0 || temp_n > (int64_t) UINT32_MAX || temp_k < K_MIN || temp_k > K_MAX) {
        return INPUT_INVALID_VALUE;
    }
    *out_N = (uint32_t) temp_n;
    *out_k = (unsigned int) temp_k;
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

static uint32_t ror32(const uint32_t N, const unsigned int k) {
    const unsigned int shift = k % BITS_IN_UINT32;
    if (shift == 0u) {
        return N;
    }
    return (N >> shift) | (N << (BITS_IN_UINT32 - shift));
}

static void print_answer(const uint32_t answer) {
    printf("%" PRIu32 "\n", answer);
}
