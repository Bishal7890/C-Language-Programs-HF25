// sieve.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BITGET(A,i)  ((A[(i)>>3] >> ((i)&7)) & 1)
#define BITSET(A,i)  (A[(i)>>3] |=  (1u << ((i)&7)))
#define BITCLR(A,i)  (A[(i)>>3] &= ~(1u << ((i)&7)))

int main(void) {
    int n = 100000; // change as you like
    int oddCount = (n - 1) / 2;                 // represent odds only: idx k -> number 2k+3
    unsigned char *bits = calloc((oddCount + 7) / 8, 1);
    if (!bits) return 1;

    int limit = (int)((sqrt(n) - 3) / 2);
    for (int i = 0; i <= limit; i++) {
        if (!BITGET(bits, i)) {
            int p = 2*i + 3;
            for (long j = (1L*i + (long)p)*i + p; j < oddCount; j += p) BITSET(bits, (int)j);
        }
    }

    // Print primes
    printf("2 ");
    for (int i = 0; i < oddCount; i++) if (!BITGET(bits, i)) printf("%d ", 2*i + 3);
    printf("\n");
    free(bits);
}
