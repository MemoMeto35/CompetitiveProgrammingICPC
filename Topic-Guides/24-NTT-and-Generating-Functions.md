# 24. NTT and generating functions

**Goal:** You turn a counting recurrence into a polynomial product and state its complexity.

**Sheet:** [ntt](https://youkn0wwho.academy/topic-list/ntt), [generating_functions](https://youkn0wwho.academy/topic-list/generating_functions)  
**Read more:** [NTT](https://cp-algorithms.com/algebra/fft.html); [Generating functions](https://codeforces.com/blog/entry/77468)  
**In the plan:** week 12 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- The result index is a sum of two indices: `c[k] = sum of a[i] * b[k - i]`.
- You count selections or arrangements by total size, and n is about 1e5.
- You need the product of many small polynomials.

## Ideas
1. **See the convolution.** Rewrite the sum until the two factors depend on i and on k - i. Reversing one array turns "difference equals d" into a convolution.
2. **Factorials split.** C(i, j) = i! / (j! (i-j)!). So the sum over i of c[i] * C(i, j) is a convolution of c[i] * i! with 1/(i-j)!, after one reversal.
3. **Product of many polynomials.** Divide and conquer by index: O(n log^2 n) when the total degree is n. A heap that multiplies the two smallest also works.
4. **Ordinary generating functions.** Choosing how many of each type: multiply (1 + x + x^2 + ...). Repeated factors give powers.
5. **Exponential generating functions.** Labelled items: divide by k!. The product then counts the ways to split the labels.
6. **At most one per group.** A group with c options gives (1 + c x). The coefficient of x^k is the number of ways to violate k groups; combine it with inclusion-exclusion as the sum of (-1)^k * m_k * (n - k)!.
7. **Equal halves.** "First half sum equals second half sum": raise the digit polynomial to n/2 and add up the squares of the coefficients.
8. **Power by repeated squaring or by log/exp.** For a sparse base of small degree d, with Q = P^n, the identity P * Q' = n * P' * Q gives each coefficient of Q from the previous d ones.
9. **Online convolution.** If f[n] depends on earlier f values through a convolution, use divide and conquer: left half, contribution to the right, right half.
10. **Bitmask counts.** Convolution over XOR, OR, AND is the Walsh-Hadamard family, not NTT.
11. **Shifted queries.** For the product of (q - a_i), choosing K elements: build the polynomial of (x + (q - a_i)) for each query, by divide and conquer.
12. **String matching.** The number of mismatches for each shift is a sum of products; one convolution per letter, or a squared difference with wildcards as 0.
13. **Small first.** Below about 64 terms, the direct double loop is faster than NTT. Use it at the bottom of the recursion.

## Skeleton
```cpp
const long long MOD = 998244353;
long long pw(long long b, long long e) { long long r = 1; for (b %= MOD; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
void ntt(vector<long long> &a, bool inv) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) { int b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) swap(a[i], a[j]); }
    for (int len = 2; len <= n; len <<= 1) {
        long long w = pw(3, (MOD - 1) / len); if (inv) w = pw(w, MOD - 2);
        for (int i = 0; i < n; i += len) { long long c = 1; for (int k = 0; k < len / 2; k++, c = c * w % MOD) { long long u = a[i + k], v = a[i + k + len / 2] * c % MOD; a[i + k] = u + v < MOD ? u + v : u + v - MOD; a[i + k + len / 2] = u >= v ? u - v : u - v + MOD; } }
    }
    if (inv) { long long ni = pw(n, MOD - 2); for (auto &x : a) x = x * ni % MOD; }
}
vector<long long> mul(vector<long long> a, vector<long long> b) {
    if (a.empty() || b.empty()) return {};
    int need = a.size() + b.size() - 1, n = 1;
    if (min(a.size(), b.size()) <= 64) { vector<long long> c(need); for (size_t i = 0; i < a.size(); i++) for (size_t j = 0; j < b.size(); j++) c[i + j] = (c[i + j] + a[i] * b[j]) % MOD; return c; }
    while (n < need) n <<= 1;
    a.resize(n); b.resize(n); ntt(a, false); ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
    ntt(a, true); a.resize(need); return a;
}
vector<long long> productAll(const vector<vector<long long>> &p, int l, int r) {      // product of p[l..r-1]
    if (l >= r) return {1};
    if (r - l == 1) return p[l];
    int m = (l + r) / 2; return mul(productAll(p, l, m), productAll(p, m, r));
}
```
Library: [NTT.cpp](../09-Polynomials-and-Convolutions/NTT.cpp), [FFT.cpp](../09-Polynomials-and-Convolutions/FFT.cpp).

## Pitfalls
- 998244353 supports sizes up to 2^23. For another modulus use three primes with CRT, or split FFT.
- The size must be at least deg A + deg B + 1, or the result wraps around.
- Multiplying a large polynomial by a small one, one after another, is O(n^2): always balance.
- Divide the EGF result: the coefficient must be multiplied by n! at the end.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [1218E Product Tuples](https://codeforces.com/contest/1218/problem/E) (2500)
   <details><summary>Hint</summary>Idea 11.</details>
2. [2038F Alternative Platforms](https://codeforces.com/contest/2038/problem/F) (2500)
   <details><summary>Hint</summary>Idea 2.</details>
3. [1613F Tree Coloring](https://codeforces.com/contest/1613/problem/F) (2600)
   <details><summary>Hint</summary>Idea 6.</details>

## Check yourself
- Rewrite "number of pairs with difference d" as a convolution.
- Give the generating function for choosing 0, 1 or 2 items from each of n types.
- Explain idea 6 for permutations with forbidden positions.

---
[Previous: XOR basis](23-XOR-Basis.md) | [All guides](README.md)
