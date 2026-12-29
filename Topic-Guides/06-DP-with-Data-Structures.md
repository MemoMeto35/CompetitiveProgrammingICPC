# 06. DP optimised with data structures

**Goal:** You can turn a correct O(n^2) DP into O(n log n) and name the exact tree operation needed.

**Sheet:** [dp_optimization_using_data_structures](https://youkn0wwho.academy/topic-list/dp_optimization_using_data_structures)  
**Read more:** [Segment trees for DP](https://codeforces.com/blog/entry/101210)  
**In the plan:** week 3 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- You have a correct O(n^2) or O(nk) DP and n is 1e5 or more.
- The transition is the min, max or sum of `dp[j]` over a range of j, a range of values, or both.

## Ideas
1. **Write the slow transition first.** Then ask three questions: which j are allowed, what is added to `dp[j]`, and which part depends on i.
2. **Range by position, value by dp.** `dp[i] = min(dp[j]) + c` over a sliding window is a monotonic deque in O(n).
3. **Index by value.** `dp[i] = max(dp[j] : a[j] < a[i]) + w` is a Fenwick tree indexed by a (compressed). LIS and its weighted versions are this.
4. **Move the DP into the tree.** Keep `dp[j] + cost(j, i)` in position j. When i increases, `cost` changes on a range of j, so do a range add and then a range max.
5. **Last occurrence.** For "number of distinct values in j+1..i", moving to i adds 1 to j in [last[a_i], i-1].
6. **Two-dimensional condition.** Sort by one coordinate, index the tree by the other. Process equal keys together or in the right order.
7. **Per-node structure.** For paths with increasing weights, each vertex keeps a map from weight to best length, with only the useful (increasing) entries stored.
8. **Few events per step.** If only O(1) flips can happen in a time interval, the DP over position becomes a sliding window minimum from both directions.
9. **Rows as states.** When each row holds intervals, assign `(dp, row)` over the interval's columns; the next row takes the range max over its own columns.
10. **Store the argmin.** Keep the index with the value so you can rebuild the solution.
11. **Divide the formula.** If the term is `(i - j) * x`, split it into `i*x - j*x`; the part with j goes in the tree.
12. **Greedy jumps.** For "minimum steps to reach everything", the best next stop is the index in range with the furthest reach: a range argmax.

## Skeleton: segment tree with range add and range max
```cpp
struct AddMax {
    int n; vector<long long> t, z;
    AddMax(int n) : n(n), t(4 * n, 0), z(4 * n, 0) {}
    void add(int l, int r, long long x) { if (l <= r) add(1, 0, n - 1, l, r, x); }
    long long get(int l, int r) { return l > r ? LLONG_MIN / 4 : get(1, 0, n - 1, l, r); }
  private:
    void add(int v, int a, int b, int l, int r, long long x) {
        if (r < a || b < l) return;
        if (l <= a && b <= r) { t[v] += x; z[v] += x; return; }
        int m = (a + b) / 2; add(2 * v, a, m, l, r, x); add(2 * v + 1, m + 1, b, l, r, x);
        t[v] = max(t[2 * v], t[2 * v + 1]) + z[v];
    }
    long long get(int v, int a, int b, int l, int r) {
        if (r < a || b < l) return LLONG_MIN / 4;
        if (l <= a && b <= r) return t[v];
        int m = (a + b) / 2; return max(get(2 * v, a, m, l, r), get(2 * v + 1, m + 1, b, l, r)) + z[v];
    }
};
```
Typical loop: for each i, insert `dp[i-1]` at position i-1, apply the range adds caused by element i, then `dp[i] = get(allowed range)`.

## Pitfalls
- Strict against non-strict comparison: with equal values, query before you insert.
- Choose -infinity so that adding to it cannot overflow or become a valid value.
- Off-by-one between `dp[i]` (first i elements) and position i in the tree. Fix the meaning once and write it in a comment.
- Resetting the tree for each layer costs O(n); that is fine for k layers but not for q queries.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [629D Babaei and Birthday Cake](https://codeforces.com/contest/629/problem/D) (2000)
   <details><summary>Hint</summary>Idea 3. Compress the volumes and think about equal ones.</details>
2. [1077F2 Pictures with Kittens (hard version)](https://codeforces.com/contest/1077/problem/F2) (2100)
   <details><summary>Hint</summary>Idea 2, once per layer.</details>
3. [960F Pathwalks](https://codeforces.com/contest/960/problem/F) (2100)
   <details><summary>Hint</summary>Idea 7.</details>
4. [1557D Ezzat and Grid](https://codeforces.com/contest/1557/problem/D) (2200)
   <details><summary>Hint</summary>Idea 9.</details>
5. [939F Cutlet](https://codeforces.com/contest/939/problem/F) (2400)
   <details><summary>Hint</summary>Idea 8. At most two flips per interval matter.</details>

## Check yourself
- Solve "split into segments, maximise the total number of distinct values" in O(nk log n).
- Turn a sliding window DP into a deque from memory.
- For any O(n^2) DP you wrote this month, name the tree operation that speeds it up.

---
[Previous: Kruskal reconstruction tree and offline MST](05-Kruskal-Reconstruction-Tree.md) | [All guides](README.md) | [Next: Contribution technique and expected value](07-Contribution-and-Expectation.md)
