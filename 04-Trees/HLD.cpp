/*
 * ============================================================================
 *  ALGORITHM: Heavy-Light Decomposition (path -> O(log n) ranges) + lazy SegTree
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Splits the tree into heavy chains so that every u-v path becomes O(log n)
 *  contiguous ranges of DFS positions, and every subtree is one range. Any range
 *  structure then answers path/subtree queries in O(log^2 n) / O(log n).
 *  Usage (1-indexed nodes): vector<vector<pair<int,int>>> adj(n + 1) holding
 *  (neighbour, edge weight); HLD hld(adj, root = 1); hld.path(u, v) returns a
 *  list of [l, r] position ranges (positions are tin[], 1..n); hld.subtree(u)
 *  returns [tin, tout]; also lca, dist (in edges), isAncestor, who[pos] = node.
 *  val[v] = weight of the edge (par[v], v). The bundled SegmentTree is range add
 *  + range sum on positions 1..n. Compared with HLD_V2.cpp (fixed-size arrays,
 *  segment tree built in, binary-lifting LCA) this one is vector based, keeps
 *  the range structure separate and gets the LCA from the chains themselves.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Path sum / path max with point updates: CSES "Path Queries",
 *    CSES "Path Queries II", SPOJ "QTREE".
 *  - Add on a path + sum on a subtree (or the other way round).
 *  - Edge-weighted path queries (store each edge on its deeper endpoint).
 *  - LCA and distance queries without binary lifting.
 *  - Path painting / assigning with a lazy segment tree.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Values on edges: build the segment tree from val[who[pos]] and, in path(),
 *    use tin[u] + 1 in the last range so the LCA position is skipped (the
 *    inline comment marks the spot). update/query already ignore l > r.
 *  - Swap SegmentTree for any range structure (max, min, assign, BIT ...); only
 *    the Node, apply, push and pull parts change.
 *  - path() returns ranges in no particular order. For non-commutative merges
 *    (matrices, hashing, "max subarray") collect the u-side and v-side ranges
 *    separately and reverse one side.
 *  - Subtree and path operations can share the same structure because the heavy
 *    child is visited first, so a subtree stays contiguous.
 *  - SegmentTree keeps sums and lazy tags in long long (query returns long
 *    long), so path sums beyond 2^31 are safe without any macro.
 *  - The constructor copies adj on purpose (dfs1 reorders it, and swaps only
 *    the neighbour id, not the weight, in that copy).
 *  - dfs1 and dfs2 are recursive: deep trees need a large stack.
 *
 * ============================================================================
 */

struct SegmentTree {
    struct Node {
        long long sum, lz;
        Node() : sum(0), lz(0) {}
    };
    int n;
    vector<Node> seg;
    SegmentTree(int size) : n(size) {
        seg.resize(4 * n + 4);
    }
    void apply(int idx, int m, long long x) {
        seg[idx].sum += m * x;
        seg[idx].lz += x;
    }
    void push(int idx, int l, int r) {
        if (seg[idx].lz != 0 && l < r) {
            int mid = (l + r) >> 1;
            apply(idx << 1, mid - l + 1, seg[idx].lz);
            apply(idx << 1 | 1, r - (mid + 1) + 1, seg[idx].lz);
            seg[idx].lz = 0;
        }
    }
    void pull(int idx) {
        seg[idx].sum = seg[idx << 1].sum + seg[idx << 1 | 1].sum;
    }
    void update(int idx, int l, int r, int ql, int qr, long long x) {
        push(idx, l, r);
        if (qr < l || r < ql)
            return;
        if (ql <= l && r <= qr) {
            apply(idx, r - l + 1, x);
            return;
        }
        int mid = (l + r) >> 1;
        update(idx << 1, l, mid, ql, qr, x);
        update(idx << 1 | 1, mid + 1, r, ql, qr, x);
        pull(idx);
    }
    long long query(int idx, int l, int r, int ql, int qr) {
        if (qr < l || r < ql)
            return 0;
        push(idx, l, r);
        if (ql <= l && r <= qr)
            return seg[idx].sum;
        int mid = (l + r) >> 1;
        long long L = query(idx << 1, l, mid, ql, qr);
        long long R = query(idx << 1 | 1, mid + 1, r, ql, qr);
        return L + R;
    }
    void update(int ql, int qr, long long x) {
        if (ql > qr) return;
        update(1, 1, n, ql, qr, x);
    }
    long long query(int ql, int qr) {
        if (ql > qr) return 0;
        return query(1, 1, n, ql, qr);
    }
};
 
struct HLD {
    // big[v] will always be stored in adj[v][0]
    // who[x]: node number with id(tin) = x
 
    vector<int> par, sz, head, tin, tout, who, depth , val;
 
    int dfs1(int u, vector<vector<pair<int , int>>> &adj) {
        for (auto &[v,w]: adj[u]) {
            if (v == par[u])continue;
            depth[v] = depth[u] + 1;
            par[v] = u;
            val[v] = w;
            sz[u] += dfs1(v, adj);
            if (sz[v] > sz[adj[u][0].first] || adj[u][0].first == par[u])
                swap(v, adj[
                        u][0].first);
        }
        return sz[u];
    }
 
    void dfs2(int u, int &timer, const vector<vector<pair<int , int>>> &adj) {
        tin[u] = ++timer;
        int heavy = (adj[u].size() && adj[u][0].first != par[u] ? adj[u][0].first : -1);
        if (heavy != -1) {
            head[heavy] = head[u];
            dfs2(heavy, timer, adj);
        }
        for (auto [v,w] : adj[u]) {
            if (v == par[u] || v == heavy) continue;
            head[v] = v;
            dfs2(v, timer, adj);
        }
        tout[u] = timer;
    }
 
    HLD(vector<vector<pair<int , int>>> adj, int r = 1)
            : par(adj.size(), -1), sz(adj.size(), 1),
              head(adj.size(), r), tin(adj.size()), who(adj.size()),
              tout(adj.size()),
              depth(adj.size()),val(adj.size()) {
        dfs1(r, adj);
        int x = 0;
        dfs2(r, x, adj);
        for (int i = 0; i < adj.size(); ++i)
            who[tin[i]] = i;
    }
 
    vector<pair<int, int>> path(int u, int v) {
        vector<pair<int, int>> res;
        for (;; v = par[head[v]]) {
            if (depth[head[u]] > depth[head[v]])swap(u, v);
            if (head[u] != head[v]) {
                res.emplace_back(tin[head[v]], tin[v]);
            } else {
                if (depth[u] > depth[v])swap(u, v);
                res.emplace_back(tin[u], tin[v]); // if the query in edges you need to skip lca by doing tin[u] + 1
                return res;
            }
        }
    }
 
    pair<int, int> subtree(int u) {
        return {tin[u], tout[u]};
    }
 
    int dist(int u, int v) {
        return depth[u] + depth[v] - 2 * depth[lca(u, v)];
    }
 
    int lca(int u, int v) {
        for (;; v = par[head[v]]) {
            if (depth[head[u]] > depth[head[v]])swap(u, v);
            if (head[u] == head[v]) {
                if (depth[u] > depth[v])swap(u, v);
                return u;
            }
        }
    }
 
    bool isAncestor(int u, int v) {
        return tin[u] <= tin[v] && tout[u] >= tout[v];
    }
};
/*
    how to use it
    -- build adjacency 1-based;
    vector<vector<pair<int, int>>> adj(n + 1);
    HLD hld(adj);
    SegmentTree seg(n); -> can be any range query;
    auto res = hld.path(a,b);
    for(auto [l,r]:res) seg.update(l,r,val);
    ll ans = 0; for(auto [l,r]:res) ans+=seg.query(l,r);
*/
