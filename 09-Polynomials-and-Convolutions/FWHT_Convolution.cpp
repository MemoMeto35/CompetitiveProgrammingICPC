/*
 * ============================================================================
 *  ALGORITHM: Fast Walsh-Hadamard Transform - exact (non-modular) convolution
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Same transform as FWHT.cpp but on plain long long values with no modulus:
 *  c[k] = sum of a[i] * b[j] over (i op j) == k for op in {AND, OR, XOR}.
 *  fwht(a, inv, f): f = 0 AND, f = 1 OR, f = 2 XOR; inv = 1 is the inverse.
 *  mul(a, b, f): convolution; for XOR the result is divided by sz with exact
 *                integer division (only when f == 2, which is correct).
 *  Complexity: O(n log n), n = size of both arrays = a power of two.
 *  Requires typedef long long ll. Typical use (see the comment in the code):
 *  pass frequency arrays of the values to count all pairs by their XOR.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Count ordered pairs (i, j) with a[i] XOR b[j] == k for every k.
 *  - Count pairs with a given AND / OR value; number of pairs with AND == 0.
 *  - Number of distinct values reachable as XOR of exactly k chosen elements
 *    (only "is it non-zero" matters, so clamp values to 0/1 after each step).
 *  - Exact pair counts that would be awkward modulo a prime (answers compared
 *    or maximised rather than printed mod p).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Overflow: after the XOR transform entries can be as large as the sum of
 *    the array, and the pointwise product squares that. Keep
 *    (sum of a) * (sum of b) below about 9e18, or use __int128 / FWHT.cpp.
 *  - Self-convolution counts ordered pairs including i == j; subtract the
 *    diagonal (c[0] -= n for XOR) and halve for unordered pairs.
 *  - For reachability over many steps, after each mul() set c[i] = (c[i] != 0)
 *    to stop the numbers from growing.
 *  - Sizes must be equal powers of two covering the maximum value: use
 *    1 << (number of bits), not max value + 1.
 *  - The add / sub wrappers are identities here; they exist so the file can be
 *    switched to a modulus by editing just those two functions.
 *
 * ============================================================================
 */

ll add(ll a, ll b) {
    return (a + b);
}
 
ll sub(ll a, ll b) {
    return (a - b);
}
 
void fwht(vector<ll> &a, int inv, int f) {
    int sz = a.size();
    for (int len = 1; 2 * len <= sz; len <<= 1) {
        for (int i = 0; i < sz; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                ll x = a[i + j];
                ll y = a[i + j + len];
 
                if (f == 0) {
                    if (!inv)  a[i + j] = y, a[i + j + len] = add(x,  y);
                    else  a[i + j] = sub(y, x), a[i + j + len] = x;
                }
                else if (f == 1) {
                    if (!inv)  a[i + j + len] = add(x, y);
                    else  a[i + j + len] = sub(y, x);
                }
                else {
                    a[i + j] = add(x, y);
                    a[i + j + len] = sub(x, y);
                }
            }
        }
    }
}
// to get all pairs xor send a and b as the frequency array of values
vector<ll> mul(vector<ll> a, vector<ll> b, int f) { // 0:AND, 1:OR, 2:XOR
    int sz = a.size();
    fwht(a, 0, f);  fwht(b, 0, f);
    vector<ll> c(sz);
    for (int i = 0; i < sz; ++i) {
        c[i] = a[i] * b[i];
    }
    fwht(c, 1, f);
    if (f == 2) {
        for (int i = 0; i < sz; ++i) {
            c[i] = c[i] / sz;
        }
    }
    return c;
}
