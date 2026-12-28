/*
 * ============================================================================
 *  ALGORITHM: nCr mod p by the Multiplicative Formula (no precomputation)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  ncr(n, r) computes C(n, r) mod `mod` as the product over i = 1..r of
 *  (n - i + 1) / i, with each division done by the Fermat inverse
 *  powr(i, mod - 2). It first replaces r by min(r, n - r).
 *  Time O(min(r, n-r) * log mod), memory O(1) - useful when n is too large
 *  for factorial tables but r is small. Requires: typedef `ll`, a global
 *  PRIME `mod`, and powr() from FastPower.cpp. The same routine appears as
 *  ncrLoop() in ModularArithmetic.cpp (which also has the O(1) table ncr).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - C(n, r) mod 1e9+7 with n up to 1e9 and r up to ~1e5 - 1e6.
 *  - Stars and bars with a huge number of items but few boxes:
 *    C(n + k - 1, k - 1).
 *  - Inclusion-exclusion over a handful of constraints where each term is a
 *    binomial with a huge top (CSES-style "bounded stars and bars").
 *  - A single binomial query where building a 1e6 table is wasteful.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Returns 0 when r < 0 or r > n (checked before taking min(r, n-r)).
 *  - Each factor (n - i + 1) is reduced mod `mod` before multiplying, so n
 *    can be as large as ~9e18 without overflowing long long.
 *  - Needs min(r, n-r) < mod, otherwise some i is a multiple of mod and has
 *    no inverse; for n >= mod combine with Lucas (ModularArithmetic.cpp).
 *  - Remove the log factor: accumulate numerator and denominator separately
 *    and do ONE powr(den, mod - 2) at the end.
 *  - The loop counter is int: fine for r up to 2e9, but such r is far too
 *    slow anyway.
 *
 * ============================================================================
 */

ll ncr(ll n, ll r){
    if(r < 0 || r > n) return 0;
    r = min(r, n-r);
    ll res  = 1;
    for(int i = 1; i<=r; ++i){
        res = res*((n-i+1)%mod)%mod;
        res = res*powr(i, mod-2)%mod;
    }
    return res;
}
