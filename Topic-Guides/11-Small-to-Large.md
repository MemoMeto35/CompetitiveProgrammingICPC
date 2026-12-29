# 11. Small-to-large and DSU on tree

**Goal:** For any subtree query you can name two solutions and choose the faster one to code.

**Sheet:** [dsu_on_tree](https://youkn0wwho.academy/topic-list/dsu_on_tree), [segment_tree_merging](https://youkn0wwho.academy/topic-list/segment_tree_merging)  
**Read more:** [DSU on tree (Sack)](https://codeforces.com/blog/entry/44351); [Small to large explained](https://codeforces.com/blog/entry/67696)  
**In the plan:** week 5 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- Each vertex needs information about its whole subtree: distinct colours, most frequent value, a set of depths.
- You merge components or sets repeatedly.
- Queries are offline and concern subtrees.

## Ideas
1. **Always move the smaller set.** Each time an element moves, its set at least doubles. So it moves at most log2(n) times: O(n log n) moves in total, times the cost of one insertion.
2. **Swap containers, do not copy.** `if (a.size() < b.size()) swap(a, b);` is O(1) for sets, maps and vectors.
3. **Sack (keep the heavy child).** Process light children and clear them, process the heavy child and keep its data, then add the light subtrees again. One global array replaces all maps.
4. **Euler tour alternative.** A subtree is a contiguous range, so distinct-count questions become offline range queries with a BIT on last occurrences, or Mo's algorithm.
5. **Merging arrays by depth.** When the key is the depth, merge the shorter array into the longer one. The total cost is O(n), because each vertex's chain is consumed once.
6. **Depth reversed.** Store depth arrays as vectors with the deepest level first; then adding a new top level is `push_back`.
7. **Lazy tag on the whole set.** "Add x to everything" or "XOR everything with x" is one tag per container. Adjust an inserted value by the tag.
8. **Pay at the merge.** Count pairs (u, v) whose LCA is the current vertex at the moment of merging: for each element of the small set query the large one, then insert.
9. **Segment tree merging.** Dynamic trees on values merge in amortised O(total nodes), and they support k-th and range sums.
10. **Trie merging.** The same recursion merges two tries. To test "delete all letters at depth d", merge the children's tries for all vertices at depth d. The cost is bounded by the smaller parts.
11. **Cut when a condition breaks.** In "min changes so that no path has XOR 0", when a conflict appears at v, change v and throw away its whole set.
12. **Nearest leaf value.** If the value depends on the shallowest leaf below v, only the first few depth levels matter: truncate to the shortest child for amortised O(n).

## Skeleton: sack
```cpp
// add(v) and del(v) change the global counters; answer(v) reads them when they hold exactly subtree(v).
struct Sack {
    const vector<vector<int>> &g; vector<int> sz, heavy, tin, at; function<void(int)> add, del, answer;
    Sack(const vector<vector<int>> &g) : g(g), sz(g.size(), 1), heavy(g.size(), -1), tin(g.size()) {}
    void init(int v, int p) {
        tin[v] = at.size(); at.push_back(v);
        for (int u : g[v]) if (u != p) { init(u, v); sz[v] += sz[u]; if (heavy[v] == -1 || sz[u] > sz[heavy[v]]) heavy[v] = u; }
    }
    void go(int v, int p, bool keep) {
        for (int u : g[v]) if (u != p && u != heavy[v]) go(u, v, false);
        if (heavy[v] != -1) go(heavy[v], v, true);
        for (int u : g[v]) if (u != p && u != heavy[v]) for (int i = tin[u]; i < tin[u] + sz[u]; i++) add(at[i]);
        add(v); answer(v);
        if (!keep) for (int i = tin[v]; i < tin[v] + sz[v]; i++) del(at[i]);
    }
    void run(int root) { init(root, -1); go(root, -1, true); }
};
```

## Pitfalls
- After the swap, results tied to the container (current best, tag) must be swapped too.
- `map` inside small-to-large gives O(n log^2 n): fine for 2e5, tight for 1e6.
- In sack, `del` must restore the state exactly. For "maximum frequency", reset the maximum when clearing everything.
- Never iterate the large container during a merge.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [1923E Count Paths](https://codeforces.com/contest/1923/problem/E) (2000)
   <details><summary>Hint</summary>Idea 8.</details>
2. [600E Lomsat gelral](https://codeforces.com/contest/600/problem/E) (2300)
   <details><summary>Hint</summary>Ideas 1 and 3. Write both versions.</details>
3. [1009F Dominant Indices](https://codeforces.com/contest/1009/problem/F) (2300)
   <details><summary>Hint</summary>Ideas 5 and 6.</details>
4. [1585G Poachers](https://codeforces.com/contest/1585/problem/G) (2500)
   <details><summary>Hint</summary>Idea 12, with Grundy values as the content (guide 17).</details>
5. [778C Peterson Polyglot](https://codeforces.com/contest/778/problem/C) (2500)
   <details><summary>Hint</summary>Idea 10.</details>

## Check yourself
- Prove the O(n log n) bound in two sentences.
- For "most frequent colour in each subtree", write both the map version and the sack version.
- When is merging by depth O(n), and why?

**Add to your library:** your own tested version as `DSU_On_Tree.cpp`.

---
[Previous: Flow modelling, min cut and Konig](10-Flow-Modelling.md) | [All guides](README.md) | [Next: Open/close intervals and connected component DP](12-Connected-Component-DP.md)
