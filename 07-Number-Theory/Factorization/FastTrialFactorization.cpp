/*
 * ============================================================================
 *  ALGORITHM: Prime Factorization by Trial Division (6k +- 1 wheel)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  fastFactor(n) returns the prime factorization of n as a vector of
 *  {prime, exponent} pairs in increasing prime order. It strips 2 and 3, then
 *  tries only i = 6k-1 and i+2 = 6k+1 while i <= n / i; whatever is left
 *  (> 1) is one last prime with exponent 1. Time O(sqrt(n) / 3) worst case
 *  (much less when n is smooth, since n shrinks), memory O(log n).
 *  For n <= 1 it returns the dummy {{1, 1}}. Uses array<int,2>, so with
 *  `#define int long long` it works for 64-bit n.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Number of divisors: product of (e + 1); sum of divisors:
 *    product of (p^(e+1) - 1) / (p - 1).
 *  - Euler phi / Mobius of a single n from its factorization.
 *  - Generating all divisors of n by DFS over the {p, e} list.
 *  - Smallest x with n | x^k, perfect-power checks, radical of n.
 *  - Legendre-style questions: exponent of each prime of n inside m!.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The loop bound `i <= n / i` is overflow-safe and uses the SHRINKING n,
 *    so do not replace it by a precomputed sqrt of the original n.
 *  - Callers must special-case the {{1,1}} result for n <= 1 (e.g. divisor
 *    count of 1 would come out as 2 if treated as a real factor).
 *  - Many numbers <= 1e7: use SieveFactorization.cpp (O(log n) each).
 *  - n up to 1e18: use PollardRho.cpp (O(n^(1/4))).
 *  - Speed-up for many queries on n <= 1e12: loop only over primes <= 1e6
 *    from a sieve instead of all 6k +- 1 candidates.
 *
 * ============================================================================
 */

vector<array<int, 2>> fastFactor(int n){
    vector<array<int, 2>> res;
    if(n <= 1)
        return {{1, 1}};
    if(n%2==0){
        int cnt0 = 0;
        while(n%2==0){
            n/=2;
            cnt0++;
        }
        res.push_back({2, cnt0});
    }
    if(n%3==0){
        int cnt0 = 0;
        while(n%3==0){
            n/=3;
            cnt0++;
        }
        res.push_back({3, cnt0});
    }
    for(int i=5; i<=n/i; i+=6){
        if(n%i==0){
            int cnt0 = 0;
            while(n%i==0){
                n/=i;
                cnt0++;
            }
            res.push_back({i, cnt0});
        }
        if(n%(i+2)==0){
            int cnt0 = 0;
            while(n%(i+2)==0){
                n/=(i+2);
                cnt0++;
            }
            res.push_back({(i+2), cnt0});
        }
    }
    if(n>1) res.push_back({n, 1});
    return res;
}
