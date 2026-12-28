/*
 * ============================================================================
 *  ALGORITHM: Knuth-Morris-Pratt (prefix function / LPS array + matching)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  computeLPS(k) returns the prefix function of k: lps[i] = length of the
 *  longest proper prefix of k[0..i] that is also a suffix of it (0-indexed).
 *  KMPsearch(s, k) uses it to count how many times pattern k occurs in text s
 *  (overlapping occurrences included) without ever moving back in the text.
 *  Time O(n + m), memory O(m). No macros needed. KMP_Automaton.cpp builds the
 *  per-character transition table on top of this same lps/pi array.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Count pattern occurrences: CSES "String Matching".
 *  - All borders of a string: CSES "Finding Borders".
 *  - Smallest period / all periods: CSES "Finding Periods"
 *    (period = n - lps[n - 1], it tiles the string exactly iff it divides n).
 *  - Count occurrences of every prefix; longest prefix that is also a suffix
 *    and also appears in the middle (Codeforces 126B "Password").
 *  - Shortest string to append to make a palindrome (lps of s + '#' + reverse).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - To get positions instead of a count, record i - m at the `ans++` line.
 *  - Non-overlapping matches: set j = 0 instead of j = lps[j - 1] after a hit.
 *  - Alternative one-liner matching: compute lps of k + '#' + s and count the
 *    indices where the value equals m.
 *  - Borders of the whole string: follow lps[n - 1], lps[lps[n - 1] - 1], ...
 *  - Works on vector<int> too if you template the functions (compare arrays
 *    of differences to match "shapes" up to a shift).
 *  - Empty pattern: computeLPS returns an empty vector and KMPsearch returns 0
 *    (change that return if your task counts the empty match n + 1 times).
 *  - Both functions take strings BY VALUE, so switch to const string& when
 *    calling them many times on long strings.
 *
 * ============================================================================
 */

vector<int> computeLPS(string k) {
    int m = k.size();
    vector<int> lps(m);
    if (m == 0) return lps;  // empty string: nothing to compute
    int len = 0;
    lps[0] = 0;  // LPS[0] is always 0
    int i = 1;
    while (i < m) {
        if (k[i] == k[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];  // Go to the previous longest prefix
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}
 
int KMPsearch(string s, string k) {
    int n = s.size(), m = k.size();
    if (m == 0) return 0;  // empty pattern: report no occurrences
    vector<int> lps = computeLPS(k);
    int i = 0, j = 0;
    int ans = 0;
    while (i < n) {
        if (s[i] == k[j]) {
            i++;
            j++;
        }
        if (j == m) {
            ans++;
            j = lps[j - 1];  // Go back using LPS array
        } else if (i < n && s[i] != k[j]) {
            if (j != 0) {
                j = lps[j - 1];  // Go back using LPS array
            } else {
                i++;
            }
        }
    }
    return ans;
}
