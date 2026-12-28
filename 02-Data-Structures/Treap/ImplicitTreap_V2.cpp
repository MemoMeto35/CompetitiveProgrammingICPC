/*
 * ============================================================================
 *  ALGORITHM: Implicit Treap with parent pointers (reverse + index-of-value lookup)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Implicit (position keyed) treap whose nodes also store sum, min, a lazy `add`, a lazy
 *  `rev` flag and a PARENT pointer. ptr[v] remembers the node holding value v, so
 *  orderOf(v) returns the current 0-based index of v in O(log n) by pushing the tags along
 *  the root path and then walking up. Compared with ImplicitTreap.cpp (O(n) DFS lookup,
 *  no aggregates) this is the version for "where is value x now?" problems.
 *  API: Treap t(maxValue); t.build(a); t.reverseR(l, r) inclusive 0-based; t.orderOf(v);
 *  split(root, k, A, B) / merge(A, B) are public for custom operations.
 *  Values passed to build() must be distinct integers in [0, n] (they index ptr).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - "Robotic Sort" (SPOJ "CERC07S"): find position of the i-th smallest, reverse [i, pos].
 *  - Permutation under range reversals with "position of element x" queries.
 *  - Range reverse + range sum (CSES "Reversals and Sums") using the stored sum.
 *  - Range add + range min on a sequence that is also being cut and reversed.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - No query/add wrappers are provided: split out [l, r] as in reverseR(), then read
 *    B->sum / B->mn, or do B->add += x, and merge back (set root->p = nullptr after).
 *  - pull() pushes both children first, because a pending `add` is not yet included in
 *    the child's sum/mn. Keep that if you add new aggregates.
 *  - ptr is keyed by the ORIGINAL value; after range adds the node's val changes but
 *    ptr[original] still points to it. For non-permutation data key ptr by input index.
 *  - reverseR() on an empty range (l > r) is a no-op; l and r are not otherwise checked.
 *  - build() is O(n): it places the middle element at the root of each range and then
 *    heapify() swaps priorities downward so the treap heap order holds from the start.
 *  - Priorities are 31 random bits built from two rand() calls (computed in unsigned, so
 *    it is safe for both 15-bit and 31-bit rand()). mt19937 is a drop-in upgrade.
 *  - orderOf(v) assumes v was passed to build(); ptr[v] is null otherwise.
 *
 * ============================================================================
 */

struct Treap {
public:
    struct Node {
        int prior, sz;
        long long val, sum, mn;
        bool rev = false;
        long long add = 0;
        Node *l = nullptr, *r = nullptr, *p = nullptr;
 
        Node(long long v):
            prior((int)((((unsigned)rand() << 16) ^ (unsigned)rand()) & 0x7fffffff)),
            sz(1), val(v), sum(v), mn(v) {}
    };
 
    using pNode = Node*;
    pNode root = nullptr;
 
    // mapping: val → node pointer (for orderOf)
    vector<pNode> ptr;
 
    Treap(int n = 0) { 
        srand(chrono::high_resolution_clock::now().time_since_epoch().count());
        ptr.resize(n+1, nullptr);
    }
 
    int sz(pNode t) { return t ? t->sz : 0; }
    long long sum(pNode t) { return t ? t->sum : 0; }
    long long mn(pNode t) { return t ? t->mn : LLONG_MAX; }
 
    void push(pNode t) {
        if (!t) return;
 
        if (t->add != 0) {
            t->val += t->add;
            t->sum += t->add * sz(t);
            t->mn += t->add;
            if (t->l) t->l->add += t->add;
            if (t->r) t->r->add += t->add;
            t->add = 0;
        }
        if (t->rev) {
            swap(t->l, t->r);
            if (t->l) t->l->rev ^= 1;
            if (t->r) t->r->rev ^= 1;
            t->rev = false;
        }
    }
 
    void pull(pNode t) {
        if (!t) return;
 
        push(t->l);
        push(t->r);
 
        if (t->l) t->l->p = t;
        if (t->r) t->r->p = t;
 
        t->sz = 1 + sz(t->l) + sz(t->r);
        t->sum = t->val + sum(t->l) + sum(t->r);
        t->mn = min({t->val, mn(t->l), mn(t->r)});
    }
 
    // split into [0..k-1] and [k..end]
    void split(pNode t, int k, pNode &a, pNode &b) {
        if (!t) { a = b = nullptr; return; }
        push(t);
        if (sz(t->l) >= k) {
            split(t->l, k, a, t->l);
            if (t->l) t->l->p = t;
            b = t;
        } else {
            split(t->r, k - sz(t->l) - 1, t->r, b);
            if (t->r) t->r->p = t;
            a = t;
        }
        pull(t);
    }
 
    pNode merge(pNode a, pNode b) {
        push(a);
        push(b);
        if (!a || !b) return a ? a : b;
        if (a->prior > b->prior) {
            a->r = merge(a->r, b);
            pull(a);
            return a;
        } else {
            b->l = merge(a, b->l);
            pull(b);
            return b;
        }
    }
 
    //-------------------------------------
    // BUILD
    //-------------------------------------
 
    // restore the heap order on priorities after a balanced build (swaps priorities only)
    void heapify(pNode t) {
        if (!t) return;
        pNode mx = t;
        if (t->l && t->l->prior > mx->prior) mx = t->l;
        if (t->r && t->r->prior > mx->prior) mx = t->r;
        if (mx != t) {
            swap(t->prior, mx->prior);
            heapify(mx);
        }
    }

    pNode build(const vector<int> &a, int l, int r) {
        if (l > r) return nullptr;
        int m = (l + r) >> 1;
        pNode t = new Node(a[m]);
        ptr[a[m]] = t;
        t->l = build(a, l, m - 1);
        t->r = build(a, m + 1, r);
        if (t->l) t->l->p = t;
        if (t->r) t->r->p = t;
        heapify(t);
        pull(t);
        return t;
    }
 
    void build(const vector<int> &a) {
        root = build(a, 0, (int)a.size() - 1);
        if (root) root->p = nullptr;
    }
 
    //-------------------------------------
    // REVERSE RANGE
    //-------------------------------------
 
    void reverseR(int l, int r) {
        pNode A, B, C;
        split(root, l, A, B);
        split(B, r - l + 1, B, C);
        if (B) B->rev ^= 1;
        root = merge(A, merge(B, C));
        if (root) root->p = nullptr;
    }
 
    //-------------------------------------
    // GET ORDER OF VALUE
    //-------------------------------------
 
    int orderOf(int v) {
        pNode t = ptr[v];
        // push lazy tags up the path
        vector<pNode> path;
        pNode cur = t;
        while (cur) {
            path.push_back(cur);
            cur = cur->p;
        }
        reverse(path.begin(), path.end());
        for (pNode nd : path) {
            push(nd);
            pull(nd);
        }
 
        // compute index
        int idx = sz(t->l);
        while (t && t->p) {
            if (t == t->p->r)
                idx += sz(t->p->l) + 1;
            t = t->p;
        }
        return idx;
    }
};
