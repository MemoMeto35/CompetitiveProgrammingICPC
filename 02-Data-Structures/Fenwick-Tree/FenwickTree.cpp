/*
 * ============================================================================
 *  ALGORITHM: Fenwick Tree (Binary Indexed Tree), point update / prefix sum
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Generic Fenwick<T> supporting point add and prefix / range sum in O(log n)
 *  with O(n) memory. The interface is 0-INDEXED (the code shifts by one
 *  internally): Fenwick<long long> f(n) covers positions 0..n-1;
 *  add(x, v) does a[x] += v; sum(x) returns the sum over [0, x] INCLUSIVE
 *  (sum(-1) is 0); rangeSum(l, r) returns the sum over [l, r] inclusive.
 *  init(n) resets the tree. T needs a zero default value, +=, + and -.
 *  For two dimensions see FenwickTree2D.cpp.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Dynamic range sum queries (CSES "Dynamic Range Sum Queries").
 *  - Counting inversions / number of smaller elements before each position
 *    (after coordinate compression).
 *  - Range add + point query through a difference array
 *    (CSES "Range Update Queries").
 *  - Offline queries sorted by one coordinate, BIT on the other (CSES
 *    "Distinct Values Queries", counting points in rectangles).
 *  - K-th smallest present element by binary descent (CSES "List Removals").
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Range add, point query: add(l, v); add(r + 1, -v); value at i is sum(i).
 *  - Range add, range sum: keep two trees B1, B2 and use
 *    prefix(i) = (i + 1) * sum_B1(i) - sum_B2(i).
 *  - Point assignment: add(x, newValue - oldValue), keep the raw array aside.
 *  - Prefix max / min: replace += and + by max; then only prefix queries and
 *    "increase only" updates are valid, rangeSum no longer makes sense.
 *  - K-th element / lower_bound on prefix sums: walk powers of two from high
 *    to low over the internal array a (remember it is shifted by one).
 *  - Use T = long long for sums (int overflows quickly); a modint works too.
 *  - Building from an array costs O(n log n) by n add calls; fine in practice.
 *  - add(x) with x >= n is silently ignored, x < -1 in sum is not checked.
 *
 * ============================================================================
 */

template <typename T>
struct Fenwick {
    int n;
    std::vector<T> a;
    
    Fenwick(int n_ = 0) {
        init(n_);
    }
    void init(int n_) {
        n = n_+1;
        a.assign(n, T{});
    }
    void add(int x, const T &v) {
        ++x;
        for (int i = x; i < n; i += i & -i) {
            a[i] += v;
        }
    }
    T sum(int x) {
        T ans{};
        ++x;
        for (int i = x; i > 0; i -= i & -i) {
            ans = ans + a[i];
        }
        return ans;
    }
    T rangeSum(int l, int r) { // zero indexed is fine;
        return sum(r) - sum(l-1);
    }
};
