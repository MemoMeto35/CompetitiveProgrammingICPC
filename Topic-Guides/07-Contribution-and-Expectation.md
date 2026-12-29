# 07. Contribution technique and expected value

**Goal:** When you see 'sum over all subsets/subarrays/permutations', your first move is the contribution of one element.

**Sheet:** [contribution_technique](https://youkn0wwho.academy/topic-list/contribution_technique), [probabilities_and_expected_values](https://youkn0wwho.academy/topic-list/probabilities_and_expected_values)  
**Read more:** [Sums and expected value, part 1](https://codeforces.com/blog/entry/62690); [Symmetry of expectations](https://codeforces.com/blog/entry/154213)  
**In the plan:** week 3 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- The statement says "sum over all subsets / subarrays / permutations / pairs".
- It asks for an expected value, or a count modulo p of something additive.

## Ideas
1. **Swap the sums.** Do not ask for the value of each configuration. Ask how many configurations count this element, pair or edge.
2. **Linearity needs no independence.** E[X + Y] = E[X] + E[Y] always. E[XY] = E[X]E[Y] only when X and Y are independent.
3. **Indicator variables.** Write the quantity as a sum of 0/1 events, then add their probabilities.
4. **Subarray counting.** Element i lies in i * (n - i + 1) subarrays (1-indexed). For "is the maximum", use the previous and next greater elements.
5. **Tree edges.** An edge with s vertices on one side is used by s * (n - s) paths. With k random marked vertices, sum over how many fall on one side.
6. **Median vertices.** For an even number k of marked vertices, the set of optimal meeting points is a path. Its expected size is 1 + sum over edges of P(k/2 on each side). For odd k it is one vertex.
7. **Bit by bit.** For XOR, AND and OR sums, treat each bit alone. For XOR over subarrays, count pairs of prefixes that differ in that bit.
8. **Symmetry of gaps.** With k special items randomly placed among m others, each of the k + 1 gaps holds m / (k + 1) others on average.
9. **Multiplicative split.** If the process acts on each prime independently and the value is multiplicative, compute the expectation for each prime power and multiply.
10. **Expected steps.** `E[v] = 1 + sum p(v, u) * E[u]`. If the state can stay where it is, move that term to the left side and divide.
11. **Tail sum.** For a non-negative integer X, E[X] = sum over t >= 1 of P(X >= t). This is useful for maxima.
12. **Powers of a count.** X^2 counts ordered pairs of events. Expand it and use linearity on pairs.

## Skeleton
```cpp
// Sum over all subarrays of (max of the subarray), by contribution of each element.
long long sumOfSubarrayMax(const vector<int> &a) {
    int n = a.size(); vector<int> L(n), R(n), st; long long res = 0;
    for (int i = 0; i < n; i++) { while (!st.empty() && a[st.back()] < a[i]) st.pop_back(); L[i] = st.empty() ? -1 : st.back(); st.push_back(i); }
    st.clear();
    for (int i = n - 1; i >= 0; i--) { while (!st.empty() && a[st.back()] <= a[i]) st.pop_back(); R[i] = st.empty() ? n : st.back(); st.push_back(i); }
    for (int i = 0; i < n; i++) res += 1LL * a[i] * (i - L[i]) * (R[i] - i);
    return res;
}
```

## Pitfalls
- Ties: use strict on one side and non-strict on the other, or equal elements are counted twice.
- An expected value modulo p needs the inverse of the total count. Make sure it is not divisible by p.
- E[max] is not the max of the expectations, and E[1/X] is not 1/E[X].

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [1612E Messages](https://codeforces.com/contest/1612/problem/E) (2000)
   <details><summary>Hint</summary>Fix the number of pinned messages. Each message then has its own independent value.</details>
2. [1525E Assimilation IV](https://codeforces.com/contest/1525/problem/E) (2100)
   <details><summary>Hint</summary>Idea 3. For one point, what is the chance that no city conquers it?</details>
3. [1097D Makoto and a Blackboard](https://codeforces.com/contest/1097/problem/D) (2200)
   <details><summary>Hint</summary>Idea 9.</details>
4. [1824B2 LuoTianyi and the Floating Islands (Hard Version)](https://codeforces.com/contest/1824/problem/B2) (2300)
   <details><summary>Hint</summary>Idea 6.</details>
5. [749E Inversions After Shuffle](https://codeforces.com/contest/749/problem/E) (2400)
   <details><summary>Hint</summary>Idea 1 on pairs. For a pair inside the shuffled part the order becomes a coin flip.</details>

## Check yourself
- Expected number of inversions of a random permutation, in one line.
- Expected number of adjacent equal pairs after shuffling a multiset.
- Why does a random marked set of odd size have exactly one optimal meeting vertex in a tree?

---
[Previous: DP optimised with data structures](06-DP-with-Data-Structures.md) | [All guides](README.md) | [Next: Inclusion-exclusion on multiples and Mobius](08-Mobius-and-Inclusion-Exclusion.md)
