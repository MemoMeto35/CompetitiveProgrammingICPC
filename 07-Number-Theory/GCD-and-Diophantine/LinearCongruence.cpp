/*
 * ============================================================================
 *  ALGORITHM: Linear Congruence Solver  a*x = b (mod p)  via Extended GCD
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  modularDiophantineEquation(a, b, p) returns ALL solutions x in [0, p) of
 *  a*x = b (mod p), sorted, or an empty vector if none exist. The congruence
 *  is the Diophantine equation a*x + p*y = b: with g = gcd(a, p) it is
 *  solvable iff g | b; one solution is x0 = x * (b / g) where a*x + p*y = g
 *  comes from extendedGCD (same function as ExtendedGCD.cpp, returns
 *  {x, y, g}); the g solutions are x0 + i * (p / g), i = 0..g-1, with x0
 *  reduced mod p / g. a and b may be negative or >= p (they are reduced
 *  into [0, p) first); p must be positive and need not be prime.
 *  Time O(log p + g log g). Types are `int`: use `#define int long long`
 *  for 64-bit values.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Solve a*x = b (mod m) for composite m / count its solutions (it is g
 *    or 0).
 *  - Modular inverse for a non-prime modulus (b = 1, needs g = 1).
 *  - General a*x + b*y = c: find one solution, then minimize x or count
 *    solutions in a range.
 *  - "Two runners on a circle" / frog-meeting problems (POJ 1061 style):
 *    smallest t with s1 + v1*t = s2 + v2*t (mod L).
 *  - One step of CRT merging for non-coprime moduli.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Only the smallest solution needed? It is x after the mulMod line:
 *    return it and skip the loop (g can be as large as p).
 *  - Overflow: x0 * (b / g) is computed with mulMod (binary doubling,
 *    O(log p) additions), so nothing exceeds 2 * p: any p up to half the
 *    range of the int type works. With __int128 or small p a plain
 *    product % m is faster.
 *  - The solutions x + i * (p / g) are already increasing and below p, so
 *    the final sort is only a safety net.
 *  - For a*x + b*y = c use extendedGCD(a, b) directly: x0 = x * (c / g),
 *    y0 = y * (c / g), general solution (x0 + k*b/g, y0 - k*a/g).
 *  - The y coefficient (v[1]) is computed but unused here.
 *
 * ============================================================================
 */

// Extended Euclid's Algorithm ax + by = gcd(a,b)
// bezout's Identity the pairs the solve this equations are(x+(k*b)/gcd, y-(k*a)/gcd);
vector<int> extendedGCD(int a,int b){
    if(b==0){
        //return the values of x and y 
        return {1,0,a};
    }
    vector<int> result = extendedGCD(b, a%b);
    // After recursive call is over
    int smallX = result[0];
    int smallY = result[1]; 
    int gcd  = result[2];
    int x = smallY;
    int y = smallX - (a/b)*smallY;
    return {x,y, gcd};
}

// a*b % m without overflow, a and b in [0, m);
int mulMod(int a, int b, int m){
    int res = 0;
    while(b>0){
        if(b&1) res = (res+a)%m;
        a = (a+a)%m;
        b >>= 1;
    }
    return res;
}

// Solves the equation ax = b(mod p), p > 0;
vector<int> modularDiophantineEquation(int a, int b, int p){
    vector<int> sols;
    a = (a%p+p)%p;
    b = (b%p+p)%p;
    auto v = extendedGCD(a, p);
    int g = v[2], x = v[0], y = v[1];
    if((b%g))return{};
    int m = p/g;
    x = mulMod((x%m+m)%m, (b/g)%m, m);
    for(int i =0; i<g; ++i){
        sols.push_back(x+i*m);
    }
    sort(sols.begin(), sols.end());
    return sols;
}
