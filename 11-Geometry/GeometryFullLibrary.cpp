/*
 * ============================================================================
 *  ALGORITHM: 2D Geometry Library on complex<long double> (points, lines,
 *             segments, polygons)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Floating-point 2D toolkit in the style of Lecomte's geometry handbook.
 *  pt = complex<ld>, with `#define x real()` and `#define y imag()`, EPS = 1e-7.
 *  Requires typedef long double ld. Table of contents:
 *    Basics     : sq, dot, cross, abs, sgn (EPS sign), isPrep, prep (rotate
 *                 90 degrees CCW).
 *    Transforms : translate, scale (about a centre), rotate(p, c, angle),
 *                 linearTrasform (map p->fp, q->fq, apply to r).
 *    Angles     : orient(a, b, c) = cross(b-a, c-a); angle(v, w) in [0, PI];
 *                 orientedAngle in [0, 2*PI); angleTravelled in [-PI, PI];
 *                 inAngle(a, b, c, p).
 *    struct line: v (direction), c, built from (v, c), from a*x + b*y = c, or
 *                 from two points; side, dist, sqDist, prepThrough, cmpProj,
 *                 translate, shiftLeft, proj, refl. Plus inter(l1, l2, out) and
 *                 bisector(l1, l2, interior).
 *    Segments   : inDisk, onSegment, properInter, inters (set of intersection
 *                 points), segPoint and segSeg distances.
 *    Polygons   : areaTriangle, areaPolygon (absolute), above, crossesRay,
 *                 inPolygon(poly, a, strict) by ray casting, O(n).
 *    Operators  : EPS-tolerant == and != for pt (defined after sgn).
 *  Points.cpp + Lines.cpp + Polygons.cpp are a separate templated family that
 *  also works on integers; ConvexHull.cpp is a third, standalone point type.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Side of a point relative to a line (CSES "Point Location Test").
 *  - Do two segments intersect, and where (CSES "Line Segment Intersection").
 *  - Area of a polygon (CSES "Polygon Area"), point in polygon
 *    (CSES "Point in Polygon").
 *  - Distance point-segment / segment-segment, projection and reflection.
 *  - Angle bisectors, rotations and similarity transforms of figures.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The x / y macros break any identifier named x or y after this file
 *    (struct fields, lambda parameters). Read input into X, Y and build
 *    pt{(ld)X, (ld)Y}.
 *  - line::side(p) is POSITIVE when p is to the LEFT of direction v, negative
 *    on the right; shiftLeft(d) moves the line d units to that left side.
 *  - pt == / != are EPS-tolerant (per coordinate) and are defined right after
 *    sgn(), so inters() and segPoint() use them. Keep them above any code that
 *    compares points, or exact std::complex equality is silently used instead.
 *  - onSegment uses sgn(orient(...)), i.e. an ABSOLUTE tolerance on a cross
 *    product: scale EPS with the coordinate magnitude (or normalise by the
 *    segment length) for very large or very small inputs.
 *  - bisector's assert still compares the cross product with 0 exactly.
 *  - On an exactly collinear c, orientedAngle gives 0 (same ray) or PI
 *    (opposite); angleTravelled gives -PI for the opposite ray.
 *  - inAngle treats the angle as the CCW sweep from ray AB to ray AC (it can be
 *    reflex), unlike the handbook version which always takes the small angle.
 *  - areaPolygon drops the sign; keep the raw sum to detect orientation
 *    (positive = counter-clockwise). inter() needs non-parallel lines.
 *
 * ============================================================================
 */

const ld EPS = 1e-7;
const ld PI = acos(-1);
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()
T sq(pt p){
    return p.x*p.x+p.y*p.y;
}
T dot(pt v, pt w){
    return v.x*w.x+v.y*w.y;
}
ld abs(pt p) {return sqrt(sq(p));}
T cross(pt v, pt w){
    return v.x*w.y-v.y*w.x; // criss-cross;
}
int sgn(T val){
    if(val>EPS) return 1;
    if(val<-EPS) return -1;
    return 0;
}
// EPS-tolerant comparison of points (must stay above their first use);
bool operator==(pt a, pt b) {return fabs(a.x - b.x) < EPS && fabs(a.y - b.y) < EPS;}
// bool operator<(ld a, ld b) {return a-b<-EPS;}
bool operator!=(pt a, pt b) {return !(a == b);}
bool isPrep(pt v, pt w){
    // their dot product is zero;
    return fabs(dot(v, w))<EPS;
}
pt prep(pt p){
    // rotate p by +90 degrees (counter-clockwise) around the origin;
    // (x, y) -> (-y, x);
    return {-p.y, p.x};
}
/////// transformations //////
pt translate(pt v, pt p){
    return p+v;
}
pt scale(pt c, ld factor, pt p){
    // scale point p with factor (factor) arround center c;
    return c+(p-c)*factor;
}
pt rotate(pt p, pt c, ld a){
    // rotate point p arrount center c with angel a;
    pt v = p-c;
    pt rotatee = {cos(a), sin(a)}; // (cis) from polar coordinates;
    return c+rotatee*v;
}
// where would point r be if we linearly transformed p->fp(image), q->fq(image);
pt linearTrasform(pt p, pt q, pt r, pt fp, pt fq){
    return fp + (r-p) * (fq-fp) / (q-p);
}
////// Angles ////////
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
T angleTravelled(pt a, pt b, pt c){
    ld ampli = angle(b-a, c-a);
    if(orient(a, b, c)>0) return ampli;
    else return -ampli;
}
// check if p is in angle BAC;
bool inAngle(pt a, pt b, pt c, pt p){
    T BAP = orient(a, b, p);
    T CAP = orient(a, c, p);
    T BAC = orient(a, b, c);
    if(BAC<0) swap(BAP, CAP);
    return (BAP>=0&&CAP<=0)^(BAC<0);
}
struct line{
    pt v; T c; // direction and const;
    line(pt v, T c) : v(v), c(c){}
    // from equation ax+by = c;
    line(T a, T b, T _c){
        v = {b, -a}; // direction of the line(from slope)
        c = _c;
    }
    // line from two points;
    line(pt p, pt q){
        v = q-p;
        // from line equation
        // vector form equation;
        // v*(x, y) = c;
        // (b, -a)*(x, y) = c;
        // if we cross v, with point p we get c;
        c = cross(v, p); 
    }
    // get if it is to the left(+) or right(-) of direction v, or on(0)
    // this is literally substitusting in the line equation;
    T side(pt p) {return cross(v, p)-c;} 
    ld dist(pt p) {return abs(side(p))/abs(v);}
    ld sqDist(pt p) {return side(p)*side(p)/(T)sq(v);}
    // line prepredicular and passing through p;
    // it gets p and translates it in direction of prep;
    line prepThrough(pt p){return {p, p+prep(v)};}
    // sorts the points along the line;
    bool cmpProj(pt p, pt q){
        return dot(v, p)<dot(v, q);
    }
    // this linearly shifts line in direction of t by t;
    // add to c cross of (v, t)-> you get from the line equation;
    line translate(pt t){return {v, c+cross(v, t)};}
    line shiftLeft(T dist) {return {v, c+dist*abs(v)};}
    // side of p -> returns the value of translation of vector v but passing through p;
    // The formula subtracts the orthogonal component to land p onto the line
    pt proj(pt p) {return p-prep(v)*side(p)/sq(v);}
    pt refl(pt p) {return p-prep(v)*(T)2.0*side(p)/sq(v);}
};
bool inter(line l1, line l2, pt&out){
    T d = cross(l1.v, l2.v);
    if(fabs(d)<EPS) return false;
    out = (l2.v*l1.c- l1.v*l2.c) / d; // requires floating-point coordinates
    return true;
}
line bisector(line l1, line l2, bool interior){
    assert(cross(l1.v, l2.v)!=0); // they can't be parallel;
    ld sign = interior ? 1 : -1;
    return {l2.v/abs(l2.v) + l1.v/abs(l1.v) * sign,
            l2.c/abs(l2.v) + l1.c/abs(l1.v) * sign};
}
//////////////// SEGMENTS /////////////////
bool inDisk(pt a, pt b, pt p){
    // the angle is obtuse or right;
    // from the circle properties;
    return dot(a-p, b-p)<=EPS; 
}
// point c is on segment ab;
bool onSegment(pt a, pt b, pt c){
    return sgn(orient(a, b, c)) == 0 && inDisk(a, b, c);
}
// does segment ab insersect cd in point point (out);
bool properInter(pt a, pt b, pt c, pt d, pt &out) {
    T oa = orient(c,d,a),
            ob = orient(c,d,b),
            oc = orient(a,b,c),
            od = orient(a,b,d);
// Proper intersection exists iff opposite signs
    if (sgn(oa)*sgn(ob) < 0 && sgn(oc)*sgn(od) < 0) {
        out = (a*ob - b*oa) / (ob-oa);
        return true;
    }
    return false;
}
// inters all points of intersection between ab, cd;
set<pair<ld,ld>> inters(pt a, pt b, pt c, pt d) {
    set<pair<ld,ld>> s;
    pt out;
    if(a == c || a == d){
        s.insert(make_pair(a.x, a.y));
    }
    if(b == c || b == d){
        s.insert(make_pair(b.x, b.y));
    }
    if(s.size()) return s;
 
    if (properInter(a,b,c,d,out)) return {make_pair(out.x, out.y)};
    if (onSegment(c,d,a)) s.insert(make_pair(a.x, a.y));
    if (onSegment(c,d,b)) s.insert(make_pair(b.x, b.y));
    if (onSegment(a,b,c)) s.insert(make_pair(c.x, c.y));
    if (onSegment(a,b,d)) s.insert(make_pair(d.x, d.y));
 
    return s;
}
// distance between point p and segment ab;
ld segPoint(pt a, pt b, pt p) {
    if (a != b) {
        line l(a,b);
        if (l.cmpProj(a,p) && l.cmpProj(p,b)) // if closest to projection
            return l.dist(p); // output distance to line
    }
    return min(abs(p-a), abs(p-b)); // otherwise distance to A or B
}
// distance between segment ab, cd;
ld segSeg(pt a, pt b, pt c, pt d) {
    pt dummy;
    if (properInter(a,b,c,d,dummy))
        return 0;
    return min({segPoint(a,b,c), segPoint(a,b,d),
                segPoint(c,d,a), segPoint(c,d,b)});
}
////////////////// polygons ////////////////
// are of a traingle abc using cross product;
ld areaTriangle(pt a, pt b, pt c) {
    return abs(cross(b-a, c-a)) / 2.0;
}
// get the area of polygon by sum of signed areas of triangles making this polygon;
ld areaPolygon(vector<pt> p) {
    ld area = 0.0;
    for (int i = 0, n = p.size(); i < n; i++) {
        area += cross(p[i], p[(i+1)%n]); // wrap back to 0 if i == n - 1
    }
    return abs(area) / 2.0;
}
// is point a above point b;
bool above(pt a, pt p) {
    return p.y >= a.y;
}
// check if [PQ] crosses ray from A
// checks if segment pq crosses (a) ray that extends from point (a) rightwards;
bool crossesRay(pt a, pt p, pt q) {
    return (above(a,q)- above(a,p)) * orient(a,p,q) > 0;
}
// check if point a inside polygon p;
bool inPolygon(vector<pt> p, pt a, bool strict = true) {
    int numCrossings = 0;
    for (int i = 0, n = p.size(); i < n; i++) {
        if (onSegment(p[i], p[(i+1)%n], a))
            return !strict;
        numCrossings += crossesRay(a, p[i], p[(i+1)%n]);
    }
    return numCrossings & 1; // inside if odd number of crossings
}
