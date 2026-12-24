// Enid Yandell's Pallas Athena, and the bandstand near it.
// EVIDENCE. J = Official History (Justi, 1898). J PDF 131: the figure in her studio, from the chest to the feet, with the finished head beside it and
// Yandell for scale; every fold on the front is read from it. J PDF 114: made in Paris, "an exact copy" of the Pallas de Velletri, on a base many thought
// too low. J PDF 109: a smaller copy stood over the main entrance (R46). E and W: 40 to 41 feet high with the pedestal. T PDF 14, first picture: the pose,
// and the size of everything, through a camera solved from the temple's own columns (evidence/athena-camera.md). It shows a plain square pedestal.
// INFER: the back, the far side, the fingers of the left hand (nothing is shown in it), the pattern on the helmet.
#pragma once
#include "sculpt.hpp"
// Drapery is laid as sheets, one over another, each with a real edge. A sheet is a grid wrapped round an upright axis: at(turn, height 0..1) gives the
// surface, turn 0 is the front. The first rows fold the hem under, so that cloth has thickness and throws a shadow on what lies below it.
constexpr int DRAPE=50000; inline V3 gCloth[DRAPE]; inline int gKeep[DRAPE];
template<class F> inline void drape(int nt,int ny,float t0,float t1,float thick,float tol,F at_,bool shut=false){const int v0=nV,i0=nI,R=ny+3;V3*g=gCloth;if((nt+1)*R>DRAPE){gOverflow=true;return;}const bool wrap=t1-t0>6.2f;
  V3 mid{0,0,0};if(shut){for(int i=0;i<nt;i++)mid=mid+at_(t0+(t1-t0)*i/nt,0.f)*(1.f/nt);mid.y+=thick*2;}
  for(int j=0;j<R;j++)for(int i=0;i<=nt;i++){float t=t0+(t1-t0)*(wrap?i%nt:i)/nt;V3 p=at_(t,max_(0.f,(j-2)/(float)ny));if(j<2){V3 q=at_(t,1.f/ny);V3 in{-pfSin(t),0,-pfCos(t)};p=p+in*(thick*(j?.5f:1.6f))+V3{0,j?-thick*.18f:thick*.5f,0};(void)q;}if(shut&&!j)p=mid;g[j*(nt+1)+i]=p;}
  for(int j=0;j<R;j++)for(int i=0;i<=nt;i++){auto P=[&](int a,int b){if(wrap)a=(a+nt)%nt;else a=(int)clamp((float)a,0,(float)nt);return g[(int)clamp((float)b,0,(float)(R-1))*(nt+1)+a];};V3 p=g[j*(nt+1)+i],n=cross(P(i+1,j)-P(i-1,j),P(i,j+1)-P(i,j-1));vert(p,n,p.x+p.z*.7f,p.y);}
  for(int j=0;j+1<R;j++)for(int i=0;i<nt;i++){u32 k=(u32)(v0+j*(nt+1)+i),d=k+nt+2,e=k+nt+1;auto turn=[](u32 x,u32 y){int8_t*p=gV[x].n,*q=gV[y].n;return p[0]*q[0]+p[1]*q[1]+p[2]*q[2];}; // cut each cell along the fold, or a slanting ridge comes out as a saw
      if(turn(k,d)>=turn(k+1,e)){tri(k,k+1,d);tri(k,d,e);}else{tri(k,k+1,e);tri(k+1,d,e);}}
  if(tol>0)thin(v0,i0,tol,.80f);
  int*to=gKeep;int n=nV-v0;for(int i=0;i<n;i++)to[i]=-1;for(int i=i0;i<nI;i++)to[gI[i]-v0]=0;int w=v0;for(int i=0;i<n;i++)if(!to[i]){to[i]=w;gV[w++]=gV[v0+i];}for(int i=i0;i<nI;i++)gI[i]=(u32)to[gI[i]-v0];nV=w;}
// one run of folds: rounded on top, sharp in the valley, no two alike
inline float ply(float t,int seed=0){t+=.22f*pfSin(t*2.3f+seed)+.10f*pfSin(t*5.1f+seed*1.7f);float f=floor_(t),u=(t-f)*2-1;float k=.55f+.45f*hash2((int)f,seed*31+7);return (1-u*u*(.55f+.45f*u*u))*k;}
inline float knots(float y,const float*k,int n){if(y<=k[0])return k[1];for(int i=1;i<n;i++)if(y<k[i*2]){float t=(y-k[i*2-2])/(k[i*2]-k[i*2-2]);t=t*t*(3-2*t);return mix(k[i*2-1],k[i*2+1],t);}return k[n*2-1];}
// feet at o, the helmet's crown H above them. fine: the smallest step of the mesh as a share of H
inline void pallas(V3 o,float H,float fine){
  const float q=clamp(.0024f/fine,.25f,1.f),tol=H*fine*.10f;auto N=[&](int n){return max_(8,(int)(n*q));};auto S=[&](V3 p){return o+p*H;};
  auto T=[&](V3 a,V3 b,float r0,float r1,float k,float fold=0,float n=0,float flat=1,V3 w={0,0,1},bool cap=false){clay(S(a),S(b),r0*H,r1*H,k*H,fold*H,n,flat,w,cap);};auto D=[&](V3 a,V3 b,float r0,float r1,float k){dent(S(a),S(b),r0*H,r1*H,k*H);};
  auto lean=[](float y){static const float k[]={0,-.012f,.30f,-.002f,.50f,.006f,.70f,-.004f,.80f,.0f};return knots(y,k,5);};
  auto put=[&](float t,float y,float r,float fz){return S({lean(y)+r*pfSin(t),y,r*pfCos(t)*fz});};
  // the under-robe, in deep straight pleats to the floor
  drape(N(300),N(26),-PI,PI,.010f*H,tol,[&](float t,float v){float y=.012f+.33f*v;static const float k[]={0,.112f,.10f,.106f,.34f,.100f};float r=knots(y,k,3)+.012f*ply(t*33/(2*PI),3)*(1.15f-.4f*v);return put(t,y+.006f*pfSin(t*7),r,.86f);});
  // the mantle. s is the way round her, in the same measure as height; every fold runs out from where it is caught at her left hip
  static const float B[]={.05f,.121f,.20f,.121f,.35f,.117f,.46f,.112f,.53f,.106f,.575f,.090f};
  auto fan=[&](float s,float y,float&g){float dx=max_(.122f-s,0.f)+.012f,dy=.553f-y,sag=1.9f*dx*max_(.30f-dx,0.f);g=pfAtan2(dy-sag*(1-.6f*smooth(.05f,.24f,dy)),dx);float d=sqrt_(dx*dx+dy*dy);
    return ply(g*8.2f+1.3f,11)*smooth(.0f,.055f,d)*mix(1.f,.50f,smooth(.17f,.36f,d));};
  auto limb=[&](float t,float y){float a=(t+.62f)/.42f,b=(y-.30f)/.13f,c=(t-.45f)/.45f;return .013f*pfExpN(min_(a*a+b*b,11.f))+.006f*pfExpN(min_(c*c+(y-.25f)*(y-.25f)*20,11.f));}; // the bent right knee comes forward under the cloth
  auto under=[&](float t,float y){float s=t*.118f,dx=.075f-s,dy=.285f-y,h;if(t<-2.2f)h=ply((y+.35f*(t+PI)*.118f)*24,5)*.8f;else if(t>1.35f)h=ply(t*5.2f,6)*.9f;
    else{float sag=1.5f*max_(dx,0.f)*max_(.24f-dx,0.f),g=pfAtan2(dy-sag,max_(dx,0.f)+.018f);h=ply(g*4.4f+.4f,8)*smooth(.01f,.07f,sqrt_(dx*dx+dy*dy));h=mix(h,ply(t*5.2f,6)*.9f,smooth(.9f,1.35f,t));}
    h=mix(h,ply((y+.35f*(t+PI)*.118f)*24,5)*.8f,smooth(-1.7f,-2.2f,t));return h;};
  auto hem=[&](float t){float s=t*.118f;float f=t<-1.25f?mix(.062f,.050f,smooth(-1.25f,-2.6f,t)):t<.95f?.062f+.112f*smooth(-1.6f,1.05f,t):mix(.174f,.062f,smooth(.95f,2.6f,t));(void)s;return f;};
  drape(N(330),N(148),-PI,PI,.008f*H,tol,[&](float t,float v){float h0=hem(t),y=mix(h0,.572f+.012f*pfSin(t),v),s=t*.118f,g,f=fan(s,y,g);float r=knots(y,B,6)+limb(t,y);float roll=smooth(.445f,.475f,y)*(1-smooth(.560f,.575f,y));
    float back=smooth(1.5f,2.1f,abs_(t));float hi=mix(f*(.013f+.004f*roll),ply((y+.16f*t*.118f)*30,9)*.010f,back);r+=mix(under(t,y)*.0095f,hi+.010f*roll,smooth(.40f,.45f,y));r-=.004f*smooth(.03f,.0f,v);return put(t,y,r,.86f);});
  // the upper fall of it across the front, whose edge drops from her right hip to a point and climbs again to her left
  auto edge=[](float t){float s=t*.118f;return s<.030f?mix(.243f,.432f,clamp((.030f-s)/.158f,0,1.25f)):.243f+.092f*smooth(0,.10f,s-.030f);};
  drape(N(230),N(96),-1.30f,1.55f,.007f*H,tol,[&](float t,float v){float y0=edge(t),y=mix(y0,.485f,v),s=t*.118f,g,f=fan(s,y,g);float r=knots(y,B,6)+limb(t,y)+.010f+f*.0135f;float side=smooth(-1.05f,-1.30f,t)+smooth(1.35f,1.55f,t);r-=.022f*min_(side,1.f)+.016f*smooth(.86f,1.f,v);r+=.0025f*smooth(.05f,.0f,v);return put(t,y,r,.86f);});
  // the robe above the waist: bloused over its cord, with the aegis on the shoulders
  drape(N(300),N(92),-PI,PI,.006f*H,tol,[&](float t,float v){float y=mix(.545f,.812f,v);static const float k[]={.545f,.080f,.560f,.082f,.578f,.096f,.615f,.093f,.68f,.088f,.74f,.093f,.775f,.086f,.795f,.060f,.812f,.034f};float r=knots(y,k,9),s=t*.092f,ch=smooth(1.2f,.7f,abs_(t));
    for(int e=-1;e<=1;e+=2){float a=(t-e*.46f)/.34f,b=(y-.706f)/.036f;r+=.017f*pfExpN(min_(a*a+b*b,11.f));}
    float ga=1+.55f*smooth(.70f,.58f,y);float f=ply(s*52*ga+(y-.6f)*(s>0?4:-4),13)*(.0045f+.0075f*smooth(.72f,.58f,y));float cup=ply((y-5.2f*s*s)*30,15)*.0055f*pfExpN(min_(s*s*900,11.f))*smooth(.600f,.635f,y)*smooth(.735f,.70f,y);f=mix(f,f*.35f+cup,pfExpN(min_(s*s*1100,11.f))*smooth(.60f,.64f,y));
    float ae=smooth(-.004f,.003f,y-(.712f+6.4f*s*s*(abs_(t)<1.6f?1:0)));if(abs_(t)>1.6f)ae=smooth(.66f,.668f,y);r+=mix(f*smooth(.80f,.765f,y),.0065f+.0011f*ply((s*.8f+y)*58,17)*smooth(.80f,.77f,y),ae);(void)ch;return put(t,y,r,mix(.84f,.95f,smooth(.77f,.81f,y)));});
  // loose falls of cloth: from the raised arm, over the lowered one, and the end of the mantle down her left side
  auto fall=[&](V3 a,V3 b,float ax,float bx,float az,float bz,float n,float deep,float slope,int seed,int nt,int ny){drape(N(nt),N(ny),-PI,PI,.006f*H,tol,[&](float t,float v){float y=1-v;float z=slope*(1-v)*(ply(t*n/(2*PI)*.5f,seed+1)-.4f);V3 c=a+(b-a)*y;float top=smooth(1.f,.93f,v);float f=deep*ply(t*n/(2*PI),seed)*(.35f+.65f*y);float rx=(mix(ax,bx,y)+f)*(.25f+.75f*top),rz=(mix(az,bz,y)+f)*(.25f+.75f*top);return S({c.x+rx*pfSin(t),c.y+z,c.z+rz*pfCos(t)});},true);};
  fall({-.106f,.788f,.0f},{-.128f,.538f,.004f},.018f,.030f,.040f,.062f,15,.012f,.016f,21,170,70);
  fall({.098f,.786f,-.004f},{.128f,.606f,.022f},.026f,.030f,.044f,.050f,13,.010f,.014f,25,150,54);
  fall({.110f,.565f,-.012f},{.120f,.165f,-.010f},.012f,.018f,.026f,.040f,9,.012f,.050f,29,120,110);
  const float h=H*max_(fine,.0021f);
  // cord and knot, the serpents that edge the aegis, the gorgon's mask
  for(int i=0;i<22;i++){float a=(i-11)*.145f,b=a+.145f;auto C=[&](float t,float u){return V3{lean(.56f)+.092f*pfSin(t),.561f+.005f*pfCos(t)+u,.092f*pfCos(t)*.86f};};T(C(a,0),C(b,0),.0046f,.0046f,.003f);T(C(a,.008f),C(b,.008f),.0040f,.0040f,.002f);}
  T({.004f,.566f,.084f},{.014f,.570f,.086f},.010f,.010f,.004f);T({.010f,.568f,.088f},{-.022f,.552f,.092f},.0045f,.0035f,.002f);T({.010f,.568f,.088f},{.040f,.555f,.090f},.0045f,.0035f,.002f);cast(h,-2,-1e9f,-1e9f,.30f,.75f);
  for(int i=0;i<19;i++){float u=(i-9)/9.f,s=u*.098f,y=.712f+6.4f*s*s*.97f,t=s/.092f;V3 c{.112f*pfSin(t),y,.108f*pfCos(t)*.86f+(abs_(u)<.75f?.010f:.004f)};float R=.0066f+.0024f*hash2(i,5),ph=hash2(i,9)*6.28f;V3 w{pfCos(t),0,-pfSin(t)},l{0,0,0};for(int k=0;k<7;k++){float a=ph+k*.85f,rr=R*(1-.08f*k);V3 p=c+w*(rr*pfCos(a))+V3{0,rr*pfSin(a),.0015f*k};if(k)T(l,p,.0031f,.0028f,.0012f);l=p;}}cast(h*.85f,-2,-1e9f,-1e9f,.30f,.70f);
  {V3 c{.0f,.722f,.103f};T(c,c+V3{0,.004f,.004f},.0155f,.0150f,.004f,0,0,.7f);T(c+V3{0,-.006f,.012f},c+V3{0,.001f,.014f},.0045f,.0035f,.003f);for(int s=-1;s<=1;s+=2){D(c+V3{s*.006f,.003f,.017f},c+V3{s*.007f,.003f,.017f},.0038f,.0038f,.002f);for(int k=0;k<4;k++)T(c+V3{s*.010f,.010f-.008f*k,.004f},c+V3{s*.020f,.016f-.010f*k,.002f},.0045f,.003f,.002f);}D(c+V3{-.005f,-.011f,.015f},c+V3{.005f,-.011f,.015f},.0024f,.0024f,.0015f);cast(h*.8f,-.6f,-1e9f,-1e9f,.30f,.70f);}
  // arms. A finger is three short lengths with a knuckle between them
  auto finger=[&](V3 a,V3 d,V3 cu,float L,float r,float c){V3 p=a;for(int k=0;k<3;k++){V3 e=norm(d*pfCos(c*(k+.5f))+cu*pfSin(c*(k+.5f)));V3 n=p+e*(L*(k==0?.44f:.29f));T(p,n,r,r*.90f,.0014f);p=n;r*=.88f;}};
  T({-.080f,.772f,.002f},{-.160f,.768f,.018f},.036f,.030f,.012f);T({-.160f,.768f,.018f},{-.268f,.782f,.040f},.030f,.0235f,.010f);T({-.268f,.782f,.040f},{-.296f,.838f,.050f},.0235f,.0245f,.008f);T({-.296f,.838f,.050f},{-.318f,.936f,.062f},.0245f,.0145f,.008f);
  cast(H*max_(fine,.0030f),-2,-1e9f,-1e9f,.25f,.75f);
  {V3 w{-.318f,.936f,.062f},u=norm(V3{.06f,1,.10f}),pn=norm(V3{.35f,-.10f,1}),sd=norm(cross(u,pn));T(w,w+u*.030f+sd*.006f,.0135f,.0125f,.006f,0,0,.62f,pn);T(w+u*.012f-sd*.004f,w+u*.034f-sd*.008f,.012f,.011f,.005f,0,0,.62f,pn);
    finger(w+u*.040f+sd*.013f,norm(u+sd*.10f),pn,.044f,.0056f,.16f);finger(w+u*.043f+sd*.003f,u,pn,.047f,.0057f,.22f);finger(w+u*.040f-sd*.007f,u,pn,.043f,.0054f,1.05f);finger(w+u*.035f-sd*.015f,u,pn,.035f,.0048f,1.15f);finger(w+u*.014f+sd*.014f,norm(u*.7f+sd*.7f+pn*.4f),pn,.034f,.0062f,.35f);}
  cast(H*max_(fine,.0018f),-2,-1e9f,-1e9f,.25f,.75f);
  T({.128f,.640f,.018f},{.150f,.590f,.052f},.0265f,.0245f,.008f);T({.150f,.590f,.052f},{.196f,.530f,.128f},.0245f,.0140f,.008f);
  {V3 w{.196f,.530f,.128f},u=norm(V3{.36f,-.10f,.90f}),pn=norm(V3{-.18f,1,.18f}),sd=norm(cross(u,pn));T(w,w+u*.030f+sd*.006f,.0130f,.0125f,.006f,0,0,.62f,pn);T(w+u*.012f-sd*.004f,w+u*.034f-sd*.008f,.012f,.011f,.005f,0,0,.62f,pn);for(int k=0;k<4;k++)finger(w+u*(.042f-.002f*abs_(k-1.3f))+sd*(.014f-.0095f*k),norm(u+sd*(.06f-.05f*k)),pn,.044f-.003f*abs_(k-1.f)-.004f*(k==3),.0055f-.0003f*k,.20f+.10f*k);finger(w+u*.012f+sd*.015f,norm(u*.7f+sd*.6f+pn*.35f),pn,.034f,.0062f,.30f);}
  cast(H*max_(fine,.0024f),-2,-1e9f,-1e9f,.25f,.75f);
  // sandalled feet: her left under the hem, her right drawn back and turned out
  for(int e=0;e<2;e++){V3 a=e?V3{.066f,.030f,.060f}:V3{-.104f,.034f,-.012f},d=e?norm(V3{.16f,0,1}):norm(V3{-.55f,0,.82f}),sd{d.z,0,-d.x};T(a,a+d*.050f-V3{0,.012f,0},.022f,.0155f,.010f,0,0,.8f,{0,1,0});T(a+d*.03f-V3{0,.027f,0},a+d*.074f-V3{0,.027f,0},.0235f,.0215f,.002f,0,0,.22f,{0,1,0});for(int k=0;k<5;k++){V3 b=a+d*(.054f-.004f*abs_(k-1.f))+sd*((k-2)*.0082f*(e?1:-1))-V3{0,.016f,0};T(b,b+d*(.018f-.0016f*k)-V3{0,.003f,0},.0062f-.0004f*k,.0050f-.0004f*k,.0018f);}}
  cast(H*max_(fine,.0030f),-2,-1e9f,o.y,.30f,.75f);
  // head and neck, turned a little to her left and bowed; lengths in heads. The helmet is pushed back clear of the face
  {const V3 f=norm(V3{.34f,-.17f,1}),r=norm(cross(V3{0,1,0},f)),u=cross(f,r),c{.012f,.881f,.020f};constexpr float Q=.112f;auto P=[&](float a,float b,float s){return c+f*(a*Q)+u*(b*Q)+r*(s*Q);};auto t=[&](V3 a,V3 b,float r0,float r1,float k,float fl=1,V3 w={0,0,1}){T(a,b,r0*Q,r1*Q,k*Q,0,0,fl,w);};auto d=[&](V3 a,V3 b,float rr,float k){D(a,b,rr*Q,rr*Q,k*Q);};
    t({0,.785f,-.004f},P(-.06f,-.22f,0),.27f,.235f,.10f);t({-.045f,.788f,-.004f},{.045f,.788f,-.004f},.18f,.18f,.20f);t(P(-.12f,.12f,0),P(.05f,.13f,0),.375f,.345f,.10f);t(P(.10f,.06f,0),P(.165f,-.24f,0),.290f,.185f,.12f);
    for(int s=-1;s<=1;s+=2){t(P(-.02f,-.17f,s*.235f),P(.215f,-.375f,s*.055f),.080f,.085f,.10f);t(P(.205f,-.095f,s*.150f),P(.215f,-.135f,s*.140f),.115f,.105f,.09f);}t(P(.262f,-.392f,-.02f),P(.262f,-.392f,.02f),.082f,.082f,.07f);
    t(P(.300f,.115f,-.165f),P(.300f,.115f,.165f),.062f,.062f,.06f);t(P(.345f,.105f,0),P(.455f,-.125f,0),.040f,.052f,.045f);for(int s=-1;s<=1;s+=2){t(P(.375f,-.140f,s*.042f),P(.350f,-.140f,s*.052f),.034f,.030f,.025f);d(P(.435f,.020f,s*.150f),P(.390f,.020f,s*.225f),.080f,.05f);}
    for(int s=-1;s<=1;s+=2){t(P(.262f,.012f,s*.138f),P(.258f,.012f,s*.144f),.078f,.078f,.012f);t(P(.338f,.034f,s*.070f),P(.344f,.056f,s*.130f),.014f,.019f,.012f);t(P(.344f,.056f,s*.130f),P(.292f,.030f,s*.215f),.019f,.013f,.012f);t(P(.334f,-.030f,s*.085f),P(.300f,-.024f,s*.200f),.013f,.012f,.014f);}
    t(P(.352f,-.225f,-.062f),P(.352f,-.225f,.062f),.034f,.034f,.022f);t(P(.340f,-.283f,-.046f),P(.340f,-.283f,.046f),.038f,.038f,.022f);d(P(.402f,-.254f,-.085f),P(.402f,-.254f,.085f),.013f,.014f);d(P(.385f,-.325f,-.03f),P(.385f,-.325f,.03f),.026f,.05f);
    for(int s=-1;s<=1;s+=2)for(int i=0;i<6;i++){float a=i*.050f;V3 p0=P(.350f-.03f*i,.215f+.036f*i,s*.015f),p1=P(.275f-.03f*i,.150f+.036f*i,s*.190f),p2=P(.115f-.045f*i,.055f+.036f*i,s*(.312f+.006f*i)),p3=P(-.10f-.03f*i,-.045f+.030f*i,s*(.330f+.004f*i)),p4=P(-.30f,-.13f+.026f*i,s*.215f);t(p0,p1,.036f,.042f,.012f);t(p1,p2,.042f,.046f,.012f);t(p2,p3,.046f,.045f,.012f);t(p3,p4,.045f,.040f,.012f);(void)a;}
    t(P(-.33f,-.06f,0),P(-.37f,-.24f,0),.16f,.13f,.05f);for(int s=-1;s<=1;s++)t(P(-.34f,-.20f,s*.08f),P(-.36f,-.56f,s*.09f),.075f,.050f,.02f);cast(H*max_(fine*.80f,.0021f),-2,-1e9f,-1e9f,.20f,.80f);
    // the helmet, pushed up off the face: a tall bowl, its eye-holes and pointed nose-guard riding above the hair, a flared neck-piece and a low ridge
    t(P(-.24f,.52f,0),P(-.02f,.70f,0),.385f,.330f,.06f);t(P(-.06f,.56f,0),P(.27f,.50f,0),.325f,.165f,.10f);for(int s=-1;s<=1;s+=2)t(P(-.02f,.50f,s*.200f),P(.285f,.455f,s*.115f),.135f,.060f,.06f);t(P(.24f,.60f,0),P(.545f,.405f,0),.066f,.020f,.04f);
    V3 l{};for(int i=0;i<=22;i++){float a=(i-11)*.215f;V3 p=P(-.115f+.455f*pfCos(a)-(abs_(a)>1.7f?.07f*(abs_(a)-1.7f):0)+.10f*pfExpN(a*a*14),.400f-.20f*smooth(1.2f,2.4f,abs_(a)),.392f*pfSin(a));if(i)t(l,p,.027f,.027f,.012f);l=p;}
    for(int s=-1;s<=1;s+=2){d(P(.400f,.545f,s*.105f),P(.315f,.555f,s*.215f),.058f,.02f);t(P(.375f,.625f,s*.05f),P(.215f,.640f,s*.250f),.020f,.014f,.018f);}
    t(P(.14f,.955f,0),P(-.10f,1.030f,0),.024f,.032f,.03f);t(P(-.10f,1.030f,0),P(-.42f,.930f,0),.032f,.032f,.03f);t(P(-.42f,.930f,0),P(-.66f,.600f,0),.032f,.026f,.03f);cast(H*max_(fine*.80f,.0021f),-2,-1e9f,-1e9f,.20f,.82f);}}
// a square block with its corners cut off, from half width w0 at y0 to w1 at y1
inline void cutBlock(float w0,float w1,float k,float y0,float y1,bool lid=true){V3 a[8],b[8];for(int i=0;i<8;i++){float q=PI/2*(i/2),c=pfCos(q),s=pfSin(q),e=i%2?1.f:-1.f;auto at_=[&](float w,float y){float x=w,z=e*(w-k);return V3{x*c-z*s,y,x*s+z*c};};a[i]=at_(w0,y0);b[i]=at_(w1,y1);}
  for(int i=0;i<8;i++){int j=(i+1)%8;V3 m=(a[i]+a[j])*.5f;V3 n=norm(V3{m.x,0,m.z});quad(a[j],a[i],b[i],b[j],n,2);if(lid){V3 c{0,y1,0};tri(vert(b[i],{0,1,0},b[i].x,b[i].z),vert(c,{0,1,0},0,0),vert(b[j],{0,1,0},b[j].x,b[j].z));}}}
// The pedestal, measured through the solved camera: a plain square block 2.5 m across under a dentilled cornice, on a spreading foot and one broad step.
inline void athena(){Place f(at(80.0f,ground(80.0f,-2.5f),-2.5f,-PI/2));Paint p(STAFF,STATUE);
  auto sq=[](float w,float y0,float y1,float e=1.2f){box(-w,w,y0,y1,-w,w,e);};auto cove=[](float w0,float w1,float y0,float y1,int n,bool out){for(int i=0;i<n;i++){float a=(float)i/n,b=(float)(i+1)/n;auto g=[&](float t){return out?1-sqrt_(max_(0.f,1-t*t)):t*t*(3-2*t);};float r0=mix(w0,w1,g(a)),r1=mix(w0,w1,g(b)),u=mix(y0,y1,a),v=mix(y0,y1,b);for(int k=0;k<4;k++){Place q(sub(fr,0,0,0,k*PI/2));quad({-r0,u,r0},{r0,u,r0},{r1,v,r1},{-r1,v,r1},{0,(r0-r1)/max_(v-u,.001f),1},1.2f);}}};
  sq(2.02f,-.4f,.20f);sq(1.96f,.20f,.30f);sq(1.70f,.30f,.72f);cove(1.70f,1.60f,.72f,.84f,5,true);sq(1.56f,.84f,.92f);cove(1.56f,1.32f,.92f,1.16f,7,false);sq(1.32f,1.16f,1.24f);
  sq(1.27f,1.24f,3.60f,.6f);sq(1.31f,3.12f,3.17f);sq(1.33f,3.60f,3.68f);sq(1.29f,3.68f,3.86f);for(int k=0;k<4;k++){Place q(sub(fr,0,0,0,k*PI/2));for(int i=0;i<14;i++){float x=-1.33f+.2046f*i;box(x-.055f,x+.055f,3.74f,3.87f,1.27f,1.39f);}}cove(1.39f,1.52f,3.87f,3.98f,4,false);sq(1.54f,3.98f,4.10f);cove(1.50f,1.36f,4.10f,4.16f,3,false);
  sq(1.14f,4.16f,4.78f);sq(1.08f,4.78f,4.84f);
  pallas({0,4.84f,0},7.16f,.0021f);block(-2.02f,2.02f,-2.02f,2.02f);}
// The bandstand. T PDF 14, fourth picture: eight-sided, all white, a low swelling dome with an onion cupola and flag, pointed fretwork arches between
// slim posts, a low spindle rail on a plain drum, and steps on the Parthenon's side. Sizes are scaled from the figures beside it: INFER.
inline void bandstand(){constexpr float R=6.1f,F=1.45f,E=6.35f;Paint p(hex(0xe9e5da),PAINTWOOD);{Paint q(STAFF,PLASTER);RY d[]={{R+.35f,-.8f},{R+.35f,.12f},{R+.25f,.16f},{R+.25f,F-.14f},{R+.42f,F-.08f},{R+.42f,F},{0,F+.01f}};lathe(d,8,0,0,PI/8);}
  const float half=R*pfSin(PI/8),in=R*pfCos(PI/8);for(int k=0;k<8;k++){{float t=PI/8+k*PI/4,x=R*pfCos(t),z=R*pfSin(t);col(x,z,.11f,F,E-.15f,SLIM,false);box(x-.17f,x+.17f,F,F+.75f,z-.17f,z+.17f);blob({x,F+2.75f,z},{.19f,.12f,.19f},9,6);}
    Place q(sub(fr,0,0,0,k*PI/4));Place w(sub(fr,0,0,in));const float a=half-.16f;auto arch=[&](float u){float v=abs_(u);return F+2.80f+(v<.45f?1.62f-.495f*sqrt_(v/.45f):(1.62f-.495f)*sqrt_(max_(0.f,1-(v-.45f)*(v-.45f)/.3025f)));};
    box(-half,half,E-.42f,E-.15f,-.07f,.07f);V3 last{-a,arch(-1),0};for(int i=1;i<=20;i++){float u=-1+i*.1f;V3 n{u*a,arch(u),0};rod(last,n,.045f,.045f,5);last=n;}
    for(int i=0;i<27;i++){float u=-1+(i+.5f)*2/27,y=arch(u);if(E-.42f-y>.06f)box(u*a-.026f,u*a+.026f,y,E-.42f,-.02f,.02f);}for(int i=1;i<4;i++){float y=F+2.95f+i*.36f;for(int s=-1;s<=1;s+=2){float u=1;while(u>0&&arch(u)<y)u-=.02f;if(u<.97f)box(min_(s*u*a,s*a),max_(s*u*a,s*a),y-.02f,y+.02f,-.025f,.025f);}}
    if(k==1){stairs(-1.1f,1.1f,F,-.5f,.45f,.32f);for(int s=-1;s<=1;s+=2)rod({s*1.15f,F+.8f,.4f},{s*1.15f,.55f,2.9f},.05f,.05f,6);}else{box(-half,half,F+.70f,F+.78f,-.07f,.07f);box(-half,half,F+.12f,F+.18f,-.05f,.05f);for(int i=0;i<24;i++){float x=-a+(i+.5f)*2*a/24;box(x-.028f,x+.028f,F+.18f,F+.70f,-.028f,.028f);}}}
  {RY e[]={{R-.1f,E-.16f},{R+.95f,E+.02f},{R+1.05f,E+.05f},{R+1.05f,E+.20f},{R+.9f,E+.24f}};lathe(e,8,0,0,PI/8);}{Paint t(hex(0xdedacd),PLASTER);RY r[]={{R+.9f,E+.24f},{5.7f,E+.62f},{5.0f,E+1.12f},{4.1f,E+1.62f},{3.0f,E+2.02f},{2.0f,E+2.26f},{1.5f,E+2.34f},{1.5f,E+2.46f}};lathe(r,8,0,0,PI/8);RY c[]={{1.42f,E+2.46f},{1.72f,E+2.62f},{1.76f,E+2.86f},{1.55f,E+3.14f},{1.05f,E+3.42f},{.60f,E+3.66f},{.30f,E+3.98f},{.12f,E+4.36f},{0,E+4.5f}};lathe(c,24,0,0);}
  {Paint t(hex(0x8f8a7c),PAINTWOOD);RY u[]={{0,E-.13f},{R-.1f,E-.14f}};lathe(u,8,0,0,PI/8);}pole(0,E+4.4f,0,3.6f,hex(0xffffff),2,true);block4(6.2f,6.2f);}
