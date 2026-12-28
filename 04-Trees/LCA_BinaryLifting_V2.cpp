/*
 * ============================================================================
 *  ALGORITHM: LCA by Binary Lifting, variant with long long k-th ancestor
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Same structure as LCA_BinaryLifting.cpp: O(n log n) build of up[v][i] (the
 *  2^i-th ancestor) plus tin/tout, then O(log n) lca / kth / dist and O(1)
 *  is_ancestor. The only difference is that kth(a, k) takes `ll k`, so huge jump
 *  counts (e.g. k up to 1e18) can be passed without truncation; it therefore
 *  needs `typedef long long ll` (or `#define ll long long`).
 *  Usage (0-indexed nodes): LCA t(n); fill t.G with both directions of each
 *  edge; t.build(); t.lca(a, b), t.kth(a, k), t.dist(a, b), t.is_ancestor(a, b).
 *  Root is node 0 and is its own parent (p[root] = root).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Company Queries I" / "Company Queries II", CSES "Distance Queries".
 *  - "Jump k steps" on a successor/functional graph when the structure is a
 *    tree pointing to the root (compare CSES "Planets Queries I", where a
 *    lifting table of this shape is built directly on the successor array).
 *  - Path aggregate queries by lifting an extra table alongside up.
 *  - Meeting point / middle of a path: kth(deeper node, dist / 2).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The root loops to itself, so any k > dep[a] returns the root; k >= 2^lg
 *    (more bits than the table has) is caught by an explicit check. If
 *    you truly need jumps on a functional graph with cycles, raise lg to 60 and
 *    build up[][] from the successor array instead of from a DFS.
 *  - Add parallel tables (max edge, sum, min) filled in the same double loop
 *    of build() to answer path aggregates.
 *  - is_ancestor based lca needs no depth equalising; it only relies on
 *    tin/tout, so it keeps working if you reroot by re-running the DFS.
 *  - Forests work: build() roots every component at its lowest index and sets
 *    up[root][0] = root, so lca/kth stay inside the component. lca(a, b) is
 *    only meaningful when a and b are in the same component.
 *  - lg = ceil(log2(n)) + 1 uses floating point; it is safe here because of
 *    the + 1, but keep that slack if you edit it.
 *  - Recursive DFS: increase the stack for deep trees.
 *
 * ============================================================================
 */

// topological sort if 1 is not the root always
struct LCA{
    int n , lg;
    vector<vector<int>> G;
    vector<vector<int>> up;
    vector<int> p , dep , tin , tout , t;
    int timer = -1;

    LCA(int _n){
        n = _n;
        lg = ceil(log2(n)) + 1;
        up = vector<vector<int>> (n , vector<int> (lg));
        G.resize(n);
        dep.resize(n , -1);
        p.resize(n , -1);
        tin.resize(n);
        tout.resize(n);
    }

    void dfs(int a){
        t.push_back(a);
        tin[a] = ++timer;
        for(auto &b : G[a]){
            if(p[b] == -1){
                p[b] = a;
                up[b][0] = a;
                dep[b] = 1 + dep[a];
                dfs(b);
            }
        }
        tout[a] = timer;
    }

    void build(){
        for(int a = 0; a < n; a ++){
            if(dep[a] == -1){
                p[a] = a;
                up[a][0] = a;
                dep[a] = 0;
                dfs(a);
            }
        }
        for(int i = 1; i < lg; i ++){
            for(int a = 0; a < n; a ++){
                int b = up[a][i - 1];
                up[a][i] = up[b][i - 1];
            }
        }
    }

    bool is_ancestor(int a, int b){
        return tin[a] <= tin[b] && tout[a] >= tout[b];
    }

    int kth(int a , ll k){
        if(k >= (1LL << lg)) return up[a][lg - 1]; // jump past the root: stay at the root
        for(int i = 0; i < lg; i ++)
            if(k >> i & 1)
                a = up[a][i];
        return a;
    }

    int lca(int a , int b){
        if (is_ancestor(a, b))
            return a;
        if (is_ancestor(b, a))
            return b;
        for (int i = lg - 1; i >= 0; i --) {
            if (!is_ancestor(up[a][i], b))
                a = up[a][i];
        }
            return up[a][0]; // p[a]
    }

    int dist(int a , int b){
        int l = lca(a , b);
        return dep[a] + dep[b] - 2 * dep[l];
    }
};
