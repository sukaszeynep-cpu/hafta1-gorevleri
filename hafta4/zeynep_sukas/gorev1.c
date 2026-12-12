#include <stdio.h>

int main() {
    unsigned int n = 11;
    int count = 0;

    while (n > 0) {
        count += n & 1;
        n = n >> 1;
    }

    printf("Number of 1 bits: %d\n", count);

    return 0;
}
