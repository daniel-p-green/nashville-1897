// Assembles the world once, in a fixed order, so vertex numbering is identical in every build.
#pragma once
#include "plants.hpp"
#include "people.hpp"
inline Range rTerrain{},rWater{},rPlants{},rBoat{},rLow{}; inline int nBaked=0; // vertices that receive baked light
struct Chunk{int first,count;float x,y,z,r;int ground;}; inline Chunk gChunk[400]; inline int nChunk=0;
struct Cell{int kind,first,count;float x,z,r;}; inline Cell gCell[24000]; inline int nCell=0;
constexpr int MW=2048,MKH=1536,IW=768; inline u8 gMask[MW*MKH*4],gMaskI[IW*IW*4]; constexpr int FW=1024,FH=256; inline u8 gFascia[FW*FH*4]; constexpr int TW=512,TH=64; inline u8 gSign[TW*TH*4];
constexpr float MX0=-580,MZ0=-490,MSX=1260,MSZ=945,IX0=112,IZ0=-180,ISZ=50;
inline void buildPart(int part){fr={};gC=STAFF;gM=PLASTER;auto R=[&](Range&r,auto f){r.first=nI;f();r.count=nI-r.first;};
  auto C=[&](auto f,int g=0){int i0=nI,v0=nV;f();fr={};if(nI==i0)return;if(nChunk>=400){gOverflow=true;return;}float lo[3]={1e9f,1e9f,1e9f},hi[3]={-1e9f,-1e9f,-1e9f};for(int v=v0;v<nV;v++)for(int k=0;k<3;k++){lo[k]=min_(lo[k],gV[v].p[k]);hi[k]=max_(hi[k],gV[v].p[k]);}V3 d{hi[0]-lo[0],hi[1]-lo[1],hi[2]-lo[2]};gChunk[nChunk++]={i0,nI-i0,(lo[0]+hi[0])*.5f,(lo[1]+hi[1])*.5f,(lo[2]+hi[2])*.5f,len(d)*.5f,g};};
  if(part==0){nV=nI=nInst=nWant=nFlags=nObs=nCell=nPad=nCut=nChunk=0;gOverflow=false;planInit();placeSites();deckTable();rTerrain.first=nI;
    for(int J=0;J<TNZ;J+=3)for(int I=0;I<TNX;I+=4)C([&]{for(int j=J;j<J+3;j++)for(int i=I;i<I+4;i++)tile(i,j);},1);C([]{patch(112,-180,192,200,.25f,1e9f,1e9f,-1e9f,-1e9f,4);},1);C(skirt,1);rTerrain.count=nI-rTerrain.first;}
  if(part==1){rStatic.first=nI;C(parthenon);C([]{for(int k=0;k<4;k++)pyramidFace(k);});C(landing);C(kiosk);C(commerce);C(commerceShell);C(education);C(kofp);C(flagstaff);C(athena);C(negroBuilding);C(rialto);C(backdrop);
    C(agriculture);C(machinery);C(transportation);C(auditorium);C(government);C(minerals);C(history);C(childrens);C(womans);C(illinois);C(entrance);C(terminal);C(sheds);C(casino);C(states);C(vanityFair);C(grounds);C(midway);C(waterside);
    C([]{{V2 b=fromLocal(87,-20.2f);bench(b.x,ground(b.x,b.z),b.z,CAMYAW+PI*.5f-.5f);} {V2 b[]={{171.8f,-112},{171.2f,-92},{173.0f,-70},{177.2f,-46}};for(auto&q:b)bench(q.x,ground(q.x,q.z),q.z,PI/2);}
      {Paint p(hex(0x8c8270),PAINTWOOD);for(int e=0;e<2;e++){V2 c=e?EASTLAND:ISLELAND;float a=e?PI:-.62f;Place f(at(c.x,0,c.z,a));for(int i=0;i<9;i++)box(-1.6f+i*.36f,-1.27f+i*.36f,e?.92f:.82f,e?.99f:.89f,-.9f,.9f);for(int s=-1;s<=1;s+=2)for(int i=0;i<2;i++)rod({-.9f+i*2.2f,-1.3f,s*.8f},{-.9f+i*2.2f,1.25f,s*.8f},.07f,.07f,6);}}});
    rStatic.count=nI-rStatic.first;nBaked=nV;}
  if(part==2){R(rPlants,plantStatic);R(rBoat,gondola);protos();planting();for(int j=0;j<gIron;j+=40)C([&]{for(int i=j;i<min_(j+40,gIron);i++){float x=gSeat[i].x,z=gSeat[i].z,e=.6f;V2 g{planSd(x+e,z)-planSd(x-e,z),planSd(x,z+e)-planSd(x,z-e)};bench(x,ground(x,z),z,pfAtan2(g.x,-g.z));}});C([]{bench(SEAT42.x,ground(SEAT42.x,SEAT42.z),SEAT42.z,SEATYAW42);});R(rFlags,[]{for(int k=0;k<nFlags;k++){FlagW&f=gFlags[k];Place q(at(f.p.x,f.p.y,f.p.z,f.yaw));Paint p(f.c,FLAG);u32 b=(u32)nV;int nx=f.us?18:8,ny=f.us?8:3;for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){float u=(float)i/nx,v=(float)j/ny;vert({.05f+u*f.w,-v*f.h-u*u*f.h*.22f,0},{0,0,1},(f.us?2.f:6.f)+u,f.us?v:v+(k%9)*2.f);}for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){u32 a=b+j*(nx+1)+i;tri(a,a+1,a+nx+2);tri(a,a+nx+2,a+nx+1);}}});
    R(rWater,[]{Paint p({255,255,255},GLASS);u32 a=vert({-90,0,-290},{0,1,0}),b=vert({200,0,-290},{0,1,0}),c=vert({200,0,110},{0,1,0}),d=vert({-90,0,110},{0,1,0});tri(a,b,c);tri(a,c,d);a=vert({88,0,310},{0,1,0});b=vert({212,0,310},{0,1,0});c=vert({212,0,380},{0,1,0});d=vert({88,0,380},{0,1,0});tri(a,b,c);tri(a,c,d);});
    R(rLow,[]{Paint p({255,255,255},GLASS);u32 a=vert({205,YLOW,-110},{0,1,0}),b=vert({655,YLOW,-110},{0,1,0}),c=vert({655,YLOW,350},{0,1,0}),d=vert({205,YLOW,350},{0,1,0});tri(a,b,c);tri(a,c,d);});}
  if(part==3){ // sort placed props into cells
    inst(0,0,0,0,1,1,1);
    for(int k=0;k<NPROTO;k++){bool tr=(k>=TREE0&&k<=TREE3);float cs=k<=LAMPTALL?48:tr?64:k==SHRUB?30:k>=WOOD?160:14;constexpr int G=110;static int cnt[G*G+1];memset(cnt,0,sizeof cnt);auto id=[&](const Inst&i){int a=(int)clamp((i.x+(k>=WOOD?2900:700))/cs,0,G-1),b=(int)clamp((i.z+(k>=WOOD?2900:640))/cs,0,G-1);return b*G+a;};
      for(int i=0;i<nWant;i++)if(gWant[i].kind==k)cnt[id(gWant[i].i)+1]++;for(int i=0;i<G*G;i++)cnt[i+1]+=cnt[i];int base=nInst,tot=cnt[G*G];static int cur[G*G];for(int i=0;i<G*G;i++)cur[i]=cnt[i];
      for(int i=0;i<nWant;i++)if(gWant[i].kind==k)gInst[base+cur[id(gWant[i].i)]++]=gWant[i].i;nInst+=tot;gProto[k].inst0=base;gProto[k].count=tot;
      for(int c=0;c<G*G;c++){int n=cnt[c+1]-cnt[c];if(!n)continue;float x=0,z=0,r=0;Inst*q=gInst+base+cnt[c];for(int i=0;i<n;i++){x+=q[i].x;z+=q[i].z;}x/=n;z/=n;for(int i=0;i<n;i++)r=max_(r,len(V2{q[i].x-x,q[i].z-z}));if(nCell<24000)gCell[nCell++]={k,base+cnt[c],n,x,z,r+((k>=TREE0&&k<=TREE3)?9.f:2.f)};else gOverflow=true;}}}
  if(part==4){ // ground masks as distance fields: R path, G planting bed, B water's edge
    auto enc=[](float d,float s){return (u8)clamp(128+d*s,0,255);};
    for(int j=0;j<MKH;j++)for(int i=0;i<MW;i++){float x=MX0+(i+.5f)*MSX/MW,z=MZ0+(j+.5f)*MSZ/MKH;u8*q=gMask+(j*MW+i)*4;float p=planSd(x,z),w=16;bool wet=(x>-110&&x<230&&z>-320&&z<150)||(z>290&&x>60&&x<240);if(wet)w=waterSd(x,z);if(wet&&sdGrotto(x,z)<1)p=min_(p,grottoWalk(x,z));if(p<1.2f&&len(V2{x,z}-M(892,953))>17)p=max_(p,min_(1.2f-builtSd(x,z),3.f));{V2 c=V2{x,z}-M(1105,559);float d=len(c);if(d<19&&!(c.x<-7&&abs_(c.z)<1.9f))p=max_(p,min_(19-d,2.5f));}p=min_(p,yardSd(x,z));q[0]=enc(p,32);q[1]=enc(mainBed(x,z),14);q[2]=enc(w,8);q[3]=enc(lowSd(x,z),8);}
    for(int j=0;j<IW;j++)for(int i=0;i<IW;i++){float x=IX0+(i+.5f)*ISZ/IW,z=IZ0+(j+.5f)*ISZ/IW;u8*q=gMaskI+(j*IW+i)*4;q[0]=enc(pathDist(x,z,ISLEPATH0,(int)(sizeof(PATHS)/sizeof(Path))),64);q[1]=enc(bedSd(x,z),64);q[2]=enc(-sdGarden(x,z),32);q[3]=255;}}
  if(part==5){ // painted cornice (panels read off S36; hues INFER) and the kiosk sign
    auto px=[&](float x,float y,Col c,float a){int i=(int)x,j=(int)y;if(i<0||j<0||i>=FW||j>=FH)return;u8*q=gFascia+(j*FW+i)*4;q[0]=(u8)mix(q[0],c.r,a);q[1]=(u8)mix(q[1],c.g,a);q[2]=(u8)mix(q[2],c.b,a);};
    for(int i=0;i<FW*FH;i++){gFascia[i*4]=0xDD;gFascia[i*4+1]=0xD5;gFascia[i*4+2]=0xC0;gFascia[i*4+3]=255;}
    Col red=hex(0x84392B),dk=hex(0x3B3230),blue=hex(0x3F5F86),gold=hex(0xBE9446);
    // each half of the sheet is one elevation: lower half long front (22.3 m), upper half the returns (6 m)
    auto rect=[&](int y0,float x0,float x1,float v0,float v1,Col c){for(int j=(int)(v0*128);j<(int)(v1*128);j++)for(int i=(int)x0;i<(int)x1;i++)px((float)i,(float)(y0+j),c,1);};
    auto palm=[&](int y0,float cx,float w,float sx){for(int j=0;j<116;j++)for(int i=(int)(cx-w);i<=(int)(cx+w);i++){float u=(i-cx)/w,v=(j-14)/100.f;float r=sqrt_(u*u+(1-v)*(1-v)*0+(v*1.05f)*(v*1.05f));float o=sqrt_(u*u*1.1f+v*v);if(v<0)continue;(void)r;if(o<.98f&&o>.80f)px((float)i,(float)(y0+j),dk,1);else if(o<=.72f&&o>.30f){float a=pfAtan2(v,u)/PI*9;float f=a-floor_(a);px((float)i,(float)(y0+j),((int)floor_(a)&1)?red:blue,f>.12f?1:.2f);}else if(o<=.26f)px((float)i,(float)(y0+j),gold,1);}(void)sx;};
    float S=FW/22.3f; const float bars[]={-10.35f,-6.2f,6.2f,10.35f};for(float c:bars){float x=(c+11.15f)*S;rect(0,x-.62f*S,x+.62f*S,.04f,.97f,dk);rect(0,x-.36f*S,x-.12f*S,.04f,.97f,red);rect(0,x+.12f*S,x+.36f*S,.04f,.97f,red);}
    palm(0,(-8.25f+11.15f)*S,1.25f*S,1);palm(0,(8.25f+11.15f)*S,1.25f*S,1);
    // centre: spread wings around a standing bird
    for(int s=-1;s<=1;s+=2)for(int i=0;i<(int)(2.9f*S);i++)for(int j=0;j<124;j++){float u=i/(2.9f*S),v=j/128.f;float top=.93f-.55f*u*u,bot=.62f-.60f*u*u+.12f*u;if(v<top&&v>bot-.02f&&u>.10f){float a=(v-bot)/(top-bot)*3;Col c=a>2?dk:a>1?blue:red;float f=u*16;f-=floor_(f);px(FW/2+s*i,(float)j,c,(f<.16f&&a<2)?.25f:1);}}
    for(int j=8;j<118;j++)for(int i=-14;i<=14;i++){float v=j/128.f,w=v<.62f?9-abs_(v-.35f)*12:v<.86f?6.5f-abs_(v-.74f)*28:0;if(abs_((float)i)<w)px(FW/2.f+i,(float)j,v>.62f?gold:red,1);}
    for(int s=-1;s<=1;s+=2)for(int j=6;j<116;j++){float v=j/128.f,x=FW/2+s*(4.35f*S-10*pfSin(v*3)),w=3+9*v*v;for(int i=(int)(x-w);i<=(int)(x+w);i++)px((float)i,(float)j,(j/14)&1?dk:red,1);}
    rect(0,0,FW,.965f,1,dk);rect(0,0,FW,0,.035f,red);
    float S2=FW/6.5f;palm(128,FW*.42f,1.25f*S2,1);rect(128,FW*.80f,FW*.93f,.04f,.97f,red);rect(128,FW*.06f,FW*.12f,.04f,.97f,dk);rect(128,0,FW,.965f,1,dk);rect(128,0,FW,0,.035f,red);
    // sign lettering, 5x7 strokes
    for(int i=0;i<TW*TH;i++){gSign[i*4]=0xDC;gSign[i*4+1]=0xD3;gSign[i*4+2]=0xBF;gSign[i*4+3]=255;}
    struct G{char c;u8 r[7];};static const G gl[]={{'W',{17,17,17,21,21,27,17}},{'I',{14,4,4,4,4,4,14}},{'N',{17,25,21,19,17,17,17}},{'C',{14,17,16,16,16,17,14}},{'H',{17,17,17,31,17,17,17}},{'E',{31,16,16,30,16,16,31}},{'S',{15,16,16,14,1,1,30}},{'T',{31,4,4,4,4,4,4}},{'R',{30,17,17,30,20,18,17}},{'A',{4,10,17,17,31,17,17}},{'M',{17,27,21,21,17,17,17}}};
    const char*t="WINCHESTER HAMS";for(int k=0;t[k];k++)for(auto&q:gl)if(q.c==t[k])for(int y=0;y<7;y++)for(int x=0;x<5;x++)if(q.r[y]>>(4-x)&1)for(int b=0;b<5;b++)for(int a=0;a<5;a++){int i=26+k*31+x*5+a,j=TH-1-(14+y*5+b);u8*o=gSign+(j*TW+i)*4;o[0]=0x3a;o[1]=0x30;o[2]=0x2b;}
  }}
inline u32 meshHash(){u32 h=2166136261u;const u8*p=(const u8*)gV;for(long i=0;i<(long)nV*(long)sizeof(Vtx);i++){if(i%28==19)continue;h=(h^p[i])*16777619u;}const u8*q=(const u8*)gI;for(long i=0;i<(long)nI*4;i++)h=(h^q[i])*16777619u;return h;}
