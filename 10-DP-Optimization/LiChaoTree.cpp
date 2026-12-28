/*
 * ============================================================================
 *  ALGORITHM: Li Chao Tree (dynamic, pointer-based, minimum of lines, with merge)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Segment tree over the x-domain [-C, C) (C = 1e6 + 10) where every node keeps the line
 *  that wins at its midpoint; the loser is pushed into the single half where it can still
 *  win. Works for any family of functions that pairwise cross at most once. Insert and
 *  query are O(log C), nodes are created on demand; no ordering of slopes or queries.
 *  API: LiChaoTree t;  t.insert({m, b});  t.query(x) -> min of m * x + b;
 *       t.merge(other) re-inserts every line of `other` (use for small-to-large);
 *       t.del() frees the nodes;  t.size().
 *  REQUIRES `#define int long long` (inf = 1e18 is stored in an int).
 *  PersistentLiChaoTree.cpp is the version that keeps old roots alive.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Convex hull trick DPs without monotonicity (CSES "Monster Game II",
 *    AtCoder Educational DP Contest Z "Frog 3").
 *  - Codeforces 932F "Escape Through Leaf": one tree per vertex, merge child into parent
 *    small-to-large (this is what merge() and size() are for).
 *  - Library Checker "Line Add Get Min" (after coordinate handling) and segment variants.
 *  - Online "add line / query min at x" when x is bounded.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Maximum: insert (-m, -b) and negate the answer. Other domain: change C (or LIM_L,
 *    LIM_R); note merge() uses -C, C directly, so keep them consistent.
 *  - Non-linear functions that cross once (e.g. b + sqrt(x - j)): replace Function and
 *    compare at l and mid instead of comparing slopes.
 *  - Line SEGMENTS: descend like a normal segment tree to the O(log) covering nodes and
 *    run insert there, O(log^2).
 *  - size() is the number of lines inserted (insert() adds 1, merge() adds other.size()),
 *    so "if (a.size() < b.size()) swap(a, b); a.merge(b);" is a valid small-to-large step.
 *  - PITFALL: query() on an empty tree returns 0, not inf. Check size() yourself.
 *  - query() may walk into the right child with x < mid when the left child is missing;
 *    the answer stays correct (it only takes the min over real lines) but do not copy it
 *    as a model. Watch m * x + b overflow.
 *
 * ============================================================================
 */

// for min value of family of functions with transcending property
const int inf = 1e18;
const int C = 1e6 + 10;
struct LiChaoTree
{
    struct Function
    {
        int m, b;
        int operator()(int x) { return m * x + b; }
    };
    struct Node
    {
        Function seg;
        Node *left, *right;
        Node(Function _seg) : seg(_seg), left(0), right(0) {}
    };

    Node *root;
    int LIM_L = -C, LIM_R = C;
    int sz = 0;

    LiChaoTree()
    {
        sz = 0;
        root = new Node({0, inf});
    }

    void insert(int l, int r, Function seg, Node *node)
    {
        if (l + 1 == r)
        {
            if (seg(l) < node->seg(l))
                node->seg = seg;
            return;
        }
        int mid = (l + r) >> 1;
        if (seg.m < node->seg.m)
            swap(seg, node->seg);
        if (node->seg(mid) > seg(mid))
        {
            swap(seg, node->seg);
            if (node->right)
                insert(mid, r, seg, node->right);
            else
                node->right = new Node(seg);
        }
        else
        {
            if (node->left)
                insert(l, mid, seg, node->left);
            else
                node->left = new Node(seg);
        }
    }
    int query(int l, int r, int x, Node *node)
    {
        if (l + 1 == r)
            return node->seg(x);
        int mid = (l + r) >> 1;
        if (x < mid && node->left)
            return min(node->seg(x), query(l, mid, x, node->left));
        else if (node->right)
            return min(node->seg(x), query(mid, r, x, node->right));
        return node->seg(x);
    }
    void del(Node *node)
    {
        if (node->left)
            del(node->left);
        if (node->right)
            del(node->right);
        delete node;
    }
    void del()
    {
        del(root);
    }
    void merge(Node *node)
    {
        if (node->seg.m != 0 || node->seg.b != inf)
            insert(-C, C, node->seg, root);
        if (node->left)
            merge(node->left);
        if (node->right)
            merge(node->right);
    }
    void merge(LiChaoTree &other)
    {
        this->sz += other.sz;
        merge(other.root);
    }

    int query(int x)
    {
        if (sz == 0)
            return 0;

        return query(LIM_L, LIM_R, x, root);
    }
    void insert(Function seg)
    {
        sz++; // one per inserted line
        insert(LIM_L, LIM_R, seg, root);
    }

    int size()
    {
        return sz;
    }
};
