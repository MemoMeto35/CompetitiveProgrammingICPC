/*
 * ============================================================================
 *  ALGORITHM: Linear Sieve (smallest prime factor), compact version
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  sieve() computes spf[i] = smallest prime factor of every i < N and the
 *  sorted list `primes`, in O(N) time: each composite i * primes[j] is set
 *  exactly once, with primes[j] <= spf[i] guaranteeing primes[j] is its
 *  smallest prime factor. spf[i] == i  <=>  i is prime (i >= 2);
 *  spf[0] = spf[1] = 0. N is 1e5 + 9 here - raise it as needed.
 *  Same algorithm as LinearSieve.cpp; that file additionally builds
 *  lst[i] = largest prime <= i and expects an external maxN.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Factorize up to ~1e6 numbers <= N in O(log x) each with spf[].
 *  - Enumerate primes up to 1e7 as a building block (segmented sieve,
 *    trial division by primes only, prime gaps).
 *  - Divisor count / divisor sum / phi / mobius tables in O(N).
 *  - GCD / LCM problems that need the prime exponents of every array value.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Factorization loop: while (x > 1) { p = spf[x]; while (x % p == 0)
 *    x /= p, e++; }.
 *  - Add phi in the same loop: phi[i*p] = phi[i] * (p == spf[i] ? p : p-1).
 *    Mobius: mu[i*p] = (p == spf[i] ? 0 : -mu[i]).
 *  - `i * primes[j] < N` is evaluated in int; safe as long as N < ~1e9
 *    because the loop stops at the first product that reaches N.
 *  - For N around 1e8 the int spf[] array is 400 MB: switch to a bitset
 *    sieve or SieveUpTo1e9.cpp if you only need the primes.
 *  - `sz` is cached per i; primes pushed for this i are included, which is
 *    required (i prime must mark i*i).
 *
 * ============================================================================
 */

const int N = 1e5 + 9;

int spf[N];
vector<int> primes;
void sieve() {
  for(int i = 2; i < N; i++) {
    if (spf[i] == 0) spf[i] = i, primes.push_back(i);
    int sz = primes.size();
    for (int j = 0; j < sz && i * primes[j] < N && primes[j] <= spf[i]; j++) {
      spf[i * primes[j]] = primes[j];
    }
  }
}
