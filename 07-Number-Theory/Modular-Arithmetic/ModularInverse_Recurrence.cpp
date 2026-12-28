/*
 * ============================================================================
 *  ALGORITHM: Modular Inverses of 1..p-1 in Linear Time (recurrence)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  calculate_modInverse_intRange(p) returns a vector inv where inv[i] is the
 *  inverse of i modulo the PRIME p, for every 1 <= i < p, in O(p) total.
 *  From p = (p / i) * i + (p % i) taken mod p one gets
 *      inv[i] = -(p / i) * inv[p % i]   (mod p),
 *  and p % i < i is already known. The code stores it as a non-negative
 *  residue: (p - (p / i) * inv[p % i] % p) % p. Index by the number itself;
 *  inv[0] is a meaningless 1.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Printing / using the inverse of every i in [1, n] modulo a prime
 *    (Luogu-style "inverse table" tasks).
 *  - Building inverse factorials: ifact[i] = ifact[i-1] * inv[i].
 *  - Expected-value DPs that divide by i at every step (harmonic sums
 *    mod p, coupon collector).
 *  - Small prime moduli in Lucas theorem or Wilson theorem exercises.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The vector has size p (indices 0..p-1), so memory is O(p): only use it
 *    as-is for small primes.
 *  - Usually you want inverses only up to n with a big modulus: give the
 *    function two arguments, size the vector n + 1 and loop i <= n while
 *    keeping p as the modulus (requires n < p).
 *  - (p / i) * inv[p % i] can reach ~p^2, so the product is done in
 *    long long (the 1LL factor); that is safe for any p that fits in int.
 *  - p must be prime; for composite p, p % i can hit a non-invertible value.
 *  - Single inverse instead of a table: pow(a, p - 2) or ExtendedGCD.cpp.
 *
 * ============================================================================
 */

// p%i = p-(p/i)*i; mod Equation;
// p%i = -(p/i)*i(mod p): %p to both sides
// inv[i] = -(p/i)*inv[p%i] : /(i*(p%i))
vector<int> calculate_modInverse_intRange(int p){
    vector<int> inv(p, 1);
    for(int i =2; i<p; ++i){
        inv[i] = (p-(1LL*(p/i)*inv[p%i])%p)%p;
    }
    return inv;
}
