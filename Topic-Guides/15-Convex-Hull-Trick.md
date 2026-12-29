# 15. Convex hull trick and Li Chao tree

**Goal:** You derive line and query form on paper in 5 minutes and pick the right structure from your own library.

**Sheet:** [cht](https://youkn0wwho.academy/topic-list/cht), [li_chao_tree](https://youkn0wwho.academy/topic-list/li_chao_tree)  
**Read more:** [CHT: geometry being useful](https://codeforces.com/blog/entry/63823); [CHT and Li Chao](https://cp-algorithms.com/geometry/convex_hull_trick.html)  
**In the plan:** week 7 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- After expanding the transition you see a product of something from j and something from i: `dp[i] = min(dp[j] + m_j * x_i + c_j) + d_i`.
- n is 1e5 or more, or there are k layers of such a DP.

## Ideas
1. **Separate the terms.** Everything with only i goes outside. Everything with only j is the intercept. The product gives slope m_j and query x_i.
2. **Expand squares.** (s_i - s_j)^2 = s_i^2 - 2 s_i s_j + s_j^2: slope -2 s_j, intercept dp[j] + s_j^2.
3. **Pick the structure.** Slopes monotone and queries monotone: deque, O(n). Only slopes monotone: binary search on the hull. Neither: Li Chao tree or a dynamic hull.
4. **Useless middle line.** Among three lines sorted by slope, the middle one is useless if the outer two meet at or before the point where the first meets the middle.
5. **Order the items first.** If the items can be sorted by the slope key (rectangles by x, cats by adjusted arrival), the monotone version applies.
6. **Lines alive for an interval.** Place each line on a segment tree over time and query all nodes on the path to the leaf: O(n log^2 n), or O(n log n) with sorted slopes and moving pointers.
7. **Segments.** A Li Chao tree also accepts a line valid only on [l, r], in O(log^2).
8. **On trees.** Each vertex keeps a Li Chao tree; merge small to large, or merge the trees.
9. **Move one element.** The gain from moving a[i] to position j is a[i] * (shift) plus a prefix sum difference: again a line in a[i] for each j, once for left moves and once for right moves.
10. **Layers.** For k groups, run the hull once for each layer. If f(k) is convex, use the Aliens trick instead.
11. **Points view.** Minimising m*x + c over (m, c) is finding the extreme point of a convex hull in a direction. It helps when the "lines" are given as points.

## Skeleton
Your library has [ConvexHullTrick.cpp](../10-DP-Optimization/ConvexHullTrick.cpp), [ConvexHullTrick_Fast.cpp](../10-DP-Optimization/ConvexHullTrick_Fast.cpp) and [LiChaoTree.cpp](../10-DP-Optimization/LiChaoTree.cpp). The dynamic hull handles any order of insertions and queries:
```cpp
struct Line { mutable long long k, m, p; bool operator<(const Line &o) const { return k < o.k; } bool operator<(long long x) const { return p < x; } };
struct LineContainer : multiset<Line, less<>> {      // maximum; insert (-k, -m) and negate for minimum
    static const long long INF = LLONG_MAX;
    long long div(long long a, long long b) { return a / b - ((a ^ b) < 0 && a % b); }
    bool isect(iterator x, iterator y) {
        if (y == end()) { x->p = INF; return false; }
        if (x->k == y->k) x->p = x->m > y->m ? INF : -INF; else x->p = div(y->m - x->m, x->k - y->k);
        return x->p >= y->p;
    }
    void add(long long k, long long m) {
        auto z = insert({k, m, 0}), y = z++, x = y;
        while (isect(y, z)) z = erase(z);
        if (x != begin() && isect(--x, y)) isect(x, y = erase(y));
        while ((y = x) != begin() && (--x)->p >= y->p) isect(x, erase(y));
    }
    long long query(long long x) { auto l = *lower_bound(x); return l.k * x + l.m; }
};
```

## Pitfalls
- The intersection test multiplies differences: 1e9 * 1e12 overflows. Use division, or `__int128`.
- Equal slopes need their own case.
- Do not query an empty structure.
- For minimum, negate both k and m, and negate the result.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [311B Cats Transport](https://codeforces.com/contest/311/problem/B) (2400)
   <details><summary>Hint</summary>Idea 5. First turn each cat into one number: the latest useful departure time.</details>
2. [91E Igloo Skyscraper](https://codeforces.com/contest/91/problem/E) (2500)
   <details><summary>Hint</summary>A query asks for the best line in an index range. Keep hulls on a segment tree (idea 3 decides how to query them).</details>
3. [678F Lena and Queries](https://codeforces.com/contest/678/problem/F) (2500)
   <details><summary>Hint</summary>Idea 6.</details>
4. [631E Product Sum](https://codeforces.com/contest/631/problem/E) (2600)
   <details><summary>Hint</summary>Idea 9.</details>

## Check yourself
- Put `dp[i] = min over j of dp[j] + (s_i - s_j - L)^2` in line form.
- Say which structure fits when queries are sorted but slopes are not.
- Explain idea 6 for lines that are inserted and deleted.

---
[Previous: Offline dynamic connectivity and parallel binary search](14-Offline-Dynamic-Connectivity.md) | [All guides](README.md) | [Next: Divide and conquer DP optimization](16-Divide-and-Conquer-DP.md)
