/*
 * ============================================================================
 *  ALGORITHM: Manacher's Algorithm (single array over 2n+1 centres)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Finds, for every centre of the string, the longest palindrome around it in
 *  O(n) total. Pal(s) returns a vector ret of size 2n + 1 where index l + r + 1
 *  is the centre of substring s[l..r] (0-indexed, inclusive) and the stored
 *  value is the LENGTH of the longest palindrome with that centre:
 *    ret[2 * i + 1] = longest odd palindrome centred at character i,
 *    ret[2 * i + 2] = longest even palindrome centred between i and i + 1,
 *    ret[0] = ret[2 * n] = 0.
 *  So s[l..r] is a palindrome iff ret[l + r + 1] >= r - l + 1. No macros needed.
 *  Manacher_V2.cpp is the other variant: two arrays (even / odd) storing
 *  half-lengths (radii) instead of one array storing full lengths.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Longest palindromic substring: CSES "Longest Palindrome".
 *  - Longest palindrome ending at each position: CSES "All Palindromes".
 *  - Count palindromic substrings (sum of (ret[c] + 1) / 2 over centres).
 *  - O(1) "is s[l..r] a palindrome" checks inside DP (palindrome partitioning).
 *  - Longest palindromic prefix / suffix (shortest palindrome by appending).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Start of the longest palindrome at centre c: l = (c - ret[c]) / 2, and its
 *    length is ret[c].
 *  - Number of palindromes centred at c is (ret[c] + 1) / 2 for odd centres and
 *    ret[c] / 2 for even centres (both equal (ret[c] + 1) / 2 in integers).
 *  - Palindromic prefix of length len exists iff ret[len] >= len (l = 0,
 *    r = len - 1 gives centre len).
 *  - Works on any sequence with ==; template it for vector<int>.
 *  - Pitfall: the comment lines in the code say "p[...]" but the function
 *    returns the vector by value; the stored numbers are lengths, not radii,
 *    so do not mix its indexing with Manacher_V2.cpp.
 *
 * ============================================================================
 */

// max pal len for each i
//p[2 * (i + 1) - 1] = max len that i is the centre
//p[2 * (i + 1)] = max len that i is the centre
// l , r is pal if p[l + r + 1] >= len // 0 based
vector<int> Pal(const string &s) {
    int n = s.size();
    vector<int> ret(2 * n + 1);
    for (int i = 1, j = -1, r = 0; i < 2 * n; i ++, j --) {
        if (i > r){ 
            r = i + 1;
            ret[i] = 1;
        }
        else 
            ret[i] = ret[j];
        if (i + ret[i] >= r) {
            int b = r >> 1, a = i - b;
            while (a > 0 && b < n && s[a - 1] == s[b]){
                a -- , b ++;
            }
            ret[i] = b - a;
            j = i;
            r = b << 1;
        }
    }
    return ret;
}
