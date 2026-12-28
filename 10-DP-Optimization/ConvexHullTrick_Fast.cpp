/*
 * ============================================================================
 *  ALGORITHM: Monotone Convex Hull Trick (deque, O(1) amortized) with count tie-break
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Linear-time CHT for MINIMUM queries when lines are inserted with DECREASING slopes and
 *  queried at INCREASING x: useless lines are popped from the back on insert and from the
 *  front on query, so n inserts + n queries cost O(n) total.
 *  Each Line {m, b, c} carries a counter c (e.g. number of groups used); query(x) returns
 *  the pair {min value, c of that line}, and ties are broken toward the LARGER c. This is
 *  exactly what the Aliens trick (lambda / WQS optimization) needs.
 *  API: CHT h; h.clear() (also inserts the line {0, 0, 0} as the dp[0] = 0 base case);
 *       h.insert({m, b, c}); h.query(x).
 *  Differs from ConvexHullTrick.cpp (multiset, any order, O(log n)). Needs `ll`, `maxN`.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - dp[i] = min over j < i of dp[j] + (p[i] - p[j])^2 + C with sorted prefix sums
 *    (AtCoder Educational DP Contest Z "Frog 3", SPOJ "ACQUIRE", CSES "Monster Game I").
 *  - Partition into exactly k groups with Aliens trick: binary search the penalty, run
 *    this CHT, read the count from .second (IOI 2016 "Aliens", CSES "Houses and Schools").
 *  - Batch scheduling / "Commando" style quadratic cost DPs.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Maximum queries: insert (-m, -b) and negate the answer, or flip the comparisons in
 *    pop_back / pop_front. Increasing slopes with decreasing x is the mirrored case.
 *  - Call clear() before use and between tests: it resets the deque and always seeds the
 *    line {0, 0, 0}; change or remove that line if dp[0] is not 0. Without clear() the
 *    deque starts empty and query() must not be called before the first insert().
 *  - To prefer the SMALLER count on ties flip both `c` comparisons.
 *  - pop_back multiplies differences of b by differences of m: can overflow long long;
 *    cast to __int128 when |b| * |m| may exceed about 9e18.
 *  - Equal slopes are allowed (non-increasing order): insert() drops a new line with the
 *    same slope as the back and a worse intercept (or equal intercept and no larger c);
 *    a better one replaces the back.
 *  - If queries are not monotone keep the back popping and binary search the deque.
 *  - dq holds 2 * maxN lines inside the struct: declare the CHT object globally.
 *
 * ============================================================================
 */

typedef pair<ll,ll> pll;
struct Line {
    ll m, b, c;
    ll operator()(ll x){
        return m * x + b;
    }
};
struct CHT {
    Line dq[2*maxN]; // don't forget to modify the maxN
    int fptr = 0, bptr = 0;
 
    void clear(){
        dq[0] = {0, 0, 0};
        fptr = 0; bptr = 1;
    }
 
    bool pop_back(Line& L, Line& L1, Line& L2){
        ll v1 = (L.b - L2.b) * (L2.m - L1.m);
        ll v2 = (L2.m - L.m) * (L1.b - L2.b);
        return (v1 == v2 ? L.c > L1.c : v1 < v2);
    }
 
    bool pop_front(Line& L1, Line& L2, ll x){
        ll v1 = L1(x);
        ll v2 = L2(x);
        return (v1 == v2 ? L1.c < L2.c : v1 > v2);
    }
 
    void insert(Line L){
        // same slope as the back: keep only the better one (smaller b, then larger c)
        if(bptr-fptr >= 1 && dq[bptr-1].m == L.m){
            if(L.b > dq[bptr-1].b || (L.b == dq[bptr-1].b && L.c <= dq[bptr-1].c))  return;
            bptr--;
        }
        while(bptr-fptr >= 2 && pop_back(L, dq[bptr-1], dq[bptr-2]))    bptr--;
        dq[bptr++] = L;
    }
 
    pll query(ll x){
        while(bptr-fptr >= 2 && pop_front(dq[fptr], dq[fptr+1], x))     fptr++;
        return {dq[fptr](x), dq[fptr].c};
    }
};
