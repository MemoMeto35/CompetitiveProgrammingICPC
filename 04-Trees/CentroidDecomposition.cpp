/*
 * ============================================================================
 *  ALGORITHM: Centroid Decomposition (centroid tree construction)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Repeatedly picks the centroid of the current tree piece (a node whose removal
 *  leaves pieces of size <= half), marks it removed and recurses on the pieces.
 *  The result is the "centroid tree" of depth O(log n): par[c] is the centroid
 *  parent of c (-1 for the top centroid). Build is O(n log n) time, O(n) memory.
 *  Usage: centroid cd; cd.init(n); cd.edge(a, b) for every edge (0-indexed
 *  nodes); cd.init_centroid(); then read cd.par[]. Needs the macro
 *  `#define pb push_back`. vis[] marks already removed centroids.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Count paths of length exactly k / at most k in a tree
 *    (CSES "Fixed-Length Paths I" and "Fixed-Length Paths II").
 *  - Nearest marked/colored node with updates: Codeforces 342E "Xenia and Tree".
 *  - Just finding one centroid: CSES "Finding a Centroid".
 *  - Path queries that decompose as "paths through the centroid" (sum of
 *    distances to marked nodes, counting pairs with some path property).
 *  - Distance-limited queries on trees ("how many nodes within distance d").
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - "Online" style: keep par[] and, for a query on node v, walk v -> par[v] ->
 *    ... (O(log n) ancestors), combining an answer stored at each centroid.
 *    You need dist(v, centroid): add an LCA, or store per-level distances
 *    during the decomposition.
 *  - "Offline / divide and conquer" style: put your work inside init_centroid
 *    right after vis[c] = true: DFS every child piece of c (skip vis nodes),
 *    count pairs of paths through c, then recurse.
 *  - To avoid double counting pairs inside the same child piece, either process
 *    children one at a time (query, then insert) or subtract per-child counts.
 *  - Store the centroid depth/level per node if you want per-level arrays
 *    (dist[level][v]) instead of an LCA for distances.
 *  - Pitfalls: find_size must be re-run for every piece (it is, in
 *    init_centroid); all three functions are recursive, so a path-like tree of
 *    2e5+ nodes needs a big stack; the parameter n of find_centroid shadows the
 *    member n (intended: it is the size of the current piece).
 *  - The graph must be a tree (connected); for a forest call init_centroid once
 *    per component root.
 *
 * ============================================================================
 */

struct centroid {
  vector<vector<int> > edges;
  vector<bool> vis;
  vector<int> par;
  vector<int> sz;
  int n;
 
  void init(int s) {
    n = s;
    edges = vector<vector<int> >(n, vector<int>());
    vis = vector<bool>(n, 0);
    par = vector<int>(n);
    sz = vector<int>(n);
  }
 
  void edge(int a, int b) {
    edges[a].pb(b);
    edges[b].pb(a);
  }
 
  int find_size(int v, int p = -1) {
    if (vis[v]) return 0;
    sz[v] = 1;
 
    for (int x: edges[v]) {
      if (x != p) {
        sz[v] += find_size(x, v);
      }
    }
 
    return sz[v];
  }
 
  int find_centroid(int v, int p, int n) {
    for (int x: edges[v]) {
      if (x != p) {
        if (!vis[x] && sz[x] > n / 2) {
          return find_centroid(x, v, n);
        }
      }
    }
 
    return v;
  }
 
  void init_centroid(int v = 0, int p = -1) {
    find_size(v);
 
    int c = find_centroid(v, -1, sz[v]);
    vis[c] = true;
    par[c] = p;
 
    for (int x: edges[c]) {
      if (!vis[x]) {
        init_centroid(x, c);
      }
    }
  }
};
