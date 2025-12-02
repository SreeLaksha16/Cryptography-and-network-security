

#include <stdio.h>
#include <math.h>

int main(void) {
    int n = 25;
    long double fact = 1.0L;
    long double log2sum = 0.0L;

    for (int i = 1; i <= n; ++i) {
        fact *= (long double)i;
        log2sum += log2((long double)i);
    }

    
    printf("Number of possible Playfair keys (ignoring equivalent keys):\n");
    printf("  %d! = %.6Le\n\n", n, fact);

    printf("Log2(25!) = %.12Lf\n", log2sum);
    printf("=> 25! ˜ 2^%.6Lf (so about 2^%.0Lf)\n", log2sum, floor(log2sum + 0.5L));

    
    long double intpart;
    long double frac = modfl(log2sum, &intpart);
    long double mant = powl(2.0L, frac);
    printf("\nDecimal approx: %.6Le ˜ %.6Lf × 2^%.0Lf\n", fact, mant, intpart);

    return 0;
}

