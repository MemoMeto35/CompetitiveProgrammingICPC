/*
 * ============================================================================
 *  ALGORITHM: Persistent Segment Tree (point add, range sum, k-th between two versions)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Pointer-based segment tree where an update copies only the O(log n) nodes on its path
 *  and returns a NEW root, so every old version stays queryable. O(log n) time and
 *  O(log n) new nodes per update. Positions are 0-indexed over [0, n-1], n = a.size().
 *  API: PST t(a, m) builds version 0 and reserves m root slots.
 *       t.roots[k] = t.update(id, i, x)   -> version id with a[i] += x (you store the root)
 *       t.query(id, l, r)                 -> sum of a[l..r] in version id
 *       t.getKth(l, r, k)                 -> index of the k-th (1-based) unit counted in
 *                                            roots[r] minus roots[l]
 *  Requires `ll`. Nodes are allocated with `new` and never freed.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - K-th smallest in a subarray (SPOJ "MKTHNUM"): build on a zero array over compressed
 *    values, roots[i] = update(i-1, rank(a_i), +1), answer getKth(l-1, r, k) for 1-based l, r.
 *  - Sum queries on old versions of an array (CSES "Range Queries and Copies").
 *  - Count of values <= x in a subarray, number of distinct values in a range (online).
 *  - K-th on a tree path: version of a node = version of its parent + its value, combine
 *    with the LCA versions.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - update() does NOT push into roots; assign the returned pointer yourself and make sure
 *    m (the constructor argument) is at least the number of versions you will store.
 *  - getKth(l, r, k) subtracts version l from version r, so it covers elements l+1..r of
 *    the insertion order; pass l-1 for an inclusive 1-based range. It returns a compressed
 *    index, map it back to the real value.
 *  - getKth does not check that k is valid: if k exceeds the count it walks to the right.
 *  - For "count <= x" call query(r, 0, x) - query(l, 0, x) on the same value-indexed trees.
 *  - For tight memory limits replace `new Node` by a preallocated pool (about
 *    2n + q * log n nodes) and int indices instead of pointers.
 *  - To change the aggregate (min, max, xor) edit the two-child Node constructor.
 *
 * ============================================================================
 */

struct Node{
    ll val{};
    Node *left{}, *right{};
    Node(){}
    Node(ll val): val(val){}
    Node(Node *l, Node*r){
        left = l;
        right = r;
        if(left) val+=left->val;
        if(right) val+=right->val;
    }
};
struct PST{
    int n;
    vector<Node*> roots;
    Node* build(int l, int r, vector<int>&a){
        if(l==r) return new Node(a[l]);
        int mid = (l+r)/2;
        Node *left = build(l, mid, a), *right = build(mid+1, r, a);
        return new Node(left, right);
    }
    Node* update(Node* node, int l, int r, int i, int x){
        if(l==r) return new Node(node->val+x);
        int mid = (l+r)/2;
        if(i<=mid) return new Node(update(node->left, l, mid, i, x), node->right);
        return new Node(node->left, update(node->right, mid+1, r, i, x));
    }
    Node* update(int id, int i, int x){
        return update(roots[id], 0, n-1, i, x);
    }
    ll query(Node* node, int l, int r, int ql, int qr){
        if(l>qr||r<ql) return 0;
        if(l>=ql&&r<=qr) return node->val;
        int mid = (l+r)/2;
        return query(node->left, l, mid, ql, qr)+query(node->right, mid+1, r, ql, qr);
    }
    ll query(int id, int l, int r){
        return query(roots[id], 0, n-1, l, r); 
    }
    ll kth(Node *U, Node *V, int l, int r, int k){
        if(l==r) return l;
        int rem = U->left->val-V->left->val;
        int mid = (l+r)/2;
        if(rem>=k) return kth(U->left, V->left, l, mid, k);
        return kth(U->right, V->right, mid+1, r, k-rem);
    }
    ll getKth(int l, int r, int k){
        Node* U = roots[r];
        Node* V = roots[l];
        return kth(U, V, 0, n-1, k);
    }
    PST(vector<int>&a, int _m){
        n = a.size();
        roots.resize(_m);
        roots[0] = build(0, n-1, a);
    }
};
