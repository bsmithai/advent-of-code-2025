#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct GenerationResult {
    int newPosition;
    int zeroCountIncrement;
};

struct GenerationResult NegativeLGenerator(int n, int r) {
    struct GenerationResult result;
    int zc = 0;
    int dL = n;

    if (n != 0 && r % 100 >= dL) {
        zc++;
    }
    zc += r / 100;

    n = (100 - abs((n - r)) % 100) % 100;
    result.newPosition = n;
    result.zeroCountIncrement = zc;
    return result;
}

struct GenerationResult PositiveLGenerator(int n, int r) {
    struct GenerationResult result;
    int zc = 0;
    int dL = n;

    if (n != 0 && r % 100 >= dL) {
        zc++;
    }
    zc += r / 100;

    n = (n - r) % 100;
    result.newPosition = n;
    result.zeroCountIncrement = zc;
    return result;
}

struct GenerationResult RGenerator(int n, int r) {
    struct GenerationResult result;
    int zc = 0;
    int dR = 100 - n;

    if (n != 0 && r % 100 >= dR) {
        zc++;
    }
    zc += r / 100;

    n = (n + r) % 100;

    result.newPosition = n;
    result.zeroCountIncrement = zc;
    return result;
}

// In order to stay within the range of 0-99 cyclically, I used a finite cyclic group from
// abstract algebra. The group is Z/100Z, which consists of the integers modulo 100.
// For keeping track of the number of times we pass 0 when using the generator, I kept track of
// the floor division of the absolute value of the rotation after having checked if 0 was passed
// by checking the distance to 0 from the current position in the L or R direction.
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
                        zeroCount += res.zeroCountIncrement;
                        break;
                    case 'L':
                        dL = n;

                        if (n - r < 0) {
                            res = NegativeLGenerator(n, r);
                            n = res.newPosition;
                            zeroCount += res.zeroCountIncrement;
                            break;
                        }

                        res = PositiveLGenerator(n, r);
                        n = res.newPosition;
                        zeroCount += res.zeroCountIncrement;
                        break;
                    default:
                        break;
                }
            }
            // if (n == 0) {
            //     zeroCount++;
            // }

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
    CountZeros("p2-dataset");
    CountZeros("input");
    return 0;
}
