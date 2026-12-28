/*
 * ============================================================================
 *  ALGORITHM: Geometric Series Sum a^1 + a^2 + ... + a^k by Divide & Conquer
 *             (no division needed)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  sumPows(a, k, mod) returns S(k) = (a + a^2 + ... + a^k) % mod (note: it
 *  starts at a^1, S(0) = 0) without ever dividing by (a - 1), so mod may be
 *  any positive integer:
 *    k odd :  S(k) = a * (1 + S(k-1))
 *    k even:  S(k) = S(h) * (1 + a^h), h = k / 2, with a^h = S(h) - S(h-1)
 *  As written the even case makes two recursive calls, so the running time
 *  is O(k), not O(log k) (recursion depth is O(log k)). The result is in
 *  [0, mod). Types are plain `int`: products reach mod^2, so use
 *  `#define int long long` when mod > 46340.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Sum of a geometric progression modulo a NON-prime m, or when a - 1 is
 *    not invertible mod m (the closed form (a^(k+1) - a) / (a - 1) fails).
 *  - Matrix version: I + A + A^2 + ... + A^k (POJ "Matrix Power Series").
 *  - Repunit-like numbers: 111...1 mod m, or a block of digits repeated k
 *    times mod m.
 *  - Sum of divisors sigma(p^e) = 1 + p + ... + p^e under an arbitrary mod.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The difference S(h) - S(h-1) is kept non-negative by adding mod before
 *    the final % (do the same if you rewrite the formula).
 *  - Make it O(log k): get a^h from fast power (FastPower.cpp) instead of
 *    the second recursive call: return half * (1 + powr(a, k / 2)) % mod.
 *    Or return the pair {S(h), a^h} from one recursion.
 *  - Want 1 + a + ... + a^k? Use (1 + sumPows(a, k, mod)) % mod.
 *  - When mod is prime and a != 1 (mod p), the closed form with one modular
 *    inverse is simpler; a == 1 (mod p) gives k % mod.
 *  - Recursion depth is only O(log k) even though the work is O(k).
 *
 * ============================================================================
 */

// return (a^1+a^2+a^3+...+a^k) % mod; O(k) time (two recursive calls when k is even), O(log k) depth;
int sumPows(int a, int k, int mod){
    if(k==0)return 0;
    a = (a%mod+mod)%mod;
    if(k&1)return a*((1+sumPows(a, k-1, mod))%mod)%mod;
    int half = sumPows(a, k/2, mod);
    return half*((1+half-sumPows(a, k/2-1, mod)+mod)%mod)%mod;
}
