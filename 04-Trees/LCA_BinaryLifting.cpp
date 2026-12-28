/*
 * ============================================================================
 *  ALGORITHM: Lowest Common Ancestor by Binary Lifting (with Euler tin/tout)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Preprocesses a rooted tree in O(n log n) so that LCA, k-th ancestor, distance
 *  and ancestor tests are answered in O(log n) (ancestor test in O(1)).
 *  up[v][i] is the 2^i-th ancestor of v; tin/tout are DFS entry/exit times.
 *  Usage (0-indexed nodes): LCA t(n); push both directions of every edge into
 *  t.G[u] / t.G[v]; t.build(); then t.lca(a, b), t.kth(a, k), t.dist(a, b)
 *  (in edges), t.is_ancestor(a, b) (a is an ancestor of b, a == b counts).
 *  Extras: dep[] depth, p[] parent (root is its own parent), t = preorder list.
 *  The root is node 0 (in a forest, the lowest index of each component).
 *  LCA_BinaryLifting_V2.cpp is the same code except that
 *  kth takes a long long k.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Company Queries I" (k-th ancestor) and "Company Queries II" (LCA).
 *  - CSES "Distance Queries" (dist = dep[a] + dep[b] - 2 * dep[lca]).
 *  - Path max/min edge queries (e.g. second-best MST, bottleneck paths).
 *  - Counting paths through nodes/edges with difference on tree
 *    (CSES "Counting Paths").
 *  - Is node x on the path a-b? dist(a, x) + dist(x, b) == dist(a, b).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Keep a second table next to up (mx[v][i] = max edge on the 2^i jump) and
 *    combine it in the same loops to get path max / min / sum / gcd.
 *  - k-th node on the path a -> b: if k <= dep[a] - dep[l] use kth(a, k), else
 *    kth(b, dist(a, b) - k).
 *  - tin/tout give subtree ranges for free: subtree of v is [tin[v], tout[v]],
 *    so a BIT/segment tree over tin handles subtree queries.
 *  - Different root: the DFS always starts from the lowest unvisited index, so
 *    relabel or change the loop in build() to start from your root.
 *  - Forests work: build() roots every component at its lowest index and sets
 *    up[root][0] = root, so lca/kth never leave the component. lca(a, b) is
 *    only meaningful when a and b are in the same component.
 *  - kth with k > dep[a] returns the root for every k (the root loops to
 *    itself and k >= 2^lg is handled explicitly); check dep[a] yourself
 *    if "no such ancestor" must be reported.
 *  - dfs is recursive: 2e5+ node chains need a large stack. The first-line
 *    comment about "topological sort" is a leftover note, not a requirement.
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
    int kth(int a , int k){
        if(k >= (1 << lg)) return up[a][lg - 1]; // jump past the root: stay at the root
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
