/*
 * ============================================================================
 *  ALGORITHM: Templated 2D Point / Vector primitives (Point<F>)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Base file of the templated geometry family: Lines.cpp and Polygons.cpp are
 *  built on top of it (include order: Points, Lines, Polygons). Point<F> works
 *  with any numeric F (int, long long, double, long double) and mixed-type
 *  expressions deduce the result type through decltype.
 *  Contents (all O(1)):
 *    Point<F>   : x, y, read(), write(), +=, -=, *=, /=, conversion casts,
 *                 stream >> and <<, makePoint(x, y).
 *    Arithmetic : unary -, +, -, scalar * and /.
 *    Products   : a * b = DOT product, a ^ b = CROSS product.
 *    ccw(l, r) = r ^ l and ccw(l, r, origin): < 0 if r is counter-clockwise
 *                 from l, 0 if collinear, > 0 if clockwise.
 *    Comparison : ==, !=, and <, >, <=, >= ordered by (y, then x).
 *    Angles     : angle(p), signed angle(l, r) via atan2(cross, dot),
 *                 rotate(p, sin, cos), rotate(p, ang), rotate(p, ang, origin),
 *                 perp(p) (+90 degrees).
 *    Distances  : abs(p) = SQUARED length, norm(p) = length, dist, dist2,
 *                 bisector(l, r) (direction vector of the angle bisector).
 *  GeometryFullLibrary.cpp is the alternative complex<ld>-based library;
 *  ConvexHull.cpp defines its own different Point - do not mix them.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Orientation test: left / right / on the line (CSES "Point Location Test").
 *  - Exact integer geometry: collinearity, turn direction, polygon area.
 *  - Sorting points by polar angle around a pivot (with Lines.cpp sortByAngle).
 *  - Rotating a figure about a point; closest / farthest pair distances.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Naming trap: here abs() is the squared length and norm() the real length,
 *    the opposite of std::complex. Use dist2 / abs to stay in integers.
 *  - Operator precedence: ^ binds weaker than ==, <, + and *. Always write
 *    ((a - b) ^ (c - b)) == 0 with the extra parentheses.
 *  - operator< sorts by y first, then x (bottom-most, then left-most). The
 *    convex hull and point-in-convex-polygon code in Polygons.cpp rely on it.
 *  - Use Point<long long> for exact predicates (coordinates up to about 1e9
 *    for cross products) and cast with Point<double>(p) only for distances.
 *  - rotate(p, s, c) takes SIN first, then COS. Passing exact sin/cos (for
 *    example 1, 0 for 90 degrees) keeps integer points exact.
 *  - For doubles there is no EPS anywhere: == and the sign tests are exact.
 *    Wrap comparisons with your own tolerance when inputs are not integers.
 *
 * ============================================================================
 */

template <class F>
struct Point {
  F x, y;
  Point() : x(0), y(0) {}
  Point(const F& x, const F& y) : x(x), y(y) {}
  void read(){cin >> x >> y;}
  void write(){cout << x << " "<< y << " ";}

  void swap(Point& other) { using std::swap; swap(x, other.x); swap(y, other.y); }
  template <class F1> explicit operator Point<F1> () const {
    return Point<F1>(static_cast<F1>(x), static_cast<F1>(y)); }
  template <class F1> Point& operator = (const Point<F1>& other) {
    x = other.x; y = other.y; return *this; }
  template <class F1> Point& operator += (const Point<F1>& other) {
    x += other.x; y += other.y; return *this; }
  template <class F1> Point& operator -= (const Point<F1>& other) {
    x -= other.x; y -= other.y; return *this; }
  template <class F1> Point& operator *= (const F1& factor) {
    x *= factor; y *= factor; return *this; }
  template <class F1> Point& operator /= (const F1& factor) {
    x /= factor; y /= factor; return *this; }
};

template <class F> istream& operator >> (istream& is, Point<F>& point) {
  return is >> point.x >> point.y; }
template <class F> ostream& operator << (ostream& os, const Point<F>& point) {
  return os << point.x << ' ' << point.y; }

template <class F> inline Point<F> makePoint(const F& x, const F& y) { return Point<F>(x, y); }
template <class F> void swap(Point<F>& lhs, Point<F>& rhs) { lhs.swap(rhs); }

#define FUNC1(name, arg, expr) \
template <class F> inline auto name(const arg) -> decltype(expr) { return expr; }
#define FUNC2(name, arg1, arg2, expr) \
template <class F1, class F2> \
inline auto name(const arg1, const arg2) -> decltype(expr) { return expr; }
#define FUNC3(name, arg1, arg2, arg3, expr) \
template <class F1, class F2, class F3> \
inline auto name(const arg1, const arg2, const arg3) -> decltype(expr) { return expr; }

FUNC1(operator -, Point<F>& point, makePoint(-point.x, -point.y))
FUNC2(operator +, Point<F1>& lhs, Point<F2>& rhs, makePoint(lhs.x + rhs.x, lhs.y + rhs.y))
FUNC2(operator -, Point<F1>& lhs, Point<F2>& rhs, makePoint(lhs.x - rhs.x, lhs.y - rhs.y))
FUNC2(operator *, F1& factor, Point<F2>& rhs, makePoint(factor * rhs.x, factor * rhs.y))
FUNC2(operator *, Point<F1>& lhs, F2& factor, makePoint(lhs.x * factor, lhs.y * factor))
FUNC2(operator /, Point<F1>& lhs, F2& factor, makePoint(lhs.x / factor, lhs.y / factor))

FUNC2(operator *, Point<F1>& lhs, Point<F2>& rhs, lhs.x * rhs.x + lhs.y * rhs.y)
FUNC2(operator ^, Point<F1>& lhs, Point<F2>& rhs, lhs.x * rhs.y - lhs.y * rhs.x)

// < 0 if rhs <- lhs counter-clockwise, 0 if collinear, > 0 if clockwise.
FUNC2(ccw, Point<F1>& lhs, Point<F2>& rhs, rhs ^ lhs)
FUNC3(ccw, Point<F1>& lhs, Point<F2>& rhs, Point<F3>& origin, ccw(lhs - origin, rhs - origin))

FUNC2(operator ==, Point<F1>& lhs, Point<F2>& rhs, lhs.x == rhs.x && lhs.y == rhs.y)
FUNC2(operator !=, Point<F1>& lhs, Point<F2>& rhs, !(lhs == rhs))

FUNC2(operator <, Point<F1>& lhs, Point<F2>& rhs,
    lhs.y < rhs.y || (lhs.y == rhs.y && lhs.x < rhs.x))
FUNC2(operator >, Point<F1>& lhs, Point<F2>& rhs, rhs < lhs)
FUNC2(operator <=, Point<F1>& lhs, Point<F2>& rhs, !(lhs > rhs))
FUNC2(operator >=, Point<F1>& lhs, Point<F2>& rhs, !(lhs < rhs))

// Angles and rotations (counter-clockwise).
FUNC1(angle, Point<F>& point, atan2(point.y, point.x))
FUNC2(angle, Point<F1>& lhs, Point<F2>& rhs, atan2(lhs ^ rhs, lhs * rhs))
FUNC3(angle, Point<F1>& lhs, Point<F2>& rhs, Point<F3>& origin,
      angle(lhs - origin, rhs - origin))
FUNC3(rotate, Point<F1>& point, F2& angleSin, F3& angleCos,
      makePoint(angleCos * point.x - angleSin * point.y,
                angleSin * point.x + angleCos * point.y))
FUNC2(rotate, Point<F1>& point, F2& angle, rotate(point, sin(angle), cos(angle)))
FUNC3(rotate, Point<F1>& point, F2& angle, Point<F3>& origin,
      origin + rotate(point - origin, angle))
FUNC1(perp, Point<F>& point, makePoint(-point.y, point.x))

// Distances.
FUNC1(abs, Point<F>& point, point * point)
FUNC1(norm, Point<F>& point, sqrt(abs(point)))
FUNC2(dist, Point<F1>& lhs, Point<F2>& rhs, norm(lhs - rhs))
FUNC2(dist2, Point<F1>& lhs, Point<F2>& rhs, abs(lhs - rhs))
FUNC2(bisector, Point<F1>& lhs, Point<F2>& rhs, lhs * norm(rhs) + rhs * norm(lhs))

#undef FUNC1
#undef FUNC2
#undef FUNC3
