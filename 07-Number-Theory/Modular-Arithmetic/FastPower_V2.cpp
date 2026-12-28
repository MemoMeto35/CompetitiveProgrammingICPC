/*
 * ============================================================================
 *  ALGORITHM: Binary (Fast) Modular Exponentiation, modulus as parameter
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  fastExpo(a, n, MOD) returns a^n mod MOD in O(log n): for each bit of n
 *  (lowest first) multiply ans by a if the bit is 1, then square a.
 *  Differs from FastPower.cpp only in style: the modulus is an argument
 *  instead of a global, and everything is typed `int`, so the file expects
 *  `#define int long long` (otherwise a * a overflows for MOD > 46340).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - a^n mod m with a different m per query (CSES "Exponentiation").
 *  - Nested exponents a^(b^c): inner call with MOD - 1, outer with MOD
 *    (CSES "Exponentiation II").
 *  - Modular inverse under a prime: fastExpo(a, MOD - 2, MOD).
 *  - Fermat / Miller-Rabin style witness checks for small moduli.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The default modulus is 1000000007, so fastExpo(a, n) with two arguments
 *    works mod 1e9+7; pass a third argument (or edit the default) for any
 *    other modulus.
 *  - a is reduced into [0, MOD) on entry, so large or negative bases are fine.
 *  - n must be non-negative; a negative n never terminates correctly
 *    (arithmetic shift keeps the sign).
 *  - For MOD up to 1e18 use __int128 products.
 *  - Drop the `%` lines to get plain integer power (watch overflow).
 *
 * ============================================================================
 */

int fastExpo(int a,int n, int MOD = 1000000007){
    int ans = 1;
    a %= MOD;
    if(a<0) a += MOD;

    while(n>0){
        int last_bit = (n&1);
        if(last_bit){
            ans = ans * a;
            ans %= MOD;
        }
        a = (a*a);
        a%=MOD;
        n = n>>1;
    }
    return ans;
}
