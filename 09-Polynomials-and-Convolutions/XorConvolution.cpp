/*
 * ============================================================================
 *  ALGORITHM: XOR Convolution of many 2-term polynomials / of intervals
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Three parts, all modulo 998244353:
 *  1) ModInt<M> / Mint - modular integer class (+, -, *, /, pow, inv by
 *     extended Euclid).
 *  2) XorConvolve2Terms(n): XOR-convolution product of N polynomials of the
 *     form (a0 * x^p0 + a1 * x^p1) over indices in [0, 2^n).
 *     add(p0, p1, a0, a1) registers one factor in O(1); run() returns all 2^n
 *     coefficients in O(n * 2^n). Idea: factor out x^p0; the Walsh transform
 *     of (a0 + a1 * x^d) at each point is either a0 + a1 or a0 - a1, so only
 *     the two products per d are stored and combined by a multiplicative
 *     Walsh-like pass, then one ordinary inverse WHT and a shift by `base`.
 *  3) xorConvolveIntervalsLR(n, ls, rs): for N half-open intervals
 *     [ls[i], rs[i]) returns, for every h in [0, 2^n), the number of ways to
 *     pick one x_i from each interval with XOR of all x_i equal to h.
 *     Roughly O(n * (N + 2^n)) instead of O(N * n * 2^n) with plain FWHT.
 *  Related: FWHT.cpp is the general two-array XOR convolution.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - N cards, each showing one of two numbers (p0 or p1) with weights: number
 *    of ways / probability that the total XOR equals each value.
 *  - Nim-like counting: pile i has a size in [l_i, r_i); count the
 *    configurations with XOR 0 (first player loses) - read ans[0].
 *  - Product of many sparse (2-term) polynomials under XOR where N is far
 *    larger than 2^n.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - A factor with a single term a0 * x^p0 is add(p0, p0, a0, 0).
 *  - run() overwrites the internal tables: call it once per object.
 *  - Intervals are half-open; for inclusive [l, r] pass r + 1. Every ls[i] and
 *    rs[i] must be strictly less than 2^n (this is asserted), so pick n one
 *    bit larger than needed when some rs[i] equals 2^n.
 *  - Verify the interval routine against an O(N * 2^n * 2^n) brute force on
 *    tiny inputs before trusting a modification.
 *  - Change the modulus through MO; it must be odd (needs inverses of 2^k).
 *  - For 3-term factors the same trick needs 4 products per index (the signs
 *    of two characters), which generalises fss[2] to fss[4].
 *
 * ============================================================================
 */

////////////////////////////////////////////////////////////////////////////////
template <unsigned M_> struct ModInt {
  static constexpr unsigned M = M_;
  unsigned x;
  constexpr ModInt() : x(0U) {}
  constexpr ModInt(unsigned x_) : x(x_ % M) {}
  constexpr ModInt(unsigned long long x_) : x(x_ % M) {}
  constexpr ModInt(int x_) : x(((x_ %= static_cast<int>(M)) < 0) ? (x_ + static_cast<int>(M)) : x_) {}
  constexpr ModInt(long long x_) : x(((x_ %= static_cast<long long>(M)) < 0) ? (x_ + static_cast<long long>(M)) : x_) {}
  ModInt &operator+=(const ModInt &a) { x = ((x += a.x) >= M) ? (x - M) : x; return *this; }
  ModInt &operator-=(const ModInt &a) { x = ((x -= a.x) >= M) ? (x + M) : x; return *this; }
  ModInt &operator*=(const ModInt &a) { x = (static_cast<unsigned long long>(x) * a.x) % M; return *this; }
  ModInt &operator/=(const ModInt &a) { return (*this *= a.inv()); }
  ModInt pow(long long e) const {
    if (e < 0) return inv().pow(-e);
    ModInt a = *this, b = 1U; for (; e; e >>= 1) { if (e & 1) b *= a; a *= a; } return b;
  }
  ModInt inv() const {
    unsigned a = M, b = x; int y = 0, z = 1;
    for (; b; ) { const unsigned q = a / b; const unsigned c = a - q * b; a = b; b = c; const int w = y - static_cast<int>(q) * z; y = z; z = w; }
    assert(a == 1U); return ModInt(y);
  }
  ModInt operator+() const { return *this; }
  ModInt operator-() const { ModInt a; a.x = x ? (M - x) : 0U; return a; }
  ModInt operator+(const ModInt &a) const { return (ModInt(*this) += a); }
  ModInt operator-(const ModInt &a) const { return (ModInt(*this) -= a); }
  ModInt operator*(const ModInt &a) const { return (ModInt(*this) *= a); }
  ModInt operator/(const ModInt &a) const { return (ModInt(*this) /= a); }
  template <class T> friend ModInt operator+(T a, const ModInt &b) { return (ModInt(a) += b); }
  template <class T> friend ModInt operator-(T a, const ModInt &b) { return (ModInt(a) -= b); }
  template <class T> friend ModInt operator*(T a, const ModInt &b) { return (ModInt(a) *= b); }
  template <class T> friend ModInt operator/(T a, const ModInt &b) { return (ModInt(a) /= b); }
  explicit operator bool() const { return x; }
  bool operator==(const ModInt &a) const { return (x == a.x); }
  bool operator!=(const ModInt &a) const { return (x != a.x); }
  friend std::ostream &operator<<(std::ostream &os, const ModInt &a) { return os << a.x; }
};
////////////////////////////////////////////////////////////////////////////////
constexpr unsigned MO = 998244353;
using Mint = ModInt<MO>;

// \prod (a0 x^p0 + a1 x^p1)
struct XorConvolve2Terms {
  int n;
  int base;
  vector<Mint> fss[2];
  XorConvolve2Terms() {}
  XorConvolve2Terms(int n_) : n(n_), base(0) {
    for (int u = 0; u < 2; ++u) fss[u].assign(1 << n, 1);
  }
  void add(int p0, int p1, Mint a0, Mint a1) {
    base ^= p0;
    fss[0][p0 ^ p1] *= (a0 + a1);
    fss[1][p0 ^ p1] *= (a0 - a1);
  }
  vector<Mint> run() {
    // *= fss[u][p] when |p \cap (higher bits)| == u (mod 2)
    for (int e = 0; e < n; ++e) {
      for (int o = 0; o < 1 << n; o += (1 << (e + 1))) for (int p0 = o; p0 < o + (1 << e); ++p0) {
        const int p1 = p0 | 1 << e;
        const Mint t00 = fss[0][p0];
        const Mint t01 = fss[0][p1];
        const Mint t10 = fss[1][p0];
        const Mint t11 = fss[1][p1];
        fss[0][p0] = t00 * t01;
        fss[0][p1] = t00 * t11;
        fss[1][p0] = t10 * t11;
        fss[1][p1] = t10 * t01;
      }
    }
    auto &fs = fss[0];
    for (int e = 0; e < n; ++e) {
      for (int o = 0; o < 1 << n; o += (1 << (e + 1))) for (int p0 = o; p0 < o + (1 << e); ++p0) {
        const int p1 = p0 | 1 << e;
        const Mint t0 = fs[p0];
        const Mint t1 = fs[p1];
        fs[p0] = t0 + t1;
        fs[p1] = t0 - t1;
      }
    }
    const Mint invTwo = Mint(1 << n).inv();
    for (int p = 0; p < 1 << n; ++p) fs[p] *= invTwo;
    for (int p = 0; p < 1 << n; ++p) if (p < (base ^ p)) swap(fs[p], fs[base ^ p]);
    return fs;
  }
};
 
vector<Mint> xorConvolveIntervalsLR(int n, const vector<int> &ls, const vector<int> &rs) {
  const int E = n;
  const int N = ls.size();
  const auto &A = ls;
  const auto &B = rs;
  // every endpoint must be < 2^n, otherwise the tables are indexed out of bounds
  for (int i = 0; i < N; ++i) assert(0 <= A[i] && A[i] < (1 << E) && 0 <= B[i] && B[i] < (1 << E));
  // Mint ans = 0;
  vector<Mint> ans(1 << E, 0);
  for (int e = 0; e < E; ++e) {
    // free bits: [0, e)
    const int mask = (1 << e) - 1;
    const int m = E - 1 - e;
    // Mint way = 0;
    vector<Mint> way(1 << (m + 1), 0);
    for (int phase = 0; phase < 2; ++phase) {
      // phase = 1: do not choose interval to make free b bits
      // mod (z^2 - 1)
      for (const int z : {+1, -1}) {
        // (high, weight) 2-taku
        XorConvolve2Terms f(m);
        for (int i = 0; i < N; ++i) {
          const int hb = B[i] >> (e + 1);
          const int ha = A[i] >> (e + 1);
          Mint wb = +Mint(B[i] & mask) * ((B[i] >> e & 1) ? z : 1);
          Mint wa = -Mint(A[i] & mask) * ((A[i] >> e & 1) ? z : 1);
          if (phase == 0) {
            if (B[i] >> e & 1) wb += +Mint(1 << e);
            if (A[i] >> e & 1) wa += -Mint(1 << e);
          }
          f.add(hb, ha, wb, wa);
        }
        // way += (phase ? -1 : +1) * f.run()[0];
        const auto res = f.run();
        for (int h = 0; h < 1 << m; ++h) {
          way[h << 1] += (phase ? -1 : +1) * res[h];
          way[h << 1 | 1] += (phase ? -1 : +1) * z * res[h];
        }
      }
    }
    // way /= 2;
    // way /= (1 << e);
    // ans += way;
    const Mint coef = Mint(2).pow(-(1 + e));
    for (int h = 0; h < 1 << E; ++h) ans[h] += coef * way[h >> e];
  }
  return {ans};
}
