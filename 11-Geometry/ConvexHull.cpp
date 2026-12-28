/*
 * ============================================================================
 *  ALGORITHM: Convex Hull (Andrew monotone chain) with KACTL-style Point
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Self-contained integer convex hull, independent of the other geometry files.
 *  Contents:
 *    Point<T>   - x, y, + - * /, cross(p), cross(a, b) (this as origin),
 *                 dist2(), dist(), half(); operator< is an ANGULAR order
 *                 (polar angle from 0 up to 2*PI, by half-plane then cross).
 *    convexHull(pts) - with P = Point<ll>; sorts by (x, y) and returns the hull
 *                 in counter-clockwise order, collinear boundary points
 *                 removed. O(n log n). Handles n <= 1 and all-equal points.
 *    lineDist(a, b, p)    - distance from p to the line through a and b.
 *    lineDist(A, B, C, p) - distance from p to the line A*x + B*y + C = 0.
 *    convert(hull) - list of {edge vector, {start, end}} for every hull edge.
 *  Requires typedefs ll and ld. Polygons.cpp has another convexHull() for the
 *  Points.cpp point type; GeometryFullLibrary.cpp is the complex<ld> family.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Build the convex hull of a point set (CSES "Convex Hull" - note that one
 *    asks to keep collinear boundary points).
 *  - Farthest pair / diameter and width via rotating calipers on the hull.
 *  - Minimum distance from the hull to a line; is a line separating the set.
 *  - Tangent / extreme-point queries: sort the edge vectors from convert() by
 *    angle and binary search for a query direction.
 *  - Minkowski sum of convex polygons by merging edge vectors sorted by angle.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Keep collinear points: change "<= 0" to "< 0" in the while loop (then
 *    handle the all-collinear case, which would list points twice).
 *  - Do not call sort(pts) without a comparator: operator< is angular, which
 *    is why convexHull() sorts with an explicit (x, y) lambda.
 *  - Overflow: cross() multiplies coordinate differences; with ll keep
 *    |coordinates| up to about 1e9. Use __int128 or ld beyond that.
 *  - The constructor is explicit: write P(x, y), not {x, y}.
 *  - Area of the hull: sum of h[i].cross(h[i+1]) / 2 (keep it doubled to stay
 *    in integers).
 *  - The hull starts at the leftmost point, so the edge vectors from convert()
 *    are in CCW cyclic order but do not start at angle 0: rotate the list (or
 *    sort it by .first) before using lower_bound with the angular operator<.
 *
 * ============================================================================
 */

#define sz(x) (int)(x).size()
#define all(x) begin(x), end(x)

template <class T> int sgn(T x) { return (x > 0) - (x < 0); }
template<class T>
struct Point {
    typedef Point P;
    T x, y;
    explicit Point(T _x=0, T _y=0) : x(_x), y(_y) {}
    bool operator<(P p) const { 
        return half() == p.half() ? cross(p) > 0 : half() < p.half();
    }
    bool operator==(P p) const { return tie(x,y)==tie(p.x,p.y); }
    P operator+(P p) const { return P(x+p.x, y+p.y); }
    P operator-(P p) const { return P(x-p.x, y-p.y); }
    P operator*(T d) const { return P(x*d, y*d); }
    P operator/(T d) const { return P(x/d, y/d); }
    T cross(P p) const { return x*p.y - y*p.x; } // + => p on right
    T cross(P a, P b) const { return (a-*this).cross(b-*this); }
    bool half() const { return y < 0 || (y == 0 && x < 0); }
    T dist2() const { return x*x + y*y; }
    ld dist() const { return sqrt((ld)dist2()); }
    friend ostream& operator<<(ostream& os, P p) {
        return os << "(" << p.x << "," << p.y << ")"; }
};

typedef Point<ll> P;
vector<P> convexHull(vector<P> pts) {
    if (sz(pts) <= 1) return pts;
    sort(all(pts), [](P a, P b) {
        return tie(a.x,a.y) < tie(b.x,b.y);
    });
    vector<P> h(sz(pts)+1);
    int s = 0, t = 0;
    for (int it = 2; it--; s = --t, reverse(all(pts)))
        for (P p : pts) {
            while (t >= s + 2 && h[t-2].cross(h[t-1], p) <= 0) t--;
            h[t++] = p;
        }
    return {h.begin(), h.begin() + t - (t == 2 && h[0] == h[1])};
}

template<class P>
ld lineDist(const P& a, const P& b, const P& p) {
    return abs((b-a).cross(p-a)/(b-a).dist());
}

template<class P>
ld lineDist(ld A, ld B, ld C, const P& p) {
    Point<ld> a, b, pp(p.x, p.y);
    //Ax + By + C = 0
    //By = -C-Ax
    //Ax = -C-By
    if(B == 0) {
        assert(A != 0);
        a = Point<ld>(-C/A, 0);
        b = Point<ld>((-C-B)/A, 1);
    }
    else {
        a = Point<ld>(0, -C/B);
        b = Point<ld>(1, (-C-A)/B);
    }
    return lineDist(a, b, pp);
}

vector<pair<P, pair<P, P>>> convert(vector<P> hull) {
    vector<pair<P, pair<P, P>>> pts;
    for(int i = 0; i < sz(hull); i++) {
        int j = (i+1)%sz(hull);
        pts.push_back({hull[j]-hull[i], {hull[i], hull[j]}});
    }
    return pts;
}
