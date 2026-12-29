# 03. Bitmask DP and SOS DP

**Goal:** You write forward and inverse SOS from memory in 5 minutes and recognise 'x is a submask of y' conditions on sight.

**Sheet:** [bitmask_dp](https://youkn0wwho.academy/topic-list/bitmask_dp), [sos_dp](https://youkn0wwho.academy/topic-list/sos_dp)  
**Read more:** [Submask enumeration](https://cp-algorithms.com/algebra/all-submasks.html); [SOS DP tutorial](https://codeforces.com/blog/entry/45223)  
**In the plan:** week 1 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- Some dimension is at most 20-22: people, letters, columns, prime factors.
- The condition is "x AND y = 0", "x is a submask of y" or "x OR y = full".
- You need a value for every subset of a small set.

## Ideas
1. **The state is the set, not the order.** `dp[mask]` or `dp[mask][last]`. If the cost of adding an item depends only on the set already placed, drop `last`.
2. **Pay when crossing.** For linear arrangements, distance |pos_a - pos_b| equals the number of prefixes that separate a and b. Adding `cut(mask)` at each step removes the need to store positions.
3. **Submask enumeration.** `for (s = m; s; s = (s-1) & m)` over all m costs 3^n in total. That is fine up to n = 16-17.
4. **SOS DP.** Sum over all submasks in n * 2^n: handle one bit at a time. After bit i is processed, `f[m]` covers submasks that differ from m only in bits 0..i.
5. **Supersets.** The same loop with the condition flipped. It counts "how many numbers contain this mask".
6. **Inverse.** Run the loop with subtraction to go from "at least" to "exactly". This is inclusion-exclusion over subsets.
7. **AND of a chosen group equals 0.** Let c[m] be how many elements contain m. The number of non-empty groups is the sum of (-1)^popcount(m) * (2^c[m] - 1).
8. **Complement trick.** `x & y = 0` means y is a submask of ~x. Store any witness for each mask with SOS and query ~x.
9. **SOS with other merges.** The sum can be max, min, or "the two largest indices", as long as repeating an element does no harm.
10. **Greedy by bits + SOS.** To maximise `a | (b & c)`, fix a, walk bits from high to low, and keep a bit if some superset pair to the right exists.
11. **Compress before masking.** If each item has many bits but the answer is a subset of one item's bits, pick an item at random, keep only its at most 15 bits, and run SOS there.
12. **Subset convolution.** Disjoint unions in n^2 * 2^n by adding popcount as a dimension.

## Skeleton
```cpp
// f has size 2^n. Subset sums: after the call f[m] = sum of the old f[s] over all s inside m.
template <class T> void subsetSum(vector<T> &f, int n) {
    for (int i = 0; i < n; i++) for (int m = 0; m < (1 << n); m++) if (m >> i & 1) f[m] += f[m ^ (1 << i)];
}
template <class T> void subsetSumInverse(vector<T> &f, int n) {
    for (int i = 0; i < n; i++) for (int m = 0; m < (1 << n); m++) if (m >> i & 1) f[m] -= f[m ^ (1 << i)];
}
// Superset sums: f[m] = sum of the old f[s] over all s that contain m.
template <class T> void supersetSum(vector<T> &f, int n) {
    for (int i = 0; i < n; i++) for (int m = 0; m < (1 << n); m++) if (!(m >> i & 1)) f[m] += f[m ^ (1 << i)];
}
```

## Pitfalls
- The bit loop must be outside. With the mask loop outside, submasks are counted several times.
- 2^22 `long long` values take 32 MB; `dp[mask][n]` for n = 20 takes 160 MB as `long long`.
- After an inverse under a modulus, normalise negative values.
- Shifts of 31 or more need `1LL`.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [1185G1 Playlist for Polycarp (easy version)](https://codeforces.com/contest/1185/problem/G1) (2100)
   <details><summary>Hint</summary>Idea 1. What must you know about the last song?</details>
2. [1238E Keyboard Purchase](https://codeforces.com/contest/1238/problem/E) (2200)
   <details><summary>Hint</summary>Idea 2. Do not store positions.</details>
3. [1523D Love-Hate](https://codeforces.com/contest/1523/problem/D) (2400)
   <details><summary>Hint</summary>Idea 11. At least half the people agree on the answer, so what does a random person tell you?</details>
4. [1620G Subsequences Galore](https://codeforces.com/contest/1620/problem/G) (2400)
   <details><summary>Hint</summary>Idea 6. The strings are sorted: count the common subsequences of a set of strings first, then combine with signs.</details>
5. [1208F Bits And Pieces](https://codeforces.com/contest/1208/problem/F) (2600)
   <details><summary>Hint</summary>Idea 10.</details>

## Check yourself
- Write all three loops from memory in 5 minutes.
- Count pairs with x & y = 0 for a[i] < 2^20.
- Explain why SOS works with max, although max has no inverse.

**Add to your library:** your own tested version as `SOS_DP.cpp`.

---
[Previous: DFS tree, bridges and block-cut tree](02-DFS-Tree-and-Bridges.md) | [All guides](README.md) | [Next: Rerooting and subtree knapsack](04-Rerooting-and-Subtree-Knapsack.md)
