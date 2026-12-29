# 16. Divide and conquer DP optimization

**Goal:** You can check whether a layered DP qualifies and code the recursion in 10 minutes.

**Sheet:** [divide_and_conquer_optimization](https://youkn0wwho.academy/topic-list/divide_and_conquer_optimization)  
**Read more:** [Divide and conquer DP](https://cp-algorithms.com/dynamic_programming/divide-and-conquer-dp.html); [USACO Guide: D&C DP](https://usaco.guide/plat/DC-DP?lang=cpp)  
**In the plan:** week 8 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- `dp[k][i] = min over j of dp[k-1][j] + cost(j, i)`, split into k groups.
- n is about 1e4-1e5, k is small, and cost(j, i) is large when the segment is long.

## Ideas
1. **Monotone argmin.** If opt(i) <= opt(i+1), compute the middle i first, then the left half searches only up to opt(mid) and the right half only from it. Each layer costs O(n log n) evaluations.
2. **Quadrangle inequality.** `cost(a,c) + cost(b,d) <= cost(a,d) + cost(b,c)` for a <= b <= c <= d implies monotone argmins. In words: crossing segments are no worse than nested ones.
3. **Test it.** For random small arrays, compute all argmins by brute force and check monotonicity. This takes 5 minutes and is safer than a rushed proof.
4. **Cost with moving pointers.** When cost(l, r) has no formula (distinct values, equal pairs, inversions), keep one global window and move its ends as in Mo's algorithm. Total movement is O(n log n) per layer.
5. **Cost in O(1).** Sums of pairs inside a block come from 2D prefix sums; weighted distances come from prefix sums of a and of i * a.
6. **Knuth's version.** For interval DP or `dp[i][j]` with opt[i][j-1] <= opt[i][j] <= opt[i+1][j], the total is O(n^2).
7. **Many trucks, one table.** When queries share the start and the number of stops, the optimal cut moves monotonically with the end, so two pointers replace the recursion.
8. **Self-dependency.** If dp[i] depends on dp[j] in the same layer, plain divide and conquer is not allowed. Use the monotone queue version (1D1D), or CDQ plus this recursion.
9. **Aliens on top.** If the answer is convex in k, a penalty per group removes the layers.
10. **Memory-limited DP.** When only the path is needed, keep the values of one row and one bit per decision; if the bits do not fit either, recompute in halves.
11. **Not only DP.** "For each row find the column of the minimum" on a totally monotone matrix is the same recursion.

## Skeleton
```cpp
// One layer: cur[i] = min over j < i (j >= 0) of prev[j] + cost(j, i). Needs monotone argmins.
template <class Cost>
void layer(const vector<long long> &prev, vector<long long> &cur, int l, int r, int optL, int optR, Cost &cost) {
    if (l > r) return;
    int m = (l + r) / 2, best = optL; long long val = LLONG_MAX;
    for (int j = optL; j <= min(m - 1, optR); j++) { long long c = prev[j] + cost(j, m); if (c < val) { val = c; best = j; } }
    cur[m] = val;
    layer(prev, cur, l, m - 1, optL, best, cost);
    layer(prev, cur, m + 1, r, best, optR, cost);
}
// dp over groups: prev = dp for k-1 groups (prev[0] = 0, others large); call layer(prev, cur, 1, n, 0, n - 1, cost)
// and set cur[0] to infinity, because k >= 1 groups need at least one element.
```

## Pitfalls
- Infinity in prev plus a cost must not overflow. Use LLONG_MAX / 4.
- For a maximum, the inequality direction flips.
- With pointer-moving costs, extend the window before you shrink it, so that it never becomes negative.
- If many prev[j] are infinite, ties can break monotonicity. Restrict j to valid states.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [Houses and Schools](https://cses.fi/problemset/task/2087) (CSES)
   <details><summary>Hint</summary>Ideas 1 and 5.</details>
2. [1101F Trucks and Cities](https://codeforces.com/contest/1101/problem/F) (2400)
   <details><summary>Hint</summary>Idea 7.</details>
3. [101E Candies and Stones](https://codeforces.com/contest/101/problem/E) (2500)
   <details><summary>Hint</summary>Idea 10.</details>

## Check yourself
- Prove the quadrangle inequality for cost = (sum of the block)^2 with non-negative values.
- Count the window movements for one layer.
- Say when CHT, divide and conquer, and Aliens each apply to the same problem.

**Add to your library:** your own tested version as `DivideAndConquerDP.cpp`.

---
[Previous: Convex hull trick and Li Chao tree](15-Convex-Hull-Trick.md) | [All guides](README.md) | [Next: Games: Grundy numbers](17-Games.md)
