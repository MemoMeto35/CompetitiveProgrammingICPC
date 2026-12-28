/*
 * ============================================================================
 *  ALGORITHM: Persistent Li Chao Tree (minimum of lines, every version kept)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Li Chao tree over x in [LIM_L, LIM_R) = [-1e12, 1e12) where insert() copies the nodes
 *  on its path (path copying) and returns a NEW root, leaving the old root usable. So you
 *  can query "min over the lines inserted up to version i" or branch versions along a
 *  tree / DFS. Insert and query are O(log(range)), about 41 levels here.
 *  Usage:  node* r0 = new node(NULL, NULL, Line(0, 1e18));     (empty version)
 *          node* r1 = insert(r0, Line(m, b), LIM_L, LIM_R);
 *          ll best  = query(r1, x, LIM_L, LIM_R);              (1e18 if no line)
 *  Free functions, not a struct. Requires `ll`. Differs from LiChaoTree.cpp, which
 *  modifies in place and supports merge but has no history.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CHT DP on a tree where the candidate lines are the ancestors of a vertex: version of
 *    a child = insert(version of parent, line), no rollback needed
 *    (the classic example is "Harbingers" from CEOI 2009).
 *  - Queries "min of lines with index in [l, r]" combined with offline tricks.
 *  - Undo / time-travel variants of "add line, get min at x".
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Maximum: insert Line(-m, -b) and negate the result.
 *  - Shrink LIM_L / LIM_R to the real query range: every insert allocates one copy per
 *    level plus up to two dummy children per level (getLeft / getright), roughly 100+
 *    nodes per line with the default range. Use a node pool for big inputs.
 *  - Overflow: lines are evaluated at LIM_L itself, so |m| * 1e12 + |b| must fit in
 *    long long (|m| up to about 9e6 with the default limits).
 *  - The midpoint is m = l + (r - l) / 2 (a floor, also for negative coordinates), so a
 *    leaf [l, l+1) has m == l. insert() and query() must use the same formula and the
 *    same (l, r) arguments, otherwise they descend into different halves.
 *  - The dummy line Line(0, 1e18) doubles as "no answer"; real values must stay below it.
 *  - Nothing is ever freed; versions share nodes, so do not delete subtrees.
 *
 * ============================================================================
 */

const ll LIM_L = -1e12;
const ll LIM_R = 1e12;
struct Line {
    ll m = 0, b = 0;
 
    Line(ll m, ll b) : m(m), b(b) {}
 
    ll operator()(ll x) {
        return m * x + b;
    }
};
 
struct node {
    node *left, *right;
    Line line;
 
    node(node *left, node *right, Line line) : left(left), right(right), line(line) {}
 
    node *getLeft() {
        if (left == NULL)
            left = new node(NULL, NULL, Line(0, 1e18));
        return left;
    }
 
    node *getright() {
        if (right == NULL)
            right = new node(NULL, NULL, Line(0, 1e18));
        return right;
    }
};
 
node *insert(node *root, Line newline, ll l, ll r) {
 
    node *cur = new node(root->getLeft(), root->getright(), root->line);
    ll m = l + (r - l) / 2; // floor midpoint, also for negative l + r
    bool lef = newline(l) < cur->line(l);
    bool mid = newline(m) < cur->line(m);
 
    if (mid)
        swap(cur->line, newline);
    if (r - l == 1)
        return cur;
    else if (lef != mid)
        cur->left = insert(root->getLeft(), newline, l, m);
    else
        cur->right = insert(root->getright(), newline, m, r);
 
    return cur;
}
 
ll query(node *cur, ll x, ll l, ll r) {
 
    if (cur == NULL)return 1e18;

    ll m = l + (r - l) / 2;
    if (r - l == 1)
        return cur->line(x);
    else if (x < m)
        return min(cur->line(x), query(cur->left, x, l, m));
    else
        return min(cur->line(x), query(cur->right, x, m, r));
 
}
