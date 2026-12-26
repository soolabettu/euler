/*
 * Project Euler 307 - Chip Defects
 * https://projecteuler.net/problem=307
 *
 * Each of k = 20,000 defects independently lands on one of n = 1,000,000
 * equally likely chips. Find the probability that some chip gets at least
 * three defects. Count the complementary event first.
 *
 * Let P_r be the probability of the following complete distribution:
 *     r chips with two defects, k - 2r with one, n - k + r with none.
 * These cases are disjoint and cover every way to avoid triples. Thus
 * the exact answer is 1 - (P_0 + P_1 + ... + P_10000).
 *
 * Choose which chips have each occupancy, then assign the k distinct
 * defects. Swapping the two defects on any paired chip changes nothing,
 * so divide by 2 for each pair. There are n^k equally likely assignments.
 *
 *   P_r = n! / (r! (k - 2r)! (n - k + r)!) * k! / (2^r n^k)
 *
 * Taking the ratio cancels the large factorials. Only the current term
 * and a running sum are needed, giving O(k) time and O(1) extra space.
 */
#include<stdio.h>

static
void solve();

int main() {
    solve();
    return 0;
}

static void solve() {
    long double pprev = 1, pnext = 0;
    long double prod = 1;
    /* Compute P_0. Given i distinct chips already hit, the next defect
     * must land on one of the n - i unused chips. Multiply these
     * conditional probabilities, using floating-point division. */
    for (int i =0;i <= 19999;++i) {
        prod = (1000000-i) / (1000000.0L);
        pprev *= prod;
    }

    /* Diagnostic: P_0 is about 3.64e-88, so fixed-point output rounds
     * it to zero. The stored value still seeds the recurrence below. */
    printf("%.10Lf\n", pprev);

    /* The exact sum starts with P_0. Starting at zero here omits P_0
     * from the sum, which has no effect at ten decimal places. */
    long double sum = 0;

    /*
     * On entry to iteration r, pprev already holds P_r. Canceling
     * factorials in P_(r+1) / P_r gives
     *
     *   P_(r+1) = P_r * (k - 2r)(k - 2r - 1)
     *                 / (2(r + 1)(n - k + r + 1)).
     *
     * Here n - k + 1 = 980001. The index r counts pairs BEFORE the step.
     *   r = 0     uses P_0 to compute and add P_1
     *   r = 1     uses P_1 to compute and add P_2
     *   r = 9999  uses P_9999 to compute and add P_10000
     * Starting at r = 1 would apply the P_2 / P_1 ratio to P_0.
     * The inclusive bound takes one extra step at r = 10000. No single
     * defects remain to pair, so the factor k - 2r makes that term zero.
     */
    for (int r = 0;r <= 10000;++r) {
        pnext = (pprev*(20000 - 2*r - 1)*(20000-2*r)) / (2.0L*(r+1)*(980001 + r));
        pprev = pnext;
        sum += pnext;
    }

    /* Subtract the probability of avoiding triples from one. */
    printf("%.10Lf\n", 1-sum);
}
