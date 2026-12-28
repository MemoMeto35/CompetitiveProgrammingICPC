/*
 * ============================================================================
 *  ALGORITHM: Number Theoretic Transform (KACTL style) + primitive root + CRT
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Exact polynomial multiplication modulo an NTT-friendly prime
 *  (default mod = 998244353 = 119 * 2^23 + 1, root = 62).
 *  Contents:
 *    modpow(b, e) / modpow(b, e, m) - binary exponentiation.
 *    generator()  - finds a primitive root of `mod` by factoring mod - 1.
 *    ntt(a)       - in-place forward transform, a.size() a power of two; the
 *                   root table rt is cached in a static vector between calls.
 *    conv(a, b)   - product of size a.size() + b.size() - 1 (the inverse is
 *                   done by index reversal out[-i & (n-1)] and a second ntt).
 *    CRT(a, m1, b, m2) - combines x = a (mod m1), x = b (mod m2), primes m1, m2.
 *  Complexity: O(n log n). Uses vector<ll>, 0-indexed coefficients in [0, mod).
 *  Same job as FFT_WithMod.cpp but faster (precomputed roots, fewer mods).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Convolution modulo 998244353 (Library Checker "Convolution").
 *  - Convolution modulo 1e9+7 or any modulus via several NTT primes + CRT
 *    (Library Checker "Convolution (Mod 1,000,000,007)").
 *  - Counting sums of pairs / subset sums with huge counts.
 *  - Building blocks for polynomial inverse, log, exp, and online
 *    (divide and conquer) convolution.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Other primes: (5 << 25) + 1, (7 << 26) + 1, (479 << 21) + 1,
 *    (483 << 21) + 1; per the code's comment the same root works for them.
 *    The transform length is limited by the power of two dividing mod - 1.
 *  - Two or more moduli: mod / root are global constants and rt is static, so
 *    pass mod and root as parameters and remove both `static` keywords (as the
 *    comment says), otherwise the cached roots of the first prime are reused.
 *  - CRT() works in __int128 internally but returns long long, so m1 * m2 must
 *    stay below 2^63 (two primes near 1e9 are fine). It needs a compiler with
 *    __int128 (64-bit GCC / Clang). For three primes, combine two first and
 *    reduce by the target modulus with a Garner-style step.
 *  - Reduce negative inputs into [0, mod) before calling conv().
 *  - conv() returns {} if either input is empty; guard before indexing.
 *  - With `#define int long long`, __builtin_clz still takes a 32-bit value;
 *    keep n as a real int or use __builtin_clzll with 63 / 64.
 *
 * ============================================================================
 */

const ll mod = (119 << 23) + 1, root = 62; // = 998244353
// For p < 2^30 there is also e.g. 5 << 25, 7 << 26, 479 << 21
// and 483 << 21 (same root). The last two are > 10^9.


ll modpow(ll b, ll e) {
    ll ans = 1;
    for (; e; b = b * b % mod, e /= 2)
        if (e & 1) ans = ans * b % mod;
    return ans;
}

// Primitive Root of the mod of form 2^a * b + 1
int generator () {
    vector<int> fact;
    int phi = mod-1,  n = phi;
    for (int i=2; i*i<=n; ++i)
        if (n % i == 0) {
            fact.push_back (i);
            while (n % i == 0)
                n /= i;
        }
    if (n > 1)
        fact.push_back (n);

    for (int res=2; res<=mod; ++res) {
        bool ok = true;
        for (size_t i=0; i<fact.size() && ok; ++i)
            ok &= modpow (res, phi / fact[i]) != 1;
        if (ok)  return res;
    }
    return -1;
}

ll modpow(ll b, ll e, ll m) {
    ll ans = 1;
    for (; e; b = b * b % m, e /= 2)
        if (e & 1) ans = ans * b % m;
    return ans;
}

void ntt(vector<ll> &a) {
    int n = (int)a.size(), L = 31 - __builtin_clz(n);
    static vector<ll> rt(2, 1); // erase the static if you want to use two moduli;
    for (static int k = 2, s = 2; k < n; k *= 2, s++) { // erase the static if you want to use two moduli;
        rt.resize(n);
        ll z[] = {1, modpow(root, mod >> s, mod)};
        for (int i = k; i < 2*k; ++i) rt[i] = rt[i / 2] * z[i & 1] % mod;
    }
    vector<int> rev(n);
    for (int i = 0; i < n; ++i) rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
    for (int i = 0; i < n; ++i) if (i < rev[i]) swap(a[i], a[rev[i]]);
    for (int k = 1; k < n; k *= 2) {
        for (int i = 0; i < n; i += 2 * k) {
            for (int j = 0; j < k; ++j) {
                ll z = rt[j + k] * a[i + j + k] % mod, &ai = a[i + j];
                a[i + j + k] = ai - z + (z > ai ? mod : 0);
                ai += (ai + z >= mod ? z - mod : z);
            }
        }
    }
}
vector<ll> conv(const vector<ll> &a, const vector<ll> &b) {
    if (a.empty() || b.empty()) return {};
    int s = (int)a.size() + (int)b.size() - 1, B = 32 - __builtin_clz(s), n = 1 << B;
    int inv = modpow(n, mod - 2, mod);
    vector<ll> L(a), R(b), out(n);
    L.resize(n), R.resize(n);
    ntt(L), ntt(R);
    for (int i = 0; i < n; ++i) out[-i & (n - 1)] = (ll)L[i] * R[i] % mod * inv % mod;
    ntt(out);
    return {out.begin(), out.begin() + s};
}

ll CRT(ll a, ll m1, ll b, ll m2) {
    __int128 m = (__int128)m1*m2;
    __int128 ans = (__int128)a*m2%m*modpow(m2%m1, m1-2, m1)%m + (__int128)m1*b%m*modpow(m1%m2, m2-2, m2)%m;
    return ans % m;
}
