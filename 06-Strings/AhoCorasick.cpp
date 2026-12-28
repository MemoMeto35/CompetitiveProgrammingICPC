/*
 * ============================================================================
 *  ALGORITHM: Aho-Corasick Automaton (multi-pattern matching)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Builds a trie of all patterns plus suffix (failure) links by BFS, turning it
 *  into a full DFA: after calc(), nxt[u][c] is always the correct next state.
 *  Lets you scan a text once and find occurrences of every pattern.
 *  Build is O(total pattern length * 26); scanning is O(text length) + matches.
 *  Usage: AC ac; ac.add_pattern(s, idx) for each pattern (lowercase 'a'..'z');
 *  ac.calc(); then walk with u = ac.advace(u, c) (sic) or u = nxt[u][c - 'a'].
 *  out[u] = ids of patterns ending exactly at u, link[u] = suffix link,
 *  out_link[u] = nearest proper-suffix state that ends a pattern (0 if none).
 *  State 0 is the root. find_smallest_string(L) greedily builds a string that
 *  avoids every state that isBad (a pattern ends there or at one of its suffixes).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Which patterns occur in a text / how many times / first position:
 *    CSES "Finding Patterns", "Counting Patterns", "Pattern Positions".
 *  - DP over automaton states: count strings of length L containing (or
 *    avoiding) a set of words.
 *  - Shortest / lexicographically smallest string avoiding forbidden words.
 *  - Sum of pattern values over all occurrences in a text.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Report matches at state u: iterate v = (out[u].empty() ? out_link[u] : u),
 *    then v = out_link[v] while v != 0, listing out[v] each time.
 *  - Count occurrences of all patterns fast: add 1 to cnt[state] per text
 *    character, then push counts along link[] in reverse BFS order.
 *  - Other alphabets: change A and get() (e.g. c - 'A', digits, or 2 for bits).
 *  - For DP, precompute bad[u] = bad[link[u]] || !out[u].empty() in BFS order.
 *  - isBad(u) is true when a pattern ends at u or at any proper suffix of u
 *    (it checks out[u] and out_link[u]); call it only after calc().
 *  - find_smallest_string is purely greedy: if no safe letter exists it
 *    appends nothing (result shorter than L, so check result.size() == L) and
 *    it never backtracks out of dead ends; a fully correct version needs
 *    reachability/cycle analysis first.
 *  - Member P is unused; the while loop in advace is redundant after calc().
 *
 * ============================================================================
 */

// it works up to 5e5
struct AC{
    int N, P;
    const int A = 26;
    vector<vector<int>> nxt, out;
    vector<int> link, out_link;
    int node(){
        nxt.emplace_back(A, 0);
        link.emplace_back(0);
        out_link.emplace_back(0);
        out.emplace_back(0);
        return N++;
    }
    AC(): N(0), P(0) {
        node();
    }
    inline int get(char c){
        return c-'a';
    }
    void add_pattern(const string&s, int idx){
        int u = 0;
        for(char c:s){
            if(!nxt[u][get(c)]) nxt[u][get(c)] = node();
            u = nxt[u][get(c)];
        }
        out[u].push_back(idx);
    }
    void calc(){
        queue<int> q;
        q.push(0);
        while(!q.empty()){
            int u = q.front();
            q.pop();
            for(int c=0; c<A;++c){
                int v = nxt[u][c];
                if(!v){
                    nxt[u][c] = nxt[link[u]][c];
                }
                else{
                    link[v] = (u?nxt[link[u]][c]:0);
                    out_link[v] = (out[link[v]].empty()?out_link[link[v]]:link[v]);
                    q.push(v);
                }
            }
        }
    }
    int advace(int u, char c){
        while(u&&!nxt[u][get(c)]) u = link[u];
        u = nxt[u][get(c)];
        return u;
    }
    bool isBad(int u){
        return !out[u].empty() || out_link[u]; // a pattern ends at u or at a suffix of u (needs calc())
    }
    string find_smallest_string(int L){
        string result;
        int u = 0;
        for(int i =0; i<L; ++i){
            for(int c = 0; c<A; ++c){
                int v = nxt[u][c];
                if(!isBad(v)){
                    result.push_back('a'+c);
                    u = v;
                    break;
                }
            }
        }
        return result;
    }
};
