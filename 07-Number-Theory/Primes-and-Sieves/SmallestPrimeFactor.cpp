/*
 * ============================================================================
 *  ALGORITHM: Smallest Prime Factor of a Single Number (trial division, 6k +- 1)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  leastPrime(n) returns the smallest prime that divides n, or n itself when
 *  n is prime. There is no sieve/table here: it is the
 *  same 6k +- 1 trial division as IsPrime.cpp, but it returns the divisor it
 *  finds instead of a boolean. Time O(sqrt(n) / 3), memory O(1).
 *  For n <= 1 it returns n unchanged (0, 1 or a negative value).
 *  For a precomputed table of smallest prime factors for all i < N, see
 *  SimpleSieve.cpp / LinearSieve.cpp.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Smallest divisor > 1 of n (e.g. "split n into equal groups, minimize
 *    group size"; largest proper divisor is n / leastPrime(n)).
 *  - Primality check: n >= 2 is prime iff leastPrime(n) == n.
 *  - Factorizing one number by repeatedly dividing out leastPrime(n).
 *  - Games / greedy where each move subtracts or divides by the smallest
 *    prime factor.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The loop bound is written `i <= n / i` instead of `i*i <= n` so it
 *    cannot overflow, even for n close to the maximum of the type.
 *  - Repeated calls n /= leastPrime(n) give the full factorization, but each
 *    call restarts from 2; FastTrialFactorization.cpp does it in one pass.
 *  - Many queries with n <= 1e7: replace by an spf[] table from a sieve
 *    (O(1) per query).
 *  - Greatest prime factor: keep dividing by the least factor; the last
 *    value > 1 is the answer.
 *
 * ============================================================================
 */

int leastPrime(int n){
    if(n <= 1)
        return n;
    if(n==2 || n==3)
        return n;
    if(n%2==0)
        return 2;
    if(n%3==0)
        return 3;
    for(int i=5; i<=n/i; i+=6){
        if(n%i==0)
            return i;
        if(n%(i+2)==0)
            return i+2;
    }
    return n;
}
