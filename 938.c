#define _POSIX_C_SOURCE 200809L
#include <alloca.h>
#include <stdint.h>
#include<stdio.h>
#include <sys/types.h>
#include<string.h>
#include <time.h>

static double fun(int, int);
static double bottomup_dp(int ,int);

int main(void) {
    struct timespec start, end;
    double (*ptr)(int, int);
    int started = clock_gettime(CLOCK_MONOTONIC, &start);
    ptr = &fun;
    ptr = &bottomup_dp;
    printf("%.10f\n", (*ptr)(24690, 12345));
    int stopped = clock_gettime(CLOCK_MONOTONIC, &end);
    if (started == 0 && stopped == 0) {
        double elapsed_s = (end.tv_sec - start.tv_sec)
                         + (end.tv_nsec - start.tv_nsec) / 1e9;
        fprintf(stderr, "Elapsed time: %.6f seconds\n", elapsed_s);
    } else {
        fprintf(stderr, "Elapsed time unavailable\n");
    }
}

double dict[24691][12346];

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
