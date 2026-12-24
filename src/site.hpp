// The site: solved camera, plan digitised from M01, ground heights and walk limits.
#pragma once
#include "plan.hpp"
// ---- solved from S36 + M01 (evidence/fit_s36.json) ----
constexpr float CAMX=147.653f,CAMZ=-163.180f,CAMY=2.982f,CAMYAW=.73133f,FOCAL=3661.f,PX_W=2440,PX_H=2590,PX_CX=1220,PX_Y0=1428.88f;
constexpr float EP=6.894f;                                   // Parthenon stylobate above the lake
constexpr float MX=40.453f,MZ=-78.314f,MTH=.38762f,MB=19.424f,MH=32.062f,EG=1.853f; // Memphis pyramid
// M01 (cropped, scaled view used for digitising) -> world metres
constexpr V2 P(float vx,float vy){return{.25864f*vx-160.35f,.25864f*vy-250.7f};}
constexpr V2 LAKE[]={P(1193,910),P(1165,870),P(1140,822),P(1113,762),P(1085,714),P(1047,666),P(1005,605),P(993,565),P(962,540),P(935,530),P(900,528),P(850,520),P(810,490),P(770,455),P(730,425),P(690,395),P(650,365),P(610,345),P(597,330),P(600,310),P(615,300),P(640,275),P(700,245),P(760,222),P(810,205),P(860,195),P(930,170),P(1000,155),P(1080,160),P(1140,165),P(1180,145),P(1200,120),P(1240,122),P(1270,150),P(1285,200),P(1283,250),P(1265,310),P(1245,370),P(1240,420),P(1250,460),P(1268,485),P(1272,500),P(1255,520),P(1230,560),P(1228,600),P(1240,660),P(1255,740),P(1270,830),P(1275,910),P(1265,990),P(1275,1060),P(1290,1110),P(1300,1179),P(1310,1260),P(1290,1330),P(1230,1350),P(1160,1320),P(1130,1250),P(1140,1179),P(1155,1110),P(1185,1050),P(1200,990)};
// The same plan in its own pixels, and the four enlarged crops used to read it (2.6x)
constexpr V2 M(float mx,float my){return{(mx-643.6f)*.9237f,(my-571.4f)*.9237f};}
constexpr V2 QN(float a,float b){return M(520+a/2.6f,130+b/2.6f);} constexpr V2 QE(float a,float b){return M(850+a/2.6f,320+b/2.6f);}
constexpr V2 QS(float a,float b){return M(440+a/2.6f,580+b/2.6f);} constexpr V2 QW(float a,float b){return M(60+a/2.6f,180+b/2.6f);}
constexpr V2 LILY[]={QN(205,470),QN(225,458),QN(246,464),QN(262,500),QN(266,540),QN(260,590),QN(260,628),QN(270,655),QN(240,676),QN(214,668),QN(204,640),QN(182,597),QN(178,570),QN(204,560),QN(211,520)};
constexpr V2 KATH[]={QS(905,935),QS(960,930),QS(1010,915),QS(1058,900),QS(1088,905),QS(1096,955),QS(1060,990),QS(1000,1000),QS(930,1010),QS(880,1030),QS(812,1040),QS(803,1010),QS(830,985),QS(880,972)};
constexpr V2 SEVIER[]={QE(600,675),QE(625,675),QE(690,695),QE(735,710),QE(780,745),QE(815,768),QE(740,790),QE(680,820),QE(620,860),QE(570,890),QE(557,870),QE(572,830),QE(575,785),QE(605,740)};
// the canal and creek below Lake Katherine (the guide: water "falls ten feet" at the entrance bridge); line from M01, depth INFER
constexpr V2 CANAL[]={QS(1112,884),QS(1165,830),QS(1240,775),QS(1352,695),M(1000,812),M(1040,745),M(1090,690),M(1140,655),M(1180,632),M(1203,600),M(1224,548),M(1245,505),M(1275,484),M(1330,474)};
constexpr float YLOW=-2.4f;
// the exposition's fence, clockwise from the main entrance
constexpr V2 BOUND[]={M(903,943),M(918,890),M(972,886),M(995,842),M(1116,842),M(1120,768),M(1252,770),M(1256,640),M(1322,636),M(1327,470),M(1334,420),M(1345,152),M(1200,78),M(1152,66),M(1100,98),M(985,86),M(850,106),M(780,128),M(700,128),M(615,140),M(560,158),M(533,176),M(372,203),M(206,226),M(166,228),M(80,238),M(64,248),M(66,292),M(122,383),M(82,415),M(67,460),M(80,510),M(132,541),M(346,550),M(346,786),M(442,790),M(442,921),M(737,929),M(738,992),M(800,985),M(850,975),M(881,962)};
constexpr V2 GARDEN[]={{138.0f,-174.4f},{144.5f,-171.5f},{152.2f,-166.4f},{153.6f,-163.6f},{151.4f,-159.5f},{143.5f,-150.5f},{136.5f,-140.5f},{133.2f,-137.4f},{129.5f,-138.2f},{122.5f,-143.2f},{118.6f,-147.2f},{119.3f,-150.6f},{127.0f,-161.0f},{134.5f,-172.0f}};
constexpr V2 GROTTO[]={P(740,287),P(790,288),P(840,297),P(856,330),P(846,370),P(862,400),P(850,418),P(790,418),P(745,388),P(682,345)};
template<int N> float sdPoly(const V2(&v)[N],float x,float z){ // <0 inside
  float d=1e18f;bool in=false;for(int i=0,j=N-1;i<N;j=i++){V2 e=v[j]-v[i],w={x-v[i].x,z-v[i].z};float t=clamp(dot(w,e)/dot(e,e),0,1);V2 b=w-e*t;d=min_(d,dot(b,b));
    bool c1=z>=v[i].z,c2=z<v[j].z,c3=e.x*w.z>e.z*w.x;if((c1&&c2&&c3)||(!c1&&!c2&&!c3))in=!in;}d=sqrt_(d);return in?-d:d;}
inline float sdBox(float x,float z,float hx,float hz){float a=abs_(x)-hx,b=abs_(z)-hz;float ax=max_(a,0.f),bz=max_(b,0.f);return sqrt_(ax*ax+bz*bz)+min_(max_(a,b),0.f);}
inline float sdGarden(float x,float z){return sdPoly(GARDEN,x,z)-.35f+(vnoise(x*.9f,z*.9f)-.5f)*.5f;}
inline float sdGrotto(float x,float z){return sdPoly(GROTTO,x,z);}
inline float dseg(V2 a,V2 b,float x,float z){V2 e=b-a,w{x-a.x,z-a.z};float t=clamp(dot(w,e)/dot(e,e),0,1);V2 q=w-e*t;return len(q);}
// positive on the mainland = metres from the edge of the lakes that share the level y=0
inline float waterSd(float x,float z){float d=sdPoly(LAKE,x,z);if(x<40&&z<-120)d=min_(d,sdPoly(LILY,x,z));if(z>250)d=min_(d,sdPoly(KATH,x,z));return d;}
inline float lowSd(float x,float z){if(x<150||z<-130)return 60;float d=sdPoly(SEVIER,x,z);for(int i=0;i+1<(int)(sizeof(CANAL)/sizeof(V2));i++)d=min_(d,dseg(CANAL[i],CANAL[i+1],x,z)-2.1f);return d;}
inline float shore(float x,float z){return waterSd(x,z)+(vnoise(x*.45f,z*.45f)-.5f)*.8f;}
// camera-local frame of the S36 position (metres forward / right)
constexpr float FWX=-.74427f,FWZ=.66788f,RTX=-.66788f,RTZ=-.74427f;
inline V2 local(float x,float z){float a=x-CAMX,b=z-CAMZ;return{a*FWX+b*FWZ,a*RTX+b*RTZ};} // .x=forward .z=right
constexpr V2 fromLocal(float f,float r){return{CAMX+f*FWX+r*RTX,CAMZ+f*FWZ+r*RTZ};}
constexpr V2 LANDING{97.9f,-98.6f};     // west-bank landing stage (M01 749.5,465)
constexpr float LANDYAW=.905f;          // its long side follows the bank (radians from +X)
constexpr V2 EASTLAND{169.4f,-122.f};   // boat landing drawn on M01 in front of the Negro Building
constexpr V2 ISLELAND{149.6f,-166.6f};  // inferred boat step on the garden island
inline float groundRaw(float x,float z){
  float l=shore(x,z);
  if(l<0){ float g=sdGarden(x,z); float h=-1.3f*smooth(0,3.5f,-l)-.02f;
    if(g<3.f){V2 c=local(x,z);float top=1.42f-.95f*smooth(9,30,c.x)-.12f*smooth(2,7,abs_(c.z));float in=smooth(1.2f,-2.6f,g);float land=mix(-1.0f,top,in)+.05f*(fbm(x*1.3f,z*1.3f)-.5f)*in;h=max_(h,land);}
    float t=sdGrotto(x,z); if(t<4){float land=mix(-1.f,1.4f+2.6f*smooth(2,-9,t)+1.2f*(fbm(x*.35f,z*.35f)-.5f),smooth(1.5f,-3,t));V2 q=M(693,393);land+=5.4f*smooth(1.f,.42f,len(V2{(x-q.x)/13,(z-q.z)/12}))*smooth(-1,-5,t);h=max_(h,land);} // the grotto mound, crest about 9 m (S29 and R42 give 9 to 12 m, R45 less; INFER)
    return h;}
  float bank=1.35f*smooth(-.2f,4.2f,l)+.35f*smooth(4,16,l); float h=bank;
  h+=1.5f*smooth(62,30,len(V2{x+66,z+98}))*smooth(0,20,l); // the ground stands higher round the Education building (S39; the shape of the rise is INFER)
  float pt=sdBox(x,z,43,23.5f); h=mix(h,2.6f,smooth(34,14,pt)*smooth(3,14,l)); h=mix(h,5.25f,smooth(6.5f,.3f,pt));
  h+=1.4f*smooth(-20,-120,x)*smooth(0,20,l);
  // a level pad under the pyramid
  float c=pfCos(MTH),s=pfSin(MTH),a=(x-MX)*c+(z-MZ)*s,b=-(x-MX)*s+(z-MZ)*c; h=mix(h,EG,smooth(9,3,sdBox(a,b,21,21))*smooth(2,7,l));
  // east side rises gently toward the avenue and the Negro Building
  if(x>150){float e=smooth(4,16,l); h=mix(h,max_(h,2.15f),e);}
  // the Vanity Fair hill west of Broadway ("at the base of the hill"; the see-saw car's solved height sets its rise; form INFER)
  {V2 q=M(240,400);float r=len(V2{(x-q.x)/148.f,(z-q.z)/139.f});h+=14.f*smooth(1.25f,.1f,r);}
  {float far=max_(max_(smooth(205,300,x),smooth(80,160,z)),smooth(-255,-330,z))*smooth(3,26,l);h+=far*2.6f*(vnoise(x*.011f+5,z*.011f+2)-.42f);}
  h+=.10f*(fbm(x*.21f,z*.21f)-.5f)*smooth(1,6,l);
  float w=lowSd(x,z);if(w<9){float n=(vnoise(x*.5f,z*.5f)-.5f)*.8f;float b=w+n;h=mix(YLOW-.9f+.95f*smooth(-3,.2f,b),h,smooth(.0f,7.5f,b));}
  return h;}
// level pads under every building, so nothing floats or sinks
struct Pad{float x,z,c,s,hx,hz,y,rise;}; inline Pad gPad[200]; inline int nPad=0;
inline float padSd(const Pad&p,float x,float z){float a=x-p.x,b=z-p.z;return sdBox(a*p.c+b*p.s,-a*p.s+b*p.c,p.hx,p.hz);}
inline float pad(V2 c,float yaw,float hx,float hz,float rise=0){Pad p{c.x,c.z,pfCos(yaw),pfSin(yaw),hx,hz,0,rise};p.y=groundRaw(c.x,c.z)+rise;if(nPad<200)gPad[nPad++]=p;else gOverflow=true;return p.y;}
// flights of steps let into a bank: the turf is cut away beneath them, and a visitor stands on the steps. Local +z runs down the flight
struct Cut{float x,z,c,s,hw,z0,z1,y0,y1;}; inline Cut gCut[8]; inline int nCut=0;
inline bool stepAt(float x,float z,float&h){for(int i=0;i<nCut;i++){const Cut&k=gCut[i];float a=x-k.x,b=z-k.z,u=a*k.c+b*k.s,v=-a*k.s+b*k.c;if(abs_(u)<k.hw&&v>=k.z0&&v<k.z1){h=mix(k.y0,k.y1,(v-k.z0)/(k.z1-k.z0));return true;}}return false;}
inline float ground(float x,float z){float h=groundRaw(x,z);for(int i=0;i<nPad;i++){const Pad&p=gPad[i];float e=p.hx+p.hz+10;if(abs_(x-p.x)>e||abs_(z-p.z)>e)continue;float d=padSd(p,x,z);if(d<9)h=mix(h,p.y,smooth(p.rise>.8f?p.rise*2.2f:7.5f,.6f,d));}
  for(int i=0;i<nCut;i++){const Cut&k=gCut[i];float a=x-k.x,b=z-k.z,u=abs_(a*k.c+b*k.s),v=-a*k.s+b*k.c;if(u<k.hw+1.4f&&v>=k.z0&&v<k.z1){float y=mix(k.y0,k.y1,(v-k.z0)/(k.z1-k.z0))-.34f;if(y<h)h=mix(y,h,smooth(k.hw+.1f,k.hw+1.4f,u));}}return h;}
inline float builtSd(float x,float z){float d=40;for(int i=0;i<nPad;i++){const Pad&p=gPad[i];float e=p.hx+p.hz+12;if(abs_(x-p.x)>e||abs_(z-p.z)>e)continue;d=min_(d,padSd(p,x,z));}return d;}
// ---- the walks, from the plan itself ----
inline float gPlan[PLW*PLH],gTmp[PLW*PLH];
inline void edt(float*f,int w,int h){ // exact squared distance (Felzenszwalb & Huttenlocher), rows then columns
  static float in[2048],z[2049];static int v[2048];auto line=[&](float*p,int n,int st){for(int i=0;i<n;i++)in[i]=p[i*st];int k=0;v[0]=0;z[0]=-1e18f;z[1]=1e18f;
    for(int q=1;q<n;q++){float s;for(;;){int r=v[k];s=((in[q]+(float)q*q)-(in[r]+(float)r*r))/(2.f*(q-r));if(s<=z[k]&&k>0)k--;else break;}if(s<=z[k]){v[0]=q;k=0;z[0]=-1e18f;z[1]=1e18f;}else{k++;v[k]=q;z[k]=s;z[k+1]=1e18f;}}
    k=0;for(int q=0;q<n;q++){while(z[k+1]<q)k++;float d=(float)(q-v[k]);p[q*st]=d*d+in[v[k]];}};
  for(int j=0;j<h;j++)line(f+j*w,w,1);for(int i=0;i<w;i++)line(f+i,h,w);}
// The road that sweeps across the lawn between Education and Commerce. M01 prints it, but its ink seals it off from the traced mask; edges read off S39 on the ground plane (map pixels)
constexpr V2 RD_MAIN[]={{498,419},{492,424},{488,431},{483.5f,443},{478.3f,458},{477,469},{468.5f,467},{465,457.6f},{469.5f,448.5f},{472,448.5f},{474.4f,447},{476.4f,441},{480,429},{484,422},{488,418.5f}};
constexpr V2 RD_NW[]={{461,419},{465,428},{468,440},{469.5f,448.5f},{471,458},{465,457.6f},{463,453},{461,446},{455,436},{452,424},{455,417}};
constexpr V2 RD_PORCH[]={{478,467},{468.5f,467},{467,471},{461,472.4f},{452,473},{447,475.6f},{405,476},{405,480},{452,479.6f},{458,480},{467,480.5f},{474,482},{477,480},{481,474}};
constexpr V2 RD_EAST[]={{476,465},{480,461.6f},{485,467},{494,474},{503,481},{508,490},{508,540},{512,552},{504,552},{503,492},{500,489},{490.5f,480.3f},{483.7f,473.2f},{478.8f,468.4f}};
constexpr V2 LAWN_BED[]={{463,406},{461.5f,419},{465,428},{468,440},{469.8f,447.5f},{472,447.5f},{474.4f,446.5f},{476.4f,441},{480,429},{484,422},{488,416},{489,406}}; // the lawn with the round bed, which the traced mask cuts through
inline void planInit(){static u8 bit[PLW*PLH];const u8*r=PLAN+PLH;for(int j=0;j<PLH;j++){int x=0,on=0;for(int k=0;k<PLAN[j];k++){int v=0;while(*r==255){v+=255;r++;}v+=*r++;int e=x+v;for(;x<e;x++)bit[j*PLW+x]=on;on^=1;}for(;x<PLW;x++)bit[j*PLW+x]=0;}
  for(int j=328;j<486;j++)for(int i=345;i<460;i++){float a=i+PLX,b=j+PLY;if(min_(min_(sdPoly(RD_MAIN,a,b),sdPoly(RD_NW,a,b)),min_(sdPoly(RD_PORCH,a,b),sdPoly(RD_EAST,a,b)))<0)bit[j*PLW+i]=1;if(sdPoly(LAWN_BED,a,b)<0)bit[j*PLW+i]=0;}
  for(int i=0;i<PLW*PLH;i++){gPlan[i]=bit[i]?0:1e6f;gTmp[i]=bit[i]?1e6f:0;}edt(gPlan,PLW,PLH);edt(gTmp,PLW,PLH);for(int i=0;i<PLW*PLH;i++)gPlan[i]=clamp(sqrt_(gPlan[i])-sqrt_(gTmp[i]),-14,14)*.9237f;
  for(int pass=0;pass<2;pass++){for(int j=0;j<PLH;j++)for(int i=0;i<PLW;i++){float a=0;for(int k=-1;k<=1;k++)a+=gPlan[j*PLW+(int)clamp(i+k,0,PLW-1)]*(k?1.f:2.f);gTmp[j*PLW+i]=a*.25f;}
    for(int j=0;j<PLH;j++)for(int i=0;i<PLW;i++){float a=0;for(int k=-1;k<=1;k++)a+=gTmp[(int)clamp(j+k,0,PLH-1)*PLW+i]*(k?1.f:2.f);gPlan[j*PLW+i]=a*.25f;}}}
inline float planBase(float x,float z){float u=x/.9237f+643.6f-PLX,v=z/.9237f+571.4f-PLY;if(u<0||v<0||u>PLW-2||v>PLH-2)return 14;int i=(int)u,j=(int)v;float a=u-i,b=v-j;const float*q=gPlan+j*PLW+i;return mix(mix(q[0],q[1],a),mix(q[PLW],q[PLW+1],a),b)-.35f;}
// Plate 42 was taken from this junction of walks, 2.4 m up. The spot is solved from the bearings of the castle, Machinery Hall and the Negro Building and from the edges of
// the walk in the foreground; the buildings then miss by about 32 px in 1528. The planted bed at its lower right reaches some 4 m further into the walk than the lawn M01 draws there
constexpr V2 EYE42=M(605,413),AIM42=M(701.7f,387.7f);
constexpr V2 BED42[]={M(606.5f,418),M(608.3f,412.6f),M(611.6f,411),M(615,411.1f),M(618.4f,411.9f),M(619.8f,413.6f),M(619.4f,418),M(613,420)};
inline float bed42(float x,float z){V2 c=EYE42;if(x<c.x-4||x>c.x+20||z<c.z-8||z>c.z+13)return 6;return sdPoly(BED42,x,z);}
inline float planSd(float x,float z){float p=planBase(x,z),b=bed42(x,z);return b<4?max_(p,-b):p;}
// the edge of the flat top of the grotto mound in direction a, or that many metres inside it
inline V2 crestEdge(float a,float inside){V2 c{45.f,-165.5f},d{pfCos(a),pfSin(a)};float r=2;while(r<16&&ground(c.x+d.x*r,c.z+d.z*r)>8.5f)r+=.25f;return c+d*(r-inside);}
inline V2 at42(float ahead,float right){V2 d=AIM42-EYE42;d=d*(1/len(d));return{EYE42.x+d.x*ahead-d.z*right,EYE42.z+d.z*ahead+d.x*right};}
constexpr V2 SEAT42=M(621.6f,413.2f);constexpr float SEATYAW42=-.35f; // the settee just past its tip
// ---- paths (polyline, half width) ----
struct Path{const V2*p;int n;float w;};
constexpr V2 PI1[]={fromLocal(-3.5f,-.2f),fromLocal(0,.12f),fromLocal(4.2f,.36f),fromLocal(6.2f,.12f),fromLocal(8.0f,.35f),fromLocal(10.4f,.95f),fromLocal(12.3f,2.3f),fromLocal(13.0f,4.2f),fromLocal(13.3f,7.2f),fromLocal(13.4f,10.4f)};
constexpr V2 PI2[]={fromLocal(8.2f,-.3f),fromLocal(10.6f,-1.5f),fromLocal(14,-1.6f),fromLocal(19,-3.2f),fromLocal(24.5f,-5.6f),fromLocal(28.2f,-6),fromLocal(29.6f,-1.5f),fromLocal(30,4.6f),fromLocal(26.6f,7),fromLocal(20,8.8f),fromLocal(13.4f,10.4f)};
constexpr V2 PI3[]={fromLocal(-3.5f,-.4f),fromLocal(-1.7f,2.6f),fromLocal(1.7f,9.8f),fromLocal(4.4f,11.4f),fromLocal(13.4f,10.4f)};
constexpr V2 PI5[]={fromLocal(5.4f,.3f),fromLocal(6.5f,2.0f),fromLocal(6.9f,4.2f),fromLocal(7.4f,7.0f),fromLocal(4.4f,11.4f)};
constexpr V2 PI4[]={fromLocal(-.6f,-.2f),{149.0f,-165.4f}};
#define PT(a,w) {a,(int)(sizeof(a)/sizeof(V2)),w}
constexpr Path PATHS[]={PT(PI1,.84f),PT(PI2,.78f),PT(PI3,.8f),PT(PI4,.8f),PT(PI5,.55f)};
constexpr int ISLEPATH0=0;
inline float pathDist(float x,float z,int from,int to){float d=1e9f;for(int k=from;k<to;k++){const Path&p=PATHS[k];for(int i=0;i+1<p.n;i++){V2 a=p.p[i],b=p.p[i+1];
   if(x<min_(a.x,b.x)-12||x>max_(a.x,b.x)+12||z<min_(a.z,b.z)-12||z>max_(a.z,b.z)+12)continue; d=min_(d,dseg(a,b,x,z)-p.w);}}return d;}
inline float pathSd(float x,float z){return sdGarden(x,z)<2?pathDist(x,z,ISLEPATH0,(int)(sizeof(PATHS)/sizeof(Path))):planSd(x,z);}
// planted beds on the island: the ground the photo shows covered by low dark foliage
inline float bedSd(float x,float z){V2 c=local(x,z);float n=(vnoise(x*1.7f,z*1.7f)-.5f)*.5f;
  auto E=[&](float d,float r,float a,float b){return len(V2{(c.x-d)/a,(c.z-r)/b})*min_(a,b)-min_(a,b);};
  float core=min_(E(16.6f,3.2f,3.3f,5.4f),E(12.6f,-.05f,2.6f,1.0f)); core=min_(core,E(23.5f,1.0f,3.4f,4.6f)); // central mound with its tongue toward the camera
  return min_(core,E(10.0f,3.55f,1.9f,1.75f))+n;}
