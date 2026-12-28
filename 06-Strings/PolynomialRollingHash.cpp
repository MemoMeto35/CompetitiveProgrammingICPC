/*
 * ============================================================================
 *  ALGORITHM: Polynomial Rolling Hash (prefix hashes, single modulus)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Maps every substring to a number so that equal substrings get equal hashes
 *  and different ones collide only with small probability. Prefix sums
 *  pre[i] = sum of (s[k] - 'a' + 1) * p^(k + 1) are built in O(n); get(l, r)
 *  (0-indexed, inclusive) returns the hash of s[l..r] normalised by dividing
 *  out p^l with a modular inverse, so equal substrings anywhere compare equal.
 *  Base p = 257, mod = 1e9 + 7. Usage: Hash h(s); h.get(l, r).
 *  Requires `ll` = long long. Inverse powers ipw[] are precomputed in the
 *  constructor (one fast power, then O(n)), so get() is O(1).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Substring equality queries; pattern matching (CSES "String Matching").
 *  - Borders and periods by comparing prefix and suffix hashes
 *    (CSES "Finding Borders", "Finding Periods").
 *  - Longest common prefix of two suffixes by binary search + hash.
 *  - Palindrome checks with a hash of the reversed string
 *    (CSES "Palindrome Queries" with a BIT/segment tree for updates).
 *  - Counting distinct substrings of each length with a set of hashes.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - get() multiplies by the precomputed ipw[l]; you can also avoid inverses
 *    entirely by comparing
 *    (pre[r1] - pre[l1 - 1]) * pw[l2] with (pre[r2] - pre[l2 - 1]) * pw[l1].
 *  - Safer on Codeforces: use two moduli (or mod 2^61 - 1) and a RANDOM base
 *    chosen at runtime; a fixed base 257 with one 1e9 + 7 modulus is hackable,
 *    and with ~1e5+ distinct hashes birthday collisions become likely.
 *  - Characters are mapped with s[i] - 'a' + 1: uppercase, digits or other
 *    symbols give zero/negative values (and negative prefix sums). Use the raw
 *    char code (unsigned) for general alphabets.
 *  - Reverse hash for palindromes: build a second Hash on the reversed string
 *    and map [l, r] to [n - 1 - r, n - 1 - l].
 *  - The const members p and mod delete copy assignment (h1 = h2 will not
 *    compile); make them static constexpr if you need to reassign objects.
 *  - The constructor re-declares a local `int n` shadowing the member; harmless.
 *
 * ============================================================================
 */

struct Hash{
    const int p = 257;
    const int mod = 1e9 + 7;
    vector<ll> pre , pw , ipw; // ipw[i] = inverse of pw[i]
    int n;

    Hash(const string &s){
        n = s.size();
        pre = pw = ipw = vector<ll> (n + 1);
        pw[0] = 1;
        for (int i = 1; i <= n; i++)
            pw[i] = (pw[i - 1] * p) % mod;
        ipw[n] = mod_inv(pw[n]);
        for (int i = n; i >= 1; i--)
            ipw[i - 1] = (ipw[i] * p) % mod;
        int n = s.size();
        for (int i = 1; i <= n; i++)
            pre[i] = (pre[i - 1] + (s[i - 1] - 'a' + 1) * pw[i]) % mod;
    }

    ll power(ll a , ll b){
        a %= mod;
        ll ret = 1;
        while(b){
            if(b & 1) 
                ret = (ret * a) % mod;
            a = (a * a) % mod;
            b >>= 1;
        }
        return ret;
    } 

    ll mod_inv(ll a){ // power(a , tot[b] - 1)
        return power(a , mod - 2);
    }

    ll get(int l , int r){ // 0 indexed
        l++ , r++;
        return(pre[r] - pre[l - 1] + mod) * ipw[l - 1] % mod;
    }
};
