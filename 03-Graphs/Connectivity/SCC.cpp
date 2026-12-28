/*
 * ============================================================================
 *  ALGORITHM: Strongly Connected Components - Kosaraju (struct) + Tarjan (snippet)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Splits a directed graph into maximal sets where every vertex reaches every
 *  other. Two implementations, both O(N + M), 0-indexed:
 *  1) struct SCC (Kosaraju): DFS on G for finishing order, then DFS on the
 *     reversed graph G_inv in decreasing finish time. Usage: `SCC s(n);` then
 *     for each edge a->b do s.G[a].push_back(b); s.G_inv[b].push_back(a);
 *     call s.build(). Results: s.k components, s.id[v], s.scc[c] (vertex
 *     lists), s.G_new = condensation DAG. Component ids are in TOPOLOGICAL
 *     order (edges of G_new go from smaller id to larger id).
 *  2) Tarjan snippet (after the dashed line): single DFS with a stack over an
 *     existing `G` and `n`; fills `scc` in REVERSE topological order.
 *  SCC_Condensation.cpp is the same Kosaraju struct alone.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Planets and Kingdoms": label every vertex with its SCC.
 *  - CSES "Flight Routes Check": is the whole graph one SCC.
 *  - CSES "Coin Collector": DP on the condensation DAG.
 *  - Library Checker "Strongly Connected Components".
 *  - Minimum edges to add to make a digraph strongly connected:
 *    max(#sources, #sinks) of the condensation (0 if already one SCC).
 *  - 2-SAT (see TwoSAT.cpp) is built directly on SCC.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The struct compiles on its own; the Tarjan half is an inline snippet (no
 *    enclosing function), so paste it inside your solve() rather than at file
 *    scope. Use one half or the other, not both.
 *  - In the Tarjan snippet id[v] ends up as the DFS time of the component root,
 *    NOT a compact 0..k-1 index; use the position in `scc` if you need one.
 *  - G_new may contain duplicate edges; sort + unique per node if you count
 *    in-degrees or paths.
 *  - Since Kosaraju ids are topological, DAG DP is a plain loop: go k-1..0 for
 *    "best from here", 0..k-1 for "best reaching here". No extra toposort.
 *  - Aggregate per component (sum of coins, size, min cost) by looping scc[c].
 *  - Both versions are recursive; increase the stack for N around 1e6.
 *
 * ============================================================================
 */

struct SCC{
    int n , k = 0;
    vector<vector<int>> G , G_inv , G_new , scc;
    vector<int> vis , id , t;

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
// --------------------------------------------------------------------------
// Tarjan variant: inline snippet, paste inside a function where `n` and `G` exist
    vector<vector<int>> scc;
    vector<int> low(n) , id(n), vis(n);
    stack<int> st;
    int timer = 0;

    function<void(int)> dfs = [&](int a){
        vis[a] = 1;
        st.push(a);
        low[a] = id[a] = timer ++;
        for(auto &b : G[a]){
            if(vis[b] == 2)
                continue;
            else if(! vis[b])        
                dfs(b);
            if(vis[b] == 1)
                low[a] = min(low[a] , low[b]);
        }

        if(id[a] == low[a]){
            scc.emplace_back();
            while(1){
                int b = st.top();
                st.pop();
                vis[b] = 2;
                id[b] = low[b] = id[a];
                scc.back().push_back(b);
                if(a == b)
                    break;
            }
        }
    };

    for(int i = 0; i < n; i ++){
        if(! vis[i])
            dfs(i);
    }
