# 20. Suffix array and suffix automaton

**Goal:** You know which of hashing, SA or SAM fits, and use your library versions without rereading them.

**Sheet:** [suffix_array](https://youkn0wwho.academy/topic-list/suffix_array), [suffix_automaton](https://youkn0wwho.academy/topic-list/suffix_automaton)  
**Read more:** [Suffix array](https://cp-algorithms.com/string/suffix-array.html); [Suffix automaton](https://cp-algorithms.com/string/suffix-automaton.html)  
**In the plan:** week 10 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- The question is about all substrings: number of distinct ones, occurrences, longest common part.
- Many patterns are searched in one text.
- Hashing would need too many comparisons.

## Ideas
1. **Every substring is a prefix of a suffix.** Sorted suffixes put equal prefixes next to each other, so occurrences of a pattern form a contiguous range.
2. **LCP by range minimum.** LCP of suffixes i and j is the minimum of the LCP array between their ranks. With a sparse table it is O(1).
3. **Distinct substrings.** n(n+1)/2 minus the sum of the LCP array. In an automaton: the sum of len[v] - len[link[v]].
4. **Automaton states.** A state is a set of substrings with the same end positions. Lengths len[link]+1 .. len[v], each a suffix of the next.
5. **Occurrences.** Set cnt = 1 for non-cloned states, then add cnt[v] to cnt[link[v]] in order of decreasing len.
6. **Weighted occurrences.** To count only allowed end positions, set the initial cnt to 1 only for allowed ones. Then maximise len[v] * cnt[v].
7. **Length ranges per state.** For "occurrences divisible by the length", loop over the divisors of cnt[v] or over the lengths in the state. All lengths in a state share cnt.
8. **Largest rectangle in the LCP array.** max of (length * occurrences) over repeated substrings is the histogram problem.
9. **Two strings.** Join them with a separator. For the longest common substring, take neighbours in the suffix array from different strings, or walk one string through the automaton of the other.
10. **Greedy matching with LCP.** For "split into at most k pieces that appear in order", `dp[pieces][i]` = furthest position matched, and each jump takes the full LCP.
11. **sqrt of the total length.** Patterns with total length M have at most about sqrt(2M) different lengths. So O(n) work for each length is fine, and total occurrences of distinct patterns is O(n sqrt M).
12. **New substrings of a suffix.** In sorted order, suffix i adds the prefixes longer than LCP with its predecessor. Combine this with any condition on the prefix length.
13. **Pick the tool.** One comparison: hashing. Online patterns or counts: automaton. Order, k-th substring, LCP: suffix array. Many fixed patterns: Aho-Corasick.

## Skeleton
Your library has [SuffixArray.cpp](../06-Strings/SuffixArray.cpp), [SuffixAutomaton.cpp](../06-Strings/SuffixAutomaton.cpp) and [AhoCorasick.cpp](../06-Strings/AhoCorasick.cpp). A compact automaton to know by heart:
```cpp
struct SAM {
    struct S { int len, link; map<char,int> to; long long cnt; }; vector<S> s; int last = 0;
    SAM() { s.push_back({0, -1, {}, 0}); }
    void add(char c, int w = 1) {                    // w = weight of this end position
        int cur = s.size(); s.push_back({s[last].len + 1, 0, {}, w}); int p = last; last = cur;
        while (p != -1 && !s[p].to.count(c)) { s[p].to[c] = cur; p = s[p].link; }
        if (p == -1) return;
        int q = s[p].to[c]; if (s[p].len + 1 == s[q].len) { s[cur].link = q; return; }
        int cl = s.size(); S copy = s[q]; copy.len = s[p].len + 1; copy.cnt = 0; s.push_back(copy);
        while (p != -1 && s[p].to[c] == q) { s[p].to[c] = cl; p = s[p].link; }
        s[q].link = s[cur].link = cl;
    }
    void count() {                                   // call once after all characters
        vector<int> o(s.size()); iota(o.begin(), o.end(), 0); sort(o.begin(), o.end(), [&](int a, int b) { return s[a].len > s[b].len; });
        for (int v : o) if (s[v].link >= 0) s[s[v].link].cnt += s[v].cnt;
    }
    long long distinct() { long long r = 0; for (size_t v = 1; v < s.size(); v++) r += s[v].len - s[s[v].link].len; return r; }
};
```

## Pitfalls
- The automaton has up to 2n - 1 states. Size static arrays with 2n.
- Clones start with cnt = 0.
- `map` transitions are slow for 1e6; use an array of 26.
- The separator must be smaller than all letters and must appear once.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [873F Forbidden Indices](https://codeforces.com/contest/873/problem/F) (2400)
   <details><summary>Hint</summary>Idea 6.</details>
2. [1780G Delicious Dessert](https://codeforces.com/contest/1780/problem/G) (2400)
   <details><summary>Hint</summary>Idea 7.</details>
3. [822E Liar](https://codeforces.com/contest/822/problem/E) (2400)
   <details><summary>Hint</summary>Idea 10.</details>
4. [963D Frequency of String](https://codeforces.com/contest/963/problem/D) (2500)
   <details><summary>Hint</summary>Idea 11.</details>
5. [653F Paper task](https://codeforces.com/contest/653/problem/F) (2600)
   <details><summary>Hint</summary>Idea 12, with a stack to find where a prefix stops being valid.</details>

## Check yourself
- Build the automaton of "abab" by hand and list each state's substrings.
- Compute the LCP array of "banana" and the number of distinct substrings.
- Decide on the tool for: k-th smallest substring, and 1e5 patterns in one text.

---
[Previous: Centroid decomposition](19-Centroid-Decomposition.md) | [All guides](README.md) | [Next: Aliens trick (WQS binary search)](21-Aliens-Trick.md)
