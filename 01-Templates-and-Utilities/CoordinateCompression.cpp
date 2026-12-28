/*
 * ============================================================================
 *  ALGORITHM: Coordinate Compression
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Replaces every value of the vector by its rank among the distinct values:
 *  smallest value -> 0, next distinct -> 1, ... Equal values get equal ranks
 *  and relative order is preserved, so huge values (up to 1e9 or 1e18) can be
 *  used as array / Fenwick / segment tree indices. Sort + unique + one
 *  lower_bound per element: O(n log n) time, O(n) memory.
 *  coordinate_compress(a) modifies a IN PLACE; results are 0-indexed ranks in
 *  [0, distinct-1]. Requires the "all(x)" macro (x.begin(), x.end()).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Counting inversions / LIS with a Fenwick tree over large values.
 *  - Mo's algorithm or frequency arrays when values are up to 1e9.
 *  - Sweep line over segment endpoints (CSES "Nested Ranges Count",
 *    union of rectangles area, CSES "Range Update Queries" style offline).
 *  - Offline queries where update values and query bounds are compressed
 *    together (CSES "Salary Queries").
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The original values are lost: keep sorted_a outside the function (make
 *    it global or return it) if you need to map a rank back to its value.
 *  - Need 1-indexed ranks for a BIT: add "+ 1" to the lower_bound result.
 *  - Offline queries: push every query bound into the same vector BEFORE
 *    compressing, otherwise bounds cannot be mapped consistently.
 *  - For interval problems where gaps matter (painting segments), also insert
 *    x + 1 (or x - 1) for each endpoint so that gaps get their own index.
 *  - Values not present: lower_bound(v) gives count of values < v and
 *    upper_bound(v) - 1 the last rank <= v.
 *  - With "#define int long long" the function works unchanged for 64-bit.
 *
 * ============================================================================
 */

void coordinate_compress(vector<int> &a) {
    int n1 = a.size();
    vector<int> sorted_a = a;
    sort(all(sorted_a));
    sorted_a.erase(unique(sorted_a.begin(),sorted_a.end()),sorted_a.end());
    for(int i =0; i<n1; ++i)
        a[i] = lower_bound(all(sorted_a), a[i])-sorted_a.begin();
}
