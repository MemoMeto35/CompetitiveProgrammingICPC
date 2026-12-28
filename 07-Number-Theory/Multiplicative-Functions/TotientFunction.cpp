/*
 * ============================================================================
 *  ALGORITHM: Euler Totient Sieve (prime-product formula)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  calculate_totient() fills tot[i] = phi(i) for all i < N (N = 2e5).
 *  It starts with tot[i] = i (iota) and, for every prime i (detected by
 *  tot[i] still being i), applies the factor (1 - 1/i) to each multiple j:
 *  tot[j] = tot[j] / i * (i - 1). Time O(N log log N), memory O(N).
 *  tot[0] = 0, tot[1] = 1. Needs <numeric> for iota.
 *  Phi_Precompute.cpp builds the same table in O(N log N) from the divisor
 *  identity; Phi_Single.cpp computes one value in O(sqrt(n)).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Many phi(n) queries with n up to 1e6 - 1e7 (SPOJ "ETF").
 *  - Number of reduced fractions with denominator <= n (Farey sequence,
 *    Project Euler 72): prefix sums of tot.
 *  - Sum over pairs of gcd(i, j) for 1 <= i < j <= n (SPOJ "GCDEX").
 *  - Counting coprime pairs / visible grid points from the origin.
 *  - Exponent reduction mod phi(m) for many different moduli.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Divide BEFORE multiplying (as the code does) so tot[j] never exceeds j
 *    and stays an exact integer.
 *  - The primality test `tot[i] == i` works because a composite i has
 *    already been reduced by a smaller prime when the loop reaches it.
 *  - Pair-gcd sums: G[n] = G[n-1] + sum_{d | n, d < n} d * tot[n / d], done
 *    with one more harmonic loop.
 *  - Prefix sums of tot grow like 3 n^2 / pi^2: use long long.
 *  - For N = 1e7+ a linear sieve (LinearSieve_V2.cpp + phi rule) is faster.
 *
 * ============================================================================
 */

const int N = 2e5;
int tot[N];
void calculate_totient() {
    iota(tot, tot+N, 0);
    for (int i = 2; i < N; i++) {
        if (tot[i]==i) { 
            for (int j = i; j < N; j += i) {
                // j is divisible by i
                // i is prime
                tot[j] /= i;
                tot[j] *= (i - 1);
            }
        }
    }
}
