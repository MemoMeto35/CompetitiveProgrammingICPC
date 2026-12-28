/*
 * ============================================================================
 *  ALGORITHM: ModInt (modular integer wrapper struct)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  modint<M> stores a value v in [0, M) and overloads + - * / ++ -- unary
 *  minus, comparisons and stream I/O so formulas can be written without
 *  manual `% MOD`. The constructor normalizes any long long (negatives
 *  included); add / subtract are branchless (mask trick), multiply is one
 *  64-bit product, divide multiplies by the Fermat inverse n^(M-2), so M
 *  must be PRIME. Also .pow(k) (negative k allowed) and .inv().
 *  Usage: `mint` is the alias for modint<MOD> with MOD = 1e9+7; write
 *  mint a = 5, b = a * a / 3; cout << b;  + - * are O(1), / and pow O(log M).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Any counting DP "print the answer modulo 1e9+7" (knapsack counts,
 *    paths in grids, digit DP).
 *  - Combinatorics with factorial tables: vector<mint> fact, ifact.
 *  - Matrix exponentiation / linear recurrences with mint entries.
 *  - Probabilities and expected values reported as P * Q^(-1) mod p.
 *  - Polynomial hashing and NTT with mod 998244353.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Change the modulus by editing MOD (e.g. 998244353), or declare a second
 *    type: using mint2 = modint<998244353>;
 *  - operator>> reads a long long and normalizes it through the constructor,
 *    so negative inputs or inputs >= M are fine (they must fit in long long).
 *  - Products are computed in long long, so M must stay below ~3e9.
 *  - Division by zero silently yields 0 (0^(M-2)); nothing is asserted.
 *  - operator< and friends compare residues, not the "real" numbers: fine
 *    for map keys, meaningless for min / max of true values.
 *  - Conversion back to an integer is explicit: (int)x or (ll)x, or x.v.
 *  - Each / costs a log factor: precompute inverses when dividing in loops.
 *
 * ============================================================================
 */

using ll = long long;
const int MOD = 1e9 + 7;
 
template<ll M>
struct modint {
 
    static ll _pow(ll n, ll k) {
        ll r = 1;
        for (; k > 0; k >>= 1, n = (n*n)%M)
            if (k&1) r = (r*n)%M;
        return r;
    }
 
    ll v; modint(ll n = 0) : v(n%M) { v += (M&(0-(v<0))); }
    
    friend string to_string(const modint n) { return to_string(n.v); }
    friend istream& operator>>(istream& i, modint& n) { ll x; i >> x; n = modint(x); return i; }
    friend ostream& operator<<(ostream& o, const modint n) { return o << n.v; }
    template<typename T> explicit operator T() { return T(v); }
 
    friend bool operator==(const modint n, const modint m) { return n.v == m.v; }
    friend bool operator!=(const modint n, const modint m) { return n.v != m.v; }
    friend bool operator<(const modint n, const modint m) { return n.v < m.v; }
    friend bool operator<=(const modint n, const modint m) { return n.v <= m.v; }
    friend bool operator>(const modint n, const modint m) { return n.v > m.v; }
    friend bool operator>=(const modint n, const modint m) { return n.v >= m.v; }
 
    modint& operator+=(const modint n) { v += n.v; v -= (M&(0-(v>=M))); return *this; }
    modint& operator-=(const modint n) { v -= n.v; v += (M&(0-(v<0))); return *this; }
    modint& operator*=(const modint n) { v = (v*n.v)%M; return *this; }
    modint& operator/=(const modint n) { v = (v*_pow(n.v, M-2))%M; return *this; }
    friend modint operator+(const modint n, const modint m) { return modint(n) += m; }
    friend modint operator-(const modint n, const modint m) { return modint(n) -= m; }
    friend modint operator*(const modint n, const modint m) { return modint(n) *= m; }
    friend modint operator/(const modint n, const modint m) { return modint(n) /= m; }
    modint& operator++() { return *this += 1; }
    modint& operator--() { return *this -= 1; }
    modint operator++(int) { modint t = *this; return *this += 1, t; }
    modint operator--(int) { modint t = *this; return *this -= 1, t; }
    modint operator+() { return *this; }
    modint operator-() { return modint(0) -= *this; }
 
    modint pow(const ll k) const {
        return k < 0 ? _pow(v, M-1-(-k%(M-1))) : _pow(v, k);
    }
    modint inv() const { return _pow(v, M-2); }
};
 
using mint = modint<int(MOD)>;
