#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

// Extract base and value from JSON entry like "  "1": { "base": "10", "value": "123" }"
void extractBaseValue(const char* buffer, const char* key, int* base, char* valueStr) {
    char search[10];
    sprintf(search, "\"%s\"", key);  // e.g. "1"
    char* pos = strstr(buffer, search);
    if (!pos) {
        printf("Key %s not found\n", key);
        exit(1);
    }
    sscanf(pos, " \"%*[^\"]\" : { \"base\" : \"%d\" , \"value\" : \"%[^\"]\" ", base, valueStr);
}

// Solve quadratic using Lagrange interpolation with 3 points
void lagrangeInterpolation(int x[], long long y[], double* a, double* b, double* c) {
    double x1 = x[0], x2 = x[1], x3 = x[2];
    double y1 = y[0], y2 = y[1], y3 = y[2];

    *a = ( y1/((x1-x2)*(x1-x3)) +
           y2/((x2-x1)*(x2-x3)) +
           y3/((x3-x1)*(x3-x2)) );

    *b = ( -(y1*(x2+x3))/((x1-x2)*(x1-x3)) 
         - (y2*(x1+x3))/((x2-x1)*(x2-x3)) 
         - (y3*(x1+x2))/((x3-x1)*(x3-x2)) );

    *c = ( y1*(x2*x3)/((x1-x2)*(x1-x3)) +
           y2*(x1*x3)/((x2-x1)*(x2-x3)) +
           y3*(x1*x2)/((x3-x1)*(x3-x2)) );
}

int main() {
    char *files[] = {"cJSON.json", "c1JSON.json"};
    for (int f = 0; f < 2; f++) {
        FILE* file = fopen(files[f], "r");
        if (!file) {
            printf("Could not open %s\n", files[f]);
            continue;
        }

        char buffer[8192];
        fread(buffer, 1, sizeof(buffer), file);
        fclose(file);

        int x[3] = {1, 2, 3};
        long long y[3];
        char valueStr[200];
        int base;

        for (int i = 0; i < 3; i++) {
            char key[5];
            sprintf(key, "%d", x[i]);
            extractBaseValue(buffer, key, &base, valueStr);
            y[i] = convertToDecimal(valueStr, base);
        }

        double a, b, c;
        lagrangeInterpolation(x, y, &a, &b, &c);

        // Print only constant term
        printf("From %s => c = %.2f\n", files[f], c);
    }

    return 0;
}
