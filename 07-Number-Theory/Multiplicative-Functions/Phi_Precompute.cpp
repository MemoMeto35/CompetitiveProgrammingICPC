/*
 * ============================================================================
 *  ALGORITHM: Euler Totient Table via the Divisor-Sum Identity
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  pre() computes phi[i] (count of 1 <= k <= i with gcd(k, i) = 1) for all
 *  i < mxN (mxN = 2e5) using  sum_{d | n} phi(d) = n.  It starts with
 *  phi[i] = i - 1 (n minus phi(1)) and then, for i in increasing order,
 *  subtracts the already-final phi[i] from every proper multiple j = 2i, 3i..
 *  Time O(N log N) (harmonic sum), memory O(N). No primes needed.
 *  TotientFunction.cpp builds the same table with the prime-product formula
 *  in O(N log log N); Phi_Single.cpp handles one large n.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Sum of gcd(i, n) for i = 1..n = sum_{d | n} d * phi(n / d)
 *    (SPOJ "GCDEX", UVa "GCD Extreme").
 *  - Count pairs (a, b) with a < b <= n and gcd(a, b) = 1: prefix sums of phi
 *    (Farey sequence length, visible lattice points).
 *  - Reducing huge exponents: a^b mod m with b mod phi(m) (Euler theorem,
 *    power towers).
 *  - Number of elements of each order in a cyclic group, necklace counting
 *    with Burnside.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The same "subtract from multiples" loop inverts ANY relation
 *    f(n) = sum_{d | n} g(d): start g = f and subtract g[i] from g[j].
 *  - phi[0] is left 0 (global); phi[1] = 1.
 *  - For N >= 1e7 prefer TotientFunction.cpp or a linear sieve; N log N
 *    starts to hurt.
 *  - Sums of phi up to 1e7 overflow int: accumulate into long long.
 *  - Under `#define int long long` the table doubles in size.
 *
 * ============================================================================
 */

const int mxN  = 2e5;
int phi[mxN];
void pre(){
    phi[1] = 1;
    for(int i = 2; i<mxN; ++i) phi[i] = i-1;
    for(int i = 2; i<mxN; ++i){
        for(int j = 2*i; j<mxN; j+=i){
            phi[j]-=phi[i];
        }
    }
}
