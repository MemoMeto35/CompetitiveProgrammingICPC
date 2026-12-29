# 19. Centroid decomposition

**Goal:** You solve 'count paths with property X' and 'nearest marked vertex' from memory.

**Sheet:** [centroid_decomposition](https://youkn0wwho.academy/topic-list/centroid_decomposition)  
**Read more:** [Centroid decomposition tutorial](https://codeforces.com/blog/entry/81661); [USACO Guide: centroid](https://usaco.guide/plat/centroid?lang=cpp)  
**In the plan:** week 9 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- You count or optimise over all paths of a tree (length, weight, colours) with n up to 2e5.
- Vertices are switched on and off and you ask for the nearest active one.

## Ideas
1. **Split at the centroid.** Some vertex leaves every remaining part with at most half the size. Remove it and recurse: depth at most log2(n).
2. **Each path belongs to one centroid.** It is the first centroid removed among its vertices. So handle only paths through the current centroid.
3. **Combine or subtract.** Either process child parts one by one (query the earlier ones, then insert), or count all pairs and subtract the pairs from the same child part.
4. **Two conditions.** For "length <= L and weight <= W", sort by weight, use two pointers, and keep a BIT over lengths: O(n log^2 n).
5. **Centroid tree for updates.** Each vertex has at most log n centroid ancestors. Store in each centroid the best or the sum over its part, and update or query along the ancestors.
6. **Distances.** Save dist(v, ancestor at level k) in a table during the build. That gives O(1) per lookup with no LCA.
7. **Sum over active vertices.** Keep count and sum of distances for each centroid, and also "to the parent centroid", so the double count can be subtracted.
8. **Interactive search.** Ask about the centroid; the answer tells you which part holds the target. About log n steps.
9. **The centroid minimises total distance.** So the maximum sum of dist(v, p(v)) over permutations is 2 * the sum of dist(v, centroid). Match vertices from different parts, for example by shifting the DFS order by n/2.
10. **Harmonic sizes.** Arrays indexed by length should have the size of the current part, not n.
11. **Tries or hashes in a part.** Path XOR and palindrome masks: store root-to-vertex values of the part and look up the needed complement.
12. **Alternatives.** Fixed-length counting can be done in O(n) by merging depth arrays, and nearest active vertex offline by two passes. Check these first.

## Skeleton
Library version: [CentroidDecomposition.cpp](../04-Trees/CentroidDecomposition.cpp). Counting version:
```cpp
// Number of vertex pairs at distance at most L (unweighted), "count all, subtract the same child part".
struct PathCount {
    vector<vector<int>> g; vector<int> sz; vector<char> dead; int L; long long res = 0;
    PathCount(const vector<vector<int>> &g, int L) : g(g), sz(g.size()), dead(g.size(), 0), L(L) { solve(0); }
    int size(int v, int p) { sz[v] = 1; for (int u : g[v]) if (u != p && !dead[u]) sz[v] += size(u, v); return sz[v]; }
    int centroid(int v, int p, int n) { for (int u : g[v]) if (u != p && !dead[u] && sz[u] * 2 > n) return centroid(u, v, n); return v; }
    void collect(int v, int p, int d, vector<int> &out) { out.push_back(d); for (int u : g[v]) if (u != p && !dead[u]) collect(u, v, d + 1, out); }
    long long pairs(vector<int> a) { sort(a.begin(), a.end()); long long r = 0; for (int i = 0, j = (int)a.size() - 1; i < j;) if (a[i] + a[j] <= L) r += j - i, i++; else j--; return r; }
    void solve(int s) {
        int c = centroid(s, -1, size(s, -1)); dead[c] = 1;
        vector<int> all = {0};
        for (int u : g[c]) if (!dead[u]) { vector<int> part; collect(u, c, 1, part); res -= pairs(part); all.insert(all.end(), part.begin(), part.end()); }
        res += pairs(all);
        for (int u : g[c]) if (!dead[u]) solve(u);
    }
};
```

## Pitfalls
- Recompute sizes in every part. Old sizes give a wrong centroid and O(n^2).
- Mark the centroid as removed before recursing.
- When you subtract same-child pairs, keep the true distances to the centroid (start from 1, not 0).
- Two passes (forward and backward over children) are needed when the order of the ends matters.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [1174F Ehab and the Big Finale](https://codeforces.com/contest/1174/problem/F) (2400)
   <details><summary>Hint</summary>Idea 8, or a heavy path in place of the centroid.</details>
2. [1387B2 Village (Maximum)](https://codeforces.com/contest/1387/problem/B2) (2500)
   <details><summary>Hint</summary>Idea 9.</details>
3. [293E Close Vertices](https://codeforces.com/contest/293/problem/E) (2700)
   <details><summary>Hint</summary>Idea 4.</details>
4. [1140G Double Tree](https://codeforces.com/contest/1140/problem/G) (2700)
   <details><summary>Hint</summary>Find the true cost between each vertex and its twin first. Then use idea 2 for the queries.</details>

## Check yourself
- Prove that a centroid exists.
- Write "nearest active vertex" with updates in O(log n) per operation.
- Say how each of ideas 3a and 3b treats pairs inside one child part.

---
[Previous: Virtual (auxiliary) tree](18-Virtual-Tree.md) | [All guides](README.md) | [Next: Suffix array and suffix automaton](20-Suffix-Structures.md)
