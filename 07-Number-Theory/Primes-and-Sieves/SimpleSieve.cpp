/*
 * ============================================================================
 *  ALGORITHM: Sieve of Eratosthenes storing the Smallest Prime Factor
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  primeSieve() fills sieve[i] with the smallest prime factor of i for every
 *  1 <= i < mxN (mxN = 2e5). It starts with sieve[i] = i and, for each prime
 *  i with i*i < mxN, stamps i on the multiples j = i*i, i*i+i, ... that are
 *  still untouched. Afterwards: i >= 2 is prime  <=>  sieve[i] == i.
 *  Time O(N log log N), memory O(N) ints. sieve[0] = 0, sieve[1] = 1.
 *  LinearSieve.cpp does the same in strict O(N) and also collects the primes.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Primality of many numbers <= 1e6 - 1e7 in O(1) each.
 *  - Fast factorization of array elements (CSES "Counting Divisors",
 *    "Common Divisors" style tasks).
 *  - Counting primes in ranges with a prefix sum over (sieve[i] == i).
 *  - Number of distinct prime factors / square-free checks for all i < N.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Factorize x: while (x > 1) { p = sieve[x]; while (x % p == 0) x /= p; }
 *    (SieveFactorization.cpp is this file plus that loop).
 *  - The outer condition `i*i < mxN` keeps i*i inside int; if you change it
 *    to `i < mxN`, j = i*i overflows for i > 46340, so make j a long long.
 *  - Only need a yes/no table? Use bitset<mxN> or vector<bool> to cut
 *    memory by 32x and reach ~1e8.
 *  - Remember 1 is not prime although sieve[1] == 1.
 *  - Build a primes vector afterwards by scanning for sieve[i] == i.
 *
 * ============================================================================
 */

const int mxN = 2e5;
int sieve[mxN];
void primeSieve(){
    for(int i=1; i<mxN; i++){
        sieve[i] = i;
    }
    for(int i=2; i*i<mxN; i++){
        if(sieve[i]==i){
            for(int j= i*i; j<mxN; j = j + i){
                if(sieve[j]==j){
                    sieve[j] = i;
                }
            }
        }
    }
}
