/*
 * ============================================================================
 *  ALGORITHM: Minimum Spanning Tree - Prim (set of candidate edges)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Grows the MST from vertex 0: keeps a std::set<edge> of edges leaving the
 *  visited set (ordered by weight), repeatedly extracts the cheapest one,
 *  skips it if both ends are already inside, otherwise adds the outside
 *  endpoint and all its edges. O(M log M) time, O(M) memory.
 *  Usage: build vector<edge> with edge(x, y, w), 0-INDEXED vertices, and call
 *  prim_algorithm(edges); returns the total MST weight (long long), or -1 if
 *  the graph is disconnected.
 *  Requirements: global `n`, macro `#define pb push_back`. The adjacency list
 *  is built inside the function from the edge list.
 *  Kruskal.cpp solves the same problem with sorting + DSU and is usually the
 *  shorter choice; Prim is better for dense or implicit graphs.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Road Reparation".
 *  - SPOJ "MST".
 *  - MST of a complete graph given by a cost formula (points in the plane):
 *    use the O(N^2) array version of Prim instead of materialising all edges.
 *  - Minimum cost to connect all cities / cables / pipes, with a virtual node
 *    for "build a source here" costs.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Disconnected graph: the function returns -1 (no spanning tree). If the
 *    weights can be negative, -1 is ambiguous; return a flag or LLONG_MAX.
 *  - The total is accumulated and returned as long long; single weights are
 *    still int inside `edge`.
 *  - set<edge> merges identical (x, y, w) parallel edges; harmless for MST.
 *  - Faster in practice: replace set<int> st with a vector<bool> and the
 *    set<edge> with a priority_queue (min-heap on w).
 *  - Dense graphs: keep best[v] = cheapest edge from the tree to v and scan
 *    all vertices each step: O(N^2), no logs, no edge list needed.
 *  - Record `e` when it is accepted to output the tree edges themselves.
 *  - Change the comparator (or negate w) for a maximum spanning tree.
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

long long prim_algorithm(vector<edge> edges){
    set<int> st;
    st.insert(0);

    vector<vector<edge>> adj(n);
    for(auto e:edges){
        adj[e.x].pb(e);
        adj[e.y].pb(e);
    }
    set<edge> edges_set;
    for(auto e:adj[0])edges_set.insert(e);
    long long cost=0;
    while((int)st.size()!=n){
        if(edges_set.empty())return -1; // graph is disconnected: no spanning tree
        auto e=*edges_set.begin();
        edges_set.erase(edges_set.begin());

        if(st.count(e.x) && st.count(e.y)){
            continue;
        }
        int outside_node=(st.count(e.x)?e.y:e.x);
        st.insert(outside_node);

        cost+=e.w;

        for(auto e2:adj[outside_node]){
            edges_set.insert(e2);
        }
    }
    return cost;
}
