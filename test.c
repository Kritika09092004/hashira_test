#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Convert string number (value) in given base to decimal
long long convertToDecimal(const char* value, int base) {
    long long result = 0;
    while (*value) {
        char c = *value++;
        int digit;

        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'f') digit = 10 + (c - 'a');
        else if (c >= 'A' && c <= 'F') digit = 10 + (c - 'A');
        else {
            printf("Invalid character in number: %c\n", c);
            exit(1);
        }

        result = result * base + digit;
    }
    return result;
}

// Process one JSON file
void processFile(const char *filename, int alpha) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open %s\n", filename);
        return;
    }

    char buffer[4096];
    fread(buffer, 1, sizeof(buffer), file);
    fclose(file);

    // Extract base and value (just take "2" entry for example)
    char baseStr[20], valueStr[200];
    if (sscanf(buffer, " { \"keys\": { \"n\": %*d , \"k\": %*d }, \"2\": { \"base\": \"%[^\"]\", \"value\": \"%[^\"]\" }", baseStr, valueStr) < 2) {
        printf("Failed to parse JSON in %s\n", filename);
        return;
    }

    int base = atoi(baseStr);
    long long beta = convertToDecimal(valueStr, base);

    // Quadratic coefficients
    int a = 1;
    int b = -(alpha + beta);
    long long c = (long long)alpha * beta;

    printf("\n=== Processing file: %s ===\n", filename);
    printf("Given root (alpha) = %d\n", alpha);
    printf("Other root (beta from JSON, base %d = %s) = %lld\n", base, valueStr, beta);
    printf("Quadratic equation: %dx^2 + (%d)x + (%lld) = 0\n", a, b, c);

    // Discriminant method
    long long D = (long long)b * b - 4 * a * c;
    printf("Discriminant (D) = %lld\n", D);

    if (D > 0) {
        double r1 = (-b + sqrt(D)) / (2.0 * a);
        double r2 = (-b - sqrt(D)) / (2.0 * a);
        printf("Roots (real & distinct): %.2f , %.2f\n", r1, r2);
    } else if (D == 0) {
        double r = -b / (2.0 * a);
        printf("Roots (real & equal): %.2f\n", r);
    } else {
        double real = -b / (2.0 * a);
        double imag = sqrt(-D) / (2.0 * a);
        printf("Roots (complex): %.2f + %.2fi , %.2f - %.2fi\n", real, imag, real, imag);
    }
}

int main() {
    int alpha = 2; // given root

    processFile("cJSON.json", alpha);
    processFile("c1JSON.json", alpha);

    return 0;
}
