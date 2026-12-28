/*
 * ============================================================================
 *  ALGORITHM: Disjoint Set Union (Union-Find) with path compression + size
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Maintains a partition of n elements into disjoint sets under two operations:
 *  find(a) returns the representative (root) of a's set, merge(a, b) unites the
 *  two sets and returns true if they were different (false if already joined).
 *  Path compression plus union by size gives O(alpha(n)) amortized per
 *  operation, O(n) memory. Elements are 0-indexed: DSU d(n) creates 0..n-1.
 *  sz[find(x)] is the size of x's component (valid only at the root).
 *  This is the plain version; see DSU_Rollback.cpp (undo), DSU_Bipartite.cpp
 *  (parity) and AugmentedDSU.cpp (weighted differences) for variants.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Online connectivity and component counting / largest component
 *    (CSES "Road Construction").
 *  - Kruskal's minimum spanning tree (CSES "Road Reparation").
 *  - Cycle detection in an undirected graph (merge returns false).
 *  - Offline "delete edges" queries answered in reverse as insertions.
 *  - Codeforces EDU DSU section, step 1 problems.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - 1-indexed input: construct DSU d(n + 1) or subtract 1 when reading.
 *  - Component count: keep "int comps = n" and decrement when merge returns 1.
 *  - Extra data per component (min, max, sum, edge count): add a vector and
 *    combine it into root a inside merge right after "sz[a] += sz[b]".
 *  - "Next free position to the right" trick: drop union by size and always
 *    set p[i] = i + 1 when i becomes occupied (direction matters there).
 *  - 2D grids: map cell (r, c) to id r * m + c.
 *  - Small-to-large merging of sets / maps per component fits naturally,
 *    since b is always the smaller side after the swap.
 *  - find is recursive but depth stays O(log n) thanks to union by size.
 *
 * ============================================================================
 */

struct DSU {
    vector<int> p;
    vector<int> sz;
    
    DSU(int n){
        p.resize(n);
        sz = vector<int>(n, 1);
        for(int i = 0; i < n; i ++){
            p[i] = i;
        }
    }

    int find(int a){
        return p[a] == a ? a : p[a] = find(p[a]);
    }

    bool merge(int a , int b){
        a = find(a);
        b = find(b);
        if(a == b) 
            return 0;
        if(sz[a]<sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return 1; 
    }
};
