/*
 * ============================================================================
 *  ALGORITHM: Tree DFS skeleton (parent-tracking depth-first search)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Minimal recursive DFS template over a global adjacency list `adj`,
 *  starting at vertex u = 0 with parent p = -1. It avoids going back to the
 *  parent instead of using a visited array, so it is correct only on TREES
 *  (connected, acyclic, undirected). O(N).
 *  Usage: fill `adj` (0-indexed, both directions per edge), then call the
 *  function and add your own work before / after the recursive call.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Subordinates": subtree sizes.
 *  - CSES "Tree Diameter": farthest vertex twice, or DP on depths.
 *  - Depth / parent arrays as preprocessing for LCA and binary lifting.
 *  - Euler tour (tin / tout) to turn subtree queries into range queries.
 *  - Tree DP (max independent set, matching, rerooting).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - If you rename graph_dfs (e.g. to dfs), rename the recursive call too.
 *  - Pre-order work (depth[v] = depth[u] + 1, tin) goes before the recursive
 *    call; post-order work (sz[u] += sz[v], dp merges, tout) goes after it.
 *  - For general graphs with cycles add a `vis` array and check `!vis[v]`
 *    instead of `v != p`; the parent trick loops forever on cycles.
 *  - With multi-edges in a tree-like graph, skip by edge id, not by parent.
 *  - For 1-indexed trees call it with (1, 0) or (1, -1).
 *  - Recursion depth equals tree height: a path of 1e6 vertices can overflow
 *    the stack; use an explicit stack or a BFS order processed in reverse.
 *
 * ============================================================================
 */

void graph_dfs(int u = 0, int p = -1){
    for(int v : adj[u]){
        if(v!=p) graph_dfs(v, u);
    }
}
