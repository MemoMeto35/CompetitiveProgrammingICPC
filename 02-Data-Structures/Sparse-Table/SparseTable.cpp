/*
 * ============================================================================
 *  ALGORITHM: Sparse Table (static idempotent range queries in O(1))
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Preprocesses a static array so that range queries with an IDEMPOTENT,
 *  associative function (min, max, gcd, and, or) are answered in O(1).
 *  SP[j][i] holds func over the 2^j elements starting at i; a query covers
 *  [l, r] with two overlapping blocks of length 2^lg. Build O(n log n) time
 *  and memory, no updates. 0-indexed, get(l, r) is INCLUSIVE and needs l <= r.
 *  Usage: sparse<int> st(v, [](int a, int b){ return min(a, b); });
 *  The combine function is a constructor argument (std::function by default).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Static range minimum / maximum (CSES "Static Range Minimum Queries",
 *    SPOJ "RMQSQ").
 *  - LCA through Euler tour + RMQ in O(1) per query.
 *  - LCP of two suffixes: RMQ over the LCP array of a suffix array.
 *  - Range gcd / and / or combined with binary search ("longest subarray
 *    with gcd > 1", "count subarrays whose max - min <= k").
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Index of the minimum instead of its value: build over indices 0..n-1 and
 *    pass a lambda returning the index with the smaller a[] (LCA uses this).
 *  - Non-idempotent functions (sum, xor, product) give WRONG answers with the
 *    overlapping query; for them decompose [l, r] into disjoint powers of two
 *    (O(log n) per query) or use a disjoint sparse table.
 *  - Speed: std::function adds a call overhead on every query. For 1e7
 *    queries pass the lambda type explicitly, e.g.
 *    auto f = [](int a, int b){ return min(a, b); };
 *    sparse<int, decltype(f)> st(v, f);
 *  - Uses __builtin_clz on 32-bit ints, fine for n < 2^31. An EMPTY vector
 *    is undefined behaviour (clz of 0); guard n == 0 yourself.
 *  - 2D version: SP[a][b][i][j] over 2^a x 2^b blocks, query with 4 lookups.
 *  - Memory is n * log n elements: about 20 * n for n = 1e6.
 *
 * ============================================================================
 */

template <typename T, class F = function<T(const T&, const T&)>>
class sparse{
    public:
        int n;
        vector<vector<T>> SP;
        F func;
 
        sparse(const vector<T>& v , const F& f) : func(f) {
            n = v.size();
            int max_log = 32 - __builtin_clz(n);
            SP.resize(max_log);
            SP[0] = v;
            for(int j = 1; j < max_log; j ++){
                SP[j].resize(n - (1 << j) + 1);
                for(int i = 0; i + (1 << j) <= n; i ++)
                    SP[j][i] = func(SP[j - 1][i], SP[j - 1][i + (1 << (j - 1))]);
            }
        }
 
        T get(int l , int r) const{
            int lg = 31 - __builtin_clz(r - l + 1);
            return func(SP[lg][l], SP[lg][r - (1 << lg) + 1]);
        }
};
