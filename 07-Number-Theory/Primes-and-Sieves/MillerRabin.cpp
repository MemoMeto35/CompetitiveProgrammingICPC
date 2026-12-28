/*
 * ============================================================================
 *  ALGORITHM: Miller-Rabin Primality Test (deterministic bases, 64-bit)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Tests whether a 64-bit integer n is prime. Writes n-1 = r * 2^s and, for
 *  each base a in {2,3,5,...,37} (the 12 primes below 38), checks the strong
 *  probable-prime condition on a^r, a^(2r), ... Numbers below P = 1e6+9 are
 *  answered straight from a linear-sieve spf[] table.
 *  Usage: call MillerRabin::init() ONCE, then MillerRabin::miller_rabin(n).
 *  Cost: O(P) init, then about 12 modular exponentiations per query;
 *  multiplication uses __int128 (GCC/Clang only). Full program with main()
 *  for Library Checker "Primality Test".
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Primality of numbers up to 1e18 (Library Checker "Primality Test",
 *    SPOJ "PON").
 *  - Subroutine of Pollard rho factorization (see PollardRho.cpp, which
 *    contains this same code).
 *  - Finding a large prime near a value (random moduli for hashing).
 *  - Counting divisors of n <= 1e18 via the "n^(1/3) trick" (is the leftover
 *    prime, a prime square, or a product of two primes?).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Forgetting init() is fatal: primes[] is all zero, so the base loop
 *    never terminates properly and small n are all reported composite.
 *  - The 12 prime bases 2..37 are deterministic for every 64-bit n. Do not
 *    drop 37: 3825123056546413051 (~3.8e18) is a strong pseudoprime to all
 *    of 2..31.
 *  - No __int128? Use the commented long double mul_mod (fine up to ~1e18).
 *  - `rnd` is unused here; shrink P if the 8 MB of tables is a problem
 *    (only the primes below 38 are really needed).
 *  - For n < 2^32 the bases {2, 7, 61} alone are enough (faster).
 *
 * ============================================================================
 */

#include<bits/stdc++.h>
using namespace std;

using ll = long long;
namespace MillerRabin {
  mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
  const int P = 1e6 + 9;
  int primes[P], spf[P];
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
  // O(it * (logn)^3), it = number of rounds performed (but faster in practice)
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
}
int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  MillerRabin::init();
  int t; cin >> t;
  while (t--) {
    ll n; cin >> n;
    if (MillerRabin::miller_rabin(n)) {
      cout << "Yes\n";
    } else {
      cout << "No\n";
    }
  }
  return 0;
}
// https://judge.yosupo.jp/problem/primality_test
