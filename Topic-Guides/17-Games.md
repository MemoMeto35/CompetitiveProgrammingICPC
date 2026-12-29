# 17. Games: Grundy numbers

**Goal:** Your default for an unknown game is a 5-minute brute force that prints the pattern.

**Sheet:** [grundy_number](https://youkn0wwho.academy/topic-list/grundy_number)  
**Read more:** [Sprague-Grundy and Nim](https://cp-algorithms.com/game_theory/sprague-grundy-nim.html); [Intuition behind Grundy](https://codeforces.com/blog/entry/66040)  
**In the plan:** week 8 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- Two players alternate, both see everything, and the player without a move loses.
- The position splits into independent parts.

## Ideas
1. **Win/lose first.** A position is losing if every move leads to a winning one. For a single small game this is enough; no Grundy numbers needed.
2. **Sprague-Grundy.** g(position) = mex of g over all moves. For independent parts, XOR the values: zero means the player to move loses.
3. **Splitting moves.** If a move turns one part into two, its value is the XOR of the two new parts.
4. **Print the table.** Compute g by brute force for small sizes and look for a constant, a formula, a period, or a dependence on parity. Do this within the first 10 minutes.
5. **Periodicity.** Taking games with a few move types become periodic. Compute some hundred values, detect the period, and answer for 1e18.
6. **Staircase Nim.** If tokens only move down one step, only the odd steps count: XOR those piles.
7. **Tree version.** When all leaves have the same parity of depth, only vertices with the same parity as the leaves matter; the other moves can be mirrored.
8. **Independence by prime.** For moves of the form "divide by p^k where possible", each prime is its own game. The state is the mask of exponents present.
9. **Restricted repeats.** "Each move size only once per pile" changes the states. With s stones and all sizes unused, the value is the largest k with k(k+1)/2 <= s.
10. **Symmetry.** Copy the opponent's move in a mirrored half. Look for it when the board has a centre.
11. **Count winning first moves.** For every pile, check whether a move to `g ^ total` exists.
12. **Hidden segments.** If a move at i disables i-1 and i+1, positions form maximal segments, and the game on length L is g(L) = mex of g(a) ^ g(b) where a + b = L - 3 for an inner move and L - 2 for a move at an end.
13. **Not normal play.** If the last player loses (misere), or scores are compared, Grundy numbers do not apply directly. Use minimax or a greedy argument.

## Skeleton
```cpp
int mex(vector<int> v) { sort(v.begin(), v.end()); int m = 0; for (int x : v) if (x == m) m++; return m; }
// Grundy values for a pile where a move removes 1 and may split the rest: neighbours of the removed cell also vanish.
vector<int> segmentGame(int n) {
    vector<int> g(n + 1, 0);
    for (int len = 1; len <= n; len++) {
        vector<int> v;
        for (int i = 0; i < len; i++) v.push_back(g[max(0, i - 1)] ^ g[max(0, len - i - 2)]);
        g[len] = mex(v);
    }
    return g;
}
// Smallest (preperiod, period) that fits the computed prefix of g; it must repeat at least twice to be trusted.
pair<int,int> findPeriod(const vector<int> &g) {
    int n = g.size();
    for (int sum = 1; 2 * sum <= n; sum++) for (int per = 1; per <= sum; per++) {
        int pre = sum - per; bool ok = pre + 2 * per <= n;
        for (int i = pre; ok && i + per < n; i++) ok = g[i] == g[i + per];
        if (ok) return {pre, per};
    }
    return {-1, -1};
}
```

## Pitfalls
- XOR is valid only for independent games. If a move affects two parts, they are one game.
- Check the terminal position: "cannot move loses" against "takes the last wins".
- mex by a set is slow. For large tables use a timestamp array.
- A period seen on 30 values may be an accident. Check several hundred.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [768E Game of Stones](https://codeforces.com/contest/768/problem/E) (2100)
   <details><summary>Hint</summary>Idea 9.</details>
2. [850C Arpa and a game with Mojtaba](https://codeforces.com/contest/850/problem/C) (2200)
   <details><summary>Hint</summary>Idea 8.</details>
3. [305E Playing with String](https://codeforces.com/contest/305/problem/E) (2300)
   <details><summary>Hint</summary>Idea 12.</details>
4. [812E Sagheer and Apple Tree](https://codeforces.com/contest/812/problem/E) (2300)
   <details><summary>Hint</summary>Idea 7.</details>
5. [1312F Attack on Red Kingdom](https://codeforces.com/contest/1312/problem/F) (2500)
   <details><summary>Hint</summary>Idea 5.</details>

## Check yourself
- Compute g(0..10) for "remove 1, 3 or 4 stones".
- Explain why only odd steps matter in staircase Nim.
- Find all winning first moves for Nim piles 3, 5, 6.

---
[Previous: Divide and conquer DP optimization](16-Divide-and-Conquer-DP.md) | [All guides](README.md) | [Next: Virtual (auxiliary) tree](18-Virtual-Tree.md)
