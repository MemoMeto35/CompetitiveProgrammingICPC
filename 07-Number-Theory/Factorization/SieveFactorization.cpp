/*
 * ============================================================================
 *  ALGORITHM: Factorization with a Smallest-Prime-Factor Sieve
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  primeSieve() fills sieve[i] = smallest prime factor of i for i < mxN
 *  (mxN = 1e7+5) in O(N log log N). getFactorisation(x) then repeatedly takes
 *  p = sieve[x], divides p out completely and records it, so each query is
 *  O(log x). It returns the DISTINCT primes of x in increasing order
 *  (exponents are discarded). Call primeSieve() once first; x must satisfy
 *  1 <= x < mxN. Same table as SimpleSieve.cpp, larger limit plus the query.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Factorizing up to 1e5 - 1e6 values <= 1e7 (GCD / LCM of arrays, coprime
 *    pairs, "is the whole array pairwise coprime").
 *  - Number of distinct prime factors, radical, square-free test.
 *  - Inclusion-exclusion over the distinct primes of x (count numbers in
 *    [1, n] coprime to x).
 *  - DSU / graph problems that connect numbers sharing a prime factor.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The outer loop stops at i*i < mxN (as in SimpleSieve.cpp): larger primes
 *    have nothing left to mark, and j = i*i stays inside 32-bit int.
 *  - To get exponents, count inside the inner while and push {x, cnt}.
 *  - number <= 1 returns an empty list.
 *  - Memory is 40 MB of ints for 1e7 (80 MB with `#define int long long`);
 *    declare the array as int32_t if memory is tight.
 *
 * ============================================================================
 */

const int mxN = 1e7+5;
int sieve[mxN];
void primeSieve(){
    for(int i=1; i<mxN; i++){
        sieve[i] = i;
    }
    for(int i=2; i*i<mxN; i++){
        if(sieve[i]==i){
            for(int j= i*i; j<mxN; j = j + i){
                if(sieve[j]==j){
                    sieve[j] = i;
                }
            }
        }
    }
}

vector<int> getFactorisation(int number){
    vector<int> factors;
    while(number>1){
        int x = sieve[number];
        while(number%x==0){
            number/=x;
        }
        factors.push_back(x);
    }
    return factors;
}
