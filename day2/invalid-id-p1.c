#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    FILE* fptr;

    fptr = fopen("input", "r");

    char ch;
    unsigned long long lower = 0;
    unsigned long long upper = 0;
    int location = 0;
    int lower_upper = 0;
    unsigned long long invalidIDTotal = 0;

    while ((ch = fgetc(fptr)) != EOF) {
        if (ch == '\n') {
            lower_upper = 0;
            lower = 0;
            upper = 0;
            continue;
        }
        if (ch == '-') {
            lower_upper = 1;
            location = 0;
            upper = 0;
            continue;
        }
        if (ch == ',') {
            // Here check for invalid IDs now that lower and upper bounds are set
            printf("Lower Bound: %llu, Upper Bound: %llu\n", lower, upper);
            for (unsigned long long id = lower; id <= upper; id++) {
                double log = log10(id);
                unsigned long long lenOfId = floor(log) + 1;
                double half_power = (int)pow(10, lenOfId / 2);
                if (lenOfId % 2 == 0) {
                    unsigned long long upper_bound = 0;
                    unsigned long long lower_bound = 0;

                    upper_bound = id / half_power;
                    lower_bound = id % (unsigned long long)half_power;

                    if (upper_bound == lower_bound) {
                        invalidIDTotal += id;
                    }
                }
            }
            lower_upper = 0;
            location = 0;
            lower = 0;
            continue;
        }
        if (lower_upper == 0) {
            location++;
            lower = (unsigned long long)lower * 10 + (ch - '0');
            continue;
        } else {
            upper = (unsigned long long)upper * 10 + (ch - '0');
            continue;
        }
        lower = 0;
        upper = 0;
    }

    printf("Total of Invalid IDs: %llu\n", invalidIDTotal);
    return 0;
}
