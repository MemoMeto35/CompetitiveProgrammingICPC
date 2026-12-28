/*
 * ============================================================================
 *  ALGORITHM: Modular Combinatorics Toolkit (factorials, nCr, Lucas,
 *             stars and bars)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Bundle for binomials modulo a prime `mod` (1e9+7). Call init() once: it
 *  builds fact[0..N] and invFact[0..N] (N = 2e6+2) in O(N + log mod) using
 *  one Fermat inverse and a backward pass. Then:
 *    fast_pow(b, e)     b^e mod, O(log e)
 *    mul(a, b)          safe product mod
 *    ncr(n, r)          C(n, r) in O(1), 0 if r < 0 or r > n, needs n <= N
 *    lucas(n, r)        C(n, r) mod p by base-p digits (Lucas theorem)
 *    ncrLoop(n, r)      C(n, r) in O(min(r, n-r) * log mod), n may be huge
 *    starsAndBars(n, k) C(n+k-1, k-1): n identical items into k boxes
 *  Requires the typedef `ll` (long long).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Up to 1e6 binomial queries mod 1e9+7 (CSES "Binomial Coefficients").
 *  - Distributing identical objects (CSES "Distributing Apples"), counting
 *    non-negative solutions of x1 + ... + xk = n.
 *  - Lattice paths, Catalan numbers C(2n, n) / (n+1), multinomials
 *    (CSES "Creating Strings II").
 *  - C(n, r) mod a small prime with n up to 1e18 (Lucas).
 *  - C(n, r) with n ~ 1e9 - 1e18 but small r (ncrLoop).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - lucas() indexes fact[] with every base-mod digit of n, so it is meant
 *    for a small prime mod (such as 1e5+3 or 1e6+3) with N set to mod - 1
 *    (N >= mod would make fact[N] = 0 and break init()). An assert stops
 *    the run if a digit exceeds N (e.g. n > N with the default mod = 1e9+7)
 *    instead of reading out of bounds; needs <cassert>.
 *  - ncrLoop returns 0 when r < 0 or r > n, and needs min(r, n-r) < mod
 *    (otherwise some i has no inverse).
 *  - fast_pow(0, 0) is 1; fast_pow(0, e) is 0 for e > 0.
 *  - Memory: two long long arrays of 2e6 ~ 32 MB; shrink N to the real bound.
 *  - Positive variant of stars and bars (each box >= 1): C(n-1, k-1).
 *  - Kummer (the comment in the code): the exponent of p in C(n, r) equals
 *    the number of carries when adding r and n-r in base p.
 *  - nPr = fact[n] * invFact[n-r]; inverse of i = invFact[i] * fact[i-1].
 *
 * ============================================================================
 */

int const mod = 1e9+7 , N = 2e6+2;
long long fact[N+1], invFact[N+1];
ll fast_pow(ll base, ll power){
    ll res = 1;
    base = base % mod;
    if (base == 0) return power == 0;
    while (power > 0)
    {
        if (power & 1)
            res = (res*base) % mod;
        power = power>>1;
        base = (base*base) % mod;
    }
    return res;
}
void init(){
    fact[0]=1;
    for(int i=1;i<=N;++i) fact[i]=fact[i-1]*i%mod;
    invFact[N]=fast_pow(fact[N],mod-2);
    for(int i=N;i>0;--i) invFact[i-1]=invFact[i]*i%mod;
}
int mul(ll a,ll b){ return ((a%mod)*(b%mod))%mod; }

int ncr(int n ,int r) {
    if (r < 0 || r > n)return 0;
    return mul(fact[n],mul(invFact[r],invFact[n-r]));
}
// writing n, r in base mod, the result of their ncr will be the ncr of each digit;
// how many P in ncr(n,r) is the number of carriers when we add r to n-r in base P;
// every base-mod digit indexes fact[], so it must be <= N: use a small prime mod with N = mod-1;
ll lucas(ll n, ll r){
    if (r < 0 || r > n)return 0;
    ll res = 1;
    while(n>0){
        assert(n%mod <= N);
        res = res*ncr(n%mod, r%mod)%mod;
        n/=mod;
        r/=mod;
    }
    return res;
}
ll ncrLoop(ll n, ll r){
    if (r < 0 || r > n)return 0;
    r = min(r, n-r);
    ll res  = 1;
    for(int i = 1; i<=r; ++i){
        res = mul(res,(n-i+1));
        res = mul(res,fast_pow(i, mod-2));
    }
    return res;
}
// n indistinguishable items distributed into k distinguishable groups;
ll starsAndBars(ll n, ll k){ 
    return ncr(n+k-1,k-1);
}
