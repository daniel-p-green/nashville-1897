// Heads for close range. One smooth solid per person (skull, jaw, cheeks, nose, lips, sockets, neck) is described by distance, and every
// patch of skin, lid, lip, brow, hair and beard is laid on that same solid, so nothing shows a join. The numbers in FACES are invented
// variations on ordinary adult proportions: no face is taken from a photograph or stands for a real person.
#pragma once
#include "geo.hpp"
// each field runs about -1..1 around an average head
struct Face{float w,jaw,chin,cheek,noseW,noseL,bridge,lip,mouth,brow,eye,tilt,fat,age;u32 iris;u8 beard,curl;u32 glove;}; // beard: 1 moustache, 2 short beard, 3 chin beard, 4 long beard, 5 light moustache. curl: tightly curled hair
struct HeadS{Face f;bool w;float kid;};
inline float smin(float a,float b,float k){float h=max_(k-abs_(a-b),0.f)/k;return min_(a,b)-h*h*k*.25f;} inline float smax(float a,float b,float k){return -smin(-a,-b,k);}
inline float dEll(V3 p,V3 c,V3 r){p=p-c;V3 a{p.x/r.x,p.y/r.y,p.z/r.z},b{a.x/r.x,a.y/r.y,a.z/r.z};float k=len(a),q=len(b);return q<1e-6f?-min_(r.x,min_(r.y,r.z)):k*(k-1)/q;}
inline float dCap(V3 p,V3 a,V3 b,float r0,float r1){V3 q=p-a,d=b-a;float t=clamp(dot(q,d)/dot(d,d),0,1);return len(q-d*t)-mix(r0,r1,t);}
inline V3 eyeC(const HeadS&h){return{.0315f+.0010f*h.f.w,.1125f,.0632f};} constexpr float EYER=.0128f;
inline float headD(V3 p,const HeadS&h){const Face&f=h.f;float W=h.w?1.f:0.f,x=abs_(p.x);p.x=x;float ag=max_(f.age,0.f),K=h.kid;
  float d=dEll(p,{0,.142f,-.014f},{.0735f+.0030f*f.w,.081f,.092f});
  d=smin(d,dEll(p,{0,.120f,.012f},{.0635f+.0034f*f.w,.084f,.0735f}),.030f);
  d=smin(d,dEll(p,{0,.062f,.020f},{.0510f+.0035f*f.jaw+.0050f*f.fat+.003f*K-.0025f*W,.056f,.052f}),.034f);
  d=smin(d,dCap(p,{.0425f+.0035f*f.jaw+.0030f*f.fat-.0055f*W,.043f-.003f*ag,.002f},{.0105f+.0040f*f.jaw-.0020f*W,.0125f-.0030f*f.chin+.004f*K,.0600f},.0150f+.0025f*f.fat,.0130f),.034f);
  d=smin(d,dCap(p,{.0430f+.0030f*f.jaw+.0030f*f.fat-.0050f*W,.045f,.000f},{.0500f+.0020f*f.w,.088f,.002f},.0135f+.0020f*f.fat,.0140f),.030f);
  d=smin(d,dEll(p,{0,.0125f-.0036f*f.chin+.009f*K,.0655f+.0030f*f.chin-.0020f*K},{.0155f+.0020f*f.jaw-.0015f*W,.0135f,.0150f}),.016f);
  d=smin(d,dEll(p,{.0425f+.0020f*f.w,.0840f,.0480f},{.0170f,.0150f+.002f*f.fat,.0190f+.0022f*f.cheek+.002f*f.fat}),.034f);
  d=smin(d,dEll(p,{0,.0465f,.0600f},{.0285f,.0245f,.0248f}),.016f);
  if(ag>.3f)d=smin(d,dEll(p,{.0330f,.0220f,.0380f},{.0110f+.0030f*ag,.0140f,.0170f+.0030f*ag}),.020f);
  d=smin(d,dCap(p,{.0090f,.1285f,.0765f+.0012f*f.brow-.0015f*W},{.0440f,.1275f,.0560f+.0010f*f.brow-.0010f*W},.0080f,.0085f),.016f);
  d=smax(d,-dEll(p,{.0310f,.1125f,.0960f},{.0200f,.0120f,.0172f+.0010f*f.brow+.0010f*ag}),.012f);
  V3 E=eyeC(h);d=smin(d,len(p-E)-(EYER+.0014f),.0045f);
  if(ag>.2f)d=smin(d,dEll(p,{.0300f,.0990f,.0660f},{.0120f,.0045f,.0070f}),.006f*ag);
  // nose: bridge, tip, wings, then the nostrils
  float nb=.0018f*f.bridge-.0026f*K,nt=.0725f-.0030f*f.noseL+.0030f*K,nz=.0962f+.0018f*f.bridge+.0010f*f.noseL-.0040f*K,nr=.0088f+.0010f*f.noseW-.0008f*W;
  float n=dCap(p,{0,.1200f,.0742f+nb},{0,.0830f,.0905f+nb*.8f-.002f*K},.0056f,.0070f+.0005f*f.noseW);
  n=smin(n,dEll(p,{0,nt,nz},{nr+.0008f,nr*.92f,nr+.0004f}),.010f);n=smin(n,dEll(p,{.0112f+.0033f*f.noseW-.0008f*W,nt-.0040f,.0868f},{.0062f+.0008f*f.noseW,.0070f,.0092f}),.0060f);
  d=smin(d,n,.0095f);d=smax(d,-dEll(p,{.0064f+.0018f*f.noseW-.0004f*W,nt-.0098f,.0922f},{.0030f+.0006f*f.noseW,.0042f,.0056f}),.0030f);
  d=smax(d,-dCap(p,{0,.0635f,.0900f},{0,.0540f,.0900f},.0028f,.0032f),.0045f);
  // lips
  float l=1+.26f*f.lip-.18f*ag,mw=.0012f*f.mouth-.0010f*W-.003f*K;
  d=smin(d,dCap(p,{.0040f,.0505f+.0004f*l,.0808f+.0006f*f.lip},{.0215f+mw,.0458f,.0705f},.0050f*l,.0026f),.0060f);
  d=smin(d,dCap(p,{0,.0396f-.0005f*l,.0800f+.0007f*f.lip},{.0190f+mw,.0438f,.0712f},.0060f*l,.0030f),.0050f);
  d=smax(d,-dCap(p,{0,.0453f,.0912f},{.0240f+mw,.0452f-.0010f*ag,.0790f},.0013f,.0010f),.0030f);
  d=smax(d,-dEll(p,{.0262f+mw,.0452f-.001f*ag,.0790f},{.0028f-.0010f*K,.0032f-.0014f*K,.0046f-.0026f*K}),.0070f);
  d=smax(d,-dCap(p,{.0160f+.002f*f.noseW,.0720f,.0880f},{.0290f+mw,.0480f,.0790f},.0020f,.0020f+.0010f*ag),.006f+.004f*ag);
  // neck, leaning forward
  float r=(h.w?.0425f:.0468f)+.004f*f.fat-.007f*K;d=smin(d,dCap(p,{0,-.100f,h.w?-.032f:-.011f},{0,.045f,h.w?-.011f:-.012f},r+(h.w?.005f:.002f),r),.018f);
  return d;}
inline V3 headN(V3 p,const HeadS&h,float e=.0007f){float a=headD(p+V3{e,-e,-e},h),b=headD(p+V3{-e,-e,e},h),c=headD(p+V3{-e,e,-e},h),d=headD(p+V3{e,e,e},h);return norm(V3{a-b-c+d,-a-b+c+d,-a+b-c+d});}
constexpr V3 HC{0,.100f,0};
inline V3 onHead(V3 dir,const HeadS&h,V3 o=HC,float t=.165f){dir=norm(dir);for(int i=0;i<26;i++){float d=headD(o+dir*t,h);t-=d*.86f;if(abs_(d)<.00006f)break;}return o+dir*t;}
// the front of the face straight ahead of (x,y)
inline V3 onFace(float x,float y,const HeadS&h){return onHead({0,0,1},h,{x,y,0},.125f);}
inline float headAO(V3 p,V3 n,const HeadS&h){float o=0,w=1;constexpr float T[]={.004f,.010f,.022f,.042f};for(float t:T){o+=max_(t-headD(p+n*t,h),0.f)/t*w;w*=.62f;}return clamp(1-o*.42f,.16f,1);}
struct Hue{float r,g,b;}; inline Hue hue(Col c){return{(float)c.r,(float)c.g,(float)c.b};} inline Hue operator*(Hue a,Hue b){return{a.r*b.r,a.g*b.g,a.b*b.b};} inline Hue mixH(Hue a,Hue b,float t){return{mix(a.r,b.r,t),mix(a.g,b.g,t),mix(a.b,b.b,t)};}
// one vertex with its own colour and shade. v carries what the surface is: 0 skin, 1 hair, 2 tight curls, 3 eye, 4 leather (v = kind*16 + pattern)
inline u32 vtx(V3 p,V3 n,Hue c,float ao,float u,float v,int kind=0){u32 k=vert(p,n,clamp(u,0,7.9f),v+kind*16);Vtx&q=gV[k];q.c[0]=(u8)clamp(c.r,0,255);q.c[1]=(u8)clamp(c.g,0,255);q.c[2]=(u8)clamp(c.b,0,255);q.c[3]=(u8)clamp(ao*255,0,255);return k;}
inline float bell(float x,float w){x/=w;return pfExpN(x*x);}
constexpr int HR=44,HC2=36,HCN=2*HC2+1; // rows from under the hat to under the jaw, columns from the nose round to the back
inline V3 gHP[HR][HC2+1],gHN[HR][HC2+1]; inline float gHA[HR][HC2+1],gAz[HC2+1]; inline bool gCov[HR][HCN]; // skin well under the hair is never drawn
struct HeadB{HeadS h;Hue skin,hair,lipc;float s,y,cz,dark;
  V3 put(V3 p)const{return{p.x*s,y+p.y*s,cz+p.z*s};}
  float almond(V3 p,float&dx,float&dy)const{V3 E=eyeC(h);float k=1+.07f*h.f.eye+.10f*h.kid;dx=(abs_(p.x)-E.x)/(.0133f*k);dy=(p.y-E.y-.0016f*dx*(1+.5f*h.f.tilt))/k;float m=max_(1-dx*dx,0.f),g=sqrt_(sqrt_(m)),lid=(dy>0?.0044f-.0008f*max_(h.f.age,0.f):.0050f)*max_(g*g*g,.05f);return sqrt_(dx*dx*.0f+(dy/lid)*(dy/lid))*(m>0?1:0)+(m>0?0:9);}
  Hue tint(V3 p)const{float x=abs_(p.x),y_=p.y;if(p.z<-.02f)return skin;float warm=.5f*bell(x-.043f,.017f)*bell(y_-.078f,.017f)+.55f*bell(x,.014f)*bell(y_-.075f,.012f)+.35f*bell(y_-.012f,.010f)*bell(x,.018f),cool=h.w||h.kid>0?0:.75f*smooth(.066f,.040f,y_)*smooth(.066f,.030f,abs_(x-.0f)>.022f?0.03f:.05f);
    float n=fbm(p.x*95+7,p.y*95+p.z*40),m=fbm(p.x*310+3,p.y*310+p.z*90);float k=mix(1.f,.55f,dark)*(h.w?1.f:.60f);Hue c=skin*Hue{1+.035f*warm*k+.03f*(n-.5f),1-.085f*warm*k+.035f*(n-.5f)+.03f*(m-.5f),1-.095f*warm*k+.035f*(n-.5f)+.04f*(m-.5f)};
    float eye=bell(x-.031f,.017f)*bell(y_-.1165f,.0085f),bag=bell(x-.028f,.012f)*bell(y_-.1015f,.0045f);c=c*Hue{1-.07f*eye-.05f*bag,1-.10f*eye-.08f*bag,1-.09f*eye-.05f*bag};
    if(cool>0){float q=cool*.5f*(1-.6f*dark);c=c*Hue{1-.16f*q,1-.10f*q,1-.05f*q};}
    float ag=max_(h.f.age,0.f);if(ag>0){float w=0;for(int i=0;i<3;i++)w+=bell(y_-.1420f-.0085f*i-.003f*pfCos(x*50+i),.0011f)*smooth(.045f,.02f,x);w+=.8f*bell(abs_(y_-.1115f-(x-.049f)*.35f),.0010f)*smooth(.047f,.050f,x)*smooth(.060f,.054f,x);c=c*Hue{1-.16f*w*ag,1-.20f*w*ag,1-.20f*w*ag};}
    return c;}
  void grid(){constexpr float D=PI/180;for(int i=0;i<=HC2;i++)gAz[i]=D*(i<=20?38.f*i/20:i<=29?38+47.f*(i-20)/9:85+95.f*(i-29)/7);
    constexpr float top[]={64,52,43,35,29,25};for(int j=0;j<HR;j++){float e=D*(j<6?top[j]:j<40?22-62.f*(j-6)/33:-46-7.f*(j-40));for(int i=0;i<=HC2;i++){V3 d{pfSin(gAz[i])*pfCos(e),pfSin(e),pfCos(gAz[i])*pfCos(e)};V3 p=onHead(d,h),n=headN(p,h);gHP[j][i]=p;gHN[j][i]=n;gHA[j][i]=headAO(p,n,h);}}}
  static V3 flip(V3 p,int q){return q<HC2?V3{-p.x,p.y,p.z}:p;}
  void skinMesh(){Paint pt(gC,SKIN);static int id[HR][HCN];for(auto&r:id)for(int&k:r)k=-1;auto V=[&](int j,int q){if(id[j][q]>=0)return (u32)id[j][q];int i=q<HC2?HC2-q:q-HC2;V3 p=flip(gHP[j][i],q),n=flip(gHN[j][i],q);float dx,dy,a=almond(p,dx,dy);bool in=p.z>.04f&&abs_(dx)<1.02f&&a<1.25f;Hue c=tint(p);if(p.z>.06f){float u=p.x/(.0236f+.0012f*h.f.mouth-.0010f*(h.w?1:0)-.003f*h.kid),m=max_(1-u*u,0.f),l=1+.26f*h.f.lip,dy2=p.y-.0453f;if(m>.02f&&dy2<.0088f*l*sqrt_(m)&&dy2>-.0108f*l*sqrt_(m))p=p-n*.0046f;}if(in){p=p-n*.0110f;c={112,96,88};}return (u32)(id[j][q]=(int)vtx(put(p),n,c,gHA[j][i],4+p.x*22,8+p.y*22));};
    for(int j=0;j+1<HR;j++)for(int i=0;i<HCN-1;i++)if(!(gCov[j][i]&&gCov[j][i+1]&&gCov[j+1][i]&&gCov[j+1][i+1])){u32 a=V(j,i),b=V(j,i+1),c=V(j+1,i+1),d=V(j+1,i);tri(a,b,c);tri(a,c,d);}
    // neck, down inside the collar
    u32 b=(u32)nV;constexpr int S=22;constexpr float OY[]={-.085f,-.055f,-.030f,.015f,.015f,.015f,.015f},EL[]={0,0,0,-.80f,-.52f,-.29f,-.08f};for(int j=0;j<7;j++)for(int i=0;i<=S;i++){float a=2*PI*(i%S)/S;V3 o{0,OY[j],-.024f+.0015f*j},p=onHead({pfSin(a)*pfCos(EL[j]),pfSin(EL[j]),pfCos(a)*pfCos(EL[j])},h,o,.10f),n=headN(p,h);vtx(put(p),n,tint(p),headAO(p,n,h),4+p.x*22,8+p.y*22);}for(int j=0;j<6;j++)for(int i=0;i<S;i++){u32 a=b+j*(S+1)+i;tri(a,a+1,a+S+2);tri(a,a+S+2,a+S+1);}}
  void eyes(){Paint pt(gC,SKIN);V3 E=eyeC(h);float kz=1+.07f*h.f.eye+.10f*h.kid,ag=max_(h.f.age,0.f);for(int e=-1;e<=1;e+=2){auto M_=[&](V3 p){p.x*=e;return p;};
      // the eye itself: pupil, iris with its dark rim, white
      {constexpr float R[]={0,.0016f,.0016f,.0036f,.0056f,.0062f,.0062f,.0092f,.0122f,.0150f};constexpr int NR=10,S=18;Hue ir=hue(hex(h.f.iris))*Hue{.82f,.76f,.72f},wh{160,150,140},bk{9,7,6};u32 b=(u32)nV;float gx=.0006f*(-e);
        for(int j=0;j<NR;j++)for(int i=0;i<=S;i++){float a=2*PI*(i%S)/S,x=R[j]*pfCos(a)*(j<7?1:1)+(j<7?gx*0:0),y_=R[j]*pfSin(a);float r2=x*x+y_*y_;V3 p{E.x+x,E.y+y_,0};V3 s=onFace(p.x,p.y,h);float pz=E.z+EYER-min_(r2/(2*EYER)*1.02f,.0046f);p.z=min_(pz,s.z-.0011f);V3 n=norm(V3{x*70*.012f,y_*70*.012f,1-r2*2600*.5f>.2f?1.f:.6f});n=norm(V3{x/EYER,y_/EYER,sqrt_(max_(1-r2/(EYER*EYER),.12f))});
          Hue c=j<2?bk:j==2?ir*Hue{.55f,.55f,.55f}:j==3?ir*Hue{1.15f,1.15f,1.15f}:j==4?ir*Hue{.8f,.8f,.8f}:j==5?ir*Hue{.34f,.34f,.36f}:wh;if(j>=6){float q=smooth(-.0112f,-.0132f,x);c=mixH(c,mixH(skin,Hue{170,120,110},.35f)*Hue{.86f,.80f,.80f},q);}
          float lid=smooth(.0060f,-.0005f,y_);vtx(put(M_(p)),M_(n),c*Hue{.42f+.58f*lid,.40f+.60f*lid,.40f+.60f*lid},.45f+.50f*lid,4,8,3);}
        for(int j=0;j+1<NR;j++)if(j!=1&&j!=5)for(int i=0;i<S;i++){u32 a=b+j*(S+1)+i;tri(a,a+1,a+S+2);tri(a,a+S+2,a+S+1);}}
      // lids: rings running out from the edge of the opening until they sink into the face
      {constexpr float Q[]={.94f,1.0f,1.05f,1.24f,1.50f,1.85f,2.25f};constexpr float O[]={-.0022f,.0002f,.0007f,.0006f,.0004f,.0002f,-.0005f};constexpr int NR=7,S=22;u32 b=(u32)nV;
        for(int j=0;j<NR;j++)for(int i=0;i<=S;i++){float a=2*PI*(i%S)/S,cx=pfCos(a),sy=pfSin(a);float ex=cx*.0133f*kz,m=max_(1-cx*cx,0.f),g=sqrt_(sqrt_(m)),up=sy>0?.0044f-.0008f*ag:.0050f,ly=up*g*g*g*(sy>0?1.f:-1.f)*kz+.0016f*cx*(1+.5f*h.f.tilt)*kz;float q=Q[j],k=q-1;V3 p=onFace(E.x+ex*(1+k*.42f),E.y+ly+(j?k*.0050f*(sy>0?1:-1)*sqrt_(m):ly*-.05f),h),n=headN(p,h);Hue c=tint(p);float ao=headAO(p,n,h);if(j<2){c=c*Hue{.66f,.56f,.54f};if(sy>0){c=c*Hue{.42f,.40f,.42f};}n=norm(n+V3{0,sy>0?-.6f:.7f,0});ao*=.8f;}else if(j==2&&sy>0)c=c*Hue{.60f,.55f,.55f};else if(j==4&&sy>0){float cr=.10f+.08f*ag;c=c*Hue{1-cr,1-cr*1.2f,1-cr*1.2f};}
          vtx(put(M_(p+n*O[j]*(j?1:0)-(j?V3{0,0,0}:V3{0,0,.0024f}))),M_(n),c,ao,4+e*p.x*22,8+p.y*22);}
        for(int j=0;j+1<NR;j++)for(int i=0;i<S;i++){u32 a=b+j*(S+1)+i;tri(a,a+1,a+S+2);tri(a,a+S+2,a+S+1);}}
      // lashes, a short dark fringe on the upper lid
      {u32 b=(u32)nV;constexpr int S=9;for(int i=0;i<=S;i++){float cx=mix(-.80f,1.02f,(float)i/S),m=max_(1-cx*cx,0.f),g=sqrt_(sqrt_(m)),y_=E.y+(.0044f-.0008f*ag)*g*g*g*kz+.0016f*cx*kz;V3 p=onFace(E.x+cx*.0133f*kz,y_,h),n=headN(p,h);Hue c=mixH(hair,Hue{16,12,10},.7f);float L=(h.w?.0036f:.0026f)*smooth(-1.f,.4f,cx)*smooth(1.12f,.72f,cx);vtx(put(M_(p+V3{0,.0002f,.0003f})),M_(n),c,.6f,4,8,1);vtx(put(M_(p+V3{cx*.0016f,-.0004f,1*L})),M_(n),c,.6f,4,8,1);}for(int i=0;i<S;i++){u32 a=b+i*2;tri(a,a+2,a+3);tri(a,a+3,a+1);}}
      // brow
      {u32 b=(u32)nV;constexpr int S=11,T=4;for(int i=0;i<=S;i++){float t=(float)i/S,x=mix(.0115f,.0475f,t),y0=(h.w?.1262f:.1248f)-.0011f*h.f.brow+(h.w?.0050f:.0034f)*pfSin(PI*.5f*min_(t/.64f,1.f))-.0052f*smooth(.62f,1.f,t)*(h.w?.85f:.55f),wd=(h.w?.0024f:.0034f)*(1+.18f*h.f.brow)*smooth(-.12f,.18f,t)*(1-.72f*t*t);for(int j=0;j<=T;j++){float v=2.f*j/T-1;V3 p=onFace(x,y0+v*wd*1.5f,h),n=headN(p,h);float k=(1-v*v)*smooth(0,.10f,t)*smooth(1,.86f,t);float st=.82f+.18f*pfSin(i*2.7f+j*1.9f);vtx(put(M_(p+n*(.0002f+.0010f*k))),M_(n),mixH(tint(p),hair*Hue{.88f,.88f,.88f},clamp(k*1.25f*st,0,.92f)),headAO(p,n,h),t*2+4,v*.3f+8,j>0&&j<T&&0?1:0);}}
        for(int i=0;i<S;i++)for(int j=0;j<T;j++){u32 a=b+i*(T+1)+j;tri(a,a+1,a+T+2);tri(a,a+T+2,a+T+1);}}
      ear(e);}}
  void ear(int e){V3 o=onHead({1,.02f,-.10f},h);constexpr int S=18,NR=9;constexpr float R[]={0,.24f,.44f,.60f,.74f,.86f,.95f,1.0f,.90f},Z[]={-.0075f,-.0070f,-.0030f,.0022f,-.0010f,.0026f,.0034f,.0008f,-.0050f};static V3 P[NR][S+1];float k=.94f-.06f*h.kid+.05f*max_(h.f.age,0.f);
    for(int j=0;j<NR;j++)for(int i=0;i<=S;i++){float a=2*PI*(i%S)/S,cx=pfCos(a),sy=pfSin(a),r=R[j];float hw=(sy>0?.0170f:.0170f-.0030f*sy*sy)*k,hh=.0310f*k;float f=cx*r*hw,u=sy*r*hh; // f forward
      float low=smooth(-.35f,-.85f,sy),front=smooth(.35f,.95f,cx);float z=mix(Z[j],j<3?-.001f:j==8?-.004f:.0014f,low);z=mix(z,j<3?Z[j]*.5f:-.0010f,front*(j>3?1.f:.4f));float out=.0025f+(hw-f)*.33f+z;P[j][i]={o.x-.0034f+out,.0935f+u,-.0100f+f*.94f-u*.20f-z*.25f};}
    Paint pt(gC,SKIN);u32 b=(u32)nV;for(int j=0;j<NR;j++)for(int i=0;i<=S;i++){int q=i%S;V3 t=P[j][(q+1)%S]-P[j][(q+S-1)%S],r=P[min_(j+1,NR-1)][q]-P[max_(j-1,0)][q];V3 n=j?norm(cross(r,t)):V3{1,0,0};if(j<8&&n.x<-.2f)n=n*-1;if(j==8)n=norm(V3{-.7f,0,-.7f});Hue c=skin*Hue{.90f,.84f+.03f*dark,.82f+.05f*dark};float ao=j<2?.42f:j==2?.62f:j==4?.72f:.95f;V3 p=P[j][i];p.x*=e;n.x*=e;vtx(put(p),n,c,ao,4+p.z*22,8+p.y*22);}
    for(int j=0;j+1<NR;j++)for(int i=0;i<S;i++){u32 a=b+j*(S+1)+i;tri(a,a+1,a+S+2);tri(a,a+S+2,a+S+1);}}
  void mouth(){Paint pt(gC,SKIN);float ag=max_(h.f.age,0.f),l=1+.26f*h.f.lip-.18f*ag,hw=.0236f+.0012f*h.f.mouth-.0010f*(h.w?1:0)-.003f*h.kid;constexpr int S=20,NR=10;u32 b=(u32)nV;
    for(int j=0;j<NR;j++)for(int i=0;i<=S;i++){float u=2.f*i/S-1,m=max_(1-u*u,0.f),g=sqrt_(m),ys=.0453f+.0009f*bell(u,.16f)-.0005f*bell(abs_(u)-.45f,.22f)-.0009f*ag*u*u-.0002f;float hu=(.0082f*l)*mix(g,m,.55f)-.0011f*bell(u,.13f)+.0002f,hd=(.0104f*l)*mix(g,m,.40f)+.0002f;
      const float Y[]={hu+.0032f,hu+.0006f,hu-.0004f,hu*.50f,.0007f,-.0002f,-hd*.45f,-hd+.0006f,-hd-.0006f,-hd-.0034f};V3 p=onFace(u*hw,ys+Y[j],h),n=headN(p,h);Hue sk=tint(p),c=j==0||j==NR-1?sk:j==1||j==8?mixH(sk,lipc,.30f):lipc*Hue{j<5?.90f:1.02f,j<5?.90f:1.02f,j<5?.90f:1.02f};if(j==4||j==5)c=lipc*Hue{.62f,.58f,.60f};c=mixH(c,sk,smooth(.86f,1.f,abs_(u))*(j==4||j==5?.3f:1.f));
      float o=j==0||j==NR-1?-.0004f:j==4||j==5?-.0005f:.0004f;vtx(put(p+n*o),n,c,headAO(p,n,h),4+p.x*22,8+p.y*22,j>1&&j<8?0:0);}
    for(int j=0;j+1<NR;j++)for(int i=0;i<S;i++){u32 a=b+j*(S+1)+i;tri(a,a+1,a+S+2);tri(a,a+S+2,a+S+1);}}
  // a coat of hair on the grid: H gives its depth at a point (below zero: none), colour thins out toward the edge
  // signed distance from a hairline y=line(angle), so steep edges at the temple stay as clean as level ones
  template<class F> static float past(F line,float y,float a){float g=(line(a+.03f)-line(a-.03f))/(.06f*.078f);return (y-line(a))/sqrt_(1+g*g);}
  template<class F> void shell(F H,int kind,Hue col,float soft,float us,float vs){static V3 P[HR][HCN];static float T[HR][HCN];static int id[HR][HCN];for(int j=0;j<HR;j++)for(int q=0;q<HCN;q++){int i=q<HC2?HC2-q:q-HC2;V3 p=flip(gHP[j][i],q),n=flip(gHN[j][i],q);float t=H(p,q<HC2?-gAz[i]:gAz[i],j);T[j][q]=t;if(t>.0030f)gCov[j][q]=true;P[j][q]=p+n*max_(t,-.0045f);id[j][q]=-1;}
    Paint pt(gC,SKIN);auto V=[&](int j,int q){if(id[j][q]<0){int ql=q?q-1:HCN-2,qr=q<HCN-1?q+1:1;V3 n=norm(cross(P[min_(j+1,HR-1)][q]-P[max_(j-1,0)][q],P[j][qr]-P[j][ql]));V3 c=P[j][q]-V3{0,.09f,0};if(dot(n,c)<0)n=n*-1;int i=q<HC2?HC2-q:q-HC2;float az=(q<HC2?-gAz[i]:gAz[i]);float k=smooth(0,soft,T[j][q]);id[j][q]=(int)vtx(put(P[j][q]),n,mixH(mixH(tint(P[j][q]),col,.10f),col,k),mix(gHA[j][i],1.f,k*.6f)*mix(.62f,1.f,k),4+az*us,8+P[j][q].y*vs,kind);}return (u32)id[j][q];};
    for(int j=0;j+1<HR;j++)for(int q=0;q+1<HCN;q++)if(max_(max_(T[j][q],T[j+1][q]),max_(T[j][q+1],T[j+1][q+1]))>0){u32 a=V(j,q),b=V(j,q+1),c=V(j+1,q+1),d=V(j+1,q);tri(a,b,c);tri(a,c,d);}}
  void hairDo(){int kind=h.f.curl?2:1;auto low=[](float t,float a,float b,float x){return smooth(a,b,x)*t;};(void)low;
    if(h.w){ // drawn up from the brow, temples and nape into the crown of the hat
      shell([&](V3 p,float az,int){float a=abs_(az);auto line=[](float a){float t=a/1.45f;return a<1.45f?.1720f-.0025f*bell(a,.12f)-.0590f*t*t*t:mix(.1130f,.0400f,smooth(1.50f,2.75f,a));};float q=past(line,p.y,a)/.026f;if(q<0)return q*.022f;q=min_(q,1.f);float vol=mix(.0190f,.0235f,smooth(.4f,1.3f,a))*mix(1.f,.80f,smooth(1.9f,2.8f,a))*(1-.35f*h.kid);float wave=h.f.curl?.0006f*pfSin(az*31+p.y*190)+.0005f*pfSin(az*17-p.y*260):.0011f*pfSin(az*15+2.2f*pfSin(p.y*75+az*2))+.0016f*pfSin(p.y*120+az*3)*smooth(1.7f,.8f,a);return vol*mix(sqrt_(q*(2-q)),q*(2-q),.6f)*(1+.22f*bell(a,.9f)*smooth(.1f,.8f,q))+wave*q+.0004f;},kind,hair,.0070f,1.10f,14);}
    else shell([&](V3 p,float az,int){float a=abs_(az);auto line=[&](float a){return a<.84f?.1720f-.004f*a+.010f*max_(h.f.age,0.f)*(1-a):a<1.24f?mix(.1683f,.0980f-.012f*max_(h.f.brow,0.f),smooth(.84f,1.24f,a)):a<1.42f?(h.f.beard==2||h.f.beard==4?.0780f:.0930f):a<1.95f?mix(.1180f,.0900f,smooth(1.45f,1.95f,a)):mix(.0900f,.0340f,smooth(1.95f,2.75f,a));};float q=past(line,p.y,a)/mix(.020f,.052f,smooth(1.7f,2.4f,a));if(q<0)return q*.014f;q=min_(q,1.f);float vol=smooth(.200f,.150f,p.y)*(h.f.curl?.0062f:.0060f+.003f*smooth(1.2f,2.6f,a));float wave=h.f.curl?0:.0007f*pfSin(az*23+p.y*60);return vol*q*(2-q)+wave*q;},kind,hair,.0058f,1.10f,14);}
  // the back of the head: a woman's coiled knot, a girl's hair tied and left to hang
  void knot(){int kind=h.f.curl?2:1;Paint pt(gC,SKIN);u32 b=(u32)nV;if(h.kid<=0){constexpr int S=26,N=9;constexpr float R[]={.0385f,.0440f,.0430f,.0365f,.0310f,.0265f,.0190f,.0120f,.0020f},Z[]={-.0140f,.0010f,.0120f,.0195f,.0180f,.0235f,.0255f,.0225f,.0235f};V3 o{0,.1200f,-.1130f},X{1,0,0},Y_=norm(V3{0,1,-.10f}),Q=norm(V3{0,-.10f,-1});
      auto At=[&](int j,int i){j=(int)clamp(j,0,N-1);float a=2*PI*((i+S)%S)/S,r=R[j]*(1+.05f*pfSin(a*2+j*.9f))+.0012f*pfSin(a*9+j*2);return o+X*(r*1.10f*pfCos(a))+Y_*(r*pfSin(a))+Q*(Z[j]+.0022f*pfSin(a+j*1.7f));};
      for(int j=0;j<N;j++)for(int i=0;i<=S;i++){V3 p=At(j,i),n=norm(cross(At(j+1,i)-At(j-1,i),At(j,i+1)-At(j,i-1)));if(dot(n,p-(o-Q*.03f))<0)n=n*-1;vtx(put(p),n,hair,j==4||j==7?.55f:j<1?.5f:.95f,4+R[j]*46,8+pfSin(PI*i/S)*1.2f,kind);}
      for(int j=0;j+1<N;j++)for(int i=0;i<S;i++){u32 a=b+j*(S+1)+i;tri(a,a+1,a+S+2);tri(a,a+S+2,a+S+1);}return;}
    // a plait: three strands crossing show as swellings that alternate from side to side
    constexpr int S=12,N=19;auto At=[&](int j,int i){j=(int)clamp(j,0,N-1);float t=(float)j/(N-1),a=2*PI*((i+S)%S)/S,r=mix(.0250f,.0130f,t)*(t<.06f?.8f:1.f)*(t>.80f?mix(.62f,1.05f,smooth(.82f,.92f,t)):1.f)*(t>.97f?.35f:1.f),w=t<.80f?1+.20f*pfSin(t*48+(pfCos(a)>0?0:PI)):1.f;return V3{r*w*1.15f*pfCos(a),mix(.088f,-.175f,t),-.092f-.030f*pfSin(min_(t*2.2f,1.57f))-.004f*t+r*w*.80f*pfSin(a)};};
    for(int j=0;j<N;j++)for(int i=0;i<=S;i++){V3 p=At(j,i),n=norm(cross(At(j+1,i)-At(j-1,i),At(j,i+1)-At(j,i-1)));if(dot(n,V3{p.x,0,p.z-(At(j,3).z+At(j,9).z)*.5f})<0)n=n*-1;float t=(float)j/(N-1);vtx(put(p),n,hair,t<.8f?.72f+.28f*pfSin(t*48+(p.x>0?0:PI)):.9f,4+p.x*12,8+t*2.2f,kind);}
    for(int j=0;j+1<N;j++)for(int i=0;i<S;i++){u32 a=b+j*(S+1)+i;tri(a,a+1,a+S+2);tri(a,a+S+2,a+S+1);}}
  void beard(){int s=h.f.beard;if(!s)return;int kind=h.f.curl?2:1;Paint pt(gC,SKIN);
    if(s==2||s==3||s==4)shell([&](V3 p,float az,int){float a=abs_(az),x=abs_(p.x);if(a>1.62f||p.z<-.014f)return -.002f;auto Top=[&](float t){return s==3?mix(.0330f,.0200f,smooth(.12f,.31f,t)):t<.34f?mix(.0320f,.0480f,smooth(.17f,.34f,t)):mix(.0480f,.1010f,smooth(.62f,1.24f,t));};float q=-past(Top,p.y,a)/(s==4?.017f:.015f);if(q<0)return q*.004f;q=min_(q,1.f);float back=mix(1.12f,1.62f,smooth(.000f,.066f,p.y)),edge=smooth(back,back-.44f,a);if(s==3)edge*=smooth(.030f,.018f,x);float under=smooth(-.036f,.014f,p.y);float t=s==4?.0200f:s==3?.0125f:.0085f;t*=mix(s==4?.24f:.34f,1.f,smooth(s==4?.066f:.080f,.016f,p.y));float wave=h.f.curl?0:.0007f*pfSin(az*37+p.y*110);float r=t*q*(2-q)*edge*mix(.35f,1.f,under)+wave*q*edge;return r>.0004f?r:-.001f;},kind,hair,.0036f,1.1f,14);
    // moustache: two wings combed from the middle
    if(s){u32 b=(u32)nV;constexpr int S=24,T=6;float hw=s==5?.0225f:.0290f,th=s==5?.0030f:.0056f;for(int i=0;i<=S;i++){float u=2.f*i/S-1,a=abs_(u);float yt=.0605f-.0010f*bell(u,.10f)-.0125f*a*a+.0030f*smooth(.8f,1.f,a),yb=.0495f+.0012f*bell(u,.12f)-.0060f*a*a+.0040f*smooth(.6f,1.f,a);for(int j=0;j<=T;j++){float v=(float)j/T;V3 p=onFace(u*hw,mix(yt,yb,v),h),n=headN(p,h);float k=(1-(2*v-1)*(2*v-1))*(1-a*a*a*a)*(1-.25f*bell(u,.07f));float lift=th*sqrt_(max_(k,0.f));V3 q=p+n*(lift-.0004f)+V3{0,-.0012f*k,0};V3 m=norm(n+V3{0,(.5f-v)*.7f,0}+V3{u*.25f,0,0});vtx(put(q),m,mixH(tint(p),hair,clamp(k*2.6f,.15f,1)),.88f+.12f*k-.12f*v,4+v*2.0f-a*1.0f,8+a*3,kind);}}
      for(int i=0;i<S;i++)for(int j=0;j<T;j++){u32 a=b+i*(T+1)+j;tri(a,a+1,a+T+2);tri(a,a+T+2,a+T+1);}}}
};
inline Hue skinHue(Col s){float l=s.r*.3f+s.g*.6f+s.b*.1f,k=mix(.90f,.80f,smooth(170,90,l));return mixH(Hue{l,l,l},hue(s),k)*Hue{.95f,.95f,.95f};}
inline void headNear(const Face&f,Col skin,Col hair,float y,float cz,bool woman,float s,float kid){static HeadB B;B.h={f,woman,kid};B.skin=skinHue(skin);{float l=hair.r*.3f+hair.g*.6f+hair.b*.1f;B.hair=mixH(Hue{l,l,l},hue(hair),.64f);}B.s=s;B.y=y;B.cz=cz;float lum=(skin.r*.3f+skin.g*.6f+skin.b*.1f)/255;B.dark=smooth(.68f,.36f,lum);
  B.lipc=B.skin*mixH(Hue{.94f,.79f,.78f},Hue{.86f,.82f,.88f},B.dark);if(woman)B.lipc=mixH(B.lipc,B.skin*mixH(Hue{.90f,.68f,.68f},Hue{.84f,.72f,.78f},B.dark),.30f);B.grid();for(auto&r:gCov)for(bool&k:r)k=false;B.hairDo();if(woman)B.knot();B.beard();B.skinMesh();B.eyes();B.mouth();}
