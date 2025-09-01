#include <stdio.h>
#include <string.h>
#include <stdlib.h>

long long convertToDecimal(const char *value, int base) {
    long long result = 0;
    int len = strlen(value);

    for (int i = 0; i < len; i++) {
        char c = value[i];
        int digit;

        if (c >= '0' && c <= '9')
            digit = c - '0';
        else if (c >= 'a' && c <= 'f')
            digit = 10 + (c - 'a');
        else if (c >= 'A' && c <= 'F')
            digit = 10 + (c - 'A');
        else {
            printf("Invalid digit %c for base %d\n", c, base);
            exit(1);
        }

        if (digit >= base) {
            printf("Invalid digit %c for base %d\n", c, base);
            exit(1);
        }

        result = result * base + digit;
    }

    return result;
}

void multiplyPolynomial(long long coeffs[], int *degree, long long root) {
    long long newCoeffs[100] = {0};

    for (int i = 0; i <= *degree; i++) {
        newCoeffs[i]     += coeffs[i];
        newCoeffs[i + 1] -= root * coeffs[i];
    }

    (*degree)++;
    for (int i = 0; i <= *degree; i++) {
        coeffs[i] = newCoeffs[i];
    }
}

void solveSampleCase() {
    printf("=== Sample Case ===\n");

    int k = 3;
    char *values[] = {"4", "111", "12"};
    int bases[] = {10, 2, 10};

    long long roots[10];
    for (int i = 0; i < k; i++) {
        roots[i] = convertToDecimal(values[i], bases[i]);
    }

    long long coeffs[50] = {0};
    int degree = 0;
    coeffs[0] = 1;

    for (int i = 0; i < k; i++) {
        multiplyPolynomial(coeffs, &degree, roots[i]);
    }

    printf("Polynomial coefficients:\n");
    for (int i = 0; i <= degree; i++) {
        printf("%lld ", coeffs[i]);
    }
    printf("\n\n");
}

void solveSecondCase() {
    printf("=== Second Case ===\n");

    int k = 7;
    char *values[] = {
        "13444211440455345511",
        "aed7015a346d635",
        "6aeeb69631c227c",
        "e1b5e05623d881f",
        "316034514573652620673",
        "2122212201122002221120200210011020220200",
        "20120221122211000100210021102001201112121"
    };
    int bases[] = {6, 15, 15, 16, 8, 3, 3};

    long long roots[10];
    for (int i = 0; i < k; i++) {
        roots[i] = convertToDecimal(values[i], bases[i]);
    }

    long long coeffs[200] = {0};
    int degree = 0;
    coeffs[0] = 1;

    for (int i = 0; i < k; i++) {
        multiplyPolynomial(coeffs, &degree, roots[i]);
    }

    printf("Polynomial coefficients:\n");
    for (int i = 0; i <= degree; i++) {
        printf("%lld ", coeffs[i]);
    }
    printf("\n\n");
}

int main() {
    solveSampleCase();
    solveSecondCase();
    return 0;
}
