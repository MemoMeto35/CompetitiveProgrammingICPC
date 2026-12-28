/*
 * ============================================================================
 *  ALGORITHM: Number Theoretic Transform, cp-algorithms style ("FFT with mod")
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Despite the name fft(), this is an NTT: the same iterative butterfly as
 *  FFT.cpp but over integers mod 998244353, so the product is exact.
 *  Constants: root = 3^119 mod p is a primitive 2^23-th root of unity,
 *  root_1 its inverse, root_pw = 2^23 the maximum transform length.
 *  fft(a, invert): a.size() must be a power of two (<= 2^23).
 *  multiply(a, b): polynomial product mod 998244353 with trailing zeros
 *                  removed by fix() (at least one coefficient is kept).
 *  `poly` is a macro for vector<int>; coefficients must be in [0, mod).
 *  Complexity: O(n log n). NTT.cpp is the faster KACTL variant of the same
 *  transform (precomputed roots, vector<ll>, plus a CRT helper).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Polynomial multiplication modulo 998244353
 *    (Library Checker "Convolution").
 *  - Counting problems whose answer is asked mod 998244353: sums of pairs,
 *    subset-sum counting, products of many small polynomials.
 *  - Polynomial power / exponentiation by squaring of a generating function.
 *  - Divide-and-conquer convolution for recurrences f[i] = sum f[j] * g[i-j].
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - mod = 119 * 2^23 + 1 with primitive root 3, hence root = 3^119.
 *  - Another modulus needs mod = c * 2^k + 1 with generator g: set
 *    root = g^c, root_1 = root^(-1), root_pw = 2^k.
 *  - For an arbitrary modulus such as 1e9+7 this file is not enough: use three
 *    NTT primes + CRT (see NTT.cpp) or split-coefficient FFT.
 *  - fix() strips trailing zeros, so the result length is NOT always
 *    a.size() + b.size() - 1; resize it yourself if you index by degree.
 *  - Reduce inputs into [0, mod) first; the add/sub butterflies assume it.
 *  - wlen is recomputed by repeated squaring for every level; precompute it per
 *    level if you call fft many times. MAXLOG is defined but unused.
 *  - Do not include together with FFT.cpp or NTT.cpp unchanged: the names fft,
 *    multiply, mod and root collide.
 *
 * ============================================================================
 */

#define poly vector<int>
#define MAXLOG 20

const int mod = 998244353; // 119*(1 << 23) + 1
const int root = 15311432; // 3 ^ 119 % mod = 15311432 (3 eh raiz primitiva)
const int root_1 = 469870224; // 15311432 ^ -1 % mod
const int root_pw = 1 << 23; // Para polinomios com N ate (1 << 23) = 8388608 > 8*10^6

// Exponenciacao binaria iterativa (pode ser tbm recursiva)
int modpot (int b, int p) {
    int ret;
    for (ret = 1; p > 0; p = (p >> 1), b = (1LL * b * b) % mod)
    {
        if (p & 1)
        {
            ret = (1LL * ret * b) % mod;
        }
    }
    return ret;
}

// Fast fourier copiada de: https://cp-algorithms.com/algebra/fft.html

void fft(vector<int> &a, bool invert) {
    int n = a.size();

    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;

        if (i < j)
            swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        int wlen = invert ? root_1 : root;
        for (int i = len; i < root_pw; i <<= 1)
            wlen = (int)(1LL * wlen * wlen % mod);

        for (int i = 0; i < n; i += len) {
            int w = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j], v = (int)(1LL * a[i + j + len / 2] * w % mod);
                a[i + j] = u + v < mod ? u + v : u + v - mod;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + mod;
                w = (int)(1LL * w * wlen % mod);
            }
        }
    }

    if (invert) {
        int n_1 = modpot(n, mod - 2); // inverso multiplicativo
        for (int i = 0 ; i < a.size() ; i++)
            a[i] = (int)(1LL * a[i] * n_1 % mod);
    }
}

void fix(poly &a)
{
    while (a.size() > 1 && a.back() == 0)
    {
        a.pop_back();
    }
}

poly multiply(poly const& a, poly const& b) {
    poly fa(a.begin(), a.end()), fb(b.begin(), b.end());
    int n = 1;
    while (n < a.size() + b.size())
        n <<= 1;
    fa.resize(n);
    fb.resize(n);

    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < n; i++)
        fa[i] = (1LL * fa[i] * fb[i]) % mod;
    fft(fa, true);

    fix(fa);
    return fa;
}
