/*
 * ============================================================================
 *  ALGORITHM: Euler Totient of a Single Number (trial division)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  phi(n) returns the number of integers in [1, n] coprime to n, using
 *  phi(n) = n * product over primes p | n of (1 - 1/p). It trial-divides n
 *  up to sqrt(n); for each prime p found it removes all copies of p and does
 *  res -= res / p; a leftover n > 1 is one more prime. Time O(sqrt(n)),
 *  memory O(1). Returns 1 for n <= 1. Requires `ll` (typedef long long ll).
 *  For a whole table use Phi_Precompute.cpp or TotientFunction.cpp.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Euler theorem: a^phi(m) = 1 (mod m) for gcd(a, m) = 1; modular inverse
 *    for a non-prime modulus is a^(phi(m) - 1).
 *  - Power towers a^(b^(c^...)) mod m using the chain m, phi(m), phi(phi(m))..
 *  - Count x in [1, n] with gcd(x, n) = d: it is phi(n / d).
 *  - Sum of gcd(i, n) over i (iterate the divisors d of n, call phi(n / d)).
 *  - Number of generators of Z_n / primitive roots mod p: phi(p - 1).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - `i*i <= n` is safe in long long for n up to ~9e18, but the loop is then
 *    3e9 steps; realistic limit is n ~ 1e12 - 1e14. Beyond that factor with
 *    PollardRho.cpp and apply res -= res / p per distinct prime.
 *  - Generalized Euler (non-coprime base): for b >= phi(m),
 *    a^b = a^(b mod phi(m) + phi(m)) (mod m).
 *  - Speed up with the 6k +- 1 wheel from FastTrialFactorization.cpp or a
 *    precomputed prime list.
 *  - phi(0) is reported as 1 here; guard it if 0 can appear.
 *  - Sum of numbers <= n coprime to n is n * phi(n) / 2 for n > 1.
 *
 * ============================================================================
 */

ll phi(ll n){
    if(n<=1) return 1;
    ll res = n;
    for(ll i = 2; i*i<=n; ++i){
        if(n%i) continue;
        while(n%i==0){
            n/=i;
        }
        res-=res/i;
    }
    if(n>1) res-=res/n;
    return (res);
}
