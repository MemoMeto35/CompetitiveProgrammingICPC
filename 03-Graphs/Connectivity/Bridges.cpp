/*
 * ============================================================================
 *  ALGORITHM: Bridges, 2-Edge-Connected Components and Bridge Tree (struct)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Finds all bridges (edges whose removal disconnects the graph) of an
 *  undirected graph with one low-link DFS, and at the same time groups the
 *  vertices into 2-edge-connected components using a stack (a component is
 *  popped when low[u] == tin[u]). O(N + M) time and memory.
 *  Usage: `Bridges b(adj);` - everything is computed in the constructor.
 *  The graph is 1-INDEXED: adj must have size N + 1, vertex 0 is ignored.
 *    b.bridges    : list of bridges as (parent, child) pairs of the DFS tree
 *    b.TwoEdgeCC  : list of components (vectors of vertices)
 *    b.root[v]    : representative vertex of v's component
 *    b.tree[r]    : bridge tree, indexed by representative (size N + 1)
 *  Compared with Bridges_And_BridgeTree.cpp (inline snippet using a DSU and
 *  compressed ids 0..k-1), this is a self-contained struct keyed by root vertex.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Necessary Roads": print all bridges.
 *  - Library Checker "Two-Edge-Connected Components".
 *  - Codeforces 1000E "We Need More Bosses": diameter of the bridge tree.
 *  - Minimum edges to add so the graph has no bridges: ceil(leaves / 2) of the
 *    bridge tree.
 *  - Queries "how many bridges lie on every path u -> v": distance in the bridge
 *    tree between root[u] and root[v] (LCA).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Multi-edges are handled correctly: only the FIRST edge back to the parent
 *    is skipped (parent_skipped), so a doubled edge is not reported as a bridge.
 *  - The tree is indexed by representative vertices, not by 0..k-1. To compress,
 *    map each root to its index in TwoEdgeCC.
 *  - Store an edge id / weight next to each neighbour if you need to output
 *    bridge indices or build a weighted bridge tree.
 *  - Orienting edges to make a graph strongly connected: possible iff there are
 *    no bridges; orient tree edges down and back edges up.
 *  - The constructor copies the whole graph (adj = graph); fine for one build.
 *  - Recursive DFS: beware of stack overflow on long paths (N >= 1e5).
 *  - For 0-indexed graphs change both `for (int i = 1; ...)` loops to start at 0.
 *
 * ============================================================================
 */

struct Bridges {
    int n;
    vector<vector<int>> adj;
 
    int timer;
    stack<int> st;
    vector<bool> visited;
    vector<int> tin, low;
 
    vector<int> root;
    vector<pair<int, int>> bridges;
    vector<vector<int>> TwoEdgeCC, tree;
 
    Bridges(vector<vector<int>>& graph) {
        timer = 0;
        adj = graph;
        n = adj.size();
        visited.assign(n, false);
        tin.assign(n, -1);
        low.assign(n, -1);
        root.assign(n, -1);
        for (int i = 1; i < n; ++i) {
            if (not visited[i])
                dfs(i);
        }
        tree.assign(n, {});
        for (int v = 1; v < n; v++) {
            for (int u: adj[v]) {
                if (root[v] != root[u]) {
                    tree[root[v]].push_back(root[u]);
                }
            }
        }
    }
 
    void dfs(int u, int p = -1) {
        st.push(u);
        visited[u] = true;
        tin[u] = low[u] = timer++;
        bool parent_skipped = false;
        for (int ch : adj[u]) {
            if (ch == p and not parent_skipped) {
                parent_skipped = true;
                continue;
            }
            if (visited[ch]) {
                low[u] = min(low[u], tin[ch]);
            } else {
                dfs(ch, u);
                low[u] = min(low[u], low[ch]);
                if (low[ch] > tin[u]) {
                    bridges.push_back({ u, ch });
                }
            }
        }
        if (low[u] == tin[u]) {
            vector<int> comp;
            while (st.top() != u)
                comp.push_back( st.top() ), st.pop();
            comp.push_back( st.top() ), st.pop();
            for (int node : comp)
                root[node] = comp.front();
            TwoEdgeCC.push_back(comp);
        }
    }
};
 
