/*
 * ============================================================================
 *  ALGORITHM: Random Number Generator (mt19937_64 seeded by clock)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Declares a global 64-bit Mersenne Twister "rng" seeded with the
 *  steady_clock time (so the seed is unpredictable and anti-hack safe), and a
 *  helper rand(l, r) returning a uniformly distributed integer in the CLOSED
 *  range [l, r]. O(1) per call. The helper is a template: both arguments must
 *  have the same integer type T.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Random bases / moduli for polynomial string hashing (anti-hack).
 *  - Treap priorities, randomized pivot, random shuffles before incremental
 *    algorithms (minimum enclosing circle, randomized incremental hull).
 *  - Zobrist / XOR hashing: assign a random 64-bit value to every element
 *    and compare XOR or sum of sets.
 *  - Stress testing: generators for random arrays, trees and graphs.
 *  - Randomized guessing (e.g. "pick a random element, it is in the answer
 *    with probability 1/2", repeat 30 times).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - rand(1, n) with n a long long fails to compile (T deduced as both int
 *    and long long): write rand(1LL, n) or rand<long long>(1, n).
 *  - Raw 64-bit value: call rng() directly. Shuffle: shuffle(all(v), rng).
 *    Never use random_shuffle or the C rand() (only 15 bits on Windows).
 *  - Random real in [0,1): uniform_real_distribution<double>(0, 1)(rng).
 *  - For reproducible debugging replace the seed with a constant (rng(42)),
 *    then restore the clock seed before submitting.
 *  - The helper is named "rand", which overloads the C library rand(); calls
 *    with two arguments pick this one. Rename it (e.g. rnd) to avoid confusion.
 *
 * ============================================================================
 */

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
template<typename T>
T rand(T l, T r){
    return uniform_int_distribution<T>(l, r)(rng);
}
