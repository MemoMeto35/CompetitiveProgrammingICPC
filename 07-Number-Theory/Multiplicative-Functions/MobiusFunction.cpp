/*
 * ============================================================================
 *  ALGORITHM: Mobius Function Sieve
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  mobius_function() fills mob[i] = mu(i) for i < N (N = 1e6):
 *  mu(n) = 0 if a square divides n, otherwise (-1)^(number of prime factors).
 *  It uses -2 as "untouched"; an index still at -2 when reached is prime.
 *  Each prime i walks its multiples j: first touch sets -1, later touches
 *  flip the sign, and if i*i divides j the entry is zeroed for good.
 *  Time O(N log log N), memory O(N). Index by the number itself (mob[n]).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Count pairs (or k-tuples) with gcd exactly 1 / exactly g:
 *    answer = sum over d of mu(d) * C(cnt[d], k), cnt[d] = #multiples of d
 *    (CSES "Counting Coprime Pairs").
 *  - Sum of gcd(i, j) / lcm(i, j) over ranges via Mobius inversion.
 *  - Count square-free numbers <= n: sum of mu(d) * floor(n / d^2).
 *  - Number of coprime lattice points / visible points in a grid.
 *  - Inclusion-exclusion over divisors in general (f = sum_{d|n} g(d)).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - mob[1] = 1 is set by hand (the loop starts at 2); every inversion
 *    formula uses that d = 1 term.
 *  - mob[0] stays -2 (meaningless); never read it.
 *  - Prefix sums of mob (Mertens function) + floor-division blocks give
 *    O(sqrt(n)) per query for sums like sum mu(d) * (n/d) * (m/d).
 *  - Linear-sieve alternative: mu[i*p] = (p divides i ? 0 : -mu[i]); see
 *    LinearSieve.cpp for the skeleton.
 *  - Identity to remember: sum_{d | n} mu(d) = [n == 1], and
 *    phi(n) = sum_{d | n} mu(d) * (n / d).
 *
 * ============================================================================
 */

const int N = 1e6;
int mob[N];
void mobius_function(){
    fill(mob, mob+N, -2);
    mob[1]=1;
    for(int i =2; i<N; ++i){
        if(mob[i]==-2){
            for(int j = i; j<N; j+=i){
                if(mob[j]==-2)mob[j]=-1;
                else if(mob[j]!=0) mob[j]*=-1;
                if((j/i)%i==0)mob[j]=0;
            }
        }
    }
}
