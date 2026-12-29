# 05. Kruskal reconstruction tree and offline MST

**Goal:** You turn 'reachable using edges up to w' into a subtree range query immediately.

**Sheet:** [reachability_tree](https://youkn0wwho.academy/topic-list/reachability_tree)  
**Read more:** [Reachability tree / DSU tree](https://codeforces.com/blog/entry/85714); [Merging queries trick](https://codeforces.com/blog/entry/100666)  
**In the plan:** week 2 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- Queries say "using only edges with weight at most w" or "only the first i edges".
- You need the minimum possible maximum edge between two vertices.
- Edges are deleted over time and queries can be read in advance.

## Ideas
1. **Build it during Kruskal.** Each union creates a new node whose two children are the merged roots. Its value is the edge weight. The result has at most 2n - 1 nodes, and the original vertices are leaves.
2. **Values are monotone.** Going up from a leaf, values never decrease. So the component of v with edges <= w is the subtree of the highest ancestor with value <= w, found by binary lifting.
3. **Bottleneck path = LCA.** The value at `lca(u, v)` is the smallest possible maximum edge on a u-v path.
4. **Component queries become range queries.** Leaves in DFS order form contiguous ranges, so max, k-th or number of distinct values in a component is a segment tree problem.
5. **Connect a whole range of vertices.** All of l..r are connected by time t exactly when every consecutive pair is. Take the maximum of `time(i, i+1)` with a sparse table.
6. **Deletions in reverse.** Process queries backwards so deletions become unions. Remember which tree node was v's root at the time of each query.
7. **Vertex weights.** For "visit vertices with height <= h", give edge (u, v) the weight max(h_u, h_v).
8. **Transform the graph first.** With several sources (charging stations), run multi-source Dijkstra and give each edge the weight `d[u] + w + d[v]`. The bottleneck then answers the query.
9. **Count edges in each component.** Add edge counts on merge. A component of size s with s(s-1)/2 edges is a clique at that moment.
10. **DP on this tree.** "Split into k clusters" becomes subtree knapsack, because clusters are nodes of the tree.
11. **MST with equal weights.** Different weights act independently: after contracting all lighter edges, a set of equal-weight edges fits in some MST exactly when it has no cycle.

## Skeleton
```cpp
struct KRT {                                   // vertices 0..n-1 are leaves, internal nodes follow
    int n, cnt; vector<int> dsu, val, tin, tout, leaves; vector<vector<int>> ch, up; static const int LG = 20;
    // edges: {w, u, v}
    KRT(int n, vector<array<int,3>> e) : n(n), cnt(n), dsu(2 * n), val(2 * n, INT_MIN), tin(2 * n), tout(2 * n), ch(2 * n) {
        iota(dsu.begin(), dsu.end(), 0); sort(e.begin(), e.end());
        for (auto &x : e) {
            int a = find(x[1]), b = find(x[2]); if (a == b) continue;
            val[cnt] = x[0]; ch[cnt] = {a, b}; dsu[a] = dsu[b] = cnt++;
        }
        up.assign(LG, vector<int>(cnt));
        for (int v = cnt - 1; v >= 0; v--) if (find(v) == v) { up[0][v] = v; dfs(v); }
        for (int k = 1; k < LG; k++) for (int v = 0; v < cnt; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    }
    int find(int x) { while (dsu[x] != x) x = dsu[x] = dsu[dsu[x]]; return x; }
    void dfs(int v) {
        tin[v] = leaves.size();
        if (v < n) leaves.push_back(v);
        for (int u : ch[v]) { up[0][u] = v; dfs(u); }
        tout[v] = leaves.size();
    }
    int component(int v, int w) {              // its vertices are leaves[tin[r]..tout[r]-1]
        for (int k = LG - 1; k >= 0; k--) if (val[up[k][v]] <= w) v = up[k][v];
        return v;
    }
};
```

## Pitfalls
- Arrays need size 2n, not n.
- The graph may be disconnected, so there can be several roots.
- In `component`, the root's parent is the root itself; check that your lifting stops there.
- The tree can be a path of depth n. Recursion depth may matter.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [891C Envy](https://codeforces.com/contest/891/problem/C) (2300)
   <details><summary>Hint</summary>Idea 11.</details>
2. [2164E Journey](https://codeforces.com/contest/2164/problem/E) (2300)
   <details><summary>Hint</summary>The edge index plays the role of the weight. To mark every edge and return, look at vertices of odd degree and pair them as low in the tree as possible.</details>
3. [1253F Cheap Robot](https://codeforces.com/contest/1253/problem/F) (2500)
   <details><summary>Hint</summary>Idea 8. Express the battery level needed to cross one edge.</details>
4. [1416D Graph and Queries](https://codeforces.com/contest/1416/problem/D) (2600)
   <details><summary>Hint</summary>Ideas 6 and 4.</details>
5. [1408G Clusterization Counting](https://codeforces.com/contest/1408/problem/G) (2700)
   <details><summary>Hint</summary>Ideas 9 and 10.</details>

## Check yourself
- Draw the tree for a 5-vertex graph and answer three "component with w" queries.
- Explain why the LCA gives the bottleneck.
- Solve "delete edges, ask for the component maximum" on paper.

**Add to your library:** your own tested version as `KruskalReconstructionTree.cpp`.

---
[Previous: Rerooting and subtree knapsack](04-Rerooting-and-Subtree-Knapsack.md) | [All guides](README.md) | [Next: DP optimised with data structures](06-DP-with-Data-Structures.md)
