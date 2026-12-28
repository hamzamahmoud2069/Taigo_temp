// Geo (prefix: Geo)
#define ld long double
// صلي على محمد
ld pie = acos(-1);
const double EPS = 1e-9;
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()
void takePoint(pt & p){
    int xx, yy; cin >> xx >> yy;
    p = {xx, yy};
}
// لو معاك نقطه ومتجه وعاوز تحسب قد اي هتتحرك عشان توصل لنقطه تانيه
struct LocalCoords {
    pt origin;  // نقطة الارتكاز (المركز)
    pt forward; // متجه خطوة واحدة للأمام
    pt left;    // متجه خطوة واحدة لليسار
    // نعطيها النقطة، ومتجه الاتجاه
    LocalCoords(pt P, pt V) {
        origin = P;
        forward = V / abs(V); // نخلي المتجه بواحد عشان نعرف نحركه
        left = {-forward.y, forward.x}; // لف 90
    }
    //  تتحرك للأمام ولليسار بتبدا من المركز
    // عاوز ترجع وري باصي سالب لقدام
    // عاوز تمشي يمين باصي سالب للشمال
    pt move(ld fwd_dist, ld left_dist) {
        return origin + (forward * fwd_dist) + (left * left_dist);
    }
};
T sq(pt p){
    return p.x * p.x + p.y * p.y;
}
//  كم يسير أحد المتجهين في اتجاه الآخر.
T dot(pt v, pt w)
{
    return v.x * w.x + v.y * w.y;
}
// قانون تاني للدوت برودكت V⋅W=∣V∣∣W∣cosθ

// معرفه الاتجاه والاشاره لو اكبر من صفر يبقي موجب عكس عقارب الساعه ولو اصغر يبقى سالب ومع عقارب الساغه
// cross(v,w) /2  بتجيب بيه مساحه متوازي الاضلاغ    &&  مساحه المثلث
T cross(pt v, pt w)
{
    return v.x * w.y - v.y * w.x;
}
int sgn(T val)
{
    if (val > EPS)
        return 1;
    if (val < -EPS)
        return -1;
    return 0;
}
// المتجهان متعامدان لو اه بترجع صح
bool isPerp(pt v, pt w)
{
    return fabs(dot(v, w)) < EPS;
}
//  لو عاوز المتجه العمودي على المتجه بتاعنا  && normal vector  && لو معاك متجه وعاوز ضلع كمان تكون مربع
pt perp(pt p)
{
    return {-p.y, p.x};
}
////////////// TRASFORMATIONS ////////////////////////
//  بتحرك النقطه حرفيا بتغير مكانها
pt translate(pt v, pt p) { return p + v; }
//  c  بتكبر او بتصغر ||| ركز لو حوالين نقطه الاصل مش بنحتاج ال
pt scale(pt c, ld factor, pt p)
{
    return c + (p - c) * factor;
}
//   لف نقطه حوالين نقطه عن طريق زاويه
pt rot(pt p, pt c, ld a)
{
    pt v = p - c;
    pt rotate = {cos(a), sin(a)};
    return c + rotate * v;
}
// معاك متجه قديم (p,q) ,متجه جديد (fp,fq) , عاوز بقي اعرف مكان r هيبقي فين
pt linearTransfo(pt p, pt q, pt r, pt fp, pt fq)
{
    return fp + (r - p) * (fq - fp) / (q - p);
}
/////////////// Angles //////////////////////////
// abs  -> بتجيب ليك طول متجه او المسافه مبين نقطتين abs(a-b) distance between two points
// norm() abs without sqrt i mean 25 in abs is 5 use it because the sqrt is slowly
// arg(p) the angle in redian
// polar(length , angle) give it length and angle and will return the point instead give it x,y
ld toangle(ld ang)
{
    return ang * 180 / pie;
}
// بتجيب اتجاه رايح يمين وشمال ولا نقطه الاصل
T orient(pt a, pt b, pt c)
{
    return cross(b - a, c - a);
}
//  زاويه مبين متجهين
T angle(pt v, pt w)
{
    return acos(clamp(dot(v, w) / abs(v) / abs(w), (T)-1.0, (T)1.0));
}

// بتحسب الزاويه من Ab to BC ولازم تعرف الاتجاه
T orientedAngle(pt a, pt b, pt c)
{
    ld ampli = angle(b - a, c - a);
    if (orient(a, b, c) > 0)
        return ampli;
    else
        return 2 * M_PI - ampli;
}
// حركه يمين او شمال و مقدارها
T angleTravelled(pt a, pt b, pt c){
    ld ampli = angle(b - a, c - a);
    if(orient(a, b, c) > 0) return ampli;
    else return -ampli;
}
// هل تقع P داخل الزاوية ∠BAC؟
bool inAngle(pt a, pt b, pt c, pt p) {
    T abp = orient(a, b, p), acp = orient(a, c, p), abc = orient(a, b, c);
    if (abc < 0) swap(abp, acp);
    return (abp >= 0 && acp <= 0) ^ (abc < 0);
}
///////////////// Lines /////////////////////////////////////////////
struct line{
    pt v; T c;
    line(pt v, T c) : v(v), c(c) {}
    // from equation ax+by = c
    line(T a, T b, T _c){
        v = {b, -a};
        c = _c;
    }
    //line from two points
    line(pt p, pt q){
        v = q - p;
        c = cross(v, p);
    }
    // لو مديك بوينت علي لاين ومديك normal vector
    // how to use line l1 =line :: fromPointAndNormal(p,v);
    static line fromPointAndNormal(pt p, pt n) {
        pt dir = perp(n);
        return line(dir, cross(dir, p));
       }
        tuple<T, T, T> getEquation() {
        T A = v.y;
        T B = -v.x;
        T C = c;
        return make_tuple(A, B, C);
    }
    // الطريقة الثانية: تمرير المتغيرات بالمرجع (إذا كنت تفضل الطريقة الكلاسيكية)
    void getEquationRef(T &A, T &B, T &C) {
        A = v.y;
        B = -v.x;
        C = c;
    }

    T side(pt p) {return cross(v,p)-c;}
    //المسافة من نقطة إلى الخط.
    ld dist(pt p) {return abs(side(p)) / abs(v);}
    // المسافه تربيع بدل المسافه
    double sqDist(pt p) {return side(p)*side(p) / (T)sq(v);}
    // خط عمودي على الخط الخالي
    line prepThrought(pt p){ return {p, p + perp(v)};}
    // Sorting points on line.   هل p قبل q علي الخط
    bool cmpProj(pt p, pt q){
        return dot(v, p) < dot(v, q);
    }
    //  تحريك الخط بدون تغير اتجاه
    line translate(pt t) {return {v, c + cross(v,t)};}
    // يحرك الخط ناحية اليسار بالنسبة لاتجاهه.
    line shiftLeft(T dist) {return {v, c + dist*abs(v)};}
    // بيحسب إسقاط نقطة على خط يعني لو عندك نقطه يجبلك النقطه الي بتعمل زايه 90 على الخط
    pt proj(pt p) {return p - perp(v)*side(p)/sq(v);}
    // تعكس النقطة حول الخط. الانعكاس
    pt refl(pt p) {return p - perp(v) * (T)2.0 * side(p)/sq(v);}
};
//  إيجاد نقطة تقاطع خطين.
bool inter(line l1, line l2, pt &out) {
    T d = cross(l1.v, l2.v);
    if (fabs(d) < EPS) return false;
    out = (l2.v*l1.c- l1.v*l2.c) / d; // requires floating-point coordinates
    return true;
}
//   Voronoi Diagram منصف الزاوية بين خطين
// لو هاوزها كده Ax+By+C=0   فهتطبع كده  -line.vy  << lin.vx << -line.c
line bisector(line l1, line l2, bool interior) {
    assert(cross(l1.v, l2.v) != 0); // l1 and l2 cannot be parallel!
    ld sign = interior ? 1 :-1;
    return {l2.v/abs(l2.v) + l1.v/abs(l1.v) * sign,
            l2.c/abs(l2.v) + l1.c/abs(l1.v) * sign};
}
//////////////////////////////////////////  SEGMENTS   //////////////////////////////////////////
//  نقطه جوه الدايره
bool inDisk(pt a, pt b, pt p) {
    return dot(a-p, b-p) <= EPS;
}
//   نقطه علي السجمنت
bool onSegment(pt a, pt b, pt c){
    return orient(a, b, c) == 0 && inDisk(a, b, c);
}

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
//  النقطتين الي بيتقاطع عندهم 2 سحمنت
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
//  لو عاوز تعرف بيتقاطع بس ولا لاه
bool intersect(pt a, pt b, pt c, pt d) {
    pt out;
    if (properInter(a, b, c, d,out))
        return true;
    if (onSegment(a, b, c))
        return true;
    if (onSegment(a, b, d))
        return true;
    if (onSegment(c, d, a))
        return true;
    if (onSegment(c, d, b))
        return true;
    return false;
}
//  المسافه مبين نقطه وسجمنت
ld segPoint(pt a, pt b, pt p) {
    if (a != b) {
        line l(a,b);
        if (l.cmpProj(a,p) && l.cmpProj(p,b)) // if closest to projection
            return l.dist(p); // output distance to line
    }
    return min(abs(p-a), abs(p-b)); // otherwise distance to A or B
}
//   المسافه مبين سجمنت و سجمنت
ld segSeg(pt a, pt b, pt c, pt d) {
    pt dummy;
    if (properInter(a,b,c,d,dummy))
        return 0;
    return min({segPoint(a,b,c), segPoint(a,b,d),
                segPoint(c,d,a), segPoint(c,d,b)});
}
//  المسافه مبين نقطه وشعاع
ld rayPoint(pt a, pt b, pt p) {
    pt d = b - a;
    if (dot(p - a, d) >= 0) {
        line l(a, b);
        return l.dist(p);
    }
    return abs(p - a);
}
// المسافة بين شعاعين
ld rayRay(pt a, pt b, pt c, pt d) {
    pt out;
    line l1(a, b), l2(c, d);

    // 1. هل يتقاطع الخطان؟
    if (inter(l1, l2, out)) {
        // 2. هل نقطة التقاطع تقع في الاتجاه الصحيح لكلا الشعاعين؟
        if (dot(out - a, b - a) >= -EPS && dot(out - c, d - c) >= -EPS) {
            return 0.0; // يتقاطعان، إذن المسافة صفر
        }
    }

    // 3. إذا لم يتقاطعا، المسافة هي الأقصر بين نقطة بداية كل شعاع والشعاع الآخر
    return min(rayPoint(a, b, c), rayPoint(c, d, a));
}

//////////////////////////////////////////  POLYGONS   //////////////////////////////////////////
bool isConvex(vector<pt> p) {
    bool hasPos=false, hasNeg=false;
    for (int i=0, n=p.size(); i<n; i++) {
        int o = orient(p[i], p[(i+1)%n], p[(i+2)%n]);
        if (o > 0) hasPos = true;
        if (o < 0) hasNeg = true;
    }
    return !(hasPos && hasNeg);
}
ld areaTriangle(pt a, pt b, pt c) {
    return abs(cross(b-a, c-a)) / 2.0;
}
ld areaPolygon(vector<pt>& p) {
    ld area = 0.0;
    for (int i = 0, n = p.size(); i < n; i++) {
        area += cross(p[i], p[(i+1)%n]); // wrap back to 0 if i == n - 1
    }
    return abs(area) / 2.0;
}
// true if P at least as high as A
bool above(pt a, pt p) {
    return p.y >= a.y;
}
// check if [PQ] crosses ray from A
bool crossesRay(pt a, pt p, pt q) {
    return (above(a,q) - above(a,p)) * orient(a,p,q) > 0;
}
// if strict, returns false when A is on the boundary
bool inPolygon(vector<pt> p, pt a, bool strict = true) {
    int numCrossings = 0;
    for (int i = 0, n = p.size(); i < n; i++) {
        if (onSegment(p[i], p[(i+1)%n], a))
            return !strict;
        numCrossings += crossesRay(a, p[i], p[(i+1)%n]);
    }
    return numCrossings & 1; // inside if odd number of crossings
}
// ***************************************************************************************************
// area of any polygn = I + b/2 - 1   I is lates points عدد النقط الداخليه  b is boundry outstide points
//  طب ازاي تحسب الboundries عندك قانون بيقولك الgcd(x2-x1,y2-y1) + 1 بيجبلك كم بويندري علي الخط يبقي تلوب علي كله وتجمع  ويبقي معاك العدد بتاع البوندري
// فانكشن تحسب الباوندري
int laticeAB(pt A, pt B){
    return gcd((long long)abs(A.x-B.x),(long long)abs(A.y-B.y))+1;
}
int calcBoundary(vector<pt> & p){
    int n = p.size(), ans = 0;
    for (int i = 0; i < n; ++i) {
        ans += laticeAB(p[i], p[(i + 1) % n]);
    }
    return ans - n;
}
    // كده تحسب الباوندري والاتس بمعلوميه النقاط بس وتحسب المساحه الاول بالفانكشن بتاعتنا
    // int n; cin >> n;
    // vector<pt> p(n);
    // for (int i = 0; i < n; ++i) takePoint(p[i]);
    // int b = calcBoundary(p);
    // int a = areaPolygon(p);
    // int i = (a - b + 2) / 2;
    // cout << i << " " << b << endl;
//////////////////////////////////////////  CIRCLES   //////////////////////////////////////////
// تحسب مركز ونصف قطر الدائرة المحيطة بمثلث (تمر برؤوسه الثلاثة)
pair<pt, T> circumCircle(pt a, pt b, pt c) {
    b = b-a, c = c-a; // consider coordinates relative to A
    assert(cross(b,c) != 0); // no circumcircle if A,B,C aligned
    return {a + perp(b*sq(c) - c*sq(b))/cross(b,c)/(T)2, abs(perp(b*sq(c) - c*sq(b))/cross(b,c)/(T)2)};
}
//   تجد نقاط التقاطع بين خط مستقيم ودائرة
int circleLine(pt o, double r, line l, pair<pt,pt> &out) {
    double h2 = r*r - l.sqDist(o);
    if (h2 >= 0) { // the line touches the circle
        pt p = l.proj(o); // point P
        pt h = l.v* (T)(sqrt(h2)/abs(l.v)); // vector parallel to l, of length h
        out = {p-h, p+h};
    }
    return 1 + sgn(h2);
}
//   circleCircle
int circleCircle(pt o1, T r1, pt o2, T r2, pair<pt,pt> &out) {
    pt d=o2-o1; T d2=sq(d);
    if (d2 == 0) {assert(r1 != r2); return 0;} // concentric circles
    T pd = (d2 + r1*r1 - r2*r2)/2; // = |O_1P| * d
    T h2 = r1*r1 - pd*pd/d2; // = hˆ2
    if (h2 >= 0) {
        pt p = o1 + d*pd/d2, h = perp(d)*sqrt(h2/d2);
        out = {p-h, p+h};
    }
    return 1 + sgn(h2);
}
//   تحسب مساحة التقاطع المشتركة بين دائرتين بمعلومية مركز ونصف قطر كل منهما.
T circleIntersectionArea(pt o1, T r1, pt o2, T r2) {
    T d = abs(o1 - o2);
    // لا يوجد تقاطع
    if (d >= r1 + r2)
        return 0;
    // دائرة داخل أخرى
    if (d <= abs(r1 - r2))
        return M_PI * sq(min(r1, r2));
    // نصف زاوية القطاع الأول
    T alpha = acos(clamp(
        (sq(d) + sq(r1) - sq(r2)) / (2 * d * r1),
        (T)-1, (T)1));
    // نصف زاوية القطاع الثاني
    T beta = acos(clamp(
        (sq(d) + sq(r2) - sq(r1)) / (2 * d * r2),
        (T)-1, (T)1));
    // مساحة القطاع الأول
    T area1 = sq(r1) * alpha;
    // مساحة القطاع الثاني
    T area2 = sq(r2) * beta;
    // مساحة الرباعي O1JO2I
    T area3 = 0.5 * sqrt(
        (-d + r1 + r2) *
        ( d + r1 - r2) *
        ( d - r1 + r2) *
        ( d + r1 + r2)
    );
    return area1 + area2 - area3;
}
// اصغر دايره بتحيط بشويه نقط
pair<pt, double> mec(vector<pt> pts) {
    mt19937 rng(1337);
    shuffle(pts.begin(), pts.end(), rng);
    pt c = pts[0];
    double r = 0;
    for (int i = 1; i < pts.size(); i++) {
        if (abs(pts[i] - c) > r + EPS) {
            c = pts[i];
            r = 0;
            for (int j = 0; j < i; j++) {
                if (abs(pts[j] - c) > r + EPS) {
                    c = (pts[i] + pts[j]) / (T)2.0;
                    r = abs(pts[i] - c);
                    for (int k = 0; k < j; k++) {
                        if (abs(pts[k] - c) > r + EPS) {
                            auto circle = circumCircle(pts[i], pts[j], pts[k]);
                            c = circle.first;
                            r = circle.second;
                        }
                    }
                }
            }
        }
    }
    return {c, r};
}
// بتجيب النقط بتاعت المماسات الماره بدايره
int tangents(pt o1, T r1, pt o2, T r2, bool inner, vector<pair<pt,pt>> &out) {
    if (inner) r2 = -r2;
    pt d = o2-o1;
    T dr = r1-r2, d2 = sq(d), h2 = d2-dr*dr;
    if (d2 == 0 || h2 < 0) {assert(h2 != 0); return 0;}
    for (T sign : {-1,1}) {
        pt v = (d*dr + perp(d)*sqrt(h2)*sign)/d2;
        out.push_back({o1 + v*r1, o2 + v*r2});
    }
    return 1 + (h2 > 0);
}
///////////////////////Convex and convexHull//////////////////////////////////////
bool cw(pt a, pt b, pt c, bool include_collinear) {
    int o = sgn(orient(a, b, c));
    return o < 0 || (include_collinear && o == 0);
}
bool collinear(pt a, pt b, pt c) { return sgn(orient(a, b, c)) == 0; }
void convex_hull(vector<pt>& a, bool include_collinear = false) {
    pt p0 = *min_element(a.begin(), a.end(), [](pt a, pt b) {
        return make_pair(a.y, a.x) < make_pair(b.y, b.x);
    });
    sort(a.begin(), a.end(), [&p0](const pt& a, const pt& b) {
        int o = sgn(orient(p0, a, b));
        if (o == 0)
            return (p0.x-a.x)*(p0.x-a.x) + (p0.y-a.y)*(p0.y-a.y)
                   < (p0.x-b.x)*(p0.x-b.x) + (p0.y-b.y)*(p0.y-b.y);
        return o < 0;
    });
    if (include_collinear) {
        int i = (int)a.size()-1;
        while (i >= 0 && collinear(p0, a[i], a.back())) i--;
        reverse(a.begin()+i+1, a.end());
    }
    vector<pt> st;
    for (int i = 0; i < (int)a.size(); i++) {
        while (st.size() > 1 && !cw(st[st.size()-2], st.back(), a[i], include_collinear))
            st.pop_back();
        if(st.empty() || a[i] != st.back())
            st.push_back(a[i]);
    }
    if (include_collinear == false && st.size() == 2 && st[0] == st[1])
        st.pop_back();
    a = st;
}
// محيط كونفكس او مجموع اطوال اضلاعه يعني
T convexPerimeter(const vector<pt>& hull){
    T per = 0;
    int n = hull.size();
    for(int i = 0; i < n; i++)
        per += abs(hull[i] - hull[(i + 1) % n]);
    return per;
}
//  مساحه كونفكس
T convexArea2(const vector<pt>& hull){
    T area = 0;
    int n = hull.size();
    for(int i = 0; i < n; i++)
        area += cross(hull[i], hull[(i+1)%n]);
    return abs(area);
}
double convexArea(const vector<pt>& hull){
    return convexArea2(hull) / 2.0;
}
//  هل نقطه موجوده علي هال كم نقطة تقع على الحدود الخارجية
bool onHull(const vector<pt>& hull, pt p){
    return find(hull.begin(), hull.end(), p) != hull.end();
}
// كل النقاط الداخليه
vector<pt> interiorPoints(vector<pt> pts){

    vector<pt> hull = pts;
    convex_hull(hull,true);

    vector<pt> inside;

    for(auto &i:pts)
        if(find(hull.begin(),hull.end(),i)==hull.end())
            inside.push_back(i);

    return inside;
}
// ابني واحذف
int onionLayers(vector<pt> pts){

    int layers=0;

    while(pts.size()>=3){

        vector<pt> hull=pts;
        convex_hull(hull,true);

        vector<pt> nxt;

        for(auto &i:pts)
            if(find(hull.begin(),hull.end(),i)==hull.end())
                nxt.push_back(i);

        pts=nxt;
        layers++;
    }

    return layers;
}
//  حذق النقاط المتكرره
void uniquePoints(vector<pt>& p){

    sort(p.begin(),p.end(),[](pt a,pt b){

        if(a.x!=b.x) return a.x<b.x;
        return a.y<b.y;
    });

    p.erase(unique(p.begin(),p.end()),p.end());
}

//////////////////////////////////////////////////////////////////////////////////////////////
////////////////////
long long closestPair(vector<pt> p)
{
    sort(p.begin(), p.end(), [](pt a, pt b)
         {
        if(a.x != b.x) return a.x < b.x;
        return a.y < b.y; });
    const long long INF_DIST = 4e18;
    const long double INF_D = 2e9;
    long long best = INF_DIST;
    long double d = INF_D;
    set<pair<long long, long long>> box;
    int left = 0;

    for (int i = 0; i < (int)p.size(); i++)
    {
        while (left < i && p[i].x - p[left].x > d)
        {
            box.erase({p[left].y, p[left].x});
            left++;
        }
        auto it1 = box.lower_bound({p[i].y - d, -4e18});
        auto it2 = box.upper_bound({p[i].y + d, 4e18});
        for (auto it = it1; it != it2; it++)
        {
            pt cur = {(long double)it->second, (long double)it->first};
            long long dist = round(sq(p[i] - cur));
            if (dist < best)
            {
                best = dist;
                d = sqrt((long double)best);
            }
        }
        box.insert({p[i].y, p[i].x});
    }
    return best;
}
// ابعد مسافه بين نقطتين
long long farthestPair(vector<pt> pts) {
    if (pts.size() < 2) return 0;
    convex_hull(pts, false);
    int n = pts.size();
    if (n == 2) return sq(pts[0] - pts[1]);
    long long max_dist = 0;
    int j = 1;
    for (int i = 0; i < n; i++) {
        while (abs(cross(pts[(i + 1) % n] - pts[i], pts[(j + 1) % n] - pts[i])) >
               abs(cross(pts[(i + 1) % n] - pts[i], pts[j] - pts[i]))) {
            j = (j + 1) % n;
        }
        max_dist = max(max_dist, (long long)sq(pts[i] - pts[j]));
        max_dist = max(max_dist, (long long)sq(pts[(i + 1) % n] - pts[j]));
    }
    return max_dist;
}
/////////////////////////////////////////////////////////////////////////////////
void reorder_polygon(vector<pt> & P){
    size_t pos = 0;
    for(size_t i = 1; i < P.size(); i++){
        if(P[i].y < P[pos].y || (P[i].y == P[pos].y && P[i].x < P[pos].x))
            pos = i;
    }
    rotate(P.begin(), P.begin() + pos, P.end());
}
//p must be counter clockwise
vector<pt> minkowski(vector<pt> P, vector<pt> Q){
    // the first vertex must be the lowest
    reorder_polygon(P);
    reorder_polygon(Q);
    // we must ensure cyclic indexing
    P.push_back(P[0]);
    P.push_back(P[1]);
    Q.push_back(Q[0]);
    Q.push_back(Q[1]);
    // main part
    vector<pt> result;
    size_t i = 0, j = 0;
    while(i < P.size() - 2 || j < Q.size() - 2){
        result.push_back(P[i] + Q[j]);
        auto c = cross((P[i + 1] - P[i]),(Q[j + 1] - Q[j]));
        if(c >= 0 && i < P.size() - 2)
            ++i;
        if(c <= 0 && j < Q.size() - 2)
            ++j;
    }
    return result;
}
 bool inconvex(vector<pt> &p,pt a){
    if(p.size()<3) return 0;
    int n=p.size(),l=1,r=n-2,mid,ans=1;
    while (l<=r)
    {
        mid = (l+r)/2;
        if(sgn(orient(p[0],p[mid],a))>0){
            l=mid + 1;
            ans = mid;
        }
        else r=mid-1;
    }
    return inPolygon({p[0],p[ans],p[ans+1]},a,0);
 }
 //////////////////////////////////////////////////////////////////////////////////////////////
//  بيحل المتباينات والتقاطع مبين الكونفكس solve inequalies ,intersections between convexs
// Basic half-plane struct.
struct Halfplane {
    // 'p' is a passing point of the line and 'pq' is the direction vector of the line.
    pt p, pq;
    long double angle;
    Halfplane() {}
    Halfplane(const pt& a, const pt& b) : p(a), pq(b - a) {
        angle = atan2l(pq.y, pq.x);
    }
    // Check if point 'r' is outside this half-plane.
    // Every half-plane allows the region to the LEFT of its line.
    bool out(const pt& r) {
        return cross(pq, r - p) < -EPS;
    }
    // Comparator for sorting.
    bool operator < (const Halfplane& e) const {
        return angle < e.angle;
    }
    // Intersection point of the lines of two half-planes. It is assumed they're never parallel.
    friend pt inter(const Halfplane& s, const Halfplane& t) {
        long double alpha = cross((t.p - s.p), t.pq) / cross(s.pq, t.pq);
        return s.p + (s.pq * alpha);
    }
};
vector<pt> hp_intersect(vector<Halfplane>& H) {
    const int inf = 1e9;
    pt box[4] = {  // Bounding box in CCW order
            pt(inf, inf),
            pt(-inf, inf),
            pt(-inf, -inf),
            pt(inf, -inf)
    };
    for(int i = 0; i<4; i++) { // Add bounding box half-planes.
        Halfplane aux(box[i], box[(i+1) % 4]);
        H.push_back(aux);
    }
    // Sort by angle and start algorithm
    sort(H.begin(), H.end());
    deque<Halfplane> dq;
    int len = 0;
    for(int i = 0; i < int(H.size()); i++) {
        // Remove from the back of the deque while last half-plane is redundant
        while (len > 1 && H[i].out(inter(dq[len-1], dq[len-2]))) {
            dq.pop_back();
            --len;
        }
        // Remove from the front of the deque while first half-plane is redundant
        while (len > 1 && H[i].out(inter(dq[0], dq[1]))) {
            dq.pop_front();
            --len;
        }
        // Special case check: Parallel half-planes
        if (len > 0 && fabsl(cross(H[i].pq, dq[len-1].pq)) < EPS) {
            // Opposite parallel half-planes that ended up checked against each other.
            if (dot(H[i].pq, dq[len-1].pq) < 0.0)
                return vector<pt>();

            // Same direction half-plane: keep only the leftmost half-plane.
            if (H[i].out(dq[len-1].p)) {
                dq.pop_back();
                --len;
            }
            else continue;
        }
        // Add new half-plane
        dq.push_back(H[i]);
        ++len;
    }
    // Final cleanup: Check half-planes at the front against the back and vice-versa
    while (len > 2 && dq[0].out(inter(dq[len-1], dq[len-2]))) {
        dq.pop_back();
        --len;
    }
    while (len > 2 && dq[len-1].out(inter(dq[0], dq[1]))) {
        dq.pop_front();
        --len;
    }
    // Report empty intersection if necessary
    if (len < 3) return vector<pt>();
    // Reconstruct the convex polygon from the remaining half-planes.
    vector<pt> ret(len);
    for(int i = 0; i+1 < len; i++) {
        ret[i] = inter(dq[i], dq[i+1]);
    }
    ret.back() = inter(dq[len-1], dq[0]);
    return ret;
}
////////////////////////////////////////////////////////////////////////////////////////
vector<pair<int, int>> all_anti_podal(int n, vector<pt> &p) {
    vector<pair<int, int>> result;
    auto nx = [&](int i){return (i+1)%n;};
    auto pv = [&](int i){return (i-1+n)%n;};
    // parallel edges should't be visited twice
    vector<bool> vis(n, false);

    for (int p1 = 0, p2 = 0; p1 < n; ++p1) {
        // the edge that we are going to consider in this iteration
        // the datatype is Point, but it acts as a vector
        pt base = p[nx(p1)] - p[p1];

        // the last condition makes sure that the cross products don't have the same sign
        while (p2 == p1 || p2 == nx(p1) || sgn(cross(base, p[nx(p2)] - p[p2])) == sgn(cross(base, p[p2] - p[pv(p2)]))) {
            p2 = nx(p2);
        }

        if (vis[p1]) continue;
        vis[p1] = true;

        result.push_back({p1, p2});
        result.push_back({nx(p1), p2});

        // if both edges from p1 and p2 are parallel to each other
        if (sgn(cross(base, p[nx(p2)] - p[p2])) == 0) {
            result.push_back({p1, nx(p2)});
            result.push_back({nx(p1), nx(p2)});
            vis[p2] = true;
        }
    }

    return result;
}

double maximum_dist_from_polygon_to_polygon(vector<pt> &u, vector<pt> &v){ //O(n)
    int n = (int)u.size(), m = (int)v.size();
    double ans = 0;
    if (n < 3 || m < 3) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) ans = max(ans, (double)sq(u[i] - v[j]));
        }
        return sqrt(ans);
    }
    if (u[0].x > v[0].x) swap(n, m), swap(u, v);
    int i = 0, j = 0, step = n + m + 10;
    while (j + 1 < m && v[j].x < v[j + 1].x) j++ ;
    while (step--) {
        if (cross(u[(i + 1)%n] - u[i], v[(j + 1)%m] - v[j]) >= 0) j = (j + 1) % m;
        else i = (i + 1) % n;
        ans = max(ans, (double)sq(u[i] - v[j]));
    }
    return sqrt(ans);
}
///////////////// 3D GEOMETRY /////////////////////////
// هيكل لجمع الأرقام العشرية الموجبة بدقة عالية جداً
struct stableSum {
    int cnt = 0;
    vector<double> v, pref{0};
    // دالة لإضافة رقم جديد للمجموع
    void operator+=(double a) {
        assert(a >= 0); // يجب أن تكون الأرقام موجبة لتجنب ضياع الدقة
        int s = ++cnt;
        while (s % 2 == 0) {
            a += v.back();
            v.pop_back(), pref.pop_back();
            s /= 2;
        }
        v.push_back(a);
        pref.push_back(pref.back() + a);
    }

    // للحصول على المجموع النهائي
    double val() {return pref.back();}
};

struct p3 {
    T X, Y, Z;
    p3 operator+(p3 p) {return {X+p.X, Y+p.Y, Z+p.Z};}
    p3 operator-(p3 p) {return {X-p.X, Y-p.Y, Z-p.Z};}
    p3 operator*(T d) {return {X*d, Y*d, Z*d};}
    p3 operator/(T d) {return {X/d, Y/d, Z/d};}
};
bool operator==(p3 a, p3 b) {return tie(a.X, a.Y, a.Z) == tie(b.X, b.Y, b.Z);}
bool operator!=(p3 a, p3 b) {return !(a == b);}
p3 zero3d{0,0,0};
// الضرب القياسي
T operator|(p3 v, p3 w) {return v.X*w.X + v.Y*w.Y + v.Z*w.Z;}
// الضرب الاتجاهي
p3 operator*(p3 v, p3 w) {
    return {v.Y*w.Z - v.Z*w.Y, v.Z*w.X - v.X*w.Z, v.X*w.Y - v.Y*w.X};
}

T sq(p3 v) {return v|v;}
double abs(p3 v) {return sqrt((double)sq(v));}
p3 unit(p3 v) {return v/abs(v);}

// الضرب المختلط
T orient(p3 p, p3 q, p3 r, p3 s) {return (q-p)*(r-p)|(s-p);}

///////////////// PLANES & LINES 3D /////////////////////////

struct plane {
    p3 n; T d;

    plane(p3 n, T d) : n(n), d(d) {}
    plane(p3 n, p3 p) : n(n), d(n|p) {}
    plane(p3 p, p3 q, p3 r) : plane((q-p)*(r-p), p) {}

    T side(p3 p) {return (n|p) - d;}
    double dist(p3 p) {return abs(side(p))/abs(n);}
    plane translate(p3 t) {return {n, d+(n|t)};}
    plane shiftUp(double dist) {return {n, d + dist*abs(n)};}
    p3 proj(p3 p) {return p - n*side(p)/sq(n);}
    p3 refl(p3 p) {return p - n*2*side(p)/sq(n);}
};

struct line3d {
    p3 d, o;

    line3d(p3 p, p3 q) : d(q-p), o(p) {}
    line3d(plane p1, plane p2) {
        d = p1.n * p2.n;
        o = (p2.n*p1.d - p1.n*p2.d)*d/sq(d);
    }

    double sqDist(p3 p) {return sq(d*(p-o))/sq(d);}
    double dist(p3 p) {return sqrt((double)sqDist(p));}
    p3 proj(p3 p) {return o + d*(d|(p-o))/sq(d);}
    p3 inter(plane p) {return o - d*p.side(o)/(d|p.n);}
};

///////////////// POLYHEDRONS /////////////////////////
//  متعدد الاوجه
p3 vectorArea2(vector<p3> p) {
    p3 S = zero3d;
    for (int i = 0, n = p.size(); i < n; i++)
        S = S + p[i] * p[(i+1)%n];
    return S;
}

double area(vector<p3> p) {
    return abs(vectorArea2(p)) / 2.0;
}

double volume(vector<vector<p3>> fs) {
    double vol6 = 0.0;
    for (vector<p3> f : fs)
        vol6 += (vectorArea2(f) | f[0]);
    return abs(vol6) / 6.0;
}

///////////////// SPHERICAL GEOMETRY /////////////////////////

p3 sph(double r, double lat, double lon) {
    lat *= acos(-1)/180.0; lon *= acos(-1)/180.0;
    return {r*cos(lat)*cos(lon), r*cos(lat)*sin(lon), r*sin(lat)};
}
// أقصر مسافة بين نقطتين على سطح الكرة
double greatCircleDist(p3 o, double r, p3 a, p3 b) {
    double cosTheta = ((a-o)|(b-o)) / abs(a-o) / abs(b-o);
    double ang = acos(max(-1.0, min(1.0, cosTheta)));
    return r * ang;
}
