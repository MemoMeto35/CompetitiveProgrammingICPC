/*
 * ============================================================================
 *  ALGORITHM: Lazy Propagation Segment Tree (range update, range query)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Recursive segment tree over a 0-indexed array with a pending-tag array `lazy`, so that
 *  a whole range can be updated in O(log n) and a range aggregate read in O(log n).
 *  Memory is 4n for `st` and 4n for `lazy`; nodes are 1-based (children 2v, 2v+1).
 *  API: LazySegTree t(n); t.build(v); t.update(l, r, value); t.query(l, r)  (inclusive l..r).
 *  Semantics: RANGE ADD + RANGE SUM. update(l, r, value) adds value to every a[i] in
 *  l..r and query(l, r) returns the sum; propagate() gives a node lazy * (segment length).
 *  Uses plain `int`; add `#define int long long` if values can exceed 32 bits.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Range add + range sum (CSES "Range Updates and Sums" family, SPOJ "HORRIBLE").
 *  - Range xor-with-value + range xor query (see the xor variant below).
 *  - Range flip + count of ones (Codeforces EDU, Segment Tree part 2).
 *  - Range assign / range add with range min or max.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Overflow: lazy * len and the sums are plain int; with n * value above about 2e9 use
 *    `#define int long long`.
 *  - Range-xor tree instead: replace every `+` on st and lazy by `^` (build, propagate,
 *    update pull, query combine) and apply the tag to st[node] only when len is odd
 *    (a value xor-ed an even number of times cancels).
 *  - For min/max: st[node] += lazy[node] (no length factor), combine with min/max and
 *    return +INF / -INF instead of 0 for out-of-range in query().
 *  - For range assign use a separate "has tag" flag, since 0 can be a valid assigned value
 *    while here lazy == 0 means "nothing pending".
 *  - update() and query() both call propagate() before the range test; keep that order,
 *    otherwise the pull  st[node] = st[2v] + st[2v+1]  reads stale children.
 *
 * ============================================================================
 */

struct LazySegTree {
    int n;
    vector<int> st, lazy;

    LazySegTree(int _n) {
        this->n = _n;
        st.resize(4 * n, 0);
        lazy.resize(4 * n, 0);
    }

    void build(int node, int lo, int hi, vector<int> &v) {
        if (lo == hi) {
            st[node] = v[lo];
            return;
        }
        int mid = (lo + hi) / 2;
        build(2 * node, lo, mid, v);
        build(2 * node + 1, mid + 1, hi, v);
        st[node] = st[2 * node] + st[2 * node + 1];
    }
    void propagate(int node, int lo, int hi) {
        if (lazy[node] != 0) {
            // Apply the lazy value to the current node
            int len = (hi - lo + 1); // Length of the segment
            st[node] = st[node] + lazy[node] * len; // every element of the segment gets +lazy
            if (lo != hi) {
                lazy[2 * node] = lazy[2 * node] + lazy[node];
                lazy[2 * node + 1] = lazy[2 * node + 1] +lazy[node];
            }
            lazy[node] = 0;
        }
    }
    void update(int node, int lo, int hi, int l, int r, int value) {
        propagate(node, lo, hi); // Ensure any pending updates are applied
        if (lo > r || hi < l) {
            return;
        }
        if (lo >= l && hi <= r) {
            lazy[node] = lazy[node] + value;
            propagate(node, lo, hi);
            return;
        }
        int mid = (lo + hi) / 2;
        update(2 * node, lo, mid, l, r, value);
        update(2 * node + 1, mid + 1, hi, l, r, value);
        st[node] = st[2 * node] + st[2 * node + 1];
    }

    int query(int node, int lo, int hi, int l, int r) {
        propagate(node, lo, hi);
        if (lo > r || hi < l) {
            return 0;
        }
        if (lo >= l && hi <= r) {
            return st[node];
        }
        int mid = (lo + hi) / 2;
        int q1 = query(2 * node, lo, mid, l, r);
        int q2 = query(2 * node + 1, mid + 1, hi, l, r);
        return q1 + q2;
    }
    void build(vector<int> &v) {
        build(1, 0, n - 1, v);
    }
    void update(int l, int r, int value) {
        update(1, 0, n - 1, l, r, value);
    }
    int query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
};
