/*
 * ============================================================================
 *  ALGORITHM: Dominator Tree (Lengauer-Tarjan, semi-dominators + DSU)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  In a directed graph with source 1, vertex d dominates v if EVERY path from
 *  1 to v passes through d. The immediate dominators form a tree rooted at 1.
 *  The code numbers vertices by DFS order (tin / inv), computes semi-dominators
 *  in reverse DFS order with a path-compressing DSU that keeps the label of
 *  minimum sdom, then fixes idom. O((N + M) log N).
 *  Usage: vertices are 1-INDEXED, source is vertex 1. Define `maxN`, set N, add
 *  edges with G[u].push_back(v), call build_dominator_tree(). DT is the
 *  dominator tree as an UNDIRECTED adjacency list on original labels.
 *  dfs_dominator_tree() then collects into `ans` all vertices on the tree path
 *  1 -> N, i.e. the vertices that lie on every path from 1 to N.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Critical Cities": exactly what dfs_dominator_tree() computes.
 *  - Library Checker "Dominator Tree".
 *  - "Which vertices become unreachable from the source if v is deleted":
 *    the subtree of v in the dominator tree (subtree sizes).
 *  - Shortest-path variants: build the shortest-path DAG with Dijkstra, then
 *    dominators tell which cities are unavoidable on all shortest paths.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - sdom, idom, p, label, dsu, GR, bucket are all in DFS-NUMBER space; convert
 *    with inv[] (number -> vertex) and tin[] (vertex -> number).
 *  - `ans` comes out in order N ... 1 (post-order); sort it before printing.
 *  - Vertices unreachable from 1 are simply left out: the loops run over the
 *    `timer` reached vertices, so such a vertex has tin == 0 and no DT edges
 *    (if N itself is unreachable, dfs_dominator_tree() leaves `ans` empty).
 *  - For another source change the default argument of dfs() and the `u > 1`
 *    checks stay valid since they refer to DFS number 1 (the root).
 *  - To dominate EDGES, subdivide each edge with an extra vertex.
 *  - On a DAG you can skip this and use LCA in topological order instead
 *    (idom[v] = LCA of all predecessors' positions in the tree).
 *  - Globals are not reset: for multiple tests clear G, GR, DT, bucket, tin,
 *    timer and ans. dfs() and find() are recursive (deep stack on big inputs).
 *
 * ============================================================================
 */

int N, M, p[maxN], sdom[maxN], idom[maxN], label[maxN];
int timer, tin[maxN], inv[maxN], dsu[maxN];
vector<int> ans, G[maxN], GR[maxN], DT[maxN], bucket[maxN];

void dfs(int u = 1){
    tin[u] = ++timer;
    inv[timer] = u;
    label[timer] = sdom[timer] = dsu[timer] = timer;
    for(int v : G[u]){
        if(!tin[v]){
            dfs(v);
            p[tin[v]] = tin[u];
        }
        GR[tin[v]].push_back(tin[u]);
    }
}
 
int find(int u, bool x = false){
    if(u == dsu[u]) return x ? -1 : u;
    int v = find(dsu[u], true);
    if(v < 0)   return u;
 
    if(sdom[label[dsu[u]]] < sdom[label[u]])
        label[u] = label[dsu[u]];
 
    dsu[u] = v;
    return x ? v : label[u];
}
 
void build_dominator_tree(){
    dfs();
 
    for(int u = timer; u > 0; u--){ // timer = number of vertices reachable from 1
        for(int v : GR[u])
            sdom[u] = min(sdom[u], sdom[find(v)]);
        if(u > 1)   bucket[sdom[u]].push_back(u);
        for(int v : bucket[u])
            idom[v] = (sdom[find(v)] == sdom[v] ? sdom[v] : find(v));
        if(u > 1)   dsu[u] = p[u];
    }
 
    for(int u = 2; u <= timer; u++){
        if(idom[u] != sdom[u])
            idom[u] = idom[idom[u]];
        DT[inv[u]].push_back(inv[idom[u]]);
        DT[inv[idom[u]]].push_back(inv[u]);
    }
}
 
bool dfs_dominator_tree(int u = 1, int p = -1){
    bool good = (u == N);
    for(int v : DT[u])
        if(v != p)
            good |= dfs_dominator_tree(v, u);
    if(good)    ans.push_back(u);
    return good;
}
