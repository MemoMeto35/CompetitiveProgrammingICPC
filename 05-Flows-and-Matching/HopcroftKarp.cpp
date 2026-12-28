/*
 * ============================================================================
 *  ALGORITHM: Hopcroft-Karp Maximum Bipartite Matching
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Finds a maximum cardinality matching in a bipartite graph in O(E * sqrt(V)).
 *  Each round runs one BFS from all free left vertices to layer the graph (d[])
 *  and then DFS-augments along shortest alternating paths only.
 *  Usage (0-indexed on both sides): g[x] = list of RIGHT vertices adjacent to
 *  LEFT vertex x; HK hk(n, m, g) with n = number of left vertices and
 *  m = number of right vertices (the constructor does all the work).
 *  Results: hk.ans = matching size, hk.l[x] = right partner of left x or -1,
 *  hk.r[y] = left partner of right y or -1. The `auto` parameters need C++20
 *  (or the GCC extension); otherwise write vector<vector<int>>&.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Maximum bipartite matching: CSES "School Dance".
 *  - Minimum vertex cover / maximum independent set in bipartite graphs
 *    (Konig's theorem).
 *  - Minimum path cover in a DAG (n - matching on the split graph).
 *  - Grid domino tilings / placing non-attacking rooks with forbidden cells.
 *  - "Can every job get a distinct worker" feasibility inside a binary search.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Min vertex cover: from free left vertices walk alternating paths
 *    (unmatched edge left -> right, matched edge right -> left); the cover is
 *    unvisited left vertices plus visited right vertices. Independent set is
 *    its complement.
 *  - DAG path cover: left copy = "out" side, right copy = "in" side of every
 *    vertex; follow l[] to rebuild the paths.
 *  - For general (non-bipartite) graphs this does not work; 2-color first and
 *    only keep edges from color 0 to color 1.
 *  - Capacities > 1 on a side: duplicate the vertex, or switch to Dinic.cpp.
 *  - Argument order is (left count n, right count m, g); only left vertices
 *    have adjacency lists.
 *  - Member p is unused. dfs is recursive with depth up to the path length.
 *
 * ============================================================================
 */

// Hopcroft-Karp
// Time Complexity: O(√V * E)
// finds the maximum cardinality matching in a bi-partite graph;
// cardinality matching: no two edges share a vertex;
// you give it the number of nodes of the left (n), the number of nodes of the right (m) and the graph
// g[left node] = list of right nodes;
struct HK {
    vector<int> l, r, d, p; int ans;
    HK(int n, int m, auto &g) : l(n, -1), r(m, -1), ans(0) {
        while (true) {
            queue<int> q; d.assign(n, -1);
            for (int i = 0; i < n; i++)
                if (l[i] == -1) q.push(i), d[i] = 0;
            while (!q.empty()) {
                int x = q.front(); q.pop();
                for (int y : g[x])
                    if (r[y] != -1 && d[r[y]] == -1)
                        d[r[y]] = d[x] + 1, q.push(r[y]);
            }
            bool match = false;
            for (int i = 0; i < n; i++)
                if (l[i] == -1 && dfs(g, i)) ++ans, match = true;
            if (!match) break;
        }
    }
    bool dfs(const auto &g, int x) {
        for (int y : g[x]) if (r[y] == -1 ||
                               (d[r[y]] == d[x] + 1 && dfs(g, r[y])))
                return l[x] = y, r[y] = x, d[x] = -1, true;
        return d[x] = -1, false;
    }
};
