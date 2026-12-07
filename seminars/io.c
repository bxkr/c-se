#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "number.h"

void readDigits(char **out_str) {
    assert(out_str != NULL);

    scanf("%ms[^\n]", out_str);
}


void numCtor(number_t *num, signed char *digits_str) {
    assert(num != NULL);
    assert(digits_str != NULL);

    // TODO: case when digits_str is empty string

    if (digits_str[0] == '-') {
        num->sign = -1;
        digits_str += 1;
    }

    size_t nums_len = strlen(digits_str);
    char *tmp = calloc(nums_len, sizeof(char));

    assert(tmp != NULL);

    num->digits = tmp;

    for (size_t idx = 0; idx < nums_len; ++idx) {
        assert(isdigit(digits_str[idx]) != 0);
        num->digits[num->size - idx - 1] = digits_str[idx] - '0';
    }
}