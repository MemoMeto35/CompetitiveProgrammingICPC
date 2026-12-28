/*
 * ============================================================================
 *  ALGORITHM: Fast Segmented Wheel Sieve up to 1e9 (min_25)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  sieve(N) returns a sorted vector<int> of all primes <= N, about 0.5 s for
 *  N = 1e9. Idea: a mod-30 wheel (only the 8 residues 1,7,11,13,17,19,23,29
 *  are stored, one bit each => 1 byte per 30 numbers), processed in
 *  cache-sized blocks (L = 2^15 bytes), with the pattern of the tiny primes
 *  7..Q (Q = 17) pre-stamped into a template that is copied into each block.
 *  Time O(N log log N) with a tiny constant; working memory O(sqrt(N) + L),
 *  plus the output vector. Needs <cmath>, <cassert>, <vector>, <algorithm>.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Print / count primes up to 1e8 - 1e9 (Library Checker "Enumerate
 *    Primes", SPOJ "TDPRIMES" / "TDKPRIME").
 *  - k-th prime queries for k up to ~5e7.
 *  - Prime sums or prime-gap statistics over a huge prefix.
 *  - Generating all primes up to sqrt(1e18) = 1e9 for offline precomputation.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Memory pitfall: the RESULT holds ~5.08e7 ints for N = 1e9 (~200 MB).
 *    If you only need a count / sum / every k-th prime, replace the
 *    `primes[psize++] = ...` line by your own accumulation and drop the vector.
 *  - Tune L (block bytes) to your L1/L2 cache: 1 << 15 to 1 << 18.
 *  - Q controls the pre-sieved pattern: prod = 7*11*13*17 = 17017 bytes.
 *    Q = 19 makes the template 323323 bytes (usually slower).
 *  - N must fit in int (so N <= ~2.1e9); `p * p` for p <= sqrt(N) stays in
 *    range. For a range [L, R] far from 0 use a plain segmented sieve.
 *  - Designed for large N; for N below a few thousand just use a simple
 *    sieve (SimpleSieve.cpp / LinearSieve.cpp).
 *
 * ============================================================================
 */

// credit: min_25
// takes 0.5s for n = 1e9
vector<int> sieve(const int N, const int Q = 17, const int L = 1 << 15) {
  static const int rs[] = {1, 7, 11, 13, 17, 19, 23, 29};
  struct P { 
    P(int p) : p(p) {}
    int p; int pos[8];
  };
  auto approx_prime_count = [] (const int N) -> int {
    return N > 60184 ? N / (log(N) - 1.1)
                     : max(1., N / (log(N) - 1.11)) + 1;
  };

  const int v = sqrt(N), vv = sqrt(v);
  vector<bool> isp(v + 1, true);
  for (int i = 2; i <= vv; ++i) if (isp[i]) {
    for (int j = i * i; j <= v; j += i) isp[j] = false;
  }

  const int rsize = approx_prime_count(N + 30);
  vector<int> primes = {2, 3, 5}; int psize = 3;
  primes.resize(rsize);

  vector<P> sprimes; size_t pbeg = 0;
  int prod = 1; 
  for (int p = 7; p <= v; ++p) {
    if (!isp[p]) continue;
    if (p <= Q) prod *= p, ++pbeg, primes[psize++] = p;
    auto pp = P(p); 
    for (int t = 0; t < 8; ++t) {
      int j = (p <= Q) ? p : p * p;
      while (j % 30 != rs[t]) j += p << 1;
      pp.pos[t] = j / 30;
    }
    sprimes.push_back(pp);
  }

  vector<unsigned char> pre(prod, 0xFF);
  for (size_t pi = 0; pi < pbeg; ++pi) {
    auto pp = sprimes[pi]; const int p = pp.p;
    for (int t = 0; t < 8; ++t) {
      const unsigned char m = ~(1 << t);
      for (int i = pp.pos[t]; i < prod; i += p) pre[i] &= m;
    }
  }

  const int block_size = (L + prod - 1) / prod * prod;
  vector<unsigned char> block(block_size); unsigned char* pblock = block.data();
  const int M = (N + 29) / 30;

  for (int beg = 0; beg < M; beg += block_size, pblock -= block_size) {
    int end = min(M, beg + block_size);
    for (int i = beg; i < end; i += prod) {
      copy(pre.begin(), pre.end(), pblock + i);
    }
    if (beg == 0) pblock[0] &= 0xFE;
    for (size_t pi = pbeg; pi < sprimes.size(); ++pi) {
      auto& pp = sprimes[pi];
      const int p = pp.p;
      for (int t = 0; t < 8; ++t) {
        int i = pp.pos[t]; const unsigned char m = ~(1 << t);
        for (; i < end; i += p) pblock[i] &= m;
        pp.pos[t] = i;
      }
    }
    for (int i = beg; i < end; ++i) {
      for (int m = pblock[i]; m > 0; m &= m - 1) {
        primes[psize++] = i * 30 + rs[__builtin_ctz(m)];
      }
    }
  }
  assert(psize <= rsize);
  while (psize > 0 && primes[psize - 1] > N) --psize;
  primes.resize(psize);
  return primes;
}
