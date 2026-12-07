#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    if (scanf("%d", &a) != 0 && scanf("%d", &b)) {
        printf("%d", a+b);
        printf("\n");
    }
}