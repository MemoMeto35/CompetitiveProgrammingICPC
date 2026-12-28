/*
 * ============================================================================
 *  ALGORITHM: Segment Tree with optional Lazy Propagation (range add, range min / sum)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Same compact 2n-1 node "node / apply / unite / push / pull" template as SegmentTree.cpp
 *  (left child x+1, right child z = x + 2 * left size), but each node also keeps a pending
 *  `add` tag and a minimum `mn`, and push() is active when the tree is built with lazy=true.
 *  API: segtree st(v, true);  st.update(l, r, x) adds x on a[l..r];  st.get(l, r) returns a
 *  node with .mn and .sm. 0-indexed inclusive, O(log n) per operation.
 *  The default is lazy = false, in which case only point updates (l == r) are correct.
 *  Requires `ll` (typedef long long ll).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Range add + range minimum (Codeforces EDU Segment Tree part 2, "Addition and Minimum").
 *  - Range add + range sum (CSES "Range Updates and Sums", SPOJ "HORRIBLE").
 *  - Sweep line "max number of overlapping intervals / rectangles" (range add, global max).
 *  - Checking "is every prefix balance >= 0" under updates (range add + global min).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - apply(l, r, x) is the only place that knows the segment length: sm gets
 *    x * (r - l + 1), mn and the tag get x. Keep that split when adding fields.
 *  - Remember to pass `true` as the second constructor argument; with the default false a
 *    range update is silently lost at the next pull().
 *  - get(l, r) with l > r returns a default node whose mn is 0, not +INF; guard it.
 *  - For range max add a field mx and combine with max in unite(); for range assign add a
 *    separate flag tag and make apply() overwrite, composing tags in apply().
 *  - unite() leaves res.add = 0, which is safe only because push() always runs before
 *    pull(); keep that order if you restructure the recursion.
 *
 * ============================================================================
 */

// Segment Tree with optional lazy propagation
class segtree {
public:
    struct node {
        ll sm = 0; // sum of the segment
        ll add = 0; // lazy addition to be propagated
        ll mn = 0; // minimum value in the range

        // Apply an update to this node
        void apply(int l, int r, ll x) {
            sm += x * (r - l + 1);
            mn += x;
            add += x;
        }
    };

    // Merge two child nodes into a parent node
    node unite(const node &a, const node &b) const {
        node res;
        res.sm = a.sm + b.sm; // Sum of the two child nodes
        res.mn = min(a.mn, b.mn); // Minimum of the two child nodes
        return res;
    }
 
    inline void push(int x, int l, int r) {
        if (!isLazy) return; // If lazy propagation is disabled, do nothing
        int y = (l + r) >> 1;
        int z = x + ((y - l + 1) << 1);
        if (tree[x].add != 0) { 
            tree[x + 1].apply(l, y, tree[x].add); // Push the lazy update to the left child
            tree[z].apply(y + 1, r, tree[x].add); // Push the lazy update to the right child
            tree[x].add = 0; // Clear the lazy value after propagation
        }
    }
 
    inline void pull(int x, int z) {
        tree[x] = unite(tree[x + 1], tree[z]); // Update the parent node using its two children
    }
 
    int n;
    vector<node> tree;
    bool isLazy = false; // Flag to enable or disable lazy propagation
 
    template <typename M>
    void build(int x, int l, int r, const vector<M> &v) {
        if (l == r) {
            tree[x].apply(l, r, v[l]);
            return;
        }
        int y = (l + r) >> 1;
        int z = x + ((y - l + 1) << 1);
        build(x + 1, l, y, v); // Build the left child
        build(z, y + 1, r, v); // Build the right child
        pull(x, z); // Update the current node based on the child nodes
    }
 
    node get(int x, int l, int r, int LLeft, int rr) {
        if (LLeft <= l && r <= rr) {
            return tree[x]; // If the current range is completely within the query range, return the node
        }
        int y = (l + r) >> 1;
        int z = x + ((y - l + 1) << 1);
        push(x, l, r); // Push lazy updates down to children
        node res{};
        if (rr <= y) {
            res = get(x + 1, l, y, LLeft, rr); // Query left child
        } 
        else if (LLeft > y) {
            res = get(z, y + 1, r, LLeft, rr); // Query right child
        } 
        else {
            res = unite(get(x + 1, l, y, LLeft, rr), get(z, y + 1, r, LLeft, rr)); // Merge results from both children
        }
        pull(x, z); // Update the current node
        return res;
    }
 
    template <typename... M>
    void update(int x, int l, int r, int LLeft, int rr, const M&... v) {
        if (LLeft <= l && r <= rr) {
            tree[x].apply(l, r, v...); // Apply update to the current range
            return;
        }
        int y = (l + r) >> 1;
        int z = x + ((y - l + 1) << 1);
        push(x, l, r); // Push lazy updates to children
        if (LLeft <= y) {
            update(x + 1, l, y, LLeft, rr, v...); // Update the left child
        }
        if (rr > y) {
            update(z, y + 1, r, LLeft, rr, v...); // Update the right child
        }
        pull(x, z); // Update the current node
    }
    
    template <typename M>
    segtree(const vector<M> &v, bool lazy = false) { // Constructor with option to enable lazy propagation
        n = v.size();
        tree.resize(2 * n - 1); // Allocate memory for the segment tree
        isLazy = lazy; // Set the lazy propagation flag
        build(0, 0, n - 1, v); // Build the segment tree
    }
 
    node get(int LLeft, int rr) {
        if (LLeft > rr) return {}; // Invalid range
        return get(0, 0, n - 1, LLeft, rr); // Call the recursive get function
    }
 
    template <typename... M>
    void update(int LLeft, int rr, const M&... v) {
        update(0, 0, n - 1, LLeft, rr, v...); // Call the recursive update function
    }
};
