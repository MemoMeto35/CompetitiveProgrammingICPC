/*
 * ============================================================================
 *  ALGORITHM: KMP Automaton (prefix-function transition table)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Snippet that turns a pattern's prefix function into a DFA: aut[i][c] = the
 *  new matched length after reading letter c while i characters of the pattern
 *  are matched. Built in O(m * 26) time and memory; afterwards each character
 *  step is O(1) with no fallback loop (useful inside DP).
 *  It is not a full function: paste it where these already exist: s = the
 *  pattern (lowercase 'a'..'z'), m = s.size(), pi = prefix function of s (the
 *  lps array from KMP.cpp), and `vi` = vector<int>.
 *  States are 0..m (0-indexed by matched length; m = whole pattern matched).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Count strings of length n that contain / avoid a given pattern
 *    (CSES "Counting Patterns"-style DP over (position, automaton state);
 *    CSES "Required Substring").
 *  - Digit DP or grid/path DP with a forbidden substring.
 *  - Matching a pattern against a compressed or generated text (apply whole
 *    blocks as state -> state maps).
 *  - Expected time until a pattern appears in a random stream.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - DP template: dp[len + 1][aut[state][c]] += dp[len][state] for each letter.
 *  - Row m is the full-match state: aut[m][j] = aut[pi[m - 1]][j], so you can
 *    keep feeding characters after a hit and count overlapping occurrences
 *    (count a hit whenever the state becomes m). For "avoid the pattern" DP
 *    simply never enter state m; for "contains" DP make m absorbing yourself.
 *  - Other alphabets: change 26 and the - 'a' offset.
 *  - Row 0 relies on zero initialisation: every letter except s[0] stays in
 *    state 0.
 *  - For several patterns at once use AhoCorasick.cpp, whose nxt table is the
 *    same idea on a trie.
 *  - Pitfall: the snippet needs m >= 1 and a pi array computed for s itself.
 *
 * ============================================================================
 */

    vector<vector<int>> aut(m + 1, vi(26)); // row m = state after a full match
    aut[0][s[0]-'a'] = 1;
    for(int i =1; i<=m; ++i){
        for(int j =0; j<26; ++j){
            if(i<m && s[i]-'a'==j) aut[i][j] = i+1;
            else aut[i][j] = aut[pi[i-1]][j];
        }
    }
