# 13. CDQ divide and conquer

**Goal:** You recognise 3D dominance in disguise and code CDQ with a BIT in 20 minutes.

**Sheet:** [cdq_divide_and_conquer](https://youkn0wwho.academy/topic-list/cdq_divide_and_conquer)  
**Read more:** [Applications of CDQ](https://codeforces.com/blog/entry/150934)  
**In the plan:** week 6 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- You count or optimise over pairs with three conditions (i < j, x_i <= x_j, y_i <= y_j).
- Point updates and rectangle sums arrive over time and may be read offline.
- A 2D structure would be too slow or too large.

## Ideas
1. **One dimension per tool.** Sorting removes the first, the recursion the second, and a Fenwick tree the third: O(n log^2 n).
2. **Left affects right.** Split the sequence by time. Solve both halves, then add the effect of left updates on right queries. No pair is missed: it is counted at the node where the two are separated.
3. **Merge sort inside.** Keep each half sorted by x after its recursion. The cross step is then two pointers, with no extra sort.
4. **Undo, do not clear.** After the cross step, remove exactly what you added to the BIT.
5. **Rectangle = four prefix queries.** Signs +, -, -, +. For intervals one dimension often needs only two.
6. **Array updates as signed points.** Changing a[i] from u to v is "remove (i, u)" and "insert (i, v)" at that time.
7. **Two permutations.** Element with position p in A and q in B is the point (p, q). A swap in B is two deletions and two insertions.
8. **Previous occurrence.** Distinct values in l..r, or the sum of (i - prev[i]), are points (prev[i], i) with prev >= l and i <= r. Changing one element changes at most a few prev links.
9. **Mutual visibility.** For "i sees j and j sees i", sort by decreasing radius: then the smaller one seeing the larger implies the reverse. Two dimensions remain.
10. **CDQ on DP.** If dp[i] depends on dp[j] with j < i, the order is left half, cross step, right half. The right half must not be solved before the cross step.
11. **When not to use it.** If one key is bounded by a small K (such as |q_i - q_j| <= 10), loop over it with one structure per key value.

## Skeleton: count points dominated in three coordinates
```cpp
struct Pt { int t, x, y, id; };            // times t must be distinct
struct CDQ {
    vector<int> bit; vector<long long> res; vector<Pt> buf;
    CDQ(int maxY, int n) : bit(maxY + 2, 0), res(n, 0) {}
    void upd(int y, int v) { for (y++; y < (int)bit.size(); y += y & -y) bit[y] += v; }
    int get(int y) { int s = 0; for (y++; y > 0; y -= y & -y) s += bit[y]; return s; }
    // a is sorted by t. After the call res[id] = number of points with smaller t, x <= x_id, y <= y_id.
    void solve(vector<Pt> &a, int l, int r) {
        if (r - l < 2) return;
        int m = (l + r) / 2; solve(a, l, m); solve(a, m, r);
        int i = l;
        for (int j = m; j < r; j++) { while (i < m && a[i].x <= a[j].x) upd(a[i++].y, 1); res[a[j].id] += get(a[j].y); }
        while (i > l) upd(a[--i].y, -1);
        inplace_merge(a.begin() + l, a.begin() + m, a.begin() + r, [](const Pt &p, const Pt &q) { return p.x < q.x; });
    }
};
```

## Pitfalls
- Equal keys: identical points must be grouped, or the tie order must match `<=` against `<`.
- With updates and queries at the same x, updates from the left half go first.
- `inplace_merge` allocates memory; a manual buffer is faster for 1e6.
- Compress y before building the BIT.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [641E Little Artem and Time Machine](https://codeforces.com/contest/641/problem/E) (2000)
   <details><summary>Hint</summary>Each value is a separate problem. Which two dimensions remain?</details>
2. [762E Radio stations](https://codeforces.com/contest/762/problem/E) (2200)
   <details><summary>Hint</summary>Idea 11.</details>
3. [1045G AI robots](https://codeforces.com/contest/1045/problem/G) (2200)
   <details><summary>Hint</summary>Ideas 9 and 11.</details>
4. [1093E Intersection of Permutations](https://codeforces.com/contest/1093/problem/E) (2400)
   <details><summary>Hint</summary>Idea 7.</details>
5. [848C Goodbye Souvenir](https://codeforces.com/contest/848/problem/C) (2600)
   <details><summary>Hint</summary>Idea 8.</details>

## Check yourself
- Trace the recursion for 4 points and list which pairs each node counts.
- Convert "swap two elements, count common values in two ranges" into signed points.
- Explain why the DP version needs left, cross, right.

**Add to your library:** your own tested version as `CDQ.cpp`.

---
[Previous: Open/close intervals and connected component DP](12-Connected-Component-DP.md) | [All guides](README.md) | [Next: Offline dynamic connectivity and parallel binary search](14-Offline-Dynamic-Connectivity.md)
