/*
 * ============================================================================
 *  ALGORITHM: Linear Sieve (smallest prime factor + "last prime <= i" table)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  pre() runs the linear (Euler) sieve: every composite p*i is marked exactly
 *  once, by its smallest prime factor p, so the whole thing is O(maxN) time
 *  and memory. It fills:
 *    spf[i]  = smallest prime factor of i (spf[i] == i  <=>  i is prime, i>=2)
 *    prms    = all primes < maxN in increasing order
 *    lst[i]  = largest prime <= i (0 for i < 2)
 *  `maxN` is NOT defined in this file; define it before (const int maxN = ...).
 *  Variant LinearSieve_V2.cpp is the same sieve without the lst[] table and
 *  with its own constant N.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - O(log n) factorization of many numbers <= maxN by walking x /= spf[x].
 *  - Count / list primes up to 1e7 (CSES "Counting Divisors" style queries).
 *  - "Nearest prime not exceeding x" queries in O(1) via lst[x].
 *  - Computing any multiplicative function (phi, mu, d, sigma) in O(n) by
 *    extending the inner loop.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Multiplicative functions: inside the inner loop, if p == spf[i] then
 *    p divides i (use the "repeated prime" formula), else f[p*i] = f[p]*f[i].
 *  - The order of the break test matters: `p*i >= maxN` is checked first, so
 *    p*i never overflows int for maxN up to ~1e9.
 *  - Want "next prime >= i" instead of lst? Fill a table from the right:
 *    nxt[i] = (spf[i] == i ? i : nxt[i+1]).
 *  - Prefix count of primes: cnt[i] = cnt[i-1] + (spf[i] == i).
 *  - Memory: two int arrays of maxN; drop lst[] if you do not need it.
 *  - spf[0] = spf[1] = 0, so never loop `while (x != 1) x /= spf[x]` on x = 0.
 *
 * ============================================================================
 */

int spf[maxN],lst[maxN];
vector<int> prms;
void pre(){
    for(int i = 2;i<maxN;++i){
        if(spf[i]==0){
            spf[i] = i;
            prms.push_back(i);
        }
        for(auto&p:prms){
            if(p*i>=maxN||p>spf[i]) break;
            spf[p*i]=p;
        }
    }
    for(int i=1;i<maxN;++i){
        if(spf[i]==i) lst[i] = i;
        else lst[i] = lst[i-1];
    }
}
