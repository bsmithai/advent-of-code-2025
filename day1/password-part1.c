#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct GenerationResult {
    int newPosition;
};

struct GenerationResult NegativeLGenerator(int n, int r) {
    struct GenerationResult result;

    n = (100 - abs((n - r)) % 100) % 100;
    result.newPosition = n;
    return result;
}

struct GenerationResult PositiveLGenerator(int n, int r) {
    struct GenerationResult result;

    n = (n - r) % 100;
    result.newPosition = n;
    return result;
}

struct GenerationResult RGenerator(int n, int r) {
    struct GenerationResult result;

    n = (n + r) % 100;
    result.newPosition = n;
    return result;
}

// In order to stay within the range of 0-99 cyclically, I used a finite cyclic group from
// abstract algebra. The group is Z/100Z, which consists of the integers modulo 100.
int CountZeros(char* filename) {
    FILE* fptr;

    fptr = fopen(filename, "r");
    char ch;
    char direction;
    int location = 0;
    int n = 50;
    int r = 0;
    int dR = 0;
    int dL = 0;
    int zeroCount = 0;
    struct GenerationResult res;
    while ((ch = fgetc(fptr)) != EOF) {
        if (ch == '\n') {
            if (r != 0) {
                switch (direction) {
                    case 'R':
                        dR = 100 - n;
                        res = RGenerator(n, r);
                        n = res.newPosition;
                        break;
                    case 'L':
                        dL = n;

                        if (n - r < 0) {
                            res = NegativeLGenerator(n, r);
                            n = res.newPosition;
                            break;
                        }

                        res = PositiveLGenerator(n, r);
                        n = res.newPosition;
                        break;
                    default:
                        break;
                }
            }
            if (n == 0) {
                zeroCount++;
            }

            location = 0;
            r = 0;
            continue;
        }

        location++;

        if (location == 1) {
            direction = ch;
            continue;
        }

        r = r * 10;
        r = (ch - '0') + r;
    }
    printf("Zero count: %d\n", zeroCount);

    return zeroCount;
}

int main() {
    CountZeros("input");
    return 0;
}
