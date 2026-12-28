/*
 * ============================================================================
 *  ALGORITHM: Eulerian Walk (iterative Hierholzer, KACTL style)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Returns the vertex sequence of an Eulerian path or circuit starting at
 *  `src`, or an empty vector if none exists. Uses an explicit stack and a
 *  per-vertex iterator, so there is no recursion. O(N + M).
 *  Usage: gr[u] holds pairs {v, edgeId} with edge ids in [0, nedges);
 *  `eulerWalk(gr, nedges, src)`. 0-indexed vertices.
 *    Directed graph  : add {v, id} to gr[u] only.
 *    Undirected graph: add {v, id} to gr[u] and {u, id} to gr[v] (same id).
 *  The D[] balance array (with D[src]++) validates the degree conditions and
 *  the length check `ret.size() == nedges + 1` validates connectivity.
 *  EulerPathAndCircuit.cpp is the recursive full-solution variant that also
 *  outputs edge ids and picks the start vertex by itself.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Mail Delivery" and "Teleporters Path".
 *  - CSES "De Bruijn Sequence".
 *  - Codeforces 508D "Tanya and Password".
 *  - Reconstruct a sequence from its adjacent pairs; arrange dominoes in a row.
 *  - Decompose edges into paths: pair up odd vertices with dummy edges, take
 *    the circuit, cut it at the dummy edges.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - For an Euler PATH you must pass the correct start: the vertex with
 *    out - in == 1 (directed) or an odd-degree vertex (undirected). For a
 *    circuit any vertex with at least one edge works.
 *  - To also get the EDGE order, keep a parallel stack of edge ids and push the
 *    id used to enter x whenever x is appended to ret.
 *  - An empty result means "no walk"; note that nedges == 0 returns {src}.
 *  - Isolated vertices are fine, but if src has no edges and nedges > 0 the
 *    answer is (correctly) empty - choose src among vertices with edges.
 *  - The comment "from->{to, idOfEdge}" is the only API doc: ids must be unique
 *    per edge, otherwise edges are silently skipped.
 *  - `ret.size() != nedges + 1` compares size_t with int; harmless here.
 *
 * ============================================================================
 */

// you need to pass from->{to, idOfEdge}
vector<int> eulerWalk(vector<vector<pair<int, int>>> &gr, int nedges, int src = 0) {
    int n = gr.size();
    vector<int> D(n), its(n), eu(nedges), ret, s = {src};
    D[src]++; // to allow Euler paths, not just cycles
    while (!s.empty()) {
        int x = s.back(), y, e, &it = its[x], end = gr[x].size();
        if (it == end) {
            ret.push_back(x);
            s.pop_back();
            continue;
        }
        tie(y, e) = gr[x][it++];
        if (!eu[e]) {
            D[x]--, D[y]++;
            eu[e] = 1;
            s.push_back(y);
        }
    }
    for (int x: D) if (x < 0 || ret.size() != nedges + 1) return {};
    return {ret.rbegin(), ret.rend()};
}
