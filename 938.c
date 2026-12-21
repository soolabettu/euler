#define _POSIX_C_SOURCE 200809L
#include <alloca.h>
#include <stdint.h>
#include<stdio.h>
#include <sys/types.h>
#include<string.h>
#include <time.h>

static double fun(int, int);
static void bottomup_dp();

int main(void) {
    struct timespec start, end;
    int started = clock_gettime(CLOCK_MONOTONIC, &start);
    double result = fun(24690, 12345);
    int stopped = clock_gettime(CLOCK_MONOTONIC, &end);
    printf("%.10f\n", result);
    if (started == 0 && stopped == 0) {
        double elapsed_s = (end.tv_sec - start.tv_sec)
                         + (end.tv_nsec - start.tv_nsec) / 1e9;
        fprintf(stderr, "Elapsed time: %.6f seconds\n", elapsed_s);
    } else {
        fprintf(stderr, "Elapsed time unavailable\n");
    }

    bottomup_dp();
}

double dict[24691][12346];

static double fun(int r, int b) {
    if (r == 0) {
        return 1;
    }

    if (b == 0) {
        return 0;
    }

    if (dict[r][b] != 0) {
        return dict[r][b];
    }

    double p =  (2 * b * fun(r, b-1) + (r-1) * fun(r-2, b)) / (r+2*b-1);
    dict[r][b] = p;
    return p;
}



static void bottomup_dp() {
    dict[0][1] = 1;
    for (int i =0;i <= 12345;++i) {
        dict[0][i] = 1;
    }

    for (int i =0;i <= 24690;++i) {
        dict[i][0] = 0;
    }

    dict[1][0] = 0;
    for (int r = 2;r <= 24690;r += 2) {
        for (int b = 1;b <= 12345;++b) {
            dict[r][b] = (2 * b * dict[r][b-1] + (r-1) * dict[r-2][b]) / (r + 2*b -1);
        }
    }

    printf("%.10f\n", dict[24690][12345]);
}
