#include <stdio.h>

static const int N_MIN = 1;
static const int N_MAX = 100;

static int solve(int);

int main(void) {
    int N = 0;
    if (scanf("%d", &N) != 0) {
        if (!(N >= N_MIN && N <= N_MAX)) {
            printf("Invalid N value! Requiring ");
            printf("%d", N_MIN);
            printf(" <= N <= ");
            printf("%d", N_MAX);
            printf(".\n");
            return 1;
        }
        printf("%d", solve(N));
    }
}

static int solve(const int N) {
    const int sum = (1+N)*N/2;
    return sum*sum;
}