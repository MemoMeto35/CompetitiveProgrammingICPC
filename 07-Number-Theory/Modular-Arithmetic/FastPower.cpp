/*
 * ============================================================================
 *  ALGORITHM: Binary (Fast) Modular Exponentiation
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  powr(a, b) returns a^b mod `mod` in O(log b) multiplications by scanning
 *  the bits of b: multiply the result by the current a when the bit is set,
 *  then square a. Requires a global `mod` and the typedef `ll` (long long);
 *  b must be >= 0. FastPower_V2.cpp is the same loop with the modulus passed
 *  as a parameter and plain `int` types.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - a^b mod m for huge b (CSES "Exponentiation", "Exponentiation II").
 *  - Modular inverse for prime mod: powr(a, mod - 2) (Fermat).
 *  - nCr mod p with factorials and inverse factorials (nCr_Loop.cpp calls
 *    this powr).
 *  - Closed forms such as geometric series, 2^n subsets counts,
 *    (n-1)! style Wilson / Fermat checks.
 *  - Polynomial rolling-hash powers.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - `a` is reduced into [0, mod) on entry, so huge or negative bases are
 *    fine and the result is always non-negative.
 *  - mod above ~3e9 overflows a * a in long long: switch the products to
 *    __int128 (see mul_mod in MillerRabin.cpp).
 *  - With mod == 1 and b == 0 it returns 1, not 0; start with res = 1 % mod
 *    if that matters.
 *  - Power tower a^(b^c) mod p: reduce the exponent mod (p - 1), i.e.
 *    powr(a, powr_with_mod_p_minus_1(b, c)).
 *  - The same loop works for matrices, permutations or any associative
 *    operation (replace *, and 1 by the identity).
 *
 * ============================================================================
 */

ll powr(ll a, ll b) {
    ll res = 1;
    a %= mod; if (a < 0) a += mod;
    while (b>0) {
        if (b & 1) res *= a, res %= mod;
        a *= a; a %= mod;
        b /= 2;
    }
    return res;
}
