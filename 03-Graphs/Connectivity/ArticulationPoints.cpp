/*
 * ============================================================================
 *  ALGORITHM: Articulation Points (Cut Vertices) - Tarjan low-link DFS
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Finds every vertex of an undirected graph whose removal increases the number
 *  of connected components. One DFS computes tin[v] (entry time) and low[v]
 *  (lowest entry time reachable from v's subtree using at most one back edge).
 *  A non-root v is a cut point if some DFS child `to` has low[to] >= tin[v];
 *  the root is a cut point iff it has more than one DFS child. O(N + M).
 *  Usage: fill the globals `n` and `adj` (0-indexed, both directions of every
 *  edge), call find_cutpoints(); results are appended to `ans` through the
 *  IS_CUTPOINT(v) callback. Handles disconnected graphs (loops over all roots).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Necessary Cities": list all cut vertices.
 *  - SPOJ "SUBMERGE": count the articulation points of a graph.
 *  - "How many components appear if vertex v is deleted" queries.
 *  - First step towards biconnected components and the block-cut tree
 *    (see Bridges_And_BridgeTree.cpp, second half).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - IS_CUTPOINT(v) is called once per child that satisfies the condition, so a
 *    vertex can be pushed into `ans` several times (the comment in the code
 *    hints at this). Replace the body with `is_cut[v] = true`, or sort + unique.
 *  - Count the calls per vertex instead: (calls + 1) for a non-root, or the
 *    number of DFS children for the root, is the number of pieces v splits its
 *    component into when removed.
 *  - `if (to == p) continue;` skips all parallel edges to the parent; that is
 *    fine for cut vertices (unlike bridges, where multi-edges matter).
 *  - `ans` is never cleared in find_cutpoints(); clear it yourself between tests.
 *  - Recursive DFS: on N ~ 1e5..1e6 path-like graphs raise the stack limit or
 *    rewrite iteratively.
 *  - For 1-indexed input either shift vertices or size arrays n + 1 and loop 1..n.
 *
 * ============================================================================
 */

int n; // number of nodes
vector<vector<int>> adj; // adjacency list of graph

vector<bool> visited;
vector<int> tin, low;
int timer;
vector<int> ans;

// sometimes, the art points are repeated?
// make sure to check that in some cases
void IS_CUTPOINT(int v){
    ans.push_back(v);
}
void dfs(int v, int p = -1) {
    visited[v] = true;
    tin[v] = low[v] = timer++;
    int children=0;
    for (int to : adj[v]) {
        if (to == p) continue;
        if (visited[to]) {
            low[v] = min(low[v], tin[to]);
        } else {
            dfs(to, v);
            low[v] = min(low[v], low[to]);
            if (low[to] >= tin[v] && p!=-1)
                IS_CUTPOINT(v);
            ++children;
        }
    }
    if(p == -1 && children > 1)
        IS_CUTPOINT(v);
}

void find_cutpoints() {
    timer = 0;
    visited.assign(n, false);
    tin.assign(n, -1);
    low.assign(n, -1);
    for (int i = 0; i < n; ++i) {
        if (!visited[i])
            dfs (i);
    }
}
