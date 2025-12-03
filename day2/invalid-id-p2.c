#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int getValidID(int lastBound, unsigned long long id, int smallestPrime, int lenOfId, int i) {
    if (smallestPrime == 0) return 0;
    if (i == lenOfId / smallestPrime) {
        if (lastBound == id % (int)pow(10, smallestPrime)) {
            return 1;
        }
        return 0;
    }
    if (lastBound == 0) {
        return getValidID(
            id / (int)pow(10, lenOfId - smallestPrime * i) % ((int)pow(10, smallestPrime)), id,
            smallestPrime, lenOfId, i + 1);
    }
    if (lastBound ==
        id / (int)pow(10, lenOfId - smallestPrime * i) % ((int)pow(10, smallestPrime))) {
        return getValidID(lastBound, id, smallestPrime, lenOfId, i + 1);
    }

    return 0;
}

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
            for (unsigned long long id = lower; id <= upper; id++) {
                double log = log10(id);
                unsigned long long lenOfId = floor(log) + 1;
                double half_power = (int)pow(10, lenOfId / 2);
                unsigned long long currentInvalidID = 0;

                for (int i = 1; i < sizeof(unsigned long long); i++) {
                    if (lenOfId % i == 0) {
                        if (lenOfId == i) {
                            break;
                        }
                        int smallestPrime = i;
                        int isInvalidID = getValidID(0, id, smallestPrime, lenOfId, 1);
                        if (isInvalidID && currentInvalidID != id) {
                            invalidIDTotal += id;
                            currentInvalidID = id;
                            continue;
                        }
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
