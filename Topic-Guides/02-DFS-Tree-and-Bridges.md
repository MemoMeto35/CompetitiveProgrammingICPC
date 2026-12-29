# 02. DFS tree, bridges and block-cut tree

**Goal:** You can reduce a cycle or connectivity question to a tree problem by drawing the DFS tree.

**Sheet:** [dfs_tree](https://youkn0wwho.academy/topic-list/dfs_tree), [articulation_bridges_and_bridge_tree](https://youkn0wwho.academy/topic-list/articulation_bridges_and_bridge_tree), [articulation_points](https://youkn0wwho.academy/topic-list/articulation_points)  
**Read more:** [The DFS tree and its applications](https://codeforces.com/blog/entry/68138); [Bridge trees](https://codeforces.com/blog/entry/99259)  
**In the plan:** week 1 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- The graph is undirected and the question mentions cycles, edges whose removal disconnects, or orientation.
- You need "either a long cycle or something else exists".
- n and m are up to 2e5 and each edge must be classified.

## Ideas
1. **Only two edge types.** In an undirected DFS, every non-tree edge joins a vertex to its ancestor. There are no cross edges, so different subtrees of a vertex are never adjacent.
2. **low-link.** `low[v]` is the smallest entry time reachable from v's subtree using at most one back edge. Tree edge (p, v) is a bridge when `low[v] > tin[p]`. A non-root p is an articulation point when `low[v] >= tin[p]` for some child v.
3. **Counting instead of low-link.** For each back edge (v, a): `cnt[v]++`, `cnt[a]--`. Subtree sums give the number of back edges covering each tree edge. Zero means bridge. One means that this tree edge and that back edge together disconnect the graph (a 2-edge cut).
4. **Bridge tree.** Contract 2-edge-connected components. "Edges that every path must use" become a tree path, so the maximum is the diameter.
5. **Block-cut tree.** Use it for vertex questions ("must pass through x"). Round nodes are vertices, square nodes are biconnected components.
6. **Orientation.** A strongly connected orientation exists exactly when there are no bridges: tree edges down, back edges up.
7. **Edges on exactly one simple cycle.** Take each biconnected component. If its edge count equals its vertex count, it is a plain cycle and all its edges qualify.
8. **Cycle length from depth.** Back edge (v, a) closes a cycle of length `dep[v] - dep[a] + 1`.
9. **Induced cycle.** Among all back edges pick the one with the smallest depth difference; that cycle has no chords.
10. **The sqrt(n) argument.** Either some back edge spans sqrt(n) levels, which gives a long cycle, or every vertex has few back edges and a greedy choice gives a large independent set.
11. **Bipartite check by depth parity.** An odd cycle exists exactly when some back edge joins equal parities. To destroy all odd cycles with one edge, count odd and even back edges over each tree edge.
12. **Spanning tree by degree.** A connected graph that is not a tree always has a back edge, so "find a cycle of length at most k, or an independent set of size k/2" splits into those two cases.

## Skeleton
Your library has [Bridges.cpp](../03-Graphs/Connectivity/Bridges.cpp) and [Bridges_And_BridgeTree.cpp](../03-Graphs/Connectivity/Bridges_And_BridgeTree.cpp). The counting version is worth knowing separately:
```cpp
// cover[v] = number of back edges passing over the tree edge (parent[v], v). 0 means bridge.
struct DfsTree {
    vector<vector<pair<int,int>>> g; vector<int> dep, par, cover; vector<char> usedEdge; int m = 0;
    DfsTree(int n) : g(n), dep(n, -1), par(n, -1), cover(n, 0) {}
    void addEdge(int a, int b) { g[a].push_back({b, m}); g[b].push_back({a, m}); m++; }
    void dfs(int v) {
        for (auto &e : g[v]) {
            if (usedEdge[e.second]) continue;
            usedEdge[e.second] = 1;
            int u = e.first;
            if (dep[u] == -1) { dep[u] = dep[v] + 1; par[u] = v; dfs(u); cover[v] += cover[u]; }
            else { cover[v]++; cover[u]--; }        // u is an ancestor of v
        }
    }
    void run() { usedEdge.assign(m, 0); for (int v = 0; v < (int)g.size(); v++) if (dep[v] == -1) { dep[v] = 0; dfs(v); } }
};
```

## Pitfalls
- Skip the parent by edge id, not by vertex. Otherwise parallel edges look like bridges.
- The root is an articulation point only if it has two or more DFS children.
- Depth 2e5 recursion can overflow the stack on some judges.
- Bridge tree answers edge questions, block-cut tree answers vertex questions. Mixing them is a common wrong answer.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [118E Bertown roads](https://codeforces.com/contest/118/problem/E) (2000)
   <details><summary>Hint</summary>Idea 6.</details>
2. [1364D Ehab's Last Corollary](https://codeforces.com/contest/1364/problem/D) (2100)
   <details><summary>Hint</summary>Ideas 9 and 12. If the graph is a tree, colour it. Otherwise find a cycle without chords.</details>
3. [1000E We Need More Bosses](https://codeforces.com/contest/1000/problem/E) (2100)
   <details><summary>Hint</summary>Idea 4. Which edges can the boss path never avoid?</details>
4. [962F Simple Cycles Edges](https://codeforces.com/contest/962/problem/F) (2400)
   <details><summary>Hint</summary>Idea 7.</details>
5. [1325F Ehab's Last Theorem](https://codeforces.com/contest/1325/problem/F) (2500)
   <details><summary>Hint</summary>Idea 10. Try both cases on one DFS tree.</details>

## Check yourself
- Draw a 7-vertex graph and compute tin, low and cover by hand.
- Prove that an orientation exists when there is no bridge.
- State the sqrt(n) argument in three sentences.

---
[Previous: Exchange arguments and invariants](01-Exchange-and-Invariants.md) | [All guides](README.md) | [Next: Bitmask DP and SOS DP](03-Bitmask-and-SOS-DP.md)
