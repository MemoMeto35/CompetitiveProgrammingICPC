/*
 * ============================================================================
 *  ALGORITHM: Extended Euclidean Algorithm (Bezout coefficients)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  extendedGCD(a, b) returns the vector {x, y, g} with a*x + b*y = g =
 *  gcd(a, b). Recursive: solve for (b, a % b), then back-substitute
 *  x = y', y = x' - (a / b) * y'. Base case b == 0 gives {1, 0, a}.
 *  Time O(log min(a, b)). All other solutions are
 *  (x + k * b / g, y - k * a / g) for any integer k. Types are `int`
 *  (use `#define int long long` for 64-bit inputs).
 *  LinearCongruence.cpp contains this same function plus a solver for
 *  a*x = b (mod p) built on top of it.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Modular inverse when the modulus is NOT prime: x from
 *    extendedGCD(a, m), valid iff g == 1, then (x % m + m) % m.
 *  - Linear Diophantine equation a*x + b*y = c (solvable iff g | c).
 *  - Chinese Remainder Theorem, merging two congruences with
 *    non-coprime moduli.
 *  - Water-jug / "reach c using steps of +a and -b" feasibility and
 *    minimal step counts.
 *  - Counting solutions of a*x + b*y = c inside a box [x1,x2] x [y1,y2].
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - For a*x + b*y = c: scale x0 = x * (c / g), y0 = y * (c / g); then shift
 *    by k to get the smallest non-negative x: x0 mod (b / g).
 *  - Negative inputs: C++ % keeps the sign, so g may come out negative.
 *    Take absolute values first and fix the signs of x, y afterwards.
 *  - The returned |x| <= |b / g| and |y| <= |a / g|, so the coefficients do
 *    not overflow, but x * (c / g) can: reduce mod (b / g) or use __int128.
 *  - Returning a vector allocates on every level; for hot loops switch to
 *    reference parameters (int &x, int &y) or an iterative version.
 *  - a = b = 0 returns g = 0: guard before dividing by g.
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
