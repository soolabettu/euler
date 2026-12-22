#define _POSIX_C_SOURCE 200809L
#include <alloca.h>
#include <stdint.h>
#include<stdio.h>
#include <sys/types.h>
#include<string.h>
#include <time.h>

static double bottomup_dp(int ,int);
static double topdown_dp(int);

#define R 24690
#define B 12345

int main(void) {
    struct timespec start, end;
    double (*ptr)(int, int);
    double (*ptr1)(int);
    int started = clock_gettime(CLOCK_MONOTONIC, &start);
    //ptr = &bottomup_dp;
    ptr1 = &topdown_dp;
    (*ptr1)(R);
    printf("%.10f\n", (*ptr1)(R));
    int stopped = clock_gettime(CLOCK_MONOTONIC, &end);
    if (started == 0 && stopped == 0) {
        double elapsed_s = (end.tv_sec - start.tv_sec)
                         + (end.tv_nsec - start.tv_nsec) / 1e9;
        fprintf(stderr, "Elapsed time: %.6f seconds\n", elapsed_s);
    } else {
        fprintf(stderr, "Elapsed time unavailable\n");
    }
}


/*
 * P(r,b) is the probability that only black cards remain at the end.
 * With one colour left, P(0,b) = 1 for b > 0 and P(r,0) = 0 for r > 0.
 *
 * Two black cards go back into the deck, so we can condition on the
 * first draw that changes the deck. Count the possible unordered pairs:
 *   mixed:  r*b pairs discard one black card, leaving (r,b-1)
 *   red-red: r*(r-1)/2 pairs discard both reds, leaving (r-2,b)
 * Divide both counts by r/2 to get weights 2*b and r-1. Their sum
 * normalizes the weighted average of the two successor probabilities.
 */

static double bottomup_dp(int x, int y) {
    /* Start with the row for zero red cards. */
    double old_dp[y+1];
    for (int i = 0;i <= y;++i) {
        old_dp[i] = 1;
    }

    /* The initial red count is even and reds leave in pairs. */
    for (int r = 2;r <= x;r += 2) {
        double dp[y+1];
        /* Each new row starts with P(r,0) = 0. */
        memset(dp, 0, sizeof(dp));
        /* Moving left to right gives us P(r,b-1) in dp[b-1].
         * The previous row still holds P(r-2,b) in old_dp[b]. */
        for (int b = 1;b <= y;++b) {
            dp[b] = (2 * b * dp[b-1] + (r-1) * old_dp[b]) / (r + 2*b -1);
        }

        for (int i = 0;i <= y;++i) {
            old_dp[i] = dp[i];
        }
    }

    return old_dp[y];
}


static double topdown_dp(int r) {
    static double dp[B+1];
    static double old_dp[B+1];
    static double *p1 = dp;
    static double *p2 = old_dp;

    if (r == 0) {
        p2[0] = 0;
        for (int i = 1;i <= B;++i) {
            p2[i] = 1;
        }

        return p2[B];
    }

    topdown_dp(r-2);
    for (int b = 1;b <= B;++b) {
        p1[b] = (2 * b * p1[b-1] + (r-1) * p2[b]) / (r + 2*b -1);
    }

    double *temp = p1;
    p1 = p2;
    p2 = temp;
    return p2[B];
}



