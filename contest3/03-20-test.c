#include <stdio.h>

void f(unsigned x)
{
    long long s = 0;
    unsigned i;
    for (i = 0; s <= x; i++) {
        s += 2 * i + 1;
    }
    printf("x: %u, s: %lld, i: %u, answer: %u\n", x, s, i, x * (i - 1));
}

int main(void) {
    for (int x = 0; x < 20; x++) {
        f(x);
    }
}