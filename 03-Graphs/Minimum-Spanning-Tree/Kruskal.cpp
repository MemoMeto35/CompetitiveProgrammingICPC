/*
 * ============================================================================
 *  ALGORITHM: Minimum Spanning Tree - Kruskal (sort edges + DSU)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Builds a minimum-weight spanning tree (forest if disconnected) of an
 *  undirected weighted graph: sort edges by weight and take an edge whenever
 *  its endpoints are in different DSU components. O(M log M).
 *  Usage: fill a vector<edge> with edge(x, y, w) and call
 *  kruskal_algorithm(edges); it returns the total weight.
 *  Requirements: a global `n` (number of vertices), an external `DSU` struct
 *  whose merge(a, b) returns true when a real union happened (see the DSU
 *  file in the data-structures folder), and the macro
 *  `#define all(v) v.begin(), v.end()`. Vertex indexing must match the DSU
 *  (DSU ds(n) implies 0-indexed). Prim.cpp solves the same task by growing
 *  one tree with a set of candidate edges.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Road Reparation": MST weight or IMPOSSIBLE.
 *  - SPOJ "MST".
 *  - Codeforces 160D "Edges in MST": classify edges as any / at least one / none.
 *  - Minimax path queries: the max edge on the MST path is the bottleneck.
 *  - Second-best MST; MST on points with implicit edges (Manhattan, sorted).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Count accepted edges: if fewer than n - 1 the graph is disconnected (this
 *    code silently returns the weight of a spanning forest).
 *  - The total is accumulated and returned as long long, so weights up to 1e9
 *    are safe; single weights are still int inside `edge`.
 *  - Maximum spanning tree: sort descending (or negate weights).
 *  - Push accepted edges into a vector to build the tree for LCA / binary
 *    lifting max-edge queries.
 *  - Process equal-weight edges in groups (check all before merging any) for
 *    "is this edge in some / every MST" problems.
 *  - Offline queries "components using only edges <= w": sort queries by w and
 *    sweep with the same DSU; store component sizes for pair counting.
 *  - Edges are passed by value (copied and sorted); pass by reference if tight.
 *
 * ============================================================================
 */

struct edge{
    int x,y,w;
    edge(){x=y=w=0;}
    edge(int x,int y,int w):x(x),y(y),w(w){}
    bool operator <(edge other) const{
        if(w<other.w)return true;
        if(w>other.w)return false;
        return make_pair(x,y)<make_pair(other.x,other.y);
    }
};

long long kruskal_algorithm(vector<edge> edges){
    DSU ds(n);
    
    sort(all(edges));
    long long cost=0;
    for(auto e:edges){
        if(ds.merge(e.x,e.y)){
            cost+=e.w;
        }
    }
    return cost;
}
