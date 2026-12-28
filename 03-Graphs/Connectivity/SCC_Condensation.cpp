/*
 * ============================================================================
 *  ALGORITHM: SCC + Condensation DAG (Kosaraju, struct)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Finds strongly connected components of a directed graph with Kosaraju's two
 *  passes (finish order on G, then DFS on the reversed graph G_inv) and builds
 *  the condensation graph G_new where each SCC is one node. O(N + M).
 *  Usage (0-indexed): `SCC s(n);` for each edge a->b do
 *  s.G[a].push_back(b); s.G_inv[b].push_back(a); then s.build().
 *    s.k       : number of components
 *    s.id[v]   : component of v, numbered in TOPOLOGICAL order of the DAG
 *    s.scc[c]  : vertices of component c
 *    s.G_new   : condensation DAG (edges go from smaller id to larger id)
 *  Same struct as the first half of SCC.cpp; SCC.cpp also carries a Tarjan
 *  snippet.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Coin Collector": sum coins per SCC, longest path DP on G_new.
 *  - CSES "Planets and Kingdoms", "Flight Routes Check".
 *  - Codeforces 427C "Checkposts": min cost and number of ways per SCC.
 *  - Count vertices reachable from all others: the unique sink component.
 *  - Minimum vertices to start from to reach everything: SCCs with in-degree 0.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - You must fill BOTH G and G_inv yourself; forgetting G_inv silently gives
 *    every vertex its own component.
 *  - Because ids are already topological, do DP with a simple loop:
 *    for c = k-1..0 pull from G_new[c] (answer starting at c), no toposort.
 *  - G_new keeps duplicate edges between the same pair of components; dedupe
 *    (sort + unique) before counting in/out degrees or number of paths.
 *  - To add data per component (size, sum, min), iterate scc[c] after build().
 *  - `comp` is declared but unused; `scc` is allocated with n slots and only
 *    the first k are meaningful.
 *  - build() can only be called once per object (t and k are not reset).
 *  - dfs1 / dfs2 are recursive: for N ~ 1e6 chains enlarge the stack.
 *
 * ============================================================================
 */

struct SCC{
    int n , k = 0;
    vector<vector<int>> G , G_inv , G_new , scc;
    vector<int> vis , comp , t, id;

    SCC(int tt){
        n = tt;
        G = G_inv = scc = vector<vector<int>> (n);
        vis = id = vector<int> (n); // 
    }
    void dfs1(int a){
        vis[a] = 1;
        for(auto b : G[a]){
            if(! vis[b])
                dfs1(b);
        }
        t.push_back(a);
    }
    void dfs2(int a){
        vis[a] = 1;
        id[a] = k;
        scc[k].push_back(a);
        for(auto b : G_inv[a]){
            if(! vis[b])    
                dfs2(b);
        }
    }

    void build(){
        for(int i = 0; i < n; i ++){
            if(! vis[i])
                dfs1(i);
        }
        reverse(t.begin() , t.end());
        for(auto &a : vis)
            a = 0;
        for(auto a : t){
            if(! vis[a]){
                dfs2(a);
                k ++;
            }
        }
        G_new = vector<vector<int>> (k);
        for(int a = 0; a < n; a ++){
            for(auto &b : G[a]){
                if(id[a] != id[b]){
                    G_new[id[a]].push_back(id[b]);
                }
            }
        }
    }
};
