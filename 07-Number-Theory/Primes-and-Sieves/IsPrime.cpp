/*
 * ============================================================================
 *  ALGORITHM: Primality Test by Trial Division (6k +- 1 wheel)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  isPrime(n) answers "is n prime?" for a single number. After handling
 *  n <= 3 and multiples of 2 and 3, it only tries divisors of the form
 *  6k-1 and 6k+1 (i = 5, 11, 17, ... and i+2) up to sqrt(n), because every
 *  prime > 3 has that form. Time O(sqrt(n) / 3), memory O(1).
 *  Returns false for n <= 1. No macros needed; works with plain int or with
 *  `#define int long long`.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Single / few primality queries with n up to ~1e12 (about 3e5 iterations).
 *  - "Find the next prime >= n" by scanning upward (prime gaps are tiny).
 *  - Checking the leftover cofactor after dividing out small primes.
 *  - Goldbach-style brute force: test n - p for small primes p.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The loop bound is written `i <= n / i` instead of `i*i <= n` so it
 *    cannot overflow, even for n close to the maximum of the type.
 *  - Many queries on values <= 1e7: use a sieve (SimpleSieve.cpp,
 *    LinearSieve.cpp) and answer in O(1).
 *  - n up to 1e18: switch to MillerRabin.cpp (O(log^3 n) per query).
 *  - Return i instead of false to get the smallest prime factor
 *    (that is exactly SmallestPrimeFactor.cpp).
 *  - To iterate only over primes up to sqrt(n), precompute them with a sieve;
 *    that cuts the loop by another factor of ~ln(n) / 3.
 *
 * ============================================================================
 */

bool isPrime(int n){
  if(n <= 1)
      return false;
  if(n==2 || n==3)
      return true;
  if(n%2==0 || n%3==0)
      return false;
  for(int i=5; i<=n/i; i+=6){
      if(n%i ==0 || n%(i+2)==0)
          return false;
  }
  return true;
}
