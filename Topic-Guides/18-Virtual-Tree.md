# 18. Virtual (auxiliary) tree

**Goal:** When a statement bounds the sum of k, you write the linear tree DP first and then move it to the virtual tree.

**Sheet:** [virtual_tree](https://youkn0wwho.academy/topic-list/virtual_tree)  
**Read more:** [Virtual trees method](https://codeforces.com/blog/entry/140066)  
**In the plan:** week 9 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- There are many queries on one tree, each with a set of k vertices, and the sum of k is bounded (often 2e5).
- Vertices are grouped by colour and you need a tree DP for each colour.

## Ideas
1. **Solve k = n first.** Write the DP on the whole tree with some vertices marked. Then run the same DP on the compressed tree.
2. **Size bound.** The marked vertices plus the LCAs of neighbours in DFS order are closed under LCA: at most 2k - 1 vertices.
3. **Build by sorting.** Sort by entry time, add LCAs of adjacent vertices, sort again, remove duplicates. The parent of v[i] is lca(v[i-1], v[i]).
4. **Compressed edges carry data.** Length is dep[v] - dep[p]. For min or max on the edge use binary lifting. For counts of skipped vertices use the depth difference minus one.
5. **Steiner tree size.** The total length of edges needed to connect the marked set is half of the cyclic sum of distances between neighbours in DFS order.
6. **Root matters.** If the root must be included, add it to the list. For a different root in each query, handle the changed subtree separately.
7. **Reset only what you touched.** Clear arrays for the vertices of this query only. A full memset per query is O(nq).
8. **Colour classes.** Building one virtual tree for each colour costs O(n log n) in total, because the class sizes sum to n.
9. **Cut into components.** Removing all edges of one colour: each vertex belongs to the component of its nearest ancestor whose parent edge has that colour. Count sizes by subtracting subtree sizes.
10. **Marked neighbours.** For "separate all marked vertices": the answer is -1 if a marked vertex's parent is marked. Otherwise a vertex with two or more unresolved children must be cut.
11. **Implicit trees.** The same idea works when the tree is too large to build (factorials by prime factors, tries): only branching points matter.
12. **Order by depth instead.** For DP that adds vertices one at a time and depends on the number of marked ancestors, sorting by that number can replace building the tree.

## Skeleton
```cpp
struct VirtualTree {
    int n, LG = 1, timer = 0; vector<vector<int>> g, up; vector<int> tin, tout, dep;
    VirtualTree(const vector<vector<int>> &g, int root = 0) : n(g.size()), g(g), tin(n), tout(n), dep(n, 0) {
        while ((1 << LG) < n) LG++;
        up.assign(LG, vector<int>(n, root)); dfs(root, root);
    }
    void dfs(int v, int p) {
        tin[v] = timer++; up[0][v] = p; for (int k = 1; k < LG; k++) up[k][v] = up[k - 1][up[k - 1][v]];
        for (int u : g[v]) if (u != p) { dep[u] = dep[v] + 1; dfs(u, v); }
        tout[v] = timer;
    }
    bool anc(int a, int b) { return tin[a] <= tin[b] && tout[b] <= tout[a]; }
    int lca(int a, int b) { if (anc(a, b)) return a; for (int k = LG - 1; k >= 0; k--) if (!anc(up[k][a], b)) a = up[k][a]; return up[0][a]; }
    // Returns (vertex, parent) in DFS order; the first entry is the top with parent -1.
    vector<pair<int,int>> build(vector<int> v) {
        auto cmp = [&](int a, int b) { return tin[a] < tin[b]; };
        sort(v.begin(), v.end(), cmp);
        for (int i = (int)v.size() - 1; i > 0; i--) v.push_back(lca(v[i - 1], v[i]));
        sort(v.begin(), v.end(), cmp); v.erase(unique(v.begin(), v.end()), v.end());
        vector<pair<int,int>> r;
        for (int i = 0; i < (int)v.size(); i++) r.push_back({v[i], i ? lca(v[i - 1], v[i]) : -1});
        return r;
    }
};
```
Process the result from the last entry to the first and every child comes before its parent.

## Pitfalls
- LCA must be fast: 2e5 * log is fine, but an O(1) version helps when the limits are tight.
- Unmarked helper vertices must not be counted as marked.
- The deepest path has 2e5 vertices, so recursion can overflow.
- Duplicate vertices in a query need `unique` before the DP.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [1675F Vlad and Unfinished Business](https://codeforces.com/contest/1675/problem/F) (1800)
   <details><summary>Hint</summary>Idea 5.</details>
2. [1681F Unique Occurrences](https://codeforces.com/contest/1681/problem/F) (2300)
   <details><summary>Hint</summary>Idea 9.</details>
3. [1111E Tree](https://codeforces.com/contest/1111/problem/E) (2500)
   <details><summary>Hint</summary>Idea 12.</details>
4. [613D Kingdom and its Cities](https://codeforces.com/contest/613/problem/D) (2800)
   <details><summary>Hint</summary>Idea 10.</details>
5. [1292D Chaotic V.](https://codeforces.com/contest/1292/problem/D) (2700)
   <details><summary>Hint</summary>Idea 11.</details>

## Check yourself
- Build the virtual tree for four vertices of a drawn tree by hand.
- Explain why LCAs of neighbours in DFS order are enough.
- Compute the Steiner tree size with the cyclic distance formula.

**Add to your library:** your own tested version as `VirtualTree.cpp`.

---
[Previous: Games: Grundy numbers](17-Games.md) | [All guides](README.md) | [Next: Centroid decomposition](19-Centroid-Decomposition.md)
