/*
 * ============================================================================
 *  ALGORITHM: Pollard's Rho Factorization (with Miller-Rabin), 64-bit
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Factorizes n up to ~1e18 in expected O(n^(1/4)) multiplications.
 *  pollard_rho(n) iterates y -> y*y + c (mod n) with Floyd cycle detection
 *  (values buffered in seq[]), multiplies the differences |y - x| together
 *  and takes one gcd every 32 steps to pull out a non-trivial divisor.
 *  factorize(n) recurses: prime (Miller-Rabin) -> done; n < P = 1e6+9 ->
 *  peel factors with the sieve table spf[]; otherwise split with rho.
 *  Usage: PollardRho::init() ONCE, then factorize(n) returns the prime
 *  factors WITH multiplicity, NOT sorted. Needs __int128. The main() reads
 *  numbers until 0 and prints p^e groups.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Factorize numbers up to 1e18 (Library Checker "Factorize",
 *    SPOJ "FACT0").
 *  - Number / sum of divisors or Euler phi of a 64-bit number.
 *  - Enumerate all divisors of n <= 1e18 (at most ~1e5 of them).
 *  - Multiplicative order / primitive root modulo a huge prime (factor p-1).
 *  - Largest or smallest prime factor of a 64-bit number.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Sort the result (or count into a map, as main() does) before using it.
 *  - init() is mandatory: it builds spf[] / primes[] used by both
 *    miller_rabin and factorize.
 *  - add_mod computes x + y in signed 64-bit, so n must be < 2^62 (~4.6e18).
 *  - The Miller-Rabin bases are the 12 primes 2..37, deterministic for all
 *    64-bit n (2..31 alone fail at 3825123056546413051).
 *  - pollard_rho runs in expected O(n^(1/4)) and returns a non-trivial
 *    divisor (not necessarily prime).
 *  - seq[] has P entries (8 MB); two are written per step. That is ample for
 *    n <= 1e18, but do not shrink P much without shrinking the input range.
 *  - The gcd batch size 32 is a speed knob (64 - 128 also work well).
 *
 * ============================================================================
 */

#include<bits/stdc++.h>
using namespace std;

using ll = long long;
namespace PollardRho {
  mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
  const int P = 1e6 + 9;
  ll seq[P];
  int primes[P], spf[P];
  inline ll add_mod(ll x, ll y, ll m) {
    return (x += y) < m ? x : x - m;
  }
  inline ll mul_mod(ll x, ll y, ll m) {
    ll res = __int128(x) * y % m;
    return res;
    // ll res = x * y - (ll)((long double)x * y / m + 0.5) * m;
    // return res < 0 ? res + m : res;
  }
  inline ll pow_mod(ll x, ll n, ll m) {
    ll res = 1 % m;
    for (; n; n >>= 1) {
      if (n & 1) res = mul_mod(res, x, m);
      x = mul_mod(x, x, m);
    }
    return res;
  }
  // O(it * (logn)^3), it = number of rounds performed
  inline bool miller_rabin(ll n) {
    if (n <= 2 || (n & 1 ^ 1)) return (n == 2);
    if (n < P) return spf[n] == n;
    ll c, d, s = 0, r = n - 1;
    for (; !(r & 1); r >>= 1, s++) {}
    // each iteration is a round
    for (int i = 0; primes[i] < n && primes[i] < 38; i++) {
      c = pow_mod(primes[i], r, n);
      for (int j = 0; j < s; j++) {
        d = mul_mod(c, c, n);
        if (d == 1 && c != 1 && c != (n - 1)) return false;
        c = d;
      }
      if (c != 1) return false;
    }
    return true;
  }
  void init() {
    int cnt = 0;
    for (int i = 2; i < P; i++) {
      if (!spf[i]) primes[cnt++] = spf[i] = i;
      for (int j = 0, k; (k = i * primes[j]) < P; j++) {
        spf[k] = primes[j];
        if (spf[i] == spf[k]) break;
      }
    }
  }
  // returns a non-trivial divisor of composite n in expected O(n^(1/4))
  ll pollard_rho(ll n) {
    while (1) {
      ll x = rnd() % n, y = x, c = rnd() % n, u = 1, v, t = 0;
      ll *px = seq, *py = seq;
      while (1) {
        *py++ = y = add_mod(mul_mod(y, y, n), c, n);
        *py++ = y = add_mod(mul_mod(y, y, n), c, n);
        if ((x = *px++) == y) break;
        v = u;
        u = mul_mod(u, abs(y - x), n);
        if (!u) return __gcd(v, n);
        if (++t == 32) {
          t = 0;
          if ((u = __gcd(u, n)) > 1 && u < n) return u;
        }
      }
      if (t && (u = __gcd(u, n)) > 1 && u < n) return u;
    }
  }
  vector<ll> factorize(ll n) {
    if (n == 1) return vector <ll>();
    if (miller_rabin(n)) return vector<ll> {n};
    vector <ll> v, w;
    while (n > 1 && n < P) {
      v.push_back(spf[n]);
      n /= spf[n];
    }
    if (n >= P) {
      ll x = pollard_rho(n);
      v = factorize(x);
      w = factorize(n / x);
      v.insert(v.end(), w.begin(), w.end());
    }
    return v;
  }
}
int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  PollardRho::init();
  int t=1;
  while (t) {
    ll n; cin >> n;
    if(n==0) break;
    auto f = PollardRho::factorize(n);
    sort(f.begin(), f.end());
    map<ll, ll> mp;
    for(auto x:f) mp[x]++;
    for(auto x:mp) cout << x.first << '^'<<x.second<< " ";
      cout << endl;
  }
  return 0;
}
// https://judge.yosupo.jp/problem/factorize
