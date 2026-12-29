# 22. Slope trick

**Goal:** You state what each heap holds after every operation and derive the update for a new cost function.

**Sheet:** [slope_trick](https://youkn0wwho.academy/topic-list/slope_trick)  
**Read more:** [Slope trick explained](https://codeforces.com/blog/entry/77298); [USACO Guide: slope trick](https://usaco.guide/adv/slope-trick?lang=cpp)  
**In the plan:** week 11 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- `dp[i][x]` is a function of a value x, and each step adds |x - a| or takes a minimum over nearby x.
- Values are up to 1e9, so x cannot be an array index.
- "Minimum cost to make the array non-decreasing" and similar problems.

## Ideas
1. **Store slopes, not values.** A convex piecewise-linear function is described by its minimum value and its breakpoints. Each breakpoint changes the slope by 1.
2. **Two heaps.** L holds breakpoints left of the minimum (max-heap), R holds those to the right (min-heap). The function is flat between top(L) and top(R).
3. **Add max(0, x - a).** The minimum grows by max(0, top(L) - a). Push a into L, pop the top of L, push it into R.
4. **Add max(0, a - x).** The mirror image: the minimum grows by max(0, a - top(R)); push a into R, pop its top, push it into L.
5. **Add |x - a|.** Do both of the above.
6. **Prefix minimum.** Replacing f(x) by the minimum over y <= x removes everything to the right: clear R.
7. **Window minimum.** g(x) = min over y in [x - b, x + a] of f(y) shifts the left part by -a and the right part by +b. Keep one lazy offset for each heap.
8. **Strictly increasing.** Replace a[i] by a[i] - i and solve the non-decreasing version.
9. **Read off the answer.** The result is the stored minimum. For the actual values, save top(L) after each step and go backwards taking minimums.
10. **Regret greedy is the same heap.** "Buy low, sell high": push the price; if it is above the smallest stored price, sell, add the difference, and push the price again as a possible undo.
11. **Weighted breakpoints.** For w * |x - a|, push a with multiplicity w as a (position, count) pair.
12. **Moving robot problems.** Between events the reachable interval grows by the time passed (idea 7), and each event adds a one-sided or two-sided penalty (ideas 3-5).
13. **Discrete alternative.** When optimal values are always input values, an O(n^2) DP over sorted values is enough for n <= 5000.

## Skeleton
```cpp
struct SlopeTrick {
    long long mn = 0, addL = 0, addR = 0;
    priority_queue<long long> L; priority_queue<long long, vector<long long>, greater<long long>> R;
    void addRight(long long a) {                 // f += max(0, x - a)
        if (!L.empty()) mn += max(0LL, L.top() + addL - a);
        L.push(a - addL); long long t = L.top() + addL; L.pop(); R.push(t - addR);
    }
    void addLeft(long long a) {                  // f += max(0, a - x)
        if (!R.empty()) mn += max(0LL, a - (R.top() + addR));
        R.push(a - addR); long long t = R.top() + addR; R.pop(); L.push(t - addL);
    }
    void addAbs(long long a) { addLeft(a); addRight(a); }
    void prefixMin() { while (!R.empty()) R.pop(); }                 // f(x) = min over y <= x
    void window(long long a, long long b) { addL -= a; addR += b; }  // f(x) = min over y in [x-b, x+a]
};
```
Non-decreasing array: for each a[i], call `prefixMin()` and then `addAbs(a[i])`; the answer is `mn`.

## Pitfalls
- Apply the operations in the order of the DP: first the move (minimum), then the new cost.
- Insert values minus the lazy offset, and read values plus the offset.
- Clearing R each step is fine: each element is removed once.
- It works only while the function stays convex. A sum of convex functions is convex; a minimum of two is not.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [13C Sequence](https://codeforces.com/contest/13/problem/C) (2200)
   <details><summary>Hint</summary>Idea 6. The small n also allows idea 13; solve it with slope trick.</details>
2. [Increasing Array II](https://cses.fi/problemset/task/2132) (CSES)
   <details><summary>Hint</summary>The same problem with a large n: ideas 5 and 6.</details>
3. [ABC 217 H - Snuketoon](https://atcoder.jp/contests/abc217/tasks/abc217_h) (AtCoder)
   <details><summary>Hint</summary>Idea 12.</details>
4. [ARC 123 D - Inc, Dec - Decomposition](https://atcoder.jp/contests/arc123/tasks/arc123_d) (AtCoder)
   <details><summary>Hint</summary>Ideas 5 and 7. Express the second sequence through the first and see how far the first may move.</details>

Optional, far above the rest: [1534G A New Beginning](https://codeforces.com/contest/1534/problem/G) (3300).

## Check yourself
- Track both heaps by hand for a = 3, 1, 2.
- Derive idea 3 by drawing the function.
- Say how the skeleton changes for non-increasing arrays.

**Add to your library:** your own tested version as `SlopeTrick.cpp`.

---
[Previous: Aliens trick (WQS binary search)](21-Aliens-Trick.md) | [All guides](README.md) | [Next: XOR basis](23-XOR-Basis.md)
