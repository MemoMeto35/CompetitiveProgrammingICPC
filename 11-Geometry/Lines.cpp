/*
 * ============================================================================
 *  ALGORITHM: Templated Lines / Segments / Rays and angular sorting (Line<F>)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Second file of the templated family; REQUIRES Points.cpp before it (uses
 *  Point<F>, * as dot, ^ as cross, abs = squared length, norm, dist, ccw).
 *  Line<F> stores a point `a` and a direction `ab` (b() = a + ab); the same
 *  struct is used as line, ray or segment depending on the function called.
 *  Contents (all O(1) unless noted):
 *    Construction : Line(a, b), Line(a, dir, false), Line(xa, ya, xb, yb),
 *                   makeLine; operator bool is false for a degenerate line.
 *    Predicates   : onLine(p, l), onSegment(p, seg).
 *    Distances    : distLine, distSegment (result type distF = floating).
 *    Constructions: projection, reflection, closest (nearest point of a
 *                   segment); the result is written to a reference argument.
 *    Intersection : intersectLines<LA, LB, RA, RB>(l, r, res), where each flag
 *                   describes one end: 0 = unbounded, 1 = closed, 2 = open
 *                   (LA, LB = start / end of l; RA, RB = of r).
 *                   intersectClosedSegments = <1,1,1,1>;
 *                   intersectSegments returns the common part as a Line and
 *                   also handles collinear overlapping segments.
 *    Angular sort : AngleCompare(origin), sortByAngle(first, last, origin),
 *                   O(n log n), exact for integer coordinates.
 *  Polygons.cpp builds on this file. GeometryFullLibrary.cpp has an unrelated
 *  `line` struct (direction + constant) on complex<ld>.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Segment-segment intersection test (CSES "Line Segment Intersection").
 *  - Distance from a point to a line / segment; mirror a point over a line.
 *  - Ray shooting against segments: intersectLines<1, 0, 1, 1>.
 *  - Sort points by polar angle around a pivot for sweeps and triangle counts.
 *  - Length of the overlap of two collinear segments.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Pick endpoint flags for the case you need: line x line <0,0,0,0>,
 *    ray x segment <1,0,1,1>, open segments <2,2,2,2> (touching not counted).
 *    intersectLines returns false for parallel lines, even if they coincide.
 *  - intersectSegments: for a single crossing point P the result is the
 *    degenerate segment res.a = P, res.ab = (0, 0); for collinear overlap it is
 *    the common sub-segment (res.ab != 0 unless they only touch).
 *  - read(line) reads two points a and b from cin (x y x y) and returns 1 on
 *    success, 0 on failed input.
 *  - Predicates are exact (== 0): use integer F for them and pass a floating
 *    F3 result type for intersection points, projections and reflections.
 *  - projection divides by abs(ab), the squared length - that is correct here.
 *  - sortByAngle puts points equal to the origin first, then the upper half
 *    (points > origin in (y, x) order), then the lower half, each CCW.
 *
 * ============================================================================
 */

template <class F>
struct Line {
  Point<F> a, ab;
  Line() : a(), ab() {}
  Line(const Point<F>& a, const Point<F>& b, bool twoPoints = true)
    : a(a), ab(twoPoints ? b - a : b) {}
  Line(const F& xa, const F& ya, const F& xb, const F& yb)
    : a(xa, ya), ab(xb - xa, yb - ya) {}

  void swap(Line& other) { using std::swap; swap(a, other.a); swap(ab, other.ab); }
  template <class F1> explicit operator Line<F1> () const {
    return Line<F1>(Point<F1>(a), Point<F1>(ab), false); }
  template <class F1> Line& operator = (const Line<F1>& other) {
    a = other.a; ab = other.ab; return *this; }

  Point<F> b() const { return a + ab; }
  operator bool () const { return ab != Point<F>(); }
};

template <class F> int read(Line<F>& line) {
  int res = (cin >> line.a >> line.ab) ? 1 : 0; // reads two points a, b
  return line.ab -= line.a, res;
}

template <class F>
inline Line<F> makeLine(const Point<F>& a, const Point<F>& b, bool twoPoints = true) {
  return Line<F>(a, b, twoPoints);
}

template <class F> void swap(Line<F>& lhs, Line<F>& rhs) { lhs.swap(rhs); }

template <class F1, class F2>
bool onLine(const Point<F1>& point, const Line<F2>& line) {
  if (!line) return point == line.a;
  return ((point - line.a) ^ line.ab) == 0;
}
template <class F1, class F2>
bool onSegment(const Point<F1>& point, const Line<F2>& seg) {
  if (!seg) return point == seg.a;
  auto vecta = seg.a - point, vectb = seg.b() - point;
  return (vecta ^ vectb) == 0 && (vecta * vectb) <= 0;
}
template <class F1, class F2> using distF = decltype(sqrt(F1() + F2()));

template <class F1, class F2>
distF<F1, F2> distLine(const Point<F1>& point, const Line<F2>& line) {
  if (!line) return dist(point, line.a);
  return abs((point - line.a) ^ line.ab) / norm(line.ab);
}
template <class F1, class F2>
distF<F1, F2> distSegment(const Point<F1>& point, const Line<F2>& seg) {
  if (((point - seg.a) * seg.ab) <= 0) return dist(point, seg.a);
  if (((point - seg.b()) * seg.ab) >= 0) return dist(point, seg.b());
  return distLine(point, seg);
}
template <class F1, class F2, class F3>
void projection(const Point<F1>& point, const Line<F2>& line, Point<F3>& res) {
  res = line.a;
  if (line) res += line.ab * static_cast<F3>((point - line.a) * line.ab) / abs(line.ab);
}

template <class F1, class F2, class F3>
void reflection(const Point<F1>& point, const Line<F2>& line, Point<F3>& res) {
  projection(point, line, res);
  res = 2 * res - point;
}
template <class F1, class F2, class F3>
void closest(const Point<F1>& point, const Line<F2>& seg, Point<F3>& res) {
  if (((point - seg.a) * seg.ab) <= 0) res = seg.a;
  else if (((point - seg.b()) * seg.ab) >= 0) res = seg.b();
  else projection(point, seg, res);
}
template <int TYPE> struct EndpointChecker {};
template <> struct EndpointChecker<0> {  // no endpoint (ray)
  template <class F> bool operator ()(const F& a, const F& b) const { return true; }};
template <> struct EndpointChecker<1> {  // closed endpoint
  template <class F> bool operator ()(const F& a, const F& b) const { return a <= b; }};
template <> struct EndpointChecker<2> {  // open endpoint
  template <class F> bool operator ()(const F& a, const F& b) const { return a < b; }};

template <int LA, int LB, int RA, int RB, class F1, class F2, class F3>
bool intersectLines(const Line<F1>& lhs, const Line<F2>& rhs, Point<F3>& res) {
  assert(lhs && rhs);
  auto s = lhs.ab ^ rhs.ab;
  if (s == 0) return false;
  auto ls = (rhs.a - lhs.a) ^ rhs.ab;
  auto rs = (rhs.a - lhs.a) ^ lhs.ab;
  if (s < 0) s = -s, ls = -ls, rs = -rs;
  bool intersect =
    EndpointChecker<LA>()(decltype(ls)(0), ls) && EndpointChecker<LB>()(ls, s) &&
    EndpointChecker<RA>()(decltype(rs)(0), rs) && EndpointChecker<RB>()(rs, s);
  if (intersect) res = lhs.a + lhs.ab * static_cast<F3>(ls) / s;
  return intersect;
}

template <class F1, class F2, class F3>
bool intersectClosedSegments(const Line<F1>& lhs, const Line<F2>& rhs, Point<F3>& res) {
  return intersectLines<1, 1, 1, 1>(lhs, rhs, res);
}
template <class F1, class F2, class F3>
bool intersectSegments(const Line<F1>& lhs, const Line<F2>& rhs, Line<F3>& res) {
  auto s = lhs.ab ^ rhs.ab;
  auto ls = (rhs.a - lhs.a) ^ rhs.ab;
  if (s == 0) {
    if (ls != 0) return false;
    auto lhsa = lhs.a, lhsb = lhs.b();
    auto rhsa = rhs.a, rhsb = rhs.b();
    if (lhsa > lhsb) swap(lhsa, lhsb);
    if (rhsa > rhsb) swap(rhsa, rhsb);
    res = Line<F3>(Point<F3>(max(lhsa, rhsa)), Point<F3>(min(lhsb, rhsb)));
    return res.ab >= Point<F3>();
  }
  auto rs = (rhs.a - lhs.a) ^ lhs.ab;
  if (s < 0) s = -s, ls = -ls, rs = -rs;
  bool intersect = 0 <= ls && ls <= s && 0 <= rs && rs <= s;
  if (intersect)
    res = Line<F3>(Point<F3>(lhs.a + lhs.ab * static_cast<F3>(ls) / s), Point<F3>(), false);
  return intersect;
}
template <class F>
struct AngleCompare {
  const Point<F> origin;
  const bool zero;

  AngleCompare(const Point<F>& origin = Point<F>())
    : origin(origin), zero(origin == Point<F>()) {}

  template <class F1, class F2>
  bool operator () (const Point<F1>& lhs, const Point<F2>& rhs) const {
    return zero ? ccw(lhs, rhs) < 0 : ccw(lhs, rhs, origin) < 0;
  }
};

template <class Iterator, class F>
void sortByAngle(Iterator first, Iterator last, const Point<F>& origin) {
  first = partition(first, last, [&origin](const decltype(*first)& point) {
    return point == origin; });
  auto pivot = partition(first, last, [&origin](const decltype(*first)& point) {
    return point > origin; });
  AngleCompare<F> acmp(origin);
  sort(first, pivot, acmp);
  sort(pivot, last, acmp);
}
