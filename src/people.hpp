// Visitors. Each figure is shaped, dressed and shaded beforehand by tools/folk (see tools/folk/folk.cpp) and unpacked here.
// Bodies start from MakeHuman's base mesh (CC0). The clothes follow plates R42 and R46: shirtwaists with full sleeves over long gored
// skirts, trimmed straw hats, black parasols, dark sack and frock suits, boaters, bowlers, canes. Every face is invented: nobody here is a named person.
// Local space: metres, standing on y=0, facing +z. The texture coordinate also carries which limb a vertex belongs to (u = limb*8 + pattern):
// 0 body, 1 left leg, 2 right leg, 3 left arm, 4 right arm, 5 skirt, 6 hat, 8-15 part left arm, 16-23 part right arm; the vertex shader swings them.
#pragma once
#include "geo.hpp"
struct Look{u8 kind;}; // 0 a dress, 1 a suit
constexpr Look LOOKS[]={{0},{0},{0},{0},{0},{0},{0},{0},{1},{1},{1},{1},{1},{1},{1},{1},{0},{0},{0},{1},{1},{1},{0}};
constexpr int LBOY=15,LGIRL=16,LSIT=17,LBOY2=21,LGIRL2=22; inline bool isBoy(int l){return l==LBOY||l==LBOY2;} inline bool isGirl(int l){return l==LGIRL||l==LGIRL2;}
constexpr int NLOOK=sizeof(LOOKS)/sizeof(Look); inline Range gBody[NLOOK][2];
#if defined(__clang__)&&__clang_major__>=19
#pragma clang diagnostic ignored "-Wc23-extensions"
#endif
alignas(4) inline constexpr u8 FOLK[]={
#embed "folk.bin"
};
inline void peopleMeshes(){fr={};const u8*p=FOLK;auto u16=[](const u8*q){return (int)(q[0]|q[1]<<8);};auto s16=[&](const u8*q){int x=u16(q);return x>32767?x-65536:x;};
  for(int k=0;k<NLOOK;k++)for(int l=0;l<2;l++){int n=u16(p)|u16(p+2)<<16,m=u16(p+4)|u16(p+6)<<16;p+=8;gBody[k][l]={nI,m};if(nV+n>MAXV||nI+m>MAXI){gOverflow=true;return;}Vtx*v=gV+nV;const u8*nr=p+n*6,*c=nr+n*3,*u=c+n*4,*w=u+n*2,*lb=w+n*2,*kd=lb+n;
    for(int a=0;a<3;a++){int x=0;for(int i=0;i<n;i++){x+=s16(p+(a*n+i)*2);v[i].p[a]=x*.0001f;v[i].n[a]=(signed char)nr[a*n+i];}}
    for(int i=0;i<n;i++){for(int a=0;a<4;a++)v[i].c[a]=c[a*n+i];v[i].c[3]=(u8)(v[i].c[3]*min_(1.f,.72f+.35f*max_(v[i].p[1],0.f)));v[i].u=u16(u+i*2)/4000.f+8*lb[i];v[i].v=u16(w+i*2)/2000.f+16*(kd[i]&15);v[i].mat=(u8)(kd[i]>>4==0?WOOL:kd[i]>>4==1?SKIN:PAINTWOOD);}
    p=kd+n;int x=0;for(int i=0;i<m;i++){u32 z=0;int s=0;do{z|=(u32)(*p&127)<<s;s+=7;}while(*p++&128);x+=z&1?-(int)((z+1)>>1):(int)(z>>1);gI[nI++]=(u32)(nV+x);}nV+=n;}}
