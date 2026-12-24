// Visitors. Each figure is shaped, dressed and shaded beforehand by tools/folk (see tools/folk/folk.cpp) and unpacked here.
// Bodies start from MakeHuman's base mesh (CC0). The clothes follow plates R42 and R46: shirtwaists with full sleeves over long gored
// skirts, trimmed straw hats, black parasols, dark sack and frock suits, boaters, bowlers, canes. Every face is invented: nobody here is a named person.
// Local space: metres, standing on y=0, facing +z. The texture coordinate also carries which limb a vertex belongs to (u = limb*8 + pattern):
// 0 body, 1 left leg, 2 right leg, 3 left arm, 4 right arm, 5 skirt, 6 hat, 32-62 part left arm, 64-94 part right arm; the vertex shader swings them.
#pragma once
#include "geo.hpp"
struct Look{u8 kind;}; // 0 a dress, 1 a suit
constexpr Look LOOKS[]={{0},{0},{0},{0},{0},{0},{0},{0},{1},{1},{1},{1},{1},{1},{1},{1},{0},{0},{0},{1},{1},{1},{0}};
constexpr int LBOY=15,LGIRL=16,LSIT=17,LBOY2=21,LGIRL2=22; inline bool isBoy(int l){return l==LBOY||l==LBOY2;} inline bool isGirl(int l){return l==LGIRL||l==LGIRL2;}
constexpr int NLOOK=sizeof(LOOKS)/sizeof(Look); struct Body{int mesh,count;}; inline Body gBody[NLOOK][2]; // near and far version of each
// One figure from web/folk.z (written by tools/folk, see `squeeze`). Triangles come as a walk from edge to edge; each new corner is stored as its
// distance from where the last triangle would have put it. Returns look*2+far, or -1 if the data is not whole.
constexpr int FOLKV=40000,FOLKI=200000; inline Vtx fV[FOLKV]; inline u32 fI[FOLKI]; inline int fNV=0,fNI=0;
inline int folkUnpack(const u8*d,int len){fNV=fNI=0;auto u32_=[&](int o){return (u32)d[o]|(u32)d[o+1]<<8|(u32)d[o+2]<<16|(u32)d[o+3]<<24;};if(len<20)return -1;u32 slot=u32_(0),n=u32_(4),nt=u32_(8),nf=u32_(12),nx=u32_(16);
  if(slot>=NLOOK*2||n>FOLKV||nt*3>FOLKI||nt>FOLKI||nf>4000000||nx>4000000||(u32)len!=20+nf+nx+n*19)return -1;
  const u8*F=d+20,*Fe=F+nf,*X=Fe,*Xe=X+nx,*L=Xe;auto B=[&](int k,u32 i){return (int)L[k*n+i];};auto un=[](int z){return (z>>1)^-(z&1);};
  struct Raw{short p[3];signed char n[3];u8 c[4];unsigned short t[2];u8 l[2];};struct Edge{int a,b,o;};static Raw R[FOLKV];static Edge S[FOLKI/3+8];int sp=0,last=-1;u32 done=0;bool ok=true;
  auto fresh=[&](int a,int b,int o,int ref){u32 i=fNV++;Raw&r=R[i];const Raw z{},&A=a<0?z:R[a],&Q=ref<0?z:R[ref];for(int j=0;j<3;j++){int e=b<0?A.p[j]:A.p[j]+R[b].p[j]-R[o].p[j],m=b<0?A.n[j]:(A.n[j]+R[b].n[j])/2;r.p[j]=(short)(e+un(B(j*2,i)|B(j*2+1,i)<<8));r.n[j]=(signed char)(m+un(B(6+j,i)));}
    for(int j=0;j<4;j++)r.c[j]=(u8)(Q.c[j]+B(9+j,i));for(int j=0;j<2;j++){r.t[j]=(unsigned short)(Q.t[j]+un(B(13+j*2,i)|B(14+j*2,i)<<8));r.l[j]=(u8)(Q.l[j]+B(17+j,i));}return (int)i;};
  auto corner=[&](int f,int a,int b,int o,int ref){if(f==1){if((u32)fNV>=n){ok=false;return 0;}return fresh(a,b,o,ref);}u32 z=0;int s=0;for(;;){if(X>=Xe||s>28){ok=false;return 0;}u8 c=*X++;z|=(u32)(c&127)<<s;s+=7;if(!(c&128))break;}int v=fNV-1-(int)z;if(f!=0||v<0||v>=fNV){ok=false;return 0;}return v;};
  auto tri=[&](int a,int b,int c){if(done>=nt){ok=false;return;}fI[fNI++]=a;fI[fNI++]=b;fI[fNI++]=c;done++;};
  while(ok&&F<Fe){if(*F++!=3||Fe-F<3)return -1;int t[3];for(int&v:t){v=corner(*F++,last,-1,-1,last);if(!ok)return -1;last=v;}tri(t[0],t[1],t[2]);sp=0;for(int e=0;e<3;e++)S[sp++]={t[(e+1)%3],t[e],t[(e+2)%3]};
    while(ok&&sp){Edge g=S[--sp];if(F>=Fe)return -1;int f=*F++;if(f==2)continue;int v=corner(f,g.a,g.b,g.o,g.a);if(!ok)return -1;tri(g.a,g.b,v);if(sp+2>FOLKI/3+8)return -1;S[sp++]={v,g.b,g.a};S[sp++]={g.a,v,g.b};}}
  if(!ok||done!=nt||(u32)fNV!=n||X!=Xe)return -1;
  for(u32 i=0;i<n;i++){const Raw&r=R[i];Vtx&v=fV[i];for(int a=0;a<3;a++){v.p[a]=r.p[a]*.0001f;v.n[a]=r.n[a];}for(int a=0;a<4;a++)v.c[a]=r.c[a];v.c[3]=(u8)(v.c[3]*min_(1.f,.72f+.35f*max_(v.p[1],0.f)));v.u=r.t[0]/4000.f+8*r.l[0];v.v=r.t[1]/2000.f+16*(r.l[1]&15);v.mat=(u8)(r.l[1]>>4==0?WOOL:r.l[1]>>4==1?SKIN:PAINTWOOD);}
  return (int)slot;}
