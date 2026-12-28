// geo (prefix: geo)
#include <bits/stdc++.h>
using namespace std;
#define ld long double
// صلي على محمد
ld pie=acos(-1);
const double EPS=1e-9;
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()

//  كم يسير أحد المتجهين في اتجاه الآخر.
T dot(pt v, pt w){
    return v.x * w.x + v.y * w.y;
}
// قانون تاني للدوت برودكت V⋅W=∣V∣∣W∣cosθ

// معرفه الاتجاه والاشاره لو اكبر من صفر يبقي موجب عكس عقارب الساعه ولو اصغر يبقى سالب ومع عقارب الساغه
// cross(v,w) /2  بتجيب بيه مساحه متوازي الاضلاغ    &&  مساحه المثلث
T cross(pt v, pt w){
    return v.x * w.y - v.y * w.x;
}
int sgn(T val){
    if(val > EPS) return 1;
    if(val < -EPS) return -1;
    return 0;
}
// المتجهان متعامدان لو اه بترجع صح
bool isPerp(pt v, pt w){
    return fabs(dot(v, w)) < EPS;
}
//  لو عاوز المتجه العمودي على المتجه بتاعنا  && normal vector  && لو معاك متجه وعاوز ضلع كمان تكون مربع
pt prep(pt p){
    return {-p.y, p.x};
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
// abs  -> بتجيب ليك طول متجه او المسافه مبين نقطتين abs(a-b) distance between two points
// norm() abs without sqrt i mean 25 in abs is 5 use it because the sqrt is slowly
// arg(p) the angle in redian
// polar(length , angle) give it length and angle and will return the point instead give it x,y
ld toangle (ld ang){
    return ang*180/pie;
}
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  pt p(1,1);
  cout <<abs(p) << " " << norm(p) << " "<< arg(p) <<  " " << toangle(arg(p)) ;
  return 0;
}
