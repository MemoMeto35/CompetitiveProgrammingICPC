# 08. Inclusion-exclusion on multiples and Mobius

**Goal:** You move between 'gcd exactly g', 'gcd divisible by g' and a Mobius sum without hesitation.

**Sheet:** [inclusion_and_exclusion_on_multiples](https://youkn0wwho.academy/topic-list/inclusion_and_exclusion_on_multiples), [mobius_function](https://youkn0wwho.academy/topic-list/mobius_function), [principle_of_inclusion_and_exclusion](https://youkn0wwho.academy/topic-list/principle_of_inclusion_and_exclusion)  
**Read more:** [Inclusion-exclusion principle](https://cp-algorithms.com/combinatorics/inclusion-exclusion.html); [Mobius inversion](https://codeforces.com/blog/entry/53925)  
**In the plan:** week 4 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- A condition says gcd = 1, gcd = g, "coprime", "squarefree" or "at least one of these".
- Values are at most about 1e6, so a loop over all multiples is possible.

## Ideas
1. **"Divisible by g" is easy, "exactly g" is hard.** Compute F(g), the count where all elements are multiples of g. Then `f(g) = F(g) - f(2g) - f(3g) - ...`, for g from large to small.
2. **Harmonic cost.** Looping over multiples of every g costs n/1 + n/2 + ... = O(n log n).
3. **Mobius shortcut.** For gcd = 1 only: the answer is the sum of mu(d) * F(d). This comes from sum over d | n of mu(d) = [n = 1].
4. **Squarefree divisors of one number.** A number up to 1e6 has at most 7 distinct primes, so at most 128 signed divisors. This gives "how many in the set are coprime to x" with online insertion and deletion.
5. **Coprime count in a prefix.** The number of y <= m coprime to x is the sum over squarefree d | x of mu(d) * floor(m / d). Combine it with binary search to find the k-th one.
6. **Totient identity.** gcd(a, b) = sum of phi(d) over d dividing both. For groups: sum of gcd over all k-subsets = sum of phi(d) * C(cnt[d], k).
7. **Tuples for every bound.** The number of n-tuples in 1..k with gcd 1 is the sum of mu(d) * floor(k/d)^n. To get all k at once, note that floor(k/d) changes only at multiples of d, and use a difference array.
8. **Inclusion-exclusion over properties.** The number with none of the bad properties = sum over sets S of (-1)^|S| * N(S). It helps when N(S) depends only on |S|, or on lcm.
9. **Exactly k from at least k.** If G(j) = sum over sets of size j of N(S), then exactly k = sum over j >= k of (-1)^(j-k) * C(j, k) * G(j).
10. **DP that carries the sign.** When the sets have structure, run a DP whose transitions multiply by -1 instead of listing the sets.
11. **Small answer bound.** The smallest group with gcd 1 has at most 7 elements for values up to 3e5. So try each size and count with idea 1.
12. **Block the floors.** floor(n/d) takes only about 2*sqrt(n) values; with prefix sums of mu, each query costs O(sqrt n).

## Skeleton
```cpp
// cntSubsets[g] = number of non-empty subsets whose gcd is exactly g (mod p).
vector<long long> subsetsByGcd(const vector<int> &a, int MX, long long p) {
    vector<long long> c(MX + 1), f(MX + 1), pw(a.size() + 1, 1);
    for (int x : a) c[x]++;
    for (size_t i = 1; i < pw.size(); i++) pw[i] = pw[i - 1] * 2 % p;
    for (int g = MX; g >= 1; g--) {
        long long k = 0;
        for (int m = g; m <= MX; m += g) k += c[m];
        f[g] = pw[k] - 1;
        for (int m = 2 * g; m <= MX; m += g) f[g] -= f[m];
        f[g] = (f[g] % p + p) % p;
    }
    return f;
}
```
Library: [MobiusFunction.cpp](../07-Number-Theory/Multiplicative-Functions/MobiusFunction.cpp), [Phi_Precompute.cpp](../07-Number-Theory/Multiplicative-Functions/Phi_Precompute.cpp).

## Pitfalls
- Normalise after subtraction under a modulus.
- mu(d) = 0 when a square divides d. Skip those terms: it saves time and avoids wrong signs.
- In idea 1 the loop over g must go downwards.
- Counting pairs: decide whether they are ordered and whether i = j is allowed.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [920G List Of Integers](https://codeforces.com/contest/920/problem/G) (2200)
   <details><summary>Hint</summary>Idea 5 with a binary search.</details>
2. [915G Coprime Arrays](https://codeforces.com/contest/915/problem/G) (2300)
   <details><summary>Hint</summary>Idea 7.</details>
3. [2287C Cirno and the Math Problem](https://codeforces.com/contest/2287/problem/C) (2300)
   <details><summary>Hint</summary>Idea 3. Modulo 2 the signs disappear, so think about packing many lengths into one machine word.</details>
4. [645F Cowslip Collections](https://codeforces.com/contest/645/problem/F) (2500)
   <details><summary>Hint</summary>Idea 6. What changes when one number is added?</details>

## Check yourself
- Count coprime pairs in an array in O(M log M).
- Derive idea 6 from the identity sum over d | n of phi(d) = n.
- Write the "exactly k" formula and test it on n = 3.

**Add to your library:** your own tested version as `GcdExactCounting.cpp`.

---
[Previous: Contribution technique and expected value](07-Contribution-and-Expectation.md) | [All guides](README.md) | [Next: Hashing, randomness and interactive problems](09-Hashing-Randomness-Interactive.md)
