/*
 * ============================================================================
 *  ALGORITHM: Suffix Automaton (online construction, map transitions)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Builds the minimal DFA that accepts exactly the suffixes of s; every path
 *  from the start state spells a distinct substring. Each state is a class of
 *  substrings with the same set of end positions. Built online, one character
 *  at a time, with at most 2n - 1 states and 3n - 4 transitions.
 *  Usage: SuffixAutomaton sa(s); state 0 is the initial state;
 *  sa.edges[v] (map<char,int>) = transitions, sa.link[v] = suffix link (-1 for
 *  state 0), sa.length[v] = longest substring in the class, sa.last = state of
 *  the whole string. Time O(n log(alphabet)) because of the maps; works for
 *  any char alphabet. Only the automaton is built: occurrence counts, terminal
 *  flags, etc. must be added by you (see the notes at the bottom of the file).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Number of distinct substrings: sum of length[v] - length[link[v]] over
 *    v > 0 (CSES "Distinct Substrings").
 *  - K-th smallest substring (CSES "Substring Order I" / "Substring Order II").
 *  - Count occurrences of many patterns in s (CSES "Counting Patterns").
 *  - Longest common substring of two strings (SPOJ "LCS") or of many (SPOJ
 *    "LCS2").
 *  - Shortest string that is not a substring; smallest cyclic shift.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Occurrence counts: set cnt = 1 for every non-clone state (r), 0 for
 *    clones (qq), then process states by decreasing length and do
 *    cnt[link[v]] += cnt[v]. The code keeps no clone flag, so record it when
 *    creating r / qq.
 *  - Terminal states (suffixes of s): walk last, link[last], ... to state 0.
 *  - First occurrence position: store firstpos[r] = i and copy it to clones.
 *  - Speed: replace map<char,int> with array<int,26> (fill with -1 or 0) for
 *    a 3-5x faster O(n * 26) memory version on lowercase strings.
 *  - LCS with another string t: walk t through the automaton, following
 *    suffix links on mismatch and clamping the current length to length[v].
 *  - DP over the DAG (paths count, total length) needs states in topological
 *    order = sorted by length[] (counting sort).
 *  - Pitfall: state indices are not in topological order by index because
 *    clones are appended later; always order by length[].
 *
 * ============================================================================
 */

struct SuffixAutomaton {
  vector<map<char,int>> edges; // edges[i]  : the labeled edges from node i
  vector<int> link;            // link[i]   : the parent of i
  vector<int> length;          // length[i] : the length of the longest string in the ith class
  int last;                    // the index of the equivalence class of the whole string

  SuffixAutomaton(string s) {
    // add the initial node
    edges.push_back(map<char,int>());
    link.push_back(-1);
    length.push_back(0);
    last = 0;

    for(int i=0;i<s.size();i++) {
      // construct r
      edges.push_back(map<char,int>());
      length.push_back(i+1);
      link.push_back(0);
      int r = edges.size() - 1;

      // add edges to r and find p with link to q
      int p = last;
      while(p >= 0 && edges[p].find(s[i]) == edges[p].end()) {
        edges[p][s[i]] = r;
        p = link[p];
      }
      if(p != -1) {
        int q = edges[p][s[i]];
        if(length[p] + 1 == length[q]) {
          // we do not have to split q, just set the correct suffix link
          link[r] = q;
        } else {
          // we have to split, add q'
          edges.push_back(edges[q]); // copy edges of q
          length.push_back(length[p] + 1);
          link.push_back(link[q]); // copy parent of q
          int qq = edges.size()-1;
          // add qq as the new parent of q and r
          link[q] = qq;
          link[r] = qq;
          // move short classes pointing to q to point to q'
          while(p >= 0 && edges[p][s[i]] == q) {
            edges[p][s[i]] = qq;
            p = link[p];
          }
        }
      }
      last = r;
    }
  }
};
/*
    things that suffix automaton does:
    -- calculating terminal nodes(nodes that can't be extended)
    -- whether a substring t is in s -> just walk on the automaton and add nodes one by one;
    -- whether a string is a suffix in s -> construct terminal nodes and 
      walk in a similar way to last one and see if you will end at a terminal node;
    -- count the number of distinct substrings -> construct DAG then find number of paths;
    -- count the number of time a word appear -> walk on automaton then see how many paths you can take from there(DAG)
    -- find where a word occure for the first time -> walk on automaton then find the longest path you can take after that;
    -- finding all occurences of a word as a substring in s: https://codeforces.com/blog/entry/20861
    -- total length of all different substrings
    -- lexcographically k-th substring;
    -- smallest cyclic shift;
    -- shortest non-appearing string;
    -- Longest common substring of two strings, and between multiple strings;
    -- states <= 2*n-1, transitions <= 3*n-4: https://cp-algorithms.com/string/suffix-automaton.html
*/
