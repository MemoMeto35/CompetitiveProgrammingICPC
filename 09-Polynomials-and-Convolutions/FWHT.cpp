/*
 * ============================================================================
 *  ALGORITHM: Fast Walsh-Hadamard Transform (AND / OR / XOR convolution, mod)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Computes c[k] = sum of a[i] * b[j] over all i, j with (i op j) == k, where
 *  op is bitwise AND, OR or XOR, modulo `mod`.
 *  fwht(a, inv, f): in-place transform; inv = 1 for the inverse.
 *      f = 0: AND (superset-sum style), f = 1: OR (subset sums / zeta),
 *      f = 2: XOR (Hadamard butterflies x+y, x-y).
 *  mul(a, b, f): transform both, multiply pointwise, inverse transform.
 *  Complexity: O(n log n), n = a.size() = b.size() = a power of two.
 *  Requires a global `mod`, typedef long long ll; values in [0, mod).
 *  FWHT_Convolution.cpp is the same code on plain long long (no modulus);
 *  XorConvolution.cpp handles the special product of many 2-term polynomials.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Bitwise convolutions (Library Checker "Bitwise XOR Convolution",
 *    "Bitwise And Convolution").
 *  - Number of pairs / k-tuples whose XOR (AND, OR) equals each value:
 *    convolve the frequency array with itself.
 *  - Number of ways to pick k elements with XOR 0: raise the transformed array
 *    to the k-th power pointwise, then invert.
 *  - Codeforces 662C "Binary Table" (XOR convolution of mask counts with cost).
 *  - Sum over subsets / supersets DP (the OR / AND transforms alone).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Only XOR (f == 2) is divided by sz at the end of mul(); the AND / OR
 *    inverses are already exact. If you call fwht() by hand for XOR, apply the
 *    1/sz factor yourself.
 *  - Both arrays must have the same power-of-two size; pad with zeros.
 *  - k-fold convolution: fwht once, c[i] = poww(a[i], k), inverse once.
 *  - fwht(a, 0, 1) alone is the SOS "sum over submasks" DP; fwht(a, 1, 1) is
 *    its Mobius inverse. Use them for inclusion-exclusion over masks.
 *  - For XOR, mod must be odd (needs the inverse of sz).
 *  - Subset (disjoint OR) convolution is NOT this: it needs the ranked version
 *    with an extra popcount dimension, O(n log^2 n).
 *  - add / sub / mul are very generic names; rename when merging with the
 *    matrix or XOR-basis snippets.
 *
 * ============================================================================
 */

int add(int a, int b) {
  return (a + b) % mod;
}
 
int sub(int a, int b) {
  return (a - b + mod) % mod;
}
 
ll poww(ll a, ll b) {
  ll ret = 1;
  while (b) {
    if (b & 1) ret = ret * a % mod;
    a = a * a % mod;
    b >>= 1;
  }
  return ret;
}
 
void fwht(vector<int> &a, int inv, int f) {
  int sz = a.size();
  for (int len = 1; 2 * len <= sz; len <<= 1) {
    for (int i = 0; i < sz; i += 2 * len) {
      for (int j = 0; j < len; j++) {
        int x = a[i + j];
        int y = a[i + j + len];
 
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
 
vector<int> mul(vector<int> a, vector<int> b, int f) { // 0:AND, 1:OR, 2:XOR
  int sz = a.size();
  fwht(a, 0, f);  fwht(b, 0, f);
  vector<int> c(sz);
  for (int i = 0; i < sz; ++i) {
    c[i] = 1ll * a[i] * b[i] % mod;
  }
  fwht(c, 1, f);
  if (f == 2) { // only XOR needs the 1/sz factor
    int sz_inv = poww(sz, mod - 2);
    for (int i = 0; i < sz; ++i) {
      c[i] = 1ll * c[i] * sz_inv % mod;
    }
  }
  return c;
}
