/*
 * ============================================================================
 *  ALGORITHM: Fast Fourier Transform (complex doubles) - polynomial multiply
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Iterative in-place radix-2 Cooley-Tukey FFT over complex<double>
 *  (bit-reversal permutation, then butterflies), the cp-algorithms version.
 *  fft(a, invert): a.size() must be a power of two; invert = true runs the
 *                  inverse transform and divides by n.
 *  multiply(a, b): product of two integer polynomials (a[i] = coefficient of
 *                  x^i, 0-indexed), rounded to the nearest integer.
 *  Complexity: O(n log n) time, O(n) memory.
 *  Note: the result has the padded power-of-two length, so it has trailing
 *  zeros beyond index a.size() + b.size() - 2.
 *  Related files: FFT_WithMod.cpp / NTT.cpp do the same exactly mod 998244353.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Multiply two polynomials / big integers (SPOJ "POLYMUL").
 *  - Count pairs with every possible sum or difference: multiply frequency
 *    arrays (CSES "Apples and Bananas", CSES "One Bit Positions").
 *  - Cross-correlation of two signals (CSES "Signal Processing").
 *  - String matching with wildcards / Hamming distance for every shift.
 *  - Knapsack-like counting: number of ways to reach each sum with k items.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Differences instead of sums: reverse one array (b'[i] = b[n-1-i]) so that
 *    index i + (n-1-j) encodes i - j.
 *  - Precision: safe roughly while (max coefficient)^2 * n < 1e15. Beyond that
 *    use long double, split coefficients into high/low 15-bit halves, or NTT.
 *  - The result is stored in vector<int> via round(); if counts can exceed
 *    2^31 switch to long long and llround.
 *  - Squaring a polynomial needs only one forward transform.
 *  - Repeated multiplications of many polynomials: do divide and conquer on
 *    sizes (always multiply the two smallest) to keep it O(n log^2 n).
 *  - wlen is advanced by repeated multiplication; for n near 2^20 and more,
 *    precomputing the roots with cos/sin once is both faster and more accurate.
 *
 * ============================================================================
 */

using cd = complex<double>;
const double PI = acos(-1);

void fft(vector<cd> & a, bool invert) {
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
        double ang = 2 * PI / len * (invert ? -1 : 1);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1);
            for (int j = 0; j < len / 2; j++) {
                cd u = a[i+j], v = a[i+j+len/2] * w;
                a[i+j] = u + v;
                a[i+j+len/2] = u - v;
                w *= wlen;
            }
        }
    }

    if (invert) {
        for (cd & x : a)
            x /= n;
    }
}

vector<int> multiply(vector<int> const& a, vector<int> const& b) {
    vector<cd> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    int n = 1;
    while (n < (int)a.size() + (int)b.size())
        n <<= 1;
    fa.resize(n);
    fb.resize(n);

    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < n; i++)
        fa[i] *= fb[i];
    fft(fa, true);

    vector<int> result(n);
    for (int i = 0; i < n; i++)
        result[i] = round(fa[i].real());
    return result;
}
