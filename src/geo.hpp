// Mesh builder. Everything that receives baked ambient occlusion goes into one static mesh.
#pragma once
#include "base.hpp"
enum Mat:u8{PLASTER,GREYBOARD,TILE,PAINTWOOD,IRON,LEAF,BARK,GROUND,FLAG,GLASS,GLOBE,FASCIA,BANDED,ROCK,ROOF,CLAP,CLOTH,BRICK,BLOSSOM,CARD,HEDGE,WOOL,SKIN,STATUE,DAYGLASS,CANVAS,GILT};
struct Vtx{float p[3];int8_t n[3];u8 mat;u8 c[4];float u,v;};
static_assert(sizeof(Vtx)==28);
constexpr int MAXV=3000000,MAXI=9600000;
inline Vtx gV[MAXV]; inline u32 gI[MAXI]; inline int nV=0,nI=0; inline bool gOverflow=false;
struct Col{u8 r,g,b;};
constexpr Col hex(u32 h){return{(u8)(h>>16),(u8)(h>>8),(u8)h};}
struct Frame{float x=0,y=0,z=0,c=1,s=0;};
inline Frame fr; inline Col gC{230,225,212}; inline Mat gM=PLASTER;
inline Frame at(float x,float y,float z,float yaw=0){return{x,y,z,pfCos(yaw),pfSin(yaw)};}
inline Frame sub(const Frame&f,float a,float y,float b,float yaw=0){float c=pfCos(yaw),s=pfSin(yaw);return{f.x+a*f.c-b*f.s,f.y+y,f.z+a*f.s+b*f.c,f.c*c-f.s*s,f.s*c+f.c*s};}
inline V3 W(V3 p){return{fr.x+p.x*fr.c-p.z*fr.s,fr.y+p.y,fr.z+p.x*fr.s+p.z*fr.c};}
inline V3 Wd(V3 p){return{p.x*fr.c-p.z*fr.s,p.y,p.x*fr.s+p.z*fr.c};}
inline u32 vert(V3 p,V3 n,float u=0,float v=0,u8 ao=255){
  if(nV>=MAXV){gOverflow=true;return 0;} p=W(p);n=norm(Wd(n));Vtx&q=gV[nV];
  q.p[0]=p.x;q.p[1]=p.y;q.p[2]=p.z;q.n[0]=(int8_t)(n.x*127);q.n[1]=(int8_t)(n.y*127);q.n[2]=(int8_t)(n.z*127);q.mat=gM;q.c[0]=gC.r;q.c[1]=gC.g;q.c[2]=gC.b;q.c[3]=ao;q.u=u;q.v=v;return (u32)nV++;}
inline void tri(u32 a,u32 b,u32 c){if(nI+3>MAXI){gOverflow=true;return;}gI[nI++]=a;gI[nI++]=b;gI[nI++]=c;}
// bilinear patch a-b-c-d with normal turned toward `out`; subdivided so vertex AO has somewhere to live
inline void quad(V3 a,V3 b,V3 c,V3 d,V3 out,float edge=1e9f,float u0=0,float v0=0,float u1=1,float v1=1){
  V3 n=cross(b-a,d-a); if(dot(n,n)<1e-12f)n=cross(c-b,a-b); if(dot(n,out)<0)n=n*-1;
  int nu=clamp((int)(max_(len(b-a),len(c-d))/edge)+1,1,64),nv=clamp((int)(max_(len(d-a),len(c-b))/edge)+1,1,64); u32 base=(u32)nV;
  for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){float s=(float)i/nu,t=(float)j/nv;V3 p=(a*(1-s)+b*s)*(1-t)+(d*(1-s)+c*s)*t;vert(p,n,mix(u0,u1,s),mix(v0,v1,t));}
  for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){u32 k=base+j*(nu+1)+i;tri(k,k+1,k+nu+2);tri(k,k+nu+2,k+nu+1);}}
inline void box(float x0,float x1,float y0,float y1,float z0,float z1,float e=1e9f,bool bottom=true){
  quad({x0,y0,z1},{x1,y0,z1},{x1,y1,z1},{x0,y1,z1},{0,0,1},e,x0,y0,x1,y1); quad({x0,y0,z0},{x1,y0,z0},{x1,y1,z0},{x0,y1,z0},{0,0,-1},e,x0,y0,x1,y1);
  quad({x1,y0,z0},{x1,y0,z1},{x1,y1,z1},{x1,y1,z0},{1,0,0},e,z0,y0,z1,y1); quad({x0,y0,z0},{x0,y0,z1},{x0,y1,z1},{x0,y1,z0},{-1,0,0},e,z0,y0,z1,y1);
  quad({x0,y1,z0},{x1,y1,z0},{x1,y1,z1},{x0,y1,z1},{0,1,0},e,x0,z0,x1,z1); if(bottom)quad({x0,y0,z0},{x1,y0,z0},{x1,y0,z1},{x0,y0,z1},{0,-1,0},e,x0,z0,x1,z1);}
struct RY{float r,y;};
inline void latheN(const RY*p,int n,int seg,float cx,float cz,float phase=0,float arc=2*PI){
  float big=0;for(int k=0;k<n;k++)big=max_(big,p[k].r);bool flat=seg<=8&&big>1.5f; // an eight-sided roof or stand has eight flat sides, not a round one
  for(int k=0;k+1<n;k++){u32 b=(u32)nV;float dr=p[k+1].r-p[k].r,dy=p[k+1].y-p[k].y;
    if(flat){float h=pfCos(arc/seg*.5f);for(int i=0;i<seg;i++){float m=phase+arc*(i+.5f)/seg;u32 a=(u32)nV;for(int j=0;j<2;j++)for(int e=0;e<2;e++){float t=phase+arc*(i+e)/seg;const RY&q=p[k+j];vert({cx+q.r*pfCos(t),q.y,cz+q.r*pfSin(t)},{dy*pfCos(m),-dr*h,dy*pfSin(m)},(float)(i+e)/seg,q.y);}tri(a,a+1,a+3);tri(a,a+3,a+2);}continue;}
    for(int j=0;j<2;j++)for(int i=0;i<=seg;i++){float t=phase+arc*i/seg,c=pfCos(t),s=pfSin(t);const RY&q=p[k+j];vert({cx+q.r*c,q.y,cz+q.r*s},{dy*c,-dr,dy*s},(float)i/seg,q.y);}
    for(int i=0;i<seg;i++){u32 a=b+i;tri(a,a+1,a+seg+2);tri(a,a+seg+2,a+seg+1);}}}
template<int N> void lathe(const RY(&p)[N],int seg,float cx,float cz,float phase=0,float arc=2*PI){latheN(p,N,seg,cx,cz,phase,arc);}
inline void rod(V3 a,V3 b,float r0,float r1,int seg=6){V3 d=norm(b-a),u=norm(cross(d,abs_(d.y)<.9f?V3{0,1,0}:V3{1,0,0})),w=cross(d,u);u32 k=(u32)nV;
  for(int i=0;i<=seg;i++){float t=2*PI*i/seg;V3 n=u*pfCos(t)+w*pfSin(t);vert(a+n*r0,n,(float)i/seg,0);vert(b+n*r1,n,(float)i/seg,1);}
  for(int i=0;i<seg;i++){u32 q=k+i*2;tri(q,q+2,q+3);tri(q,q+3,q+1);}}
inline void blob(V3 c,V3 r,int seg=10,int ring=6,float rough=0,u32 seed=1){u32 k=(u32)nV;
  for(int j=0;j<=ring;j++)for(int i=0;i<=seg;i++){float a=PI*j/ring,b=2*PI*(i%seg)/seg;V3 n{pfSin(a)*pfCos(b),pfCos(a),pfSin(a)*pfSin(b)};float q=1+rough*(hash2((i%seg)*31+seed,j*17+seed*3)-.5f)*((j==0||j==ring)?0:1);
    vert({c.x+n.x*r.x*q,c.y+n.y*r.y*q,c.z+n.z*r.z*q},{n.x/r.x,n.y/r.y,n.z/r.z},(float)i/seg,(float)j/ring);}
  for(int j=0;j<ring;j++)for(int i=0;i<seg;i++){u32 a=k+j*(seg+1)+i;tri(a,a+1,a+seg+2);tri(a,a+seg+2,a+seg+1);}}
struct Paint{Col c;Mat m;Paint(Col a,Mat b){c=gC;m=gM;gC=a;gM=b;}~Paint(){gC=c;gM=m;}};
struct Place{Frame f;Place(Frame n){f=fr;fr=n;}~Place(){fr=f;}};
struct Range{int first,count;};
