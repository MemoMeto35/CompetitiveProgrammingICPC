/*
 * ============================================================================
 *  ALGORITHM: Segment Tree (point / range add, range sum) - compact 2n-1 node layout
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Generic "node / apply / unite" segment tree template stored in exactly 2n-1 nodes using
 *  the Euler-tour layout: left child of x is x+1, right child is z = x + 2*(size of left).
 *  Build O(n), update and query O(log n). 0-indexed, inclusive ranges.
 *  API: segtree st(v);  st.update(l, r, x) ADDS x to every a[l..r] (l == r for a point
 *  update);  st.query(l, r).sm is the sum of a[l..r] (returns a default node if l > r).
 *  Range updates work through the `add` tag that push() hands to the children (always
 *  on). SegmentTree_WithLazy.cpp is the same template with a minimum and a lazy on/off flag.
 *  Needs <cassert>; `sm` is int, so use `#define int long long` for large sums.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Point update + range sum (CSES "Dynamic Range Sum Queries").
 *  - Point update + range min/max/gcd (CSES "Dynamic Range Minimum Queries").
 *  - Maximum subarray sum with updates (SPOJ "GSS3"): store pref/suf/best/sum in node.
 *  - Counting inversions / order statistics over compressed values.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Everything problem-specific lives in struct node: add fields, change apply() (what a
 *    single update does) and unite() (how two children combine).
 *  - For point "assign" instead of "add" change apply() to  sm = x * (r - l + 1)  and
 *    drop the `add` line; range assign needs its own tag with a "has value" flag.
 *  - update() is variadic: apply() may take several parameters, e.g. update(i, i, a, b).
 *  - For min/max give the node a neutral default (INF) because query() with l > r and
 *    `node res{}` both rely on the default-constructed node.
 *  - unite() returns a node with add = 0; that is safe because push() always runs before
 *    pull(). Any new tag you add must be pushed in push() and composed in apply().
 *  - The asserts reject out-of-range indices and n == 0.
 *
 * ============================================================================
 */

// check add
class segtree {
    public:
    struct node {
        int sm = 0;
        int add = 0; // pending addition for the children

        void apply(int l, int r, int x) {
            sm += x*(r-l+1);
            add += x;
        }
    };
 
    node unite(const node &a, const node &b) const {
        node res;
        res.sm = a.sm + b.sm;
        return res;
    }
 
    inline void push(int x, int l, int r) {
        int y = (l + r) >> 1;
        int z = x + ((y - l + 1) << 1);
        if (tree[x].add != 0) {
            tree[x + 1].apply(l, y, tree[x].add);
            tree[z].apply(y + 1, r, tree[x].add);
            tree[x].add = 0;
        }
    }
 
    inline void pull(int x, int z) {
        tree[x] = unite(tree[x + 1], tree[z]);
    }
 
    int n;
    vector<node> tree;
 
    template <typename M>
    void build(int x, int l, int r, const vector<M> &v) {
        if (l == r) {
            tree[x].apply(l, r, v[l]);
            return;
        }
        int y = (l + r) >> 1;
        int z = x + ((y - l + 1) << 1);
        build(x + 1, l, y, v);
        build(z, y + 1, r, v);
        pull(x, z);
    }
 
    node query(int x, int l, int r, int LL, int rr) {
        if (LL <= l && r <= rr) {
            return tree[x];
        }
        int y = (l + r) >> 1;
        int z = x + ((y - l + 1) << 1);
        push(x, l, r);
        node res{};
        if (rr <= y) {
            res = query(x + 1, l, y, LL, rr);
        } 
        else{
            if (LL > y) {
                res = query(z, y + 1, r, LL, rr);
            } 
            else{
                res = unite(query(x + 1, l, y, LL, rr), query(z, y + 1, r, LL, rr));
            }
        }
        pull(x, z);
        return res;
    }
 
    template <typename... M>
    void update(int x, int l, int r, int LL, int rr, const M&... v) {
        if (LL <= l && r <= rr) {
            tree[x].apply(l, r, v...);
            return;
        }
        int y = (l + r) >> 1;
        int z = x + ((y - l + 1) << 1);
        push(x, l, r);
        if (LL <= y) {
            update(x + 1, l, y, LL, rr, v...);
        }
        if (rr > y) {
            update(z, y + 1, r, LL, rr, v...);
        }
        pull(x, z);
    }
    
    template <typename M>
    segtree(const vector<M> &v) {
        n = v.size();
        assert(n > 0);
        tree.resize(2 * n - 1);
        build(0, 0, n - 1, v);
    }
 
    node query(int LL, int rr) {
        if(LL > rr)
            return {};
        assert(0 <= LL && LL <= rr && rr <= n - 1);
        return query(0, 0, n - 1, LL, rr);
    }
 
    template <typename... M>
    void update(int LL, int rr, const M&... v) {
        assert(0 <= LL && LL <= rr && rr <= n - 1);
        update(0, 0, n - 1, LL, rr, v...);
    }
};
