/*
 * ============================================================================
 *  ALGORITHM: DSU with Parity (online bipartiteness check)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Union-Find where each node stores p[x] = {parent, parity of the path to the
 *  parent}. find(x) returns {root, colour of x relative to the root} and
 *  compresses the path while XOR-ing parities. merge(x, y) adds an edge x - y
 *  meaning "x and y must have DIFFERENT colours" and returns whether the
 *  resulting component is still bipartite; an edge closing an odd cycle sets
 *  is_bip[root] = 0. Path compression only (no union by size): O(log n)
 *  amortized. 0-indexed, DSU d(n). is_bip is meaningful only at a root:
 *  query it as d.is_bip[d.find(x).first]. Written without structured bindings;
 *  the same struct in C++17 style is DSUBipartite in DSU_WithExtras.cpp.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - "Is the graph bipartite after each added edge?" / first edge creating
 *    an odd cycle (Codeforces EDU DSU step 2, bipartite graph problems).
 *  - Two-team / enemy constraints: "a and b are in different groups", then
 *    "are u and v in the same group?" (POJ "Find them, Catch them").
 *  - Parity constraints on prefix sums (POJ "Parity game").
 *  - Odd cycle detection in offline dynamic connectivity (needs rollback).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Same / different colour query: compare find(u).second and
 *    find(v).second when the roots are equal.
 *  - "Same colour" edge: use parity d ^ d2 instead of 1 ^ d ^ d2 in merge.
 *  - More than 2 classes (food-chain style mod 3): store the offset mod k
 *    and replace XOR with addition mod k, or use AugmentedDSU.cpp.
 *  - Add union by size for a guaranteed log bound; keep the parity formula.
 *  - The flag is sticky: once an odd cycle appears, is_bip[root] stays 0 even
 *    if later edges inside that component are consistent. merge returns the
 *    state of the whole component, not "was this edge consistent"; for the
 *    latter compare find(x).second and find(y).second before merging.
 *  - Recursive find without union by size can go deep on a long chain.
 *
 * ============================================================================
 */

struct DSU {
    vector<pair<int, int>> p; 
    vector<int> is_bip;
    DSU(int n) {
        p.resize(n);
        is_bip.resize(n);
        
        for (int i = 0; i < n; i++) {
            p[i] = {i, 0};
            is_bip[i] = 1;
        }
    }
    pair<int, int> find(int x) {
        int a = p[x].first;   
        int d = p[x].second;
        if (a != x) {
            pair<int, int> result = find(a);
            int b = result.first;
            int d2 = result.second;
            p[x] = {b, d ^ d2}; // propagate the parity
        }
        
        return p[x];
    }
    bool merge(int x, int y) {
        pair<int, int> res_x = find(x);
        pair<int, int> res_y = find(y);
        
        int a = res_x.first;
        int d = res_x.second;
        int b = res_y.first;
        int d2 = res_y.second;

        // If a and b are already in the same component, check if they can be bipartite
        if (a == b) {
            if (d == d2) is_bip[a] = 0;    // Same parity on both ends => odd cycle, never bipartite again
            return is_bip[a];
        }
        p[b] = {a, 1 ^ d ^ d2};  // Set the parent of b to be a with the combined parity
        is_bip[a] &= is_bip[b];            // The new component is bipartite if both components were bipartite

        return is_bip[a];
    }
};
