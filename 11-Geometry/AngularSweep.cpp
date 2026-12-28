/*
 * ============================================================================
 *  ALGORITHM: Angular Sweep + Binary Search (largest empty circle in a box)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  A complete solution program (has its own includes and main), not a library.
 *  Input: n m p and p points inside the rectangle [0, n] x [0, m]. It binary
 *  searches (200 iterations) the largest radius r of a circle that lies inside
 *  the rectangle and has no given point strictly inside it.
 *  check(r): an optimal circle can be pushed until it touches some point, so
 *  for each point P the centre lies on the circle of radius r around P.
 *  can(idx, r) collects the forbidden arcs of that circle as {start, length}:
 *  one arc per other point closer than 2r (half-width acos(d / 2r)) and one
 *  per wall closer than 2r, sorts them by start angle and tests whether they
 *  cover the whole [0, 2*PI) range. Any uncovered angle = feasible centre.
 *  Complexity: O(iterations * p^2 log p). Uses complex<long double> points with
 *  the macros x = real(), y = imag(); helper functions are copied from
 *  GeometryFullLibrary.cpp (sq, abs, dot, cross, orient, angle, orientedAngle).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Largest empty circle among points inside a bounding rectangle.
 *  - Maximum number of points covered by a circle of fixed radius R (sweep the
 *    entry/exit angles around each point and take the best prefix count).
 *  - Is a circle fully covered by other discs / visible from some direction
 *    (union of arcs covers 2*PI or not).
 *  - Area or perimeter of a union of circles (uncovered arcs per circle).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - "Max points in a radius-R circle": push (start, +1), (end, -1) events
 *    instead of testing coverage, and handle arcs that wrap past 2*PI by
 *    splitting them or by duplicating events shifted by 2*PI.
 *  - The main loop first tries the centre of the rectangle with radius mid
 *    (no point strictly inside): this covers circles limited only by the walls,
 *    which touch no point and are therefore never found by can().
 *  - The p == 0 case prints min(n, m) / 2 directly.
 *  - orientedAngle returns values in [0, 2*PI): 0 for a point exactly in the
 *    +x direction; regulize() then brings start angles back into range.
 *  - acosl arguments are not clamped; near-tangent cases rely on the
 *    "distance >= 2r" skip and on EPS = 1e-7.
 *  - Because of `#define x real()`, no variable may be called x or y.
 *
 * ============================================================================
 */

#define _USE_MATH_DEFINES
#include<bits/stdc++.h>
using namespace std;

#define ll            long long int
#define ld long double
const int maxN = 1e6+5;
const ld EPS = 1e-7;
const ld PI = acos(-1);
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()
ld sq(pt p){
    return p.x*p.x+p.y*p.y;
}
ld abs(pt p){
    return sqrtl(sq(p));
}
T dot(pt v, pt w){
    return v.x*w.x+v.y*w.y;
}
T cross(pt v, pt w){
    return v.x*w.y-v.y*w.x; // criss-cross;
}
T orient(pt a, pt b, pt c){
    // measures the signed area of the traingle a,b,c;
    // a is the vertex of the angle;
    // the angle from b to c;
    return cross(b-a, c-a);
}
T angle(pt v, pt w){
    // this gets the angle  between vector v and w;
    // this is from the dot product of v*w;
    // theta = acos(v*w)/(|v|*|w|);
    // clamp just makes sure that the range is between -1, 1(due to precision errors);
    T theta = dot(v, w)/abs(v)/abs(w);
    theta = max((T)-1.0, theta); // normalization for precision;
    theta = min((T)1.0, theta);
    return acos(theta);
}
T orientedAngle(pt a, pt b, pt c){
    // returns the orienged angle;
    ld ampli = angle(b-a, c-a); // this returns the small angle;
    if(orient(a, b, c)>=0) return ampli; // if they are in the correct direction (or collinear: 0 / PI);
    else return 2*PI-ampli; // the reverse direction;
}

void lol() {
    int n, m, p; cin >> n >> m >> p;
    auto readP = [&](pt&P){
        int X, Y; cin >> X >> Y;
        P = {(ld)X, (ld)Y};
    };
    vector<pt> points(p);
    for(int i =0;i<p; ++i){
        readP(points[i]);
    }
    cout << fixed << setprecision(12);
    if(!p){
        cout << min(n/2.0, m/2.0) << '\n';
        return;
    }
    auto regulize =[&](ld ang){
        if(ang>2*PI) ang-=2*PI;
        if(ang<0) ang+=2*PI;
        return ang;
    };
    auto can = [&](int idx, ld r){
        pt&pi = points[idx];
        vector<array<ld,2>> angs;
        for(int i =0; i<p; ++i){
            pt pj = points[i];
            if(i==idx||pi==pj||abs(pi-pj)>=2*r||abs(pi-pj)<EPS) continue;
            ld theta = orientedAngle(pi, pi+pt{(ld)1.0, (ld)0.0}, pj);
            theta = regulize(theta);
            ld alpha = acosl(abs(pi-pj)/2.0/r);
            angs.push_back({regulize(theta-alpha), alpha*2});
        }
        if(pi.y<=2*r){
            ld d = pi.y;
            ld a = regulize(3*PI/2.0 - acosl((d-r)/r));
            angs.push_back({a, (2*acosl((d-r)/r))});
        }
        if(m-pi.y<=2*r){
            ld d = m-pi.y;
            ld a = regulize(PI/2.0 - acosl((d-r)/r));
            angs.push_back({a, (2*acosl((d-r)/r))});
        }
        if(n-pi.x<=2*r){
            ld d = n-pi.x;
            ld a = regulize(- acosl((d-r)/r));
            angs.push_back({a, (2*acosl((d-r)/r))});
        }
        if(pi.x<=2*r){
            ld d = pi.x;
            ld a = regulize(PI - acosl((d-r)/r));
            angs.push_back({a, (2*acosl((d-r)/r))});
        }
        if(!angs.size()) return 1;
        sort(angs.begin(), angs.end());
        ld mxV = 0, WRAP = angs[0][0]+angs[0][1];
        bool isG = 0;
        for(int i = 1; i<angs.size(); ++i){
            ld st = angs[i][0], end = st+angs[i][1];
            if(!isG&&st>WRAP) mxV = st;
            if(!isG&&end>=2*PI){
                isG = 1;
                WRAP = end;
            }
            WRAP = max(WRAP, end);
        }
        if(!isG) return 1;
        if(WRAP>=2*PI) WRAP-=2*PI;
        if(WRAP>=mxV&&WRAP>=angs[0][0]) return 0;
        return 1;
    };
    auto check = [&](ld r){
        for(int i=0; i<p; ++i){
            if(can(i,r)){
                return 1;
            }
        }
        return 0;
    };
    ld l = 0, r = min(n/2.0, m/2.0);
    for(int i =0;i<200; ++i){
        ld mid = (l+r)/2;
        bool isG = 1;
        pt c = pt{(ld)n/2.0,(ld)m/2.0};
        for(int j=0;j<p;++j){
            if(abs(c-points[j])<mid) isG = 0;
        }
        if(isG||check(mid)){
            l = mid;
        }
        else r = mid;
    }
    ld res = (l+r)/2;
    cout << res << '\n';
}

int32_t main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);

    int tt = 1;
    // cin >> tt;
    while (tt--) lol();
    return 0;
}
