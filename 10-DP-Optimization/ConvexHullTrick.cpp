/*
 * ============================================================================
 *  ALGORITHM: Dynamic Convex Hull Trick (Line Container, arbitrary insert / query order)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Maintains the upper envelope of lines y = k * x + m in a multiset ordered by slope,
 *  where each line also stores p = the last x at which it is optimal. Lines may be added
 *  in ANY slope order and queried at ANY x; add is amortized O(log n), query O(log n)
 *  through lower_bound on p.
 *  API: HullDynamic h;  h.type = -1 (default, MINIMUM queries) or 1 (MAXIMUM queries);
 *       h.add(k, m);  h.query(x). Set type before the first add.
 *  Differs from ConvexHullTrick_Fast.cpp, which is an O(1) amortized deque but requires
 *  monotone slopes and monotone queries.
 *  Requires `ll` and C++14 (less<> transparent comparator); query asserts non-empty.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - dp[i] = min over j of (dp[j] + b[j] * a[i]) with no monotonicity
 *    (Codeforces 319C "Kalila and Dimna in the Logging Industry", CSES "Monster Game I/II").
 *  - AtCoder Educational DP Contest Z "Frog 3".
 *  - Codeforces 1083E "The Fair Nut and Rectangles".
 *  - Small-to-large merging of hulls on trees (Codeforces 932F "Escape Through Leaf").
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Rewrite the transition as (slope depending on j) * (value depending on i) + constant;
 *    terms depending only on i are added after the query.
 *  - type simply negates k and m on insert and the result on query, so one struct serves
 *    both min and max. Do not change type after lines were added.
 *  - Overflow: k * x + m and the differences inside div() must fit in long long. For
 *    doubles follow the comment in the code (inf = 1/.0, div(a, b) = a / b).
 *  - Small-to-large: iterate over the smaller container and add() each line (un-negate
 *    with type) into the larger one for O(n log^2 n) total.
 *  - The const member `inf` deletes copy assignment; make it static if you need to assign
 *    or swap containers. There is no line removal: use offline divide and conquer or a
 *    Li Chao tree (LiChaoTree.cpp) with rollback for that.
 *
 * ============================================================================
 */

struct Line {
    mutable ll k, m, p;
    bool operator<(const Line &o) const { return k < o.k; }
    bool operator<(ll x) const { return p < x; }
};
 
struct HullDynamic : multiset<Line, less<> > {
    // (for doubles, use inf = 1/.0, div(a,b) = a/b)
    const ll inf = 2e18;
    ll type = -1; //1 -> maximum, -1 -> minimum
    ll div(ll a, ll b) {
        // floored division
        return a / b - ((a ^ b) < 0 && a % b);
    }
 
    bool isect(iterator x, iterator y) {
        if (y == end()) {
            x->p = inf;
            return false;
        }
        if (x->k == y->k) x->p = x->m > y->m ? inf : -inf;
        else x->p = div(y->m - x->m, x->k - y->k);
        return x->p >= y->p;
    }
 
    void add(ll k, ll m) {
        k *= type;
        m *= type;
        auto z = insert({k, m, 0}), y = z++, x = y;
        while (isect(y, z)) z = erase(z);
        if (x != begin() && isect(--x, y)) isect(x, y = erase(y));
        while ((y = x) != begin() && (--x)->p >= y->p)
            isect(x, erase(y));
    }
 
    ll query(ll x) {
        assert(!empty());
        auto l = *lower_bound(x);
        return type * (l.k * x + l.m);
    }
};
