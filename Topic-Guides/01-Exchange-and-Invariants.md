# 01. Exchange arguments and invariants

**Goal:** Given a new operation, you write its invariant within 10 minutes and can argue that it is also sufficient, not only necessary.

**Sheet:** [exchange_arguments](https://youkn0wwho.academy/topic-list/exchange_arguments), [invariants_and_monovariants](https://youkn0wwho.academy/topic-list/invariants_and_monovariants)  
**Read more:** [Exchange arguments (sorting with DP)](https://codeforces.com/blog/entry/63533); [Invariants and monovariants](https://codeforces.com/blog/entry/57216)  
**In the plan:** week 0 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- The answer depends on an order you may choose freely, or on which pairs go together.
- The statement gives a strange operation and asks "can A become B?" or "minimum number of operations".
- n is large, no obvious DP exists, and the rating is 1800-2400. This is where most of your missed contest problems are.

## Ideas
1. **Adjacent swap test.** Take two neighbours i, j in the order. Write the cost with i first and with j first, cancel what is equal, and what remains is the comparator. It is valid only if the comparator is transitive.
2. **Separate the variables.** If the pair cost is `min(x_i + y_j, x_j + y_i)`, the choice depends only on `x_i - y_i`. Sort by the difference, then use prefix sums.
3. **Sort, then DP.** When you also choose *which* items to take, the exchange argument fixes their order and a knapsack or LIS-style DP decides the subset.
4. **Prefix sums turn range operations into point operations.** "+1 on l..r" becomes two point changes in the difference array. "+1, -1 alternating on a subsequence" becomes +1 on some prefix sums.
5. **Difference array as a multiset.** If the operation replaces `a[i]` by `a[i-1] + a[i+1] - a[i]`, it swaps two adjacent differences. Reachability is then "same multiset, same ends".
6. **Prefix XOR for toggles.** An operation that flips neighbours often becomes a swap or a move in the prefix XOR array.
7. **Invariant hunt, in this order.** Sum, sum mod k, XOR, parity of inversions, multiset of (element, position mod k), pairs (a[i], a[n+1-i]), number of components.
8. **Monovariant.** To bound the number of steps or prove termination, find a quantity that strictly decreases: sum, inversions, or a lexicographic order.
9. **Necessary, then sufficient.** Write the obvious lower bound first. Then try to build a solution that meets it. The place where the construction fails shows you the missing condition.
10. **Extremes first.** Place the largest or smallest element, or fix the ends. The forced choice usually starts the construction.
11. **Reverse the process.** Undoing operations from the target is often deterministic when going forward is not.
12. **Small brute force.** BFS over all states for n <= 6 and print the reachable classes. This takes 10 minutes and beats 40 minutes of guessing.

## Skeleton: brute-force the reachable states
```cpp
// All states reachable from s. next(state) returns the neighbours after one operation.
template <class State, class Next>
set<State> reachable(State s, Next next) {
    set<State> seen = {s};
    queue<State> q; q.push(s);
    while (!q.empty()) {
        State u = q.front(); q.pop();
        for (const State &v : next(u)) if (seen.insert(v).second) q.push(v);
    }
    return seen;
}
```
Group all small inputs by their reachable set, then test your invariant: it must be equal inside a group and different between groups.

## Pitfalls
- A comparator with `<=`, or one that is not transitive, makes `std::sort` crash or give a wrong order.
- An invariant shows what is impossible. It does not show that everything else is possible; check with the brute force.
- Greedy that passes the samples is not a proof. After one wrong answer, write the brute force instead of patching.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [1043E Train Hard, Win Easy](https://codeforces.com/contest/1043/problem/E) (1900)
   <details><summary>Hint</summary>Idea 2. Ignore the forbidden pairs first, then subtract them.</details>
2. [1775E The Human Equation](https://codeforces.com/contest/1775/problem/E) (2100)
   <details><summary>Hint</summary>Idea 4. Look at the prefix sums: what does one operation do to them?</details>
3. [1365F Swaps Again](https://codeforces.com/contest/1365/problem/F) (2100)
   <details><summary>Hint</summary>Idea 7. Which pairs of elements always stay together, whatever you swap?</details>
4. [1110E Magic Stones](https://codeforces.com/contest/1110/problem/E) (2200)
   <details><summary>Hint</summary>Idea 5. Write the difference array before and after one operation.</details>
5. [1906B Button Pressing](https://codeforces.com/contest/1906/problem/B) (2600)
   <details><summary>Hint</summary>Idea 6. In the prefix XOR array one press is a very simple move.</details>

## Check yourself
- Derive the comparator for scheduling jobs with time t and penalty w per unit of delay.
- Explain why the operation in idea 5 preserves the multiset of differences.
- Name five invariants without looking.

---
[All guides](README.md) | [Next: DFS tree, bridges and block-cut tree](02-DFS-Tree-and-Bridges.md)
