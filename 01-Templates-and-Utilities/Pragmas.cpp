/*
 * ============================================================================
 *  ALGORITHM: GCC Optimization Pragmas (Ofast, unroll-loops, AVX2, popcnt)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Compiler hints that must be placed at the very top of the file, BEFORE any
 *  #include. Ofast / O3 enable aggressive optimization, unroll-loops unrolls
 *  small loops, target("avx2") lets GCC auto-vectorize simple loops over arrays
 *  (8 ints per instruction), target("popcnt") turns __builtin_popcount and
 *  bitset::count into a single hardware instruction. No algorithmic change,
 *  only a constant-factor speed-up (often 2-8x on tight array loops).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - "Intended O(n sqrt n) but mine is O(n sqrt n log n)" squeezes.
 *  - O(n^2) with n around 1e5 over plain arrays (min/sum/count loops).
 *  - bitset solutions: knapsack/subset-sum bitsets, transitive closure,
 *    counting triangles, where popcnt and avx2 matter a lot.
 *  - Heavy Mo's algorithm or sqrt-decomposition solutions near the time limit.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - If the judge gives Runtime Error / "Illegal instruction", its CPU has no
 *    AVX2: remove the avx2 line (keep popcnt, or try target("sse4.2")).
 *  - Ofast implies -ffast-math: floating point is no longer IEEE exact, NaN
 *    and inf checks may be optimized away. For geometry / precision problems
 *    use only "O3" and "unroll-loops".
 *  - The last optimize("O3") line is redundant after Ofast; harmless.
 *  - Vectorization only helps loops over contiguous arrays with no branches
 *    and no dependencies between iterations; it does nothing for pointer
 *    chasing (sets, maps, linked structures).
 *  - Some judges (and some GCC versions with bits/stdc++.h) break on
 *    target pragmas; if you get a Compilation Error, drop the target lines.
 *
 * ============================================================================
 */

#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("popcnt")
#pragma GCC target("avx2")
#pragma GCC optimize("O3")
