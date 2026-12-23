// Prototypes that repeat (balusters, lamps, trees, bedding, grass) and where they grow.
#pragma once
#include "world.hpp"
inline void rhomb(V3 c,V3 d,V3 w,V3 n){u32 a=vert(c-d,n,0,.5f),b=vert(c+w,n,.5f,1),e=vert(c+d,n,1,.5f),f=vert(c-w,n,.5f,0);tri(a,b,e);tri(a,e,f);}
inline void roundleaf(V3 c,V3 d,V3 w,V3 n){u32 a=vert(c-d,n,0,.5f),b=vert(c-d*.35f+w*.9f,n,.3f,1),e=vert(c+d*.45f+w*.7f,n,.7f,1),f=vert(c+d,n,1,.5f),g=vert(c+d*.45f-w*.7f,n,.7f,0),h=vert(c-d*.35f-w*.9f,n,.3f,0);tri(a,b,h);tri(b,e,g);tri(b,g,h);tri(e,f,g);}
inline V3 rdir(Rng&r){float z=r.r(-1,1),a=r.r(0,2*PI),q=sqrt_(1-z*z);return{q*pfCos(a),z,q*pfSin(a)};}
inline Col vary(Col c,float k){auto f=[&](u8 v){return (u8)clamp(v*k,0,255);};return{f(c.r),f(c.g),f(c.b)};}
// a big blade built as a curved sheet: used for caladium / elephant-ear leaves, canna leaves and fallen leaves
inline void sheet(V3 base,float yaw,float lift,float droop,float L,float Wd,float cup,Col c,u32 seed,int nl=10,int nw=8,bool heart=true){
  static V3 g[49][21];Rng r{seed};float ph=r.r(0,6),rip=r.r(.02f,.05f)*Wd;float cy=pfCos(yaw),sy=pfSin(yaw);V3 p=base;float ang=lift;
  for(int i=0;i<=nl;i++){float t=(float)i/nl;float w=heart?Wd*(t<.22f?mix(.62f,1,smooth(0,.22f,t)):sqrt_(max_(0.f,1-(t-.22f)*(t-.22f)/.608f))*mix(1,.86f,t)):Wd*pfSin(PI*clamp(t*.94f+.03f,0,1));
    ang=lift-droop*t;V3 d{pfCos(ang)*cy,pfSin(ang),pfCos(ang)*sy},up{-pfSin(ang)*cy,pfCos(ang),-pfSin(ang)*sy},s{-sy,0,cy};
    for(int j=0;j<=nw;j++){float q=(float)j/nw*2-1;float back=heart&&t<.2f?-.22f*L*abs_(q)*(1-t/.2f):0;g[i][j]=p+s*(q*w*.5f*(heart?1+.05f*pfSin(t*31+ph+q*3)*abs_(q)*abs_(q):1))+up*(cup*Wd*q*q+rip*pfSin(t*13+ph+q*2.f)*abs_(q)+(heart?.007f*Wd*pfSin((t-abs_(q)*.5f)*30.f)*(.25f+abs_(q)):0))+d*back;}
    p=p+d*(L/nl);}
  u32 b=(u32)nV;Paint q(c,LEAF);for(int i=0;i<=nl;i++)for(int j=0;j<=nw;j++){V3 a=g[min_(i+1,nl)][j]-g[max_(i-1,0)][j],e=g[i][min_(j+1,nw)]-g[i][max_(j-1,0)];V3 n=cross(e,a);vert(g[i][j],n,(float)i/nl+2.f,(float)j/nw);}
  for(int i=0;i<nl;i++)for(int j=0;j<nw;j++){u32 k=b+i*(nw+1)+j;tri(k,k+1,k+nw+2);tri(k,k+nw+2,k+nw+1);}}
inline void protos(){
  fr={};auto begin=[&](int k,float range){gProto[k].mesh.first=nI;gProto[k].range=range;};auto end=[&](int k){gProto[k].mesh.count=nI-gProto[k].mesh.first;};
  begin(BALUSTER,170);{Paint p(STAFF2,PLASTER);RY r[]={{.075f,0},{.075f,.06f},{.05f,.09f},{.085f,.22f},{.09f,.28f},{.045f,.46f},{.05f,.52f},{.075f,.57f},{.075f,.64f}};lathe(r,8,0,0);}end(BALUSTER);
  auto lamp=[&](float h){Paint p(IRONC,IRON);RY r[]={{.17f,0},{.17f,.22f},{.10f,.32f},{.085f,.9f},{.11f,.95f},{.055f,1.02f},{.045f,h-.75f},{.09f,h-.72f},{.05f,h-.62f},{.12f,h-.52f}};lathe(r,9,0,0);{Paint q(hex(0xECE8DC),GLOBE);blob({0,h-.33f,0},{.19f,.22f,.19f},12,8);}RY c[]={{.27f,h-.14f},{.10f,h+.04f},{.06f,h+.14f},{.01f,h+.24f}};lathe(c,10,0,0);for(int i=0;i<4;i++){float a=i*PI/2;rod({.12f*pfCos(a),h-.52f,.12f*pfSin(a)},{.23f*pfCos(a),h-.13f,.23f*pfSin(a)},.012f,.012f,4);}};
  begin(LAMP,420);lamp(4.6f);end(LAMP);begin(LAMPTALL,420);lamp(6.9f);end(LAMPTALL);
  for(int k=0;k<3;k++){begin(TREE0+k,900);Rng r{(u32)(k*91+7)};float H=k==0?9.5f:k==1?12.5f:7.0f;{Paint b(hex(0x5A4C3E),BARK);rod({0,-.3f,0},{.12f,H*.36f,.05f},.24f,.17f,8);
      V3 top{.12f,H*.36f,.05f};for(int i=0;i<7;i++){float a=i*2.4f+r.f();V3 e{pfCos(a)*H*.22f*r.r(.6f,1),H*r.r(.52f,.82f),pfSin(a)*H*.22f*r.r(.6f,1)};rod(top,e,.11f,.035f,5);}}
    Paint p(hex(0xFFFFFF),LEAF);int cl=k==1?30:24;V3 qc[32];float Rc[32];for(int c=0;c<cl;c++){V3 d=rdir(r);qc[c]={d.x*H*.27f*r.r(.35f,1.05f),H*.62f+d.y*H*.29f*r.r(.4f,1),d.z*H*.27f*r.r(.35f,1.05f)};Rc[c]=H*r.r(.08f,.135f);}
      for(int i=0;i<120;i++)for(int c=0;c<cl;c++){V3 q=qc[c];float R=Rc[c];V3 e=rdir(r);V3 a=norm(cross(e,rdir(r))),w=norm(cross(e,a));V3 pos=q+V3{e.x*R,e.y*R*.75f,e.z*R}*r.r(.75f,1.05f);V3 n=norm(e*.8f+norm(pos-V3{0,H*.55f,0})*.8f);float depth=clamp(len(pos-V3{0,H*.62f,0})/(H*.34f),0,1);gC=vary(hex(0x53652F),r.r(.75f,1.25f)*mix(.55f,1.05f,depth));float s=r.r(.085f,.15f)*(i<40?1.25f:1.f);rhomb(pos,a*s*1.35f,w*s*.75f,n);}end(TREE0+k);}
  begin(SHRUB,330);{Rng r{5};Paint p(hex(0xFFFFFF),LEAF);for(int i=0;i<520;i++){V3 e=rdir(r);if(e.y<-.2f)e.y*=-.5f;float R=r.r(.72f,1.05f)+.22f*pfSin(e.x*5+1)*pfSin(e.z*6);V3 pos{e.x*R,e.y*R*.95f+.1f,e.z*R};V3 a=norm(cross(e,rdir(r))),w=norm(cross(e,a));gC=vary(hex(0x4E5E2E),r.r(.65f,1.3f)*mix(.6f,1.1f,clamp(e.y,0,1)));float s=r.r(.06f,.11f);rhomb(pos,a*s*1.4f,w*s*.75f,norm(e+V3{0,.4f,0}));}}end(SHRUB);
  begin(FOLIAGE,95);{Rng r{9};Paint p(hex(0xFFFFFF),LEAF);for(int i=0;i<120;i++){float a=r.r(0,2*PI),q=sqrt_(r.f())*.42f,h=(.44f-.55f*q*q)*r.r(.62f,1.05f);V3 pos{q*pfCos(a),h,q*pfSin(a)};float b=a+r.r(-1,1),tl=r.r(-.5f,.35f);V3 d{pfCos(b)*pfCos(tl),pfSin(tl),pfSin(b)*pfCos(tl)};V3 w=norm(cross(d,{r.r(-.4f,.4f),1,r.r(-.4f,.4f)}));V3 n=norm(cross(w,d));if(n.y<0)n=n*-1;gC=vary(hex(0x47522F),r.r(.6f,1.3f)*mix(.45f,1.12f,h/.44f));float s=r.r(.026f,.046f);roundleaf(pos,d*s*1.35f,w*s*.8f,norm(n+V3{pfCos(a)*.5f,.5f,pfSin(a)*.5f}));}}end(FOLIAGE);
  begin(TUFT,24);{Rng r{31};Paint p(hex(0xFFFFFF),LEAF);for(int i=0;i<26;i++){float a=r.r(0,2*PI),q=sqrt_(r.f())*.19f,h=r.r(.035f,.125f),b=r.r(0,2*PI),ln=r.r(.02f,.09f),w=r.r(.0019f,.0036f);V3 o{q*pfCos(a),-.012f,q*pfSin(a)},l{pfCos(b)*ln,0,pfSin(b)*ln},s{-pfSin(b)*w,0,pfCos(b)*w};V3 n=norm(V3{pfCos(b)*.35f,1,pfSin(b)*.35f});
      gC=vary(r.f()<.30f?hex(0x958A58):hex(0x5D6C38),r.r(.72f,1.2f));Col tip=gC;gC=vary(gC,.45f);u32 v0=vert(o-s,n),v1=vert(o+s,n);gC=tip;V3 m=o+l*.35f+V3{0,h*.62f,0};u32 v2=vert(m-s*.8f,n),v3=vert(m+s*.8f,n),v4=vert(o+l+V3{0,h,0},n);tri(v0,v1,v3);tri(v0,v3,v2);tri(v2,v3,v4);}}end(TUFT);
  begin(REED,150);{Rng r{44};Paint p(hex(0xFFFFFF),LEAF);for(int i=0;i<44;i++){float a=r.r(0,2*PI),q=r.r(0,.34f),h=r.r(.7f,1.5f),b=a+r.r(-.6f,.6f),ln=r.r(.05f,.75f),w=r.r(.010f,.017f);V3 o{q*pfCos(a),-.25f,q*pfSin(a)},l{pfCos(b)*ln,0,pfSin(b)*ln},s{-pfSin(b)*w,0,pfCos(b)*w};V3 n=norm(V3{pfCos(b)*.6f,.7f,pfSin(b)*.6f});gC=vary(r.f()<.3f?hex(0x857A48):hex(0x55663A),r.r(.65f,1.1f));u32 pv=0,pw=0;for(int k=0;k<=5;k++){float t=k/5.f;V3 c=o+l*(t*t)+V3{0,(h+.25f)*(t-.28f*t*t*ln),0};float ww=1-t*t*.97f;u32 x=vert(c-s*ww,n),y=vert(c+s*ww,n);if(k){tri(pv,pw,y);tri(pv,y,x);}pv=x;pw=y;}}}end(REED);
  begin(CANNA,190);{Rng r{61};for(int i=0;i<5;i++){float a=i*1.26f+r.f(),q=.10f+.08f*r.f(),h=r.r(.75f,1.15f);{Paint p(hex(0x5E6F3B),LEAF);rod({q*pfCos(a),-.05f,q*pfSin(a)},{q*1.5f*pfCos(a),h,q*1.5f*pfSin(a)},.014f,.009f,4);}
      for(int k=0;k<4;k++)sheet({q*pfCos(a)*(1+.12f*k),h*(.18f+.2f*k),q*pfSin(a)*(1+.12f*k)},a+k*2.5f+r.f(),1.15f,.9f,r.r(.34f,.5f),.14f,.25f,vary(hex(0x566B38),r.r(.75f,1.15f)),(u32)(i*9+k),5,2,false);
      if(i==0){Paint p(hex(0xA8503A),PAINTWOOD);for(int k=0;k<6;k++){V3 e=rdir(r);rhomb(V3{q*1.55f*pfCos(a),h+.10f,q*1.55f*pfSin(a)}+e*.055f,norm(cross(e,{0,1,.2f}))*.06f,e*.045f,e);}}}}end(CANNA);
  gProto[PALM]={};
}
inline void plantStatic(){ // the individually modelled foreground of S36
  fr={};auto L=[&](float d,float r,float h){V2 c=fromLocal(d,r);return V3{c.x,ground(c.x,c.z)+h,c.z};};
  auto ear=[&](float bd,float br,float d,float r,float h,float hdg,float lift,float droop,float len_,float w,float shade,u32 seed){V3 b=L(bd,br,0),t=L(d,r,h);V3 m=(b+t)*.5f+V3{0,.18f,0};{Paint p(hex(0x6B7142),LEAF);rod(b,m,.026f,.02f,6);rod(m,t,.02f,.013f,6);}
    // heading given relative to the S36 view: 0 = away from camera, + = toward image right
    float dx=pfCos(hdg)*FWX+pfSin(hdg)*RTX,dz=pfCos(hdg)*FWZ+pfSin(hdg)*RTZ;sheet(t,pfAtan2(dz,dx),lift,droop,len_,w,.10f,vary(hex(0x465030),shade),seed,46,16);};
  // screen position (px in the 1220-wide S36 frame), depth and size: placed by eye against the photograph
  struct E{float px,py,d,hd,li,dr,l,w,s;}e[]={
    {30,800,4.6f,-2.6f,.3f,1.5f,.30f,.25f,1.0f},{70,790,4.8f,2.8f,.3f,1.6f,.34f,.28f,.9f},{120,785,4.7f,2.4f,.35f,1.7f,.34f,.27f,.95f},{170,800,4.6f,2.0f,.25f,1.7f,.32f,.25f,.9f},{215,825,4.7f,1.8f,.2f,1.8f,.30f,.24f,.85f},
    {40,860,4.3f,-2.9f,-.3f,1.1f,.38f,.33f,.62f},{100,850,4.4f,3.0f,-.5f,1.0f,.40f,.34f,.70f},{160,860,4.4f,2.6f,-.6f,.9f,.38f,.30f,.62f},{215,870,4.4f,2.3f,-.7f,.8f,.36f,.26f,.72f},{262,850,4.6f,2.0f,-.9f,.6f,.34f,.24f,.70f},
    {20,950,4.2f,-2.6f,-.6f,.9f,.40f,.34f,.52f},{80,950,4.2f,3.1f,-.7f,.8f,.42f,.36f,.55f},{140,960,4.2f,2.7f,-.8f,.7f,.40f,.32f,.50f},{200,970,4.3f,2.5f,-.9f,.6f,.38f,.26f,.58f},
    {345,890,4.5f,2.4f,-1.25f,.25f,.31f,.18f,.60f},{275,905,4.5f,2.2f,-1.1f,.4f,.24f,.17f,.55f},
    {30,1050,4.0f,-2.9f,-.8f,.7f,.38f,.32f,.45f},{95,1050,4.0f,3.0f,-.9f,.6f,.38f,.30f,.45f},{160,1060,4.1f,2.6f,-1.f,.5f,.34f,.24f,.48f},{215,1075,4.1f,2.4f,-1.f,.5f,.28f,.20f,.50f},{60,1130,3.9f,2.9f,-.9f,.6f,.34f,.26f,.42f},{140,1140,3.9f,2.6f,-1.f,.5f,.30f,.22f,.42f}};
  u32 k=0;for(auto&q:e){k++;float r=(q.px-610)*2/FOCAL*q.d,h=CAMY-(q.py-714.4f)*2/FOCAL*q.d;V2 c=fromLocal(q.d,r);h-=ground(c.x,c.z);ear(4.55f,-1.45f+.05f*(k%5),q.d,r,h,q.hd,q.li,q.dr,q.l,q.w,q.s,k*7);}
  struct F{float d,r,hd,l,w;u32 c;}f[]={{6.05f,.27f,1.4f,.17f,.36f,0x7B7450},{7.1f,1.02f,1.7f,.42f,.17f,0x8A7F58},{7.65f,-.45f,1.9f,.38f,.22f,0x978C66},{7.6f,.68f,2.6f,.26f,.18f,0x6E6A48},{6.6f,-1.05f,.4f,.24f,.16f,0x8A8260},{5.4f,-1.0f,2.f,.4f,.3f,0x5f6540}};
  for(auto&q:f){float dx=pfCos(q.hd)*FWX+pfSin(q.hd)*RTX,dz=pfCos(q.hd)*FWZ+pfSin(q.hd)*RTZ;V3 b=L(q.d,q.r,.02f);sheet(b,pfAtan2(dz,dx),.10f,.22f,q.l*.62f,q.w*.62f,.10f,hex(q.c),k++,8,6,false);}
  // the pale edging board that keeps the left-hand bed off the path
  {Paint p(BOARDW,PAINTWOOD);V3 a=L(12.6f,-2.45f,.03f),b=L(15.1f,-1.05f,.03f),d=norm(b-a),s{-d.z*.02f,0,d.x*.02f},u{0,.13f,0};quad(a-s,b-s,b-s+u,a-s+u,s*-1);quad(a+s,b+s,b+s+u,a+s+u,s);quad(a-s+u,b-s+u,b+s+u,a+s+u,{0,1,0});}
}
inline void planting(){
  Rng r{2024};
  // island: grass, bedding, bright flower beds behind the camera
  for(int i=0;i<90000;i++){float x=r.r(117,155),z=r.r(-176,-136);float g=sdGarden(x,z);if(g>-.9f)continue;float p=pathSd(x,z),b=bedSd(x,z);float edge=p+(vnoise(x*2.3f,z*2.3f)-.5f)*.55f;if(edge<.02f&&r.f()>.03f+.45f*smooth(-.45f,0,edge))continue;if(b<-.1f)continue;float k=.75f+.7f*vnoise(x*.7f,z*.7f);V2 c=local(x,z);if(len(V2{c.x,c.z})<1.1f)continue;want(TUFT,x,ground(x,z),z,r.r(0,6.28f),r.r(.8f,1.3f)*k,vary(hex(0xFFFFFF),r.r(.68f,1.f)),r.r(.7f,1.25f)*k*(edge<.02f?.5f:1.f)*mix(1.5f,1.f,smooth(0,2.2f,len(V2{c.x-4.4f,c.z+1.5f})-.6f)));}
  for(int i=0;i<17000;i++){float x=r.r(117,155),z=r.r(-176,-136);if(bedSd(x,z)>.04f||sdGarden(x,z)>-.5f||pathSd(x,z)<.12f)continue;V2 c=local(x,z);float s=r.r(.75f,1.15f)*(c.z>1.6f&&c.x<12.6f?.55f:c.x<12.5f?.8f:1.f);want(FOLIAGE,x,ground(x,z)-.03f,z,r.r(0,6.28f),s,vary(hex(0xFFFFFF),r.r(.6f,1.f)),s*r.r(.85f,1.2f));}
  {struct R{float d,r,s;}q[]={{27.6f,-3.55f,1.15f},{27.9f,-3.0f,1.0f},{27.3f,-3.9f,.85f},{28.1f,8.0f,.85f},{28.4f,8.5f,.8f},{27.9f,7.6f,.6f},{26.2f,-7.6f,.9f},{25.6f,-8.6f,.8f}};for(auto&c:q){V2 p=fromLocal(c.d,c.r);want(REED,p.x,max_(ground(p.x,p.z),.05f),p.z,c.r,c.s);}}
  for(int i=0;i<150;i++){V2 c=fromLocal(r.r(3.6f,9.6f),r.r(5.2f,8.2f));if(pathSd(c.x,c.z)<.45f||sdGarden(c.x,c.z)>-.8f)continue;want(CANNA,c.x,ground(c.x,c.z),c.z,r.r(0,6.28f),r.r(.75f,1.05f));}
  for(int i=0;i<260;i++){float a=r.r(0,2*PI);V2 c=fromLocal(14+18*pfCos(a),1+11*pfSin(a));float g=sdGarden(c.x,c.z);if(g<-.75f||g>.2f)continue;V2 l=local(c.x,c.z);if(l.x>10&&l.x<40&&r.f()<.72f)continue;if(l.x<3.5f)continue;want(REED,c.x,max_(ground(c.x,c.z),0.f),c.z,r.r(0,6),r.r(.35f,.7f));}
  // cannas before the pyramid's right-hand porch, shrubs by the corner (S36)
  for(int k=0;k<4;k++){Place f(sub(at(MX,0,MZ,MTH),0,0,0,k*PI/2));for(int i=0;i<(k==3?300:120);i++){float z=r.r(-11.5f,8.5f),x=r.r(23.0f,24.7f);V3 p=W({x,0,z});want(CANNA,p.x,ground(p.x,p.z)-.05f,p.z,r.r(0,6.28f),r.r(.8f,1.15f));}
    for(int i=0;i<12;i++){V3 p=W({r.r(20.8f,22.2f),0,(i&1?1:-1)*r.r(13.5f,19.f)});want(SHRUB,p.x,ground(p.x,p.z),p.z,r.r(0,6.28f),r.r(.3f,.6f));}}
  // east bank and island-facing lawns
  for(int i=0;i<62000;i++){float x=r.r(150,184),z=r.r(-190,-8);float s=shore(x,z);if(s<.5f||s>14)continue;if(pathSd(x,z)<.1f)continue;if(r.f()>smooth(18,5,s)*.9f+.1f)continue;float k=.8f+.6f*vnoise(x*.5f,z*.5f);want(TUFT,x,ground(x,z),z,r.r(0,6.28f),r.r(.9f,1.5f)*k,vary(hex(0xFFFFFF),r.r(.7f,1.f)),r.r(.9f,1.7f)*k);}
  for(int i=0;i<900;i++){int e=(int)(r.f()*56);V2 a=LAKE[e],b=LAKE[e+1];float t=r.f();V2 p=a*(1-t)+b*t;if(vnoise(p.x*.11f+40,p.z*.11f)<.62f)continue;if(len(p-EASTLAND)<6||len(p-LANDING)<22||local(p.x,p.z).x>60)continue;p.x+=r.r(-.6f,.6f);p.z+=r.r(-.6f,.6f);want(REED,p.x,max_(0.f,ground(p.x,p.z)),p.z,r.r(0,6),r.r(.5f,1.f));}
  for(int i=0;i<70;i++){int e=(int)(r.f()*18)%18;V2 a=LILY[e],b=LILY[(e+1)%18];float t=r.f();V2 p=a*(1-t)+b*t;p.x+=r.r(-1,1);p.z+=r.r(-1,1);if(e>=16||e<2)continue;if(i%3)want(REED,p.x,max_(0.f,ground(p.x,p.z)),p.z,r.r(0,6),r.r(.8f,1.3f));else want(SHRUB,p.x,max_(.2f,ground(p.x,p.z)),p.z,r.r(0,6),r.r(.8f,1.9f),vary(hex(0xFFFFFF),r.r(.7f,1.f)));}
  // grotto island: thickly planted rockwork (R45)
  for(int i=0;i<420;i++){V2 p{r.r(12,64),r.r(-179,-139)};float t=sdGrotto(p.x,p.z);if(t>-1)continue;want(SHRUB,p.x,ground(p.x,p.z)-.2f,p.z,r.r(0,6),r.r(.7f,1.9f),vary(hex(0xFFFFFF),r.r(.7f,1.f)));}
  for(int i=0;i<16;i++){V2 p{r.r(18,58),r.r(-176,-144)};if(sdGrotto(p.x,p.z)>-4)continue;want(TREE0+(i%3),p.x,ground(p.x,p.z)-.2f,p.z,r.r(0,6),r.r(.45f,.75f));}
  // lamps: photo-placed where S36 shows them, otherwise spaced along the walks (INFER)
  auto lampL=[&](int k,float d,float q){V2 c=fromLocal(d,q);want(k,c.x,ground(c.x,c.z),c.z,0,1);};lampL(LAMPTALL,89,-21.5f);lampL(LAMPTALL,128,-25.5f);lampL(LAMPTALL,144,-21.6f);lampL(LAMP,90.f,10.08f);lampL(LAMPTALL,150,44.f);
  for(float z=-184;z<-12;z+=26){float x=156;while(shore(x,z)<4.9f&&x<200)x+=.25f;if(abs_(z+122)<4)continue;want(LAMPTALL,x,ground(x,z),z,0,1);}
  // trees: none stand in the S36 view; the east side, north shore and outer grounds had them (S37, R45). Exact positions INFER
  for(int i=0;i<330;i++){float x,z;if(i<120){x=r.r(212,300);z=r.r(-330,90);}else if(i<190){x=r.r(-60,230);z=r.r(-330,-232);}else if(i<240){x=r.r(190,300);z=r.r(20,230);}else{x=r.r(-235,300);z=r.r(130,250);}
    if(sdBox(x-180,z+270,34,62)<8||sdBox(x-52,z+352,84,34)<8||sdBox(x+77,z+237,34,68)<6||pathSd(x,z)<3||shore(x,z)<4)continue;want(TREE0+(i%3),x,ground(x,z)-.1f,z,r.r(0,6.28f),r.r(.8f,1.35f),vary(hex(0xFFFFFF),r.r(.72f,1.f)));}
  {float t[][2]={{181,-68},{184,-56},{181,-40},{183,-26},{182,-178},{184,-190},{60,-150}};int i=0;for(auto&q:t){if(shore(q[0],q[1])<3)continue;want(TREE0+(i++%3),q[0],ground(q[0],q[1]),q[1],q[1],.62f);if(nObs<600)gObs[nObs++]={q[0],q[1],1,0,.3f,.3f};}}
  for(int i=0;i<190;i++){float a=2*PI*i/190+r.f()*.02f,R=r.r(395,520);float x=20+R*pfCos(a),z=-30+R*pfSin(a);want(TREE0+(i%3),x,3.f,z,r.r(0,6),r.r(1.1f,1.9f),vary(hex(0xFFFFFF),r.r(.7f,.95f)));}
}
// ---- terrain ----
inline void patch(float x0,float z0,int nx,int nz,float s,float hx0,float hz0,float hx1,float hz1,int snap){Paint p({255,255,255},GROUND);u32 b=(u32)nV;
  for(int j=0;j<=nz;j++)for(int i=0;i<=nx;i++){float x=x0+i*s,z=z0+j*s,h;
    if(snap&&(i==0||i==nx||j==0||j==nz)){float S=s*snap;if(j==0||j==nz){float a=floor_((x-x0)/S)*S+x0,t=(x-a)/S;h=mix(ground(a,z),ground(a+S,z),t);}else{float a=floor_((z-z0)/S)*S+z0,t=(z-a)/S;h=mix(ground(x,a),ground(x,a+S),t);}}else h=ground(x,z);
    float e=s*.5f;V3 n{ground(x-e,z)-ground(x+e,z),2*e,ground(x,z-e)-ground(x,z+e)};vert({x,h,z},n,x,z);}
  for(int j=0;j<nz;j++)for(int i=0;i<nx;i++){float x=x0+(i+.5f)*s,z=z0+(j+.5f)*s;if(x>hx0&&x<hx1&&z>hz0&&z<hz1)continue;u32 k=b+j*(nx+1)+i;tri(k,k+1,k+nx+2);tri(k,k+nx+2,k+nx+1);}}
inline void terrain(){
  patch(-264,-344,152,152,4,40,-200,192,16,0);            // whole ground, 4 m
  patch(40,-200,152,216,1,112,-180,160,-130,4);           // lake shores, 1 m
  patch(112,-180,192,200,.25f,1e9f,1e9f,-1e9f,-1e9f,4);   // garden island, 0.25 m
  // beyond the grounds: a skirt of country rising to low hills
  Paint p({0,0,0},GROUND);u32 b=(u32)nV;constexpr int S=96;float R[]={300,420,600,900,1400,2100,2900};for(int k=0;k<7;k++)for(int i=0;i<=S;i++){float a=2*PI*(i%S)/S;float x=20+R[k]*1.02f*pfCos(a),z=-40+R[k]*1.02f*pfSin(a);float h=k<2?(k?3.f:.6f):(R[k]/2900.f)*(12+46*fbm(pfCos(a)*3.1f+k*.7f+9,pfSin(a)*3.1f+4))+3;vert({x,h,z},{0,1,0},x,z);}
  for(int k=0;k<6;k++)for(int i=0;i<S;i++){u32 q=b+k*(S+1)+i;tri(q,q+1,q+S+2);tri(q,q+S+2,q+S+1);}}
