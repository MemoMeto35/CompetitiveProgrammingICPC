/*
 * ============================================================================
 *  ALGORITHM: Ordered Set (GNU PBDS order-statistics tree)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Defines ordered_set<T>: a red-black tree from GNU policy-based data
 *  structures that behaves like std::set (insert, erase, find, lower_bound)
 *  plus two O(log n) extras:
 *    s.find_by_order(k) -> iterator to the k-th smallest element (0-indexed),
 *                          s.end() if k >= size.
 *    s.order_of_key(v)  -> number of elements strictly less than v
 *                          (v does not have to be in the set).
 *  GCC only. Include it after bits/stdc++.h. Elements are unique (less<T>).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Counting inversions online / "how many smaller elements to the left".
 *  - K-th smallest in a dynamic set, sliding window median (CSES "Sliding
 *    Window Median").
 *  - Josephus problem simulation (CSES "Josephus Problem II").
 *  - Dynamic ranking / leaderboard queries (CSES "Salary Queries").
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Multiset: store pair<value, unique id> (e.g. index or a running counter);
 *    count of values < v is order_of_key({v, -1}), count <= v is
 *    order_of_key({v, INF}). Avoid less_equal: erase/find stop working with it.
 *  - Descending order: replace less<T> with greater<T>.
 *  - Count in value range [l, r]: order_of_key(r + 1) - order_of_key(l).
 *  - Map with order statistics: replace null_type with the mapped type.
 *  - It is 3-5x slower than a Fenwick tree; if values can be compressed
 *    offline, a BIT with binary lifting does the same job faster.
 *  - Only find_by_order returns an iterator (dereference it with *, and
 *    check against s.end()); order_of_key returns an integer count.
 *
 * ============================================================================
 */

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template<class T> using ordered_set =tree<T, null_type, less<T>, rb_tree_tag,tree_order_statistics_node_update> ;
// s.find_by_order(k); returns an iterator to the k-th smallest element (0-indexed);
// s.order_of_key(val); returns the number of elements strictly less than val;
