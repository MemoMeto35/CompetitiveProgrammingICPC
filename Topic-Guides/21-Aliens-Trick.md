# 21. Aliens trick (WQS binary search)

**Goal:** You handle ties correctly on the first try and can explain why the answer is right when the count jumps over k.

**Sheet:** [aliens_trick](https://youkn0wwho.academy/topic-list/aliens_trick)  
**Read more:** [Theory of lambda optimization](https://codeforces.com/blog/entry/98334); [N^3 to N log^2](https://codeforces.com/blog/entry/49691)  
**In the plan:** week 10 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- You must take exactly k items (or groups) and the DP has a dimension for k that is too large.
- The best value f(k) is convex (minimum) or concave (maximum) in k.

## Ideas
1. **Charge for each item.** Add a penalty lambda per item and drop k. Let g(lambda) = min over k of f(k) + lambda * k. The number of items used falls as lambda grows.
2. **Recover the answer.** Find lambda so that some optimal solution uses k items. Then f(k) = g(lambda) - lambda * k.
3. **Why convexity is needed.** Lines of slope -lambda touch only the lower convex hull of the points (k, f(k)). If f is not convex, some k is never touched.
4. **Ties.** For one lambda many counts can be optimal. Track the smallest count (or the largest) and use it consistently: "find the smallest lambda whose minimum count is <= k".
5. **Use the given k, not the found count.** The recovery formula takes k itself, even if your DP returned another count at that lambda.
6. **Integer lambda.** If all costs are integers, the slopes f(k+1) - f(k) are integers, so an integer search is enough.
7. **Convincing yourself.** Compute f by brute force for random small inputs and check f(k+1) - f(k) >= f(k) - f(k-1). Min-cost flow models are always convex in the flow amount.
8. **Regret greedy.** Choosing k non-adjacent items: take the best, then replace it by (left + right - itself) as an option to undo. This simulates the flow and needs no lambda.
9. **Spanning tree with exactly k special edges.** Add lambda to the special edges, run Kruskal, and count them. Choose tie order by "special first" or "special last".
10. **At most or exactly.** If the constraint is "at most k", first check whether lambda = 0 already uses at most k.
11. **Combine with CHT or a deque.** The inner DP without k is often `min over j of dp[j] + cost(j, i)`, so the total is O(n log n log C).
12. **Sum of convex functions.** With several independent parts, use the same lambda for all: each part takes every step whose gain is at least lambda, and binary search finds lambda.
13. **Two constraints.** Two nested penalties work when the problem is a flow; otherwise the two-dimensional function may fail.

## Skeleton
```cpp
// solve(lambda) returns {best value of (cost + lambda * count), smallest count reaching it}.
// f must be convex in the count and k must be reachable. Range [lo, hi] must contain all slopes.
template <class Solve>
long long aliensMin(int k, long long lo, long long hi, Solve solve) {
    while (lo < hi) {                                  // smallest lambda whose minimum count is <= k
        long long mid = lo + (hi - lo) / 2;
        if (solve(mid).second <= k) hi = mid; else lo = mid + 1;
    }
    return solve(lo).first - lo * k;
}
```
Inside the DP compare pairs (value, count), so that ties take the smaller count.

## Pitfalls
- Negative lambda: `(lo + hi) / 2` rounds towards zero and can loop forever. Use `lo + (hi - lo) / 2`.
- The search range must be larger than the biggest possible single change of f.
- lambda * k can overflow: 1e9 * 1e5 is fine, 1e14 * 1e5 is not.
- With doubles, compare counts carefully; prefer integers.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [958E2 Guard Duty (medium)](https://codeforces.com/contest/958/problem/E2) (2200)
   <details><summary>Hint</summary>Idea 8. Only neighbouring times can form a pair.</details>
2. [125E MST Company](https://codeforces.com/contest/125/problem/E) (2400)
   <details><summary>Hint</summary>Idea 9.</details>
3. [ABC 218 H - Red and Blue Lamps](https://atcoder.jp/contests/abc218/tasks/abc218_h) (AtCoder)
   <details><summary>Hint</summary>Ideas 1 and 7. The DP without the count is linear.</details>
4. [1661F Teleporters](https://codeforces.com/contest/1661/problem/F) (2600)
   <details><summary>Hint</summary>Idea 12.</details>
5. [1279F New Year and Handle Change](https://codeforces.com/contest/1279/problem/F) (2800)
   <details><summary>Hint</summary>Ideas 1 and 10.</details>

## Check yourself
- Draw a convex f and show the tangent for one lambda.
- Explain why idea 5 is right when the count jumps from 3 to 7 and k = 5.
- Test an "exactly k segments" DP against the O(nk) version.

**Add to your library:** your own tested version as `AliensTrick.cpp`.

---
[Previous: Suffix array and suffix automaton](20-Suffix-Structures.md) | [All guides](README.md) | [Next: Slope trick](22-Slope-Trick.md)
