// The site: solved camera, plan digitised from M01, ground heights and walk limits.
#pragma once
#include "geo.hpp"
// ---- solved from S36 + M01 (evidence/fit_s36.json) ----
constexpr float CAMX=147.653f,CAMZ=-163.180f,CAMY=2.982f,CAMYAW=.73133f,FOCAL=3661.f,PX_W=2440,PX_H=2590,PX_CX=1220,PX_Y0=1428.88f;
constexpr float EP=6.894f;                                   // Parthenon stylobate above the lake
constexpr float MX=40.453f,MZ=-78.314f,MTH=.38762f,MB=19.424f,MH=32.062f,EG=1.853f; // Memphis pyramid
// M01 (cropped, scaled view used for digitising) -> world metres
constexpr V2 P(float vx,float vy){return{.25864f*vx-160.35f,.25864f*vy-250.7f};}
constexpr V2 LAKE[]={P(1193,910),P(1165,870),P(1140,822),P(1113,762),P(1085,714),P(1047,666),P(1005,605),P(993,565),P(962,540),P(935,530),P(900,528),P(850,520),P(810,490),P(770,455),P(730,425),P(690,395),P(650,365),P(610,345),P(597,330),P(600,310),P(615,300),P(640,275),P(700,245),P(760,222),P(810,205),P(860,195),P(930,170),P(1000,155),P(1080,160),P(1140,165),P(1180,145),P(1200,120),P(1240,122),P(1270,150),P(1285,200),P(1283,250),P(1265,310),P(1245,370),P(1240,420),P(1250,460),P(1268,485),P(1272,500),P(1255,520),P(1230,560),P(1228,600),P(1240,660),P(1255,740),P(1270,830),P(1275,910),P(1265,990),P(1275,1060),P(1290,1110),P(1300,1179),P(1310,1260),P(1290,1330),P(1230,1350),P(1160,1320),P(1130,1250),P(1140,1179),P(1155,1110),P(1185,1050),P(1200,990)};
// Lily Lake: outline from M01, its north-west end drawn out to the water's edge where S29's solved camera stands (INFER)
constexpr V2 LILY[]={{-64.f,-258.f},{-57.f,-264.f},{-44.f,-262.f},{-31.f,-248.f},{-25.f,-226.f},{-24.f,-206.f},{-19.f,-190.f},{-17.f,-177.f},{-25.f,-168.f},{-35.f,-167.f},{-41.f,-174.f},{-43.f,-187.f},{-49.f,-198.f},{-57.f,-201.f},{-58.f,-210.f},{-50.f,-213.f},{-52.f,-228.f},{-60.f,-244.f}};
constexpr V2 GARDEN[]={{138.0f,-174.4f},{144.5f,-171.5f},{152.2f,-166.4f},{153.6f,-163.6f},{151.4f,-159.5f},{143.5f,-150.5f},{136.5f,-140.5f},{133.2f,-137.4f},{129.5f,-138.2f},{122.5f,-143.2f},{118.6f,-147.2f},{119.3f,-150.6f},{127.0f,-161.0f},{134.5f,-172.0f}};
constexpr V2 GROTTO[]={P(740,287),P(790,288),P(840,297),P(856,330),P(846,370),P(862,400),P(850,418),P(790,418),P(745,388),P(682,345)};
template<int N> float sdPoly(const V2(&v)[N],float x,float z){ // <0 inside
  float d=1e18f;bool in=false;for(int i=0,j=N-1;i<N;j=i++){V2 e=v[j]-v[i],w={x-v[i].x,z-v[i].z};float t=clamp(dot(w,e)/dot(e,e),0,1);V2 b=w-e*t;d=min_(d,dot(b,b));
    bool c1=z>=v[i].z,c2=z<v[j].z,c3=e.x*w.z>e.z*w.x;if((c1&&c2&&c3)||(!c1&&!c2&&!c3))in=!in;}d=sqrt_(d);return in?-d:d;}
inline float sdBox(float x,float z,float hx,float hz){float a=abs_(x)-hx,b=abs_(z)-hz;float ax=max_(a,0.f),bz=max_(b,0.f);return sqrt_(ax*ax+bz*bz)+min_(max_(a,b),0.f);}
inline float sdGarden(float x,float z){return sdPoly(GARDEN,x,z)-.35f+(vnoise(x*.9f,z*.9f)-.5f)*.5f;}
inline float sdGrotto(float x,float z){return sdPoly(GROTTO,x,z);}
// positive on the mainland = metres from the water's edge
inline float waterSd(float x,float z){float d=sdPoly(LAKE,x,z);return x<40&&z<-120?min_(d,sdPoly(LILY,x,z)):d;}
inline float shore(float x,float z){return waterSd(x,z)+(vnoise(x*.45f,z*.45f)-.5f)*.8f;}
// camera-local frame of the S36 position (metres forward / right)
constexpr float FWX=-.74427f,FWZ=.66788f,RTX=-.66788f,RTZ=-.74427f;
inline V2 local(float x,float z){float a=x-CAMX,b=z-CAMZ;return{a*FWX+b*FWZ,a*RTX+b*RTZ};} // .x=forward .z=right
constexpr V2 fromLocal(float f,float r){return{CAMX+f*FWX+r*RTX,CAMZ+f*FWZ+r*RTZ};}
constexpr V2 LANDING{97.9f,-98.6f};     // west-bank landing stage (M01 749.5,465)
constexpr float LANDYAW=.905f;          // its long side follows the bank (radians from +X)
constexpr V2 EASTLAND{169.4f,-122.f};   // boat landing drawn on M01 in front of the Negro Building
constexpr V2 ISLELAND{149.6f,-166.6f};  // inferred boat step on the garden island
inline float ground(float x,float z){
  float l=shore(x,z);
  if(l<0){ float g=sdGarden(x,z); float h=-1.3f*smooth(0,3.5f,-l)-.02f;
    if(g<3.f){V2 c=local(x,z);float top=1.42f-.95f*smooth(9,30,c.x)-.12f*smooth(2,7,abs_(c.z));float in=smooth(1.2f,-2.6f,g);float land=mix(-1.0f,top,in)+.05f*(fbm(x*1.3f,z*1.3f)-.5f)*in;h=max_(h,land);}
    float t=sdGrotto(x,z); if(t<4){float land=mix(-1.f,1.4f+2.6f*smooth(2,-9,t)+1.2f*(fbm(x*.35f,z*.35f)-.5f),smooth(1.5f,-3,t));h=max_(h,land);}
    return h;}
  float bank=1.35f*smooth(-.2f,4.2f,l)+.35f*smooth(4,16,l); float h=bank;
  float pt=sdBox(x,z,43,23.5f); h=mix(h,2.6f,smooth(34,14,pt)*smooth(3,14,l)); h=mix(h,5.25f,smooth(6.5f,.3f,pt));
  h+=1.4f*smooth(-20,-120,x)*smooth(0,20,l);
  // a level pad under the pyramid
  float c=pfCos(MTH),s=pfSin(MTH),a=(x-MX)*c+(z-MZ)*s,b=-(x-MX)*s+(z-MZ)*c; h=mix(h,EG,smooth(9,3,sdBox(a,b,21,21))*smooth(2,7,l));
  // east side rises gently toward the avenue and the Negro Building
  if(x>150){float e=smooth(4,16,l); h=mix(h,max_(h,2.15f),e);}
  h+=.10f*(fbm(x*.21f,z*.21f)-.5f)*smooth(1,6,l);
  return h;}
// ---- paths (polyline, half width) ----
struct Path{const V2*p;int n;float w;};
constexpr V2 PW[]={P(1160,935),P(1122,870),P(1085,790),P(1050,735),P(1010,680),P(972,622),P(938,578),P(870,556),P(800,520),P(740,465),P(690,428),P(640,398),P(590,375)};
constexpr V2 PE[]={P(1289,925),P(1289,830),P(1276,740),P(1262,665),P(1250,600),P(1256,555),P(1280,520),P(1296,498),P(1280,470),P(1267,430),P(1272,380),P(1290,315),P(1307,250),P(1308,190),P(1290,140),P(1240,102),P(1200,103),P(1175,124),P(1100,138),P(1000,132),P(930,148),P(860,175)};
constexpr V2 PA[]={P(1312,940),P(1310,840),P(1300,740),P(1293,660),P(1290,590),P(1302,500),P(1306,420),P(1312,330),P(1318,240),P(1316,150)};
constexpr V2 PN[]={P(1290,498),P(1345,498)};
constexpr V2 PR[]={P(1170,950),P(1030,950),P(935,900),P(850,840),P(842,960),P(850,1110),P(930,1060),P(1030,985),P(1170,955)};
constexpr V2 PM[]={P(855,760),P(872,690),P(905,625),P(940,578)};
constexpr V2 PM2[]={P(850,840),P(850,790),P(760,745),P(640,700),P(560,690)};
constexpr V2 PS[]={P(740,500),P(700,560),P(660,660),P(610,720),P(620,860)};
constexpr V2 PX[]={P(1300,952),P(1420,952),P(1500,952)};
constexpr V2 PQ1[]={{-104,-108},{-91,-78},{-81,-47},{-79,-10},{-79,40}};
constexpr V2 PQ2[]={{-86,-60},{-74,-37},{-50,-60},{-13,-70},{0,-66},{22,-48},{58,-40}};
constexpr V2 PI1[]={fromLocal(-3.5f,-.2f),fromLocal(0,.12f),fromLocal(4.2f,.36f),fromLocal(6.2f,.12f),fromLocal(8.0f,.35f),fromLocal(10.4f,.95f),fromLocal(12.3f,2.3f),fromLocal(13.0f,4.2f),fromLocal(13.3f,7.2f),fromLocal(13.4f,10.4f)};
constexpr V2 PI2[]={fromLocal(8.2f,-.3f),fromLocal(10.6f,-1.5f),fromLocal(14,-1.6f),fromLocal(19,-3.2f),fromLocal(24.5f,-5.6f),fromLocal(28.2f,-6),fromLocal(29.6f,-1.5f),fromLocal(30,4.6f),fromLocal(26.6f,7),fromLocal(20,8.8f),fromLocal(13.4f,10.4f)};
constexpr V2 PI3[]={fromLocal(-3.5f,-.4f),fromLocal(-1.7f,2.6f),fromLocal(1.7f,9.8f),fromLocal(4.4f,11.4f),fromLocal(13.4f,10.4f)};
constexpr V2 PI5[]={fromLocal(5.4f,.3f),fromLocal(6.5f,2.0f),fromLocal(6.9f,4.2f),fromLocal(7.4f,7.0f),fromLocal(4.4f,11.4f)};
constexpr V2 PI4[]={fromLocal(-.6f,-.2f),{149.0f,-165.4f}};
#define PT(a,w) {a,(int)(sizeof(a)/sizeof(V2)),w}
constexpr Path PATHS[]={PT(PW,1.7f),PT(PE,2.0f),PT(PA,4.2f),PT(PN,3.2f),PT(PR,4.2f),PT(PM,3.6f),PT(PM2,3.6f),PT(PS,4.f),PT(PX,5.f),PT(PQ1,5.f),PT(PQ2,4.f),PT(PI1,.84f),PT(PI2,.78f),PT(PI3,.8f),PT(PI4,.8f),PT(PI5,.55f)};
constexpr int ISLEPATH0=11;
inline float dseg(V2 a,V2 b,float x,float z){V2 e=b-a,w{x-a.x,z-a.z};float t=clamp(dot(w,e)/dot(e,e),0,1);V2 q=w-e*t;return len(q);}
inline float pathDist(float x,float z,int from,int to){float d=1e9f;for(int k=from;k<to;k++){const Path&p=PATHS[k];for(int i=0;i+1<p.n;i++){V2 a=p.p[i],b=p.p[i+1];
   if(x<min_(a.x,b.x)-12||x>max_(a.x,b.x)+12||z<min_(a.z,b.z)-12||z>max_(a.z,b.z)+12)continue; d=min_(d,dseg(a,b,x,z)-p.w);}}return d;}
inline float pathSd(float x,float z){return sdGarden(x,z)<2?pathDist(x,z,ISLEPATH0,(int)(sizeof(PATHS)/sizeof(Path))):pathDist(x,z,0,ISLEPATH0);}
// planted beds on the island: the ground the photo shows covered by low dark foliage
inline float bedSd(float x,float z){V2 c=local(x,z);float n=(vnoise(x*1.7f,z*1.7f)-.5f)*.5f;
  auto E=[&](float d,float r,float a,float b){return len(V2{(c.x-d)/a,(c.z-r)/b})*min_(a,b)-min_(a,b);};
  float core=min_(E(16.6f,3.2f,3.3f,5.4f),E(12.6f,-.05f,2.6f,1.0f)); core=min_(core,E(23.5f,1.0f,3.4f,4.6f)); // central mound with its tongue toward the camera
  return min_(core,E(10.0f,3.55f,1.9f,1.75f))+n;}
