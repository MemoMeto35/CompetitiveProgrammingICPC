/*
 * ============================================================================
 *  ALGORITHM: Manacher's Algorithm (compact two-array version, radii)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Computes all maximal palindromes of a string in O(n). manacher(s) returns
 *  p (array of two vectors, 0-indexed) holding half-lengths:
 *    p[1][i] = radius of the longest ODD palindrome centred at i, i.e. it is
 *              s[i - p[1][i] .. i + p[1][i]], length 2 * p[1][i] + 1;
 *    p[0][i] = half-length of the longest EVEN palindrome whose right half
 *              starts at i, i.e. s[i - p[0][i] .. i + p[0][i] - 1], length
 *              2 * p[0][i]. p[0] has size n + 1 (p[0][0] = p[0][n] = 0).
 *  No macros needed. Manacher.cpp is the other variant: one array of size
 *  2n + 1 indexed by l + r + 1 that stores full palindrome lengths.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Longest palindromic substring: CSES "Longest Palindrome".
 *  - Counting palindromic substrings: sum of p[1][i] + 1 and of p[0][i].
 *  - CSES "All Palindromes" (longest palindrome ending at each index).
 *  - Palindrome checks in O(1) for partition / cutting DPs.
 *  - Number of palindromes starting or ending at each index (difference array
 *    over the ranges given by the radii).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Is s[l..r] a palindrome? len = r - l + 1, mid = (l + r + 1) / 2:
 *    if len is odd check p[1][mid] >= len / 2, else check p[0][mid] >= len / 2.
 *  - Longest palindrome: max over i of 2 * p[1][i] + 1 and 2 * p[0][i]; the
 *    start index is i - p[z][i] in both cases.
 *  - For "longest palindrome ending at r", sweep centres and propagate
 *    best[r + 1 side] from the maximal palindromes (shrinking by 2 each step).
 *  - Works unchanged on other containers if you template the string type.
 *  - Pitfalls: remember the even array is shifted (centre is the gap BEFORE
 *    index i) and has n + 1 entries; values are radii, not lengths, unlike
 *    Manacher.cpp.
 *
 * ============================================================================
 */

array<vector<int>, 2> manacher(const string &s) {
    int n = s.size();
    array<vector<int>, 2> p = {vector<int>(n + 1), vector<int>(n)};
    for (int z = 0; z < 2; z++)
        for (int i = 0, l = 0, r = 0; i < n; i++) {
            int t = r - i + !z;
            if (i < r) p[z][i] = min(t, p[z][l + t]);
            int L = i - p[z][i], R = i + p[z][i] - !z;
            while (L >= 1 && R + 1 < n && s[L - 1] == s[R + 1])
                p[z][i]++, L--, R++;
            if (R > r) l = L, r = R;
        }
    return p;
}
