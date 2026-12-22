#define _POSIX_C_SOURCE 200809L
#include <alloca.h>
#include <stdint.h>
#include<stdio.h>
#include <sys/types.h>
#include <time.h>
#include<string.h>

static double bottomup_dp(void);
static double topdown_dp(int);

#define R 24690
#define B 12345

static void show_time(const char *name, int started, const struct timespec *start) {
    struct timespec end;
    int stopped = clock_gettime(CLOCK_MONOTONIC, &end);
    if (started == 0 && stopped == 0) {
        double elapsed_s = (end.tv_sec - start->tv_sec)
                         + (end.tv_nsec - start->tv_nsec) / 1e9;
        fprintf(stderr, "%s elapsed time: %.6f seconds\n", name, elapsed_s);
    } else {
        fprintf(stderr, "%s elapsed time unavailable\n", name);
    }
}

int main(void) {
    struct timespec start;
    double (*ptr)(void) = bottomup_dp;
    double (*ptr1)(int) = topdown_dp;

    /* Time each solver separately. show_time stops the clock before printing. */
    int started = clock_gettime(CLOCK_MONOTONIC, &start);
    double bottom = ptr();
    show_time("bottomup", started, &start);
    printf("bottomup-> %.10f\n", bottom);

    started = clock_gettime(CLOCK_MONOTONIC, &start);
    double top = ptr1(R);
    show_time("topdown", started, &start);
    printf("topdown-> %.10f\n", top);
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
 *
 * Both solvers update one row in place, from left to right. Before
 * writing dp[b], dp[b-1] already holds P(r,b-1) for the current row
 * and dp[b] still holds P(r-2,b) from the previous row.
 * The loop starts at b = 1, so dp[0] stays zero for every positive r.
 */

static double bottomup_dp(void) {
    /* Set P(0,b) to 1.0 for b > 0. memset would repeat a byte value. */
    double dp[B+1];
    dp[0] = 0.0;
    for (int b = 1; b <= B; ++b) {
        dp[b] = 1.0;
    }

    /* The initial red count is even and reds leave in pairs. */
    for (int r = 2;r <= R;r += 2) {
        for (int b = 1;b <= B;++b) {
            dp[b] = (2 * b * dp[b-1] + (r-1) * dp[b]) / (r + 2*b -1);
        }
    }

    return dp[B];
}


static double topdown_dp(int r) {
    /* All recursive calls share this row. Only the call stack grows with r. */
    static double dp[B+1];

    if (r == 0) {
        dp[0] = 0;
        for (int i = 1;i <= B;++i) {
            dp[i] = 1;
        }

        return dp[B];
    }

    /* The recursive call fills row r-2. Build row r as the stack unwinds. */
    topdown_dp(r-2);
    for (int b = 1;b <= B;++b) {
        dp[b] = (2 * b * dp[b-1] + (r-1) * dp[b]) / (r + 2*b -1);
    }

    return dp[B];
}



