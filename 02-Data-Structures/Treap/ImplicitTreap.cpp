/*
 * ============================================================================
 *  ALGORITHM: Implicit Treap (sequence with insert-at-position and range reverse)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  A randomized balanced BST keyed by POSITION (the key is implicit: size of the left
 *  subtree), so it behaves like an array that supports cutting and gluing. Built on
 *  split(t, k, a, b) = first k elements / the rest, and merge(a, b). Expected O(log n) per
 *  operation, O(n) memory. 0-indexed.
 *  API: insert_at(pos, v), reverse(l, r) inclusive (lazy `rev` flag), find_position(x)
 *  -> current index of value x or -1, to_vector() -> the whole sequence.
 *  This is the minimal variant: no aggregates, no erase. ImplicitTreap_V2.cpp adds
 *  sum/min/add and an O(log n) position lookup; ImplicitLazyTreap.cpp adds erase/rotate.
 *  Priorities come from an mt19937 seeded with the clock (needs <random>, <chrono>).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Reverse a subarray many times, print the final array (CSES "Reversals and Sums"
 *    without the sums, SPOJ "TWIST" style).
 *  - Cut a block and paste it elsewhere (CSES "Cut and Paste", UVa 11922 "Permutation
 *    Transformer").
 *  - Rope / text editor simulation with insertions in the middle.
 *  - "Robotic sort" style tasks: find where value x is now, reverse a prefix or range.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Erase position p: split off [p, p], drop the middle piece, merge the two others.
 *  - Cut-paste / cyclic shift: split into three pieces and merge them in another order.
 *  - To add range sum/min keep the aggregate in Node, recompute it in pull() and read it
 *    from the middle piece after two splits (see ImplicitTreap_V2.cpp).
 *  - find_position() is a full DFS, O(n) per call. For many lookups store parent
 *    pointers and walk up, as ImplicitTreap_V2.cpp does in orderOf().
 *  - find_position() returns -1 when the value is absent or the treap is empty. Values
 *    are assumed distinct (otherwise the first match in DFS order is returned).
 *  - Always push() a node before touching its children; split/merge/to_vector already do.
 *  - Recursion depth is O(log n) expected, but to_vector() on 1e6 nodes is still fine.
 *
 * ============================================================================
 */

struct ImplicitTreap {

    struct Node {
        int val, pr, sz;
        bool rev;
        Node *l, *r;
        Node(int v, int p) : val(v), pr(p), sz(1), rev(false), l(NULL), r(NULL) {}
    };

    Node* root = NULL;
    mt19937 rng;

    ImplicitTreap() {
        rng.seed(chrono::high_resolution_clock::now().time_since_epoch().count());
    }

    static int sz(Node* t) { return t ? t->sz : 0; }

    static void push(Node* t) {
        if (!t || !t->rev) return;
        t->rev = false;
        swap(t->l, t->r);
        if (t->l) t->l->rev ^= 1;
        if (t->r) t->r->rev ^= 1;
    }

    static void pull(Node* t) {
        if (!t) return;
        t->sz = 1 + sz(t->l) + sz(t->r);
    }

    Node* merge(Node* a, Node* b) {
        if (!a) return b;
        if (!b) return a;
        if (a->pr > b->pr) {
            push(a);
            a->r = merge(a->r, b);
            pull(a);
            return a;
        } else {
            push(b);
            b->l = merge(a, b->l);
            pull(b);
            return b;
        }
    }

    // split first k elements
    void split(Node* t, int k, Node*& a, Node*& b) {
        if (!t) {
            a = b = NULL;
            return;
        }
        push(t);
        int leftSize = sz(t->l);
        if (k <= leftSize) {
            split(t->l, k, a, t->l);
            pull(t);
            b = t;
        } else {
            split(t->r, k - leftSize - 1, t->r, b);
            pull(t);
            a = t;
        }
    }

    void insert_at(int pos, int v) {
        Node *a, *b;
        split(root, pos, a, b);
        root = merge(merge(a, new Node(v, (int)rng())), b);
    }

    // reverse interval [l, r]
    void reverse(int l, int r) {
        Node *a, *b, *c;
        split(root, l, a, b);
        split(b, r - l + 1, b, c);
        if (b) b->rev ^= 1;
        root = merge(merge(a, b), c);
    }

    // find current index of value x
    int find_position(Node* t, int x, int add = 0) {
        if (!t) return -1;
        push(t);
        if (t->val == x) {
            return add + sz(t->l);
        }
        if (t->l) {
            int ans = find_position(t->l, x, add);
            if (ans != -1) return ans;
        }
        if (t->r) {
            int ans = find_position(t->r, x, add + sz(t->l) + 1);
            return ans;
        }
        return -1;
    }

    int find_position(int x) { return find_position(root, x, 0); }

    vector<int> to_vector() {
        vector<int> res;
        to_vector(root, res);
        return res;
    }

    void to_vector(Node* t, vector<int>& out) {
        if (!t) return;
        push(t);
        to_vector(t->l, out);
        out.push_back(t->val);
        to_vector(t->r, out);
    }
};
