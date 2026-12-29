# 12. Open/close intervals and connected component DP

**Goal:** You write the three transitions with correct multipliers for a permutation-counting problem from scratch.

**Sheet:** [open_and_close_interval_trick](https://youkn0wwho.academy/topic-list/open_and_close_interval_trick), [connected_component_dp](https://youkn0wwho.academy/topic-list/connected_component_dp)  
**Read more:** [Non-trivial DP tricks](https://codeforces.com/blog/entry/47764); [Connected components DP](https://codeforces.com/blog/entry/92602)  
**In the plan:** week 6 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- You count permutations or groupings, and the cost depends on neighbours or on max - min of a group.
- Sorting the values and inserting them one by one makes the cost easy.
- n is at most a few hundred or a few thousand.

## Ideas
1. **Insert in sorted order.** When values come from small to large, each new value is larger than everything placed, so absolute values and max/min disappear.
2. **State = number of unfinished pieces.** Do not store which pieces exist, only how many (j).
3. **Open/close groups.** For groups with cost max - min, each value is alone in a group, opens one, joins an open one (j ways), or closes one (j ways).
4. **Pay for the gap.** Moving from value a[i] to a[i+1] costs `j * (a[i+1] - a[i])`, because each open group is stretched by that gap.
5. **Components in a permutation.** With j ordered components, a new element can create a component (j + 1 places), extend one at an end (2j ways), or merge two neighbours (j - 1 ways).
6. **Contribution of the new element.** Both neighbours larger: a new component, contributes -2x to the sum of |differences|. One each: 0. Both smaller: merge, contributes +2x.
7. **Fixed ends.** If the first or last position is already used, the number of places changes by one for each fixed end. Carry two flags, or handle s and t as special values.
8. **Only the final merge ends it.** Forbid states with one closed component before all elements are placed.
9. **Intervals with distinct ends and no nesting.** Sweep the coordinate and count opened and closed intervals. Without nesting, the first opened is the first closed, so closing has one way.
10. **Same cells instead of elements.** Counting sequences whose prefix sums have a given structure: place all prefix-sum values from the highest level down; each level creates or joins components.
11. **Avoid adjacent consecutive values.** Insert n in increasing order and track how many bad adjacent pairs exist, plus whether the last inserted element is in one.
12. **Interval alternative.** Some of these are also `dp[length]` with segments switched on one after another, joined by single gaps. Try the simpler recurrence first.

## Skeleton: permutations by components
```cpp
// Number of permutations of a (sorted, distinct) with sum |p[i] - p[i+1]| <= S. States: components j, open ends.
// ends = how many of the two outer ends are fixed (0..2).
long long countBySum(vector<int> a, int S, long long MOD) {
    sort(a.begin(), a.end()); int n = a.size();
    if (n == 1) return 1;
    typedef vector<long long> V; vector<vector<V>> dp(n + 2, vector<V>(3, V(S + 1, 0)));
    dp[0][0][0] = 1;
    for (int i = 0; i < n; i++) {
        vector<vector<V>> nd(n + 2, vector<V>(3, V(S + 1, 0)));
        int gap = i ? a[i] - a[i - 1] : 0;
        for (int j = 0; j <= i; j++) for (int e = 0; e <= 2; e++) for (int s = 0; s <= S; s++) {
            long long w = dp[j][e][s]; if (!w) continue;
            long long t = s + 1LL * gap * (2 * j - e); if (t > S) continue;     // each unfinished side pays the gap
            auto put = [&](int jj, int ee, long long ways) { if (jj > 0 && ee <= 2 && ways > 0) nd[jj][ee][t] = (nd[jj][ee][t] + w * ways) % MOD; };
            put(j + 1, e, j + 1 - e);                 // new component in the middle
            put(j, e, 2 * j - e);                     // extend a free side
            put(j - 1, e, j - 1);                     // merge two neighbours
            put(j + 1, e + 1, 2 - e);                 // new component fixed at an outer end
            if (j) put(j, e + 1, 2 - e);              // extend the outer component and fix that end
        }
        // one component with both ends fixed is a finished permutation: allowed only after the last element
        if (i + 1 < n) fill(nd[1][2].begin(), nd[1][2].end(), 0);
        dp.swap(nd);
    }
    long long r = 0; for (long long x : dp[1][2]) r += x;
    return r % MOD;
}
```

## Pitfalls
- Decide whether components are ordered. The multipliers 2j and j - 1 assume they are.
- Memory: keep two layers only.
- Equal values: when the elements are distinct objects, ties in sorting are harmless; when they are identical, divide by the factorials.
- Pay the gap before applying the transition of the new element.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [1515E Phoenix and Computers](https://codeforces.com/contest/1515/problem/E) (2200)
   <details><summary>Hint</summary>Idea 12. How many orders switch on a block of length k?</details>
2. [Coding Company](https://cses.fi/problemset/task/1665) (CSES)
   <details><summary>Hint</summary>Ideas 3 and 4.</details>
3. [704B Ant Man](https://codeforces.com/contest/704/problem/B) (2500)
   <details><summary>Hint</summary>Idea 7.</details>
4. [ARC 117 E - Zero-Sum Ranges 2](https://atcoder.jp/contests/arc117/tasks/arc117_e) (AtCoder)
   <details><summary>Hint</summary>Idea 10.</details>
5. [367E Sereja and Intervals](https://codeforces.com/contest/367/problem/E) (2700)
   <details><summary>Hint</summary>Idea 9. If n is large compared with m, the answer is 0.</details>

Optional: [Counting Permutations](https://cses.fi/problemset/task/1075) (CSES) (idea 11).

## Check yourself
- Derive the number of ways for each of the three transitions with no fixed ends.
- Solve "groups with sum of (max - min) <= K" on paper.
- Check your DP against all permutations for n = 5.

**Add to your library:** your own tested version as `ConnectedComponentDP.cpp`.

---
[Previous: Small-to-large and DSU on tree](11-Small-to-Large.md) | [All guides](README.md) | [Next: CDQ divide and conquer](13-CDQ.md)
