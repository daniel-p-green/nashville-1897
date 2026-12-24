// Every building and prop, generated in code. Dimensions trace to evidence/ledger.md; anything guessed is marked INFER.
#pragma once
#include "site.hpp"
#include "marbles.hpp"

constexpr Col STAFF=hex(0xE9E3D4),STAFF2=hex(0xDDD5C2),SHADEW=hex(0xCFC7B6),MRED=hex(0x8E3B2C),MBLUE=hex(0x3F5F86),OCHRE=hex(0xB98D43),
 PYR=hex(0x7F7C75),PYR2=hex(0x7C7A75),DARKW=hex(0x2C2724),SLATE=hex(0x5C5A58),TILEC=hex(0xA59C8C),IRONC=hex(0x23302A),BOARDW=hex(0xDCD5C6),GRASSC=hex(0x6C7A3C),STONE=hex(0xB9B2A4),DOMEC=hex(0x553229);
constexpr float WIND=.84f; // S36: every flag streams toward image left
inline Range rStatic{},rFlags{};
struct Inst{float x,y,z,yaw,sx,sy,sz;u8 c[4];}; static_assert(sizeof(Inst)==32);
constexpr int MAXINST=260000; inline Inst gInst[MAXINST]; inline int nInst=0;
inline void inst(float x,float y,float z,float yaw,float sx,float sy,float sz,Col c={255,255,255},u8 ao=255){if(nInst<MAXINST)gInst[nInst++]={x,y,z,yaw,sx,sy,sz,{c.r,c.g,c.b,ao}};else gOverflow=true;}
// props that repeat are drawn from one prototype each
struct Proto{Range mesh;int inst0,count;float radius,range;}; enum{BALUSTER,LAMP,LAMPTALL,TREE0,TREE1,TREE2,TREE3,SHRUB,FOLIAGE,TUFT,REED,CANNA,PALM,TREEF0,TREEF1,TREEF2,TREEF3,AGAVE,CROP,LILYPAD,CONIFER,BLOOM,ROSE,DAISY,SPIRE,EDGING,VINE,WOOD,HOUSE,NPROTO}; inline Proto gProto[NPROTO];
struct Want{int kind;Inst i;}; inline Want gWant[MAXINST]; inline int nWant=0;
inline void want(int k,float x,float y,float z,float yaw,float s,Col c={255,255,255},float sy=-1,u8 ao=255){if(nWant<MAXINST)gWant[nWant++]={k,{x,y,z,yaw,s,sy<0?s:sy,s,{c.r,c.g,c.b,ao}}};else gOverflow=true;}
inline void wantL(int k,float x,float y,float z,float s=1,Col c={255,255,255}){V3 p=W({x,y,z});want(k,p.x,p.y,p.z,pfAtan2(fr.s,fr.c),s,c);}
// ---- obstacles for walking ----
struct Obs{float x,z,c,s,hx,hz;}; inline Obs gObs[4400]; inline int nObs=0;
inline void block(float x0,float x1,float z0,float z1){V3 m=W({(x0+x1)*.5f,0,(z0+z1)*.5f});if(nObs<4400)gObs[nObs++]={m.x,m.z,fr.c,fr.s,abs_(x1-x0)*.5f,abs_(z1-z0)*.5f};}

inline void fluted(float cx,float cz,float r0,float r1,float y0,float y1,int flutes,int rings){
  constexpr int S=4; u32 b=(u32)nV; int row=flutes*(S+1);
  for(int j=0;j<=rings;j++){float t=(float)j/rings,y=mix(y0,y1,t),r=mix(r0,r1,t)+.018f*pfSin(PI*t);
    for(int f=0;f<flutes;f++)for(int k=0;k<=S;k++){float q=(float)k/S*2-1,a=2*PI*(f+(k/(float)S))/flutes,c=pfCos(a),s=pfSin(a),rr=r*(1-.062f*(1-q*q));
      V3 n{c+s*q*.75f,(r0-r1)/(y1-y0),s-c*q*.75f};vert({cx+c*rr,y,cz+s*rr},n,a,y);}}
  for(int j=0;j<rings;j++)for(int f=0;f<flutes;f++)for(int k=0;k<S;k++){u32 a=b+j*row+f*(S+1)+k;tri(a,a+1,a+row+1);tri(a,a+row+1,a+row);}}
inline void ringBox(float hx,float hz,float t,float y0,float y1,float e=1e9f){ // hollow rectangular band, outer half sizes hx,hz
  box(-hx,hx,y0,y1,-hz,-hz+t,e);box(-hx,hx,y0,y1,hz-t,hz,e);box(-hx,-hx+t,y0,y1,-hz+t,hz-t,e);box(hx-t,hx,y0,y1,-hz+t,hz-t,e);}
// a wall in the local xy plane facing +z, with arched or square openings; recess darkened behind
inline void arcadeWall(float x0,float x1,float y0,float y1,int bays,float ow,float sill,float spring,bool arch,float depth,Col glass,bool open=false,float mull=.09f){
  float bw=(x1-x0)/bays,r=ow*.5f; V3 o{0,0,1};
  for(int i=0;i<bays;i++){float c=x0+bw*(i+.5f),l=c-r,q=c+r,L=x0+bw*i,R=L+bw;
    quad({L,y0,0},{l,y0,0},{l,y1,0},{L,y1,0},o,2.5f);quad({q,y0,0},{R,y0,0},{R,y1,0},{q,y1,0},o,2.5f);
    if(sill>y0)quad({l,y0,0},{q,y0,0},{q,sill,0},{l,sill,0},o);
    float top=arch?spring+r:spring;
    if(arch){constexpr int N=10;for(int k=0;k<N;k++){float a0=PI-PI*k/N,a1=PI-PI*(k+1)/N;V3 p{c+r*pfCos(a0),spring+r*pfSin(a0),0},s{c+r*pfCos(a1),spring+r*pfSin(a1),0};
        quad(p,s,{s.x,top+.001f,0},{p.x,top+.001f,0},o);V3 pb=p,sb=s;pb.z=sb.z=-depth;quad(p,s,sb,pb,{c-p.x,spring-p.y,0});
        {Paint g(STAFF,PLASTER);V3 p2{c+(r+.28f)*pfCos(a0),spring+(r+.28f)*pfSin(a0),.07f},s2{c+(r+.28f)*pfCos(a1),spring+(r+.28f)*pfSin(a1),.07f};p.z=s.z=.07f;quad(p,s,s2,p2,o);}}}
    else quad({l,spring,0},{q,spring,0},{q,spring,-depth},{l,spring,-depth},{0,-1,0});
    quad({l,top,0},{q,top,0},{q,y1,0},{l,y1,0},o);
    quad({l,sill,0},{l,spring,0},{l,spring,-depth},{l,sill,-depth},{1,0,0});quad({q,sill,0},{q,spring,0},{q,spring,-depth},{q,sill,-depth},{-1,0,0});
    quad({l,sill,0},{q,sill,0},{q,sill,-depth},{l,sill,-depth},{0,1,0});
    if(!open){{Paint g(glass,GLASS);quad({l,sill,-depth},{q,sill,-depth},{q,spring,-depth},{l,spring,-depth},o);
        if(arch)for(int k=0;k<8;k++){float a0=PI*k/8,a1=PI*(k+1)/8;u32 a=vert({c,spring,-depth},o),b=vert({c+r*pfCos(a0),spring+r*pfSin(a0),-depth},o),d=vert({c+r*pfCos(a1),spring+r*pfSin(a1),-depth},o);tri(a,b,d);}}
      if(mull>0){Paint g(BOARDW,PAINTWOOD);box(c-mull*.5f,c+mull*.5f,sill,top,-depth,-depth+.05f);box(l,q,spring-mull*.5f,spring+mull*.5f,-depth,-depth+.06f);box(c-r*.5f-.02f,c-r*.5f+.02f,sill,spring,-depth,-depth+.04f);box(c+r*.5f-.02f,c+r*.5f+.02f,sill,spring,-depth,-depth+.04f);}}}}
inline void hip(float x0,float x1,float z0,float z1,float y,float h,float in){V3 a{x0,y,z0},b{x1,y,z0},c{x1,y,z1},d{x0,y,z1};bool alongX=x1-x0>z1-z0;float m=alongX?(z0+z1)*.5f:(x0+x1)*.5f;
  V3 p=alongX?V3{x0+in,y+h,m}:V3{m,y+h,z0+in},q=alongX?V3{x1-in,y+h,m}:V3{m,y+h,z1-in};
  if(alongX){quad(a,b,q,p,{0,1,-1});quad(d,c,q,p,{0,1,1});quad(a,d,p,p,{-1,1,0});quad(b,c,q,q,{1,1,0});}else{quad(a,d,q,p,{-1,1,0});quad(b,c,q,p,{1,1,0});quad(a,b,p,p,{0,1,-1});quad(d,c,q,q,{0,1,1});}}
inline void flagpole(float x,float y,float z,float h,float r,float fw,float fh,Col c,float dir,int style){ // the flag itself is added to the flag mesh later
  Paint p(style==1?hex(0xE8E4DA):hex(0x4a4038),PAINTWOOD);rod({x,y,z},{x,y+h,z},r,r*.45f,7);blob({x,y+h+.08f,z},{r*1.4f,r*1.6f,r*1.4f},6,4);(void)fw;(void)fh;(void)c;(void)dir;}
struct FlagW{V3 p;float w,h,yaw;Col c;u8 us;}; inline FlagW gFlags[900]; inline int nFlags=0;
inline void flag(float x,float y,float z,float w,float h,Col c,float yaw,bool us=false){V3 p=W({x,y,z});if(nFlags<900)gFlags[nFlags++]={p,w,h,yaw,c,(u8)us};}

// ============ THE PARTHENON ============
// The great doorway. S17 shows the east one standing open, a dark hall behind and a man on the sill, so its leaves are folded back; the west one is shut.
// Leaves, panelling and the bare first bay of the hall are INFER. Local +z is outward, the wall face at 0.
inline void leafFace(float,float,float,float,float,int,bool,float,float);
inline void templeDoor(int s,float x){Place q(sub(fr,x,0,0,s>0?-PI/2:PI/2));constexpr float W=2.45f,H=9.7f,D=.95f;const Col wood=hex(0x8A6A4E);
  for(int e=-1;e<=1;e+=2)quad({e*W,0,-D},{e*W,0,0},{e*W,H,0},{e*W,H,-D},{(float)-e,0,0},1.2f);quad({-W,H,-D},{W,H,-D},{W,H,0},{-W,H,0},{0,-1,0},1.2f);{Paint t(STONE,PLASTER);box(-W,W,-.05f,.07f,-D,.12f,1.2f);}
  auto leaf=[&](Frame f,bool back){Place l(f);Paint p(wood,PAINTWOOD);leafFace(0,W-.02f,.09f,H-.03f,.05f,2,false,2.3f,.06f);if(back){Place r(sub(fr,W-.02f,0,0,PI));leafFace(0,W-.02f,.09f,H-.03f,.05f,2,false,2.3f,.06f);}box(W-.02f,W+.0f,.09f,H-.03f,-.05f,.05f);box(0,W-.02f,H-.05f,H-.03f,-.05f,.05f);};
  if(s<0){leaf(sub(fr,-W,0,-D+.05f),false);{Place m(sub(fr,0,0,-D+.05f));Paint p(wood,PAINTWOOD);leafFace(.02f,W,.09f,H-.03f,.05f,2,false,2.3f,.06f);box(-.05f,.05f,.09f,H-.03f,.03f,.09f);}{Paint b(hex(0x5E4C2C),IRON);for(int e=-1;e<=1;e+=2){box(e*.22f-.05f,e*.22f+.05f,1.3f,1.9f,-D+.10f,-D+.12f);blob({e*.22f,1.6f,-D+.17f},{.07f,.07f,.06f},9,6);}}return;}
  constexpr float X=6.2f,B=-19.f;const float Y=13.f;{Paint w(hex(0x9C917C),PLASTER);for(int e=-1;e<=1;e+=2){quad({e*X,0,B},{e*X,0,-D},{e*X,Y,-D},{e*X,Y,B},{(float)-e,0,0},1.5f);quad({e*W,0,-D},{e*X,0,-D},{e*X,Y,-D},{e*W,Y,-D},{0,0,-1},1.5f);}quad({-W,H,-D},{W,H,-D},{W,Y,-D},{-W,Y,-D},{0,0,-1},1.5f);quad({-X,0,B},{X,0,B},{X,Y,B},{-X,Y,B},{0,0,1},1.5f);quad({-X,Y,B},{X,Y,B},{X,Y,-D},{-X,Y,-D},{0,-1,0},1.5f);}
  {Paint f(hex(0x7D715E),PLASTER);quad({-X,.02f,B},{X,.02f,B},{X,.02f,-D},{-X,.02f,-D},{0,1,0},1.5f);}
  leaf(sub(fr,-W+.06f,0,-D-.02f,-PI*.36f),true);{Place m(sub(fr,W-.06f,0,-D-.02f,PI+PI*.36f));leaf(fr,true);}}
inline void precinct();
// The east stair, from T PDF 14, first picture: a flight to a wide landing, a wider flight below it parted by a block with a lion, great blocks
// with a lion each at both sides, and a pier beyond the northern one. Sizes are read against the columns; the pier at the south is INFER.
inline void stairs(float x0,float x1,float y1,float y0,float z,float run);
inline void eastStair(){Place f(at(0,0,0,-PI/2));Paint g(STAFF2,PLASTER);stairs(-5.2f,5.2f,5.25f,3.95f,43.2f,.33f);box(-8,8,2.0f,3.95f,45.82f,47.22f,3);stairs(-8,8,3.95f,2.6f,47.2f,.35f);static Cast L;bool first=true;
  auto cap=[&](float x0,float x1,float y,float z0,float z1){box(x0,x1,1.9f,y,z0,z1,2);box(x0-.09f,x1+.09f,y-.01f,y+.15f,z0-.09f,z1+.09f,2);box(x0-.07f,x1+.07f,1.9f,2.86f,z0-.07f,z1+.07f,2);block(x0,x1,z0,z1);};
  auto beastAt=[&](float x,float y,float z,float yaw){Place q(sub(fr,x,y,z,yaw));box(-1.06f,1.2f,-.02f,.07f,-.50f,.56f,2);Place u(sub(fr,0,.06f,0));if(first)L=lion();else stamp(L);first=false;};
  for(int s=-1;s<=1;s+=2){auto side=[&](float a,float b,float y,float z0,float z1){cap(s>0?a:-b,s>0?b:-a,y,z0,z1);};side(5.2f,6.5f,5.45f,43.0f,46.0f);side(6.5f,8.05f,4.70f,43.4f,45.86f);side(8.0f,10.1f,4.30f,45.9f,50.05f);side(10.45f,11.25f,4.60f,48.8f,49.6f);beastAt(s*9.05f,4.45f,48.4f,PI/2);}
  cap(-1.35f,1.35f,4.05f,47.5f,50.2f);beastAt(0,4.20f,48.9f,PI/2);}
inline void parthenon(){
  Place pl(at(0,EP,0)); Paint p(STAFF,PLASTER); constexpr float HX=34.75f,HZ=15.44f,CH=10.43f;
  for(int i=0;i<3;i++){float o=.72f*i;quad({-HX-o,-.55f*i,-HZ-o},{HX+o,-.55f*i,-HZ-o},{HX+o,-.55f*i,HZ+o},{-HX-o,-.55f*i,HZ+o},{0,1,0},2.2f,-HX,-HZ,HX,HZ);
    float a=HX+o,b=HZ+o,y=-.55f*i,l=y-.55f;quad({-a,l,-b},{a,l,-b},{a,y,-b},{-a,y,-b},{0,0,-1},3);quad({-a,l,b},{a,l,b},{a,y,b},{-a,y,b},{0,0,1},3);quad({a,l,-b},{a,l,b},{a,y,b},{a,y,-b},{1,0,0},3);quad({-a,l,-b},{-a,l,b},{-a,y,b},{-a,y,-b},{-1,0,0},3);}
  auto column=[&](float x,float z,float r0,float r1,float h,int fl){fluted(x,z,r0,r1,0,h-.86f,fl,5);RY e[]={{r1,h-.90f},{r1*1.04f,h-.84f},{r1*1.10f,h-.78f},{r1*1.30f,h-.58f},{r1*1.36f,h-.46f},{r1*1.30f,h-.37f}};lathe(e,20,x,z);float a=r1*1.38f;box(x-a,x+a,h-.37f,h,z-a,z+a);block(x-r0,x+r0,z-r0,z+r0);};
  auto fz=[](int i){constexpr float v[]={2.148f,6.444f,10.74f,14.42f};return i<4?-v[3-i]:v[i-4];}; auto fx=[](int i){return i==0?33.72f:i==1?30.03f:i==15?-30.03f:i==16?-33.72f:25.74f-4.29f*(i-2);};
  for(int s=-1;s<=1;s+=2)for(int i=0;i<8;i++)column(s*33.72f,fz(i),.9525f,.741f,CH,20);
  for(int s=-1;s<=1;s+=2)for(int i=1;i<16;i++)column(fx(i),s*14.42f,.9525f,.741f,CH,20);
  for(int s=-1;s<=1;s+=2)for(int i=0;i<6;i++)column(s*28.1f,(i-2.5f)*4.17f,.825f,.65f,CH-.35f,20);
  // cella: thick walls with a tall east doorway; tessellated so the porch shade falls off properly
  {float cx=24.6f,cz=10.6f,h=CH+1.35f;Paint q(hex(0xDAD0BC),PLASTER);
   for(int s=-1;s<=1;s+=2){quad({-cx,0,s*cz},{cx,0,s*cz},{cx,h,s*cz},{-cx,h,s*cz},{0,0,(float)s},1.6f,-cx,0,cx,h);box(-cx-2.2f,-cx,0,h,s*cz-.8f,s*cz+.8f,1.5f);box(cx,cx+2.2f,0,h,s*cz-.8f,s*cz+.8f,1.5f);
     float x=s*cx;quad({x,0,-cz},{x,0,-2.45f},{x,h,-2.45f},{x,h,-cz},{(float)s,0,0},1.6f);quad({x,0,2.45f},{x,0,cz},{x,h,cz},{x,h,2.45f},{(float)s,0,0},1.6f);quad({x,9.7f,-2.45f},{x,9.7f,2.45f},{x,h,2.45f},{x,h,-2.45f},{(float)s,0,0},1.6f);
     templeDoor(s,x);
     box(min_(x,x+s*.25f),max_(x,x+s*.25f),0,10.2f,-2.95f,-2.45f);box(min_(x,x+s*.25f),max_(x,x+s*.25f),0,10.2f,2.45f,2.95f);box(min_(x,x+s*.3f),max_(x,x+s*.3f),9.7f,10.4f,-3.1f,3.1f);}
   block(-cx-2.2f,cx+2.2f,-cz-.8f,cz+.8f);
   box(-29,-27.3f,CH-.35f,h,-cz-.8f,cz+.8f,3);box(27.3f,29,CH-.35f,h,-cz-.8f,cz+.8f,3);
   {Paint d(hex(0xB9AE99),PLASTER);quad({-33.f,h+.5f,-13.7f},{33.f,h+.5f,-13.7f},{33.f,h+.5f,13.7f},{-33.f,h+.5f,13.7f},{0,-1,0},2.2f);}}
  float ex=34.55f,ez=15.25f; ringBox(ex,ez,1.7f,CH,CH+1.27f,2.2f); ringBox(ex+.09f,ez+.09f,.5f,CH+1.27f,CH+1.37f);
  // frieze: triglyphs and metopes with carved figures (red ground documented; blue triglyphs INFER)
  float fy=CH+1.37f,fh=1.34f; {Paint m(hex(0xA2513C),PLASTER);ringBox(ex-.10f,ez-.10f,1.2f,fy,fy+fh,2.2f);}
  Cast group[NMET];bool cut[NMET]={}; // each group is modelled where it is first needed and stamped after that; +20 mirrors it
  // order along each side, left to right as seen from outside. East 0-6 as S17; the rest as fighting groups (see marbles.hpp)
  constexpr int EASTM[14]={0,1,2,3,4,5,6,7,8,10,9,27,30,29},SOUTHM[14]={7,8,27,9,28,7,10,8,27,29,7,28,9,30},NORTHM[14]={9,10,11,3,29,30,0,31,9,2,10,31,29,22},WESTM[14]={9,11,10,29,31,9,30,11,29,10,31,9,30,11};
  auto side=[&](Frame f,int n,auto pos,const int*run){Place q(f);for(int i=0;i<n;i++){float a=pos(i),b=i+1<n?pos(i+1):a;for(int h=0;h<(i+1<n?2:1);h++){float c=h?(a+b)*.5f:a;
      if(!h&&i==0)c+=c<0?-.36f:.36f;if(!h&&i==n-1)c+=c<0?-.36f:.36f;
      {Paint t(hex(0x7F8A97),PLASTER);for(int k=-1;k<=1;k++)box(c+k*.285f-.105f,c+k*.285f+.105f,fy,fy+fh-.14f,-.1f,.05f);box(c-.43f,c+.43f,fy,fy+fh-.14f,-.1f,-.02f);box(c-.45f,c+.45f,fy+fh-.14f,fy+fh,-.1f,.08f);}
      {box(c-.43f,c+.43f,fy-.20f,fy-.10f,0.f,.09f);}
      if(i+1<n){float m=h?(c+b)*.5f:(c+(a+b)*.5f)*.5f;Place w(sub(fr,m,fy+.02f,0));int j=i*2+h;int k=run[j%14];int g=k%20;if(!cut[g]){cut[g]=true;group[g]=metopeGroup(g);}else stamp(group[g],k>=20);}}}};
  side({0,EP,ez,1,0},17,[&](int i){return -fx(i);},SOUTHM); side({0,EP,-ez,-1,0},17,[&](int i){return -fx(i);},NORTHM);
  side({ex,EP,0,0,-1},8,[&](int i){return fz(i);},EASTM); side({-ex,EP,0,0,1},8,[&](int i){return fz(i);},WESTM);
  float cy=fy+fh; ringBox(ex+.18f,ez+.18f,1.8f,cy,cy+.16f); ringBox(ex+.86f,ez+.86f,2.4f,cy+.16f,cy+.50f,3); 
  // mutules
  for(int s=-1;s<=1;s+=2){for(int i=0;i<64;i++){float x=-33.7f+i*1.0698f;box(x-.36f,x+.36f,cy+.08f,cy+.16f,min_(s*(ez+.2f),s*(ez+.78f)),max_(s*(ez+.2f),s*(ez+.78f)));}for(int i=0;i<28;i++){float z=-14.45f+i*1.0704f;box(min_(s*(ex+.2f),s*(ex+.78f)),max_(s*(ex+.2f),s*(ex+.78f)),cy+.08f,cy+.16f,z-.36f,z+.36f);}}
  // roof and pediments
  Cast bst{};float ry=cy+.50f,eave=ez+.95f,rx=ex+.86f,apex=18.05f,slope=(apex-ry)/eave;
  for(int s=-1;s<=1;s+=2){{Paint t(TILEC,TILE);quad({-rx,ry+.12f,s*eave},{rx,ry+.12f,s*eave},{rx,apex,0},{-rx,apex,0},{0,1,(float)s*.3f},4,-rx,0,rx,eave);}
    {Paint t(hex(0x59605F),GLASS);quad({-25,apex-3.2f*slope+.12f,s*3.2f},{25,apex-3.2f*slope+.12f,s*3.2f},{25,apex-1.2f*slope+.12f,s*1.2f},{-25,apex-1.2f*slope+.12f,s*1.2f},{0,1,s*.3f},6);}
    box(-rx,rx,ry,ry+.2f,min_(s*(eave-.35f),s*(eave+.05f)),max_(s*(eave-.35f),s*(eave+.05f)));
    for(int i=0;i<65;i++){float x=-34.2f+i*1.0698f;box(x-.13f,x+.13f,ry+.2f,ry+.46f,min_(s*(eave-.12f),s*eave),max_(s*(eave-.12f),s*eave));blob({x,ry+.5f,s*(eave-.05f)},{.17f,.17f,.06f},6,4);}
    float x=s*(ex-.35f);{Paint t(hex(0x9C5140),PLASTER);constexpr int N=20;auto top=[&](float z){return max_(ry+.02f,apex-.3f-abs_(z)*slope);};for(int i=0;i<N;i++){float a=mix(-eave+.8f,eave-.8f,(float)i/N),b=mix(-eave+.8f,eave-.8f,(i+1.f)/N);quad({x,ry+.01f,a},{x,ry+.01f,b},{x,top(b),b},{x,top(a),a},{(float)s,0,0},.75f);}}
    for(int d=-1;d<=1;d+=2){float x0=min_(s*(ex-.45f),s*rx),x1=max_(s*(ex-.45f),s*rx);V3 A{x0,ry,d*eave},B{x1,ry,d*eave},C{x1,apex,0},D{x0,apex,0};V3 up{0,.42f,0};quad(A,B,C,D,{0,-1,(float)d*.2f},3);quad(A+up,B+up,C+up,D+up,{0,1,0},3);quad(B,B+up,C+up,C,{1,0,0},3);quad(A,A+up,D+up,D,{-1,0,0},3);}
    // the raking cornice is deep: in S17 the sculpture fills a field that stops well inside the outer slope
    for(int d=-1;d<=1;d+=2){constexpr float t=.45f;float in=eave*(1-t/(apex-ry)),x0=s*(ex-.45f),x1=s*(rx-.10f),x2=s*(rx+.006f);V3 n{0,-1,(float)d*-.27f},o{(float)s,0,0};quad({x0,ry,d*in},{x1,ry,d*in},{x1,apex-t,0},{x0,apex-t,0},n,2);quad({x1,ry,d*in},{x1,ry,d*eave},{x1,apex,0},{x1,apex-t,0},o,2);
      quad({x2,ry+.02f,d*(eave-.75f)},{x2,ry+.02f,d*eave},{x2,apex,0},{x2,apex-.20f,0},o,3);quad({x1,ry+.02f,d*(eave-.95f)},{x2,ry+.02f,d*(eave-.75f)},{x2,apex-.20f,0},{x1,apex-.26f,0},o,3);}
    {Place q(sub(fr,s*(ex-.35f),ry,0,s>0?-PI/2:PI/2));gCoarse=s<0?1.45f:1;pediment();gCoarse=1;}
    // acroteria: winged beasts at the corners, looking out along the flanks; the palmette is seen on the east peak only (S39 shows none on the west)
    for(int d=-1;d<=1;d+=2){Place q(sub(fr,s*(ex-.05f),ry+.40f,d*(eave-.80f),d*PI/2));box(-.92f,.72f,-.1f,.20f,-.48f,.48f);Place u(sub(fr,0,.18f,0));if(bst.v1==0)bst=beast();else stamp(bst);}
    if(s>0){Place q(sub(fr,s*(ex+.35f),apex+.46f,0,-PI/2));box(-.60f,.60f,-.46f,.12f,-.22f,.22f);palmette();}}
  box(-34,34,apex-.05f,apex+.14f,-.18f,.18f);
  for(int i=-3;i<=3;i++){Paint t(TILEC,TILE);box(i*7.2f-1.1f,i*7.2f+1.1f,apex-.2f,apex+.42f,-.6f,.6f);}
  eastStair();
  // flank stairs INFER from M01
  {Place q(at(0,0,0));Paint g(STAFF2,PLASTER);
    for(int i=0;i<15;i++){float y=5.22f-i*.165f,z=-23.7f-i*.34f;box(-3.4f,3.4f,y-1.2f,y,z-.38f,z,3);}}
  precinct();}
// ============ MEMPHIS & SHELBY COUNTY PYRAMID ============
inline void pyramidFace(int k){ // +x local axis is outward, z runs along the face
  Place f(sub(at(MX,EG,MZ,MTH),0,0,0,k*PI/2)); constexpr float pw=10.6f,dk=10.66f,fb=7.45f,col=18.41f,fo=18.96f,fl=1.42f,back=12.95f; float H=MH,B=MB;
  auto X=[&](float y){return B*(1-y/H);}; V3 out{H,B,0};
  {Paint p(PYR,GREYBOARD);
   for(int i=0;i<9;i++){float y0=mix(dk,H,i/9.f),y1=mix(dk,H,(i+1)/9.f),a=X(y0),b=X(y1);if(i<8)quad({a,y0,-a},{a,y0,a},{b,y1,b},{b,y1,-b},out,2.4f,-a,y0,a,y1);else{u32 u=vert({a,y0,-a},out),v=vert({a,y0,a},out),w=vert({b,y1,0},out);tri(u,v,w);}}
   for(int s=-1;s<=1;s+=2)for(int i=0;i<6;i++){float y0=dk*i/6-(i==0?.6f:0),y1=dk*(i+1)/6,a=X(y0),b=X(y1);quad({a,y0,s*pw},{a,y0,s*a},{b,y1,s*b},{b,y1,s*pw},out,1.7f,pw,y0,a,y1);
     quad({back,y0,s*pw},{a,y0,s*pw},{b,y1,s*pw},{back,y1,s*pw},{0,0,(float)-s},1.4f,back,y0,a,y1);}
   // capping thickness of boards along the corners
   rod({B,-.3f,B},{0,H,0},.16f,.10f,5);
  }
  {Paint p(hex(0x57524c),GREYBOARD);quad({back,0,-pw},{back,0,pw},{back,dk,pw},{back,dk,-pw},{1,0,0},1.3f,-pw,0,pw,dk);}
  {Paint p(hex(0x2a2320),PAINTWOOD);box(back,back+.12f,fl,fl+3.9f,-1.7f,1.7f);for(int s=-1;s<=1;s+=2)box(back,back+.1f,fl+.9f,fl+3.4f,s*6-1.1f,s*6+1.1f);}
  {Paint p(BOARDW,PAINTWOOD);box(back+.02f,back+.2f,fl,fl+4.2f,-2.f,-1.7f);box(back+.02f,back+.2f,fl,fl+4.2f,1.7f,2.f);box(back+.02f,back+.24f,fl+3.9f,fl+4.3f,-2.1f,2.1f);}
  {Paint p(hex(0x8d8474),PAINTWOOD);quad({back,fl,-pw},{19.1f,fl,-pw},{19.1f,fl,pw},{back,fl,pw},{0,1,0},1.3f,0,-pw,6,pw);}
  {Paint p(hex(0x9b9284),PAINTWOOD);quad({back,fb+.02f,-pw},{fo,fb+.02f,-pw},{fo,fb+.02f,pw},{back,fb+.02f,pw},{0,-1,0},1.3f);}
  {Paint p(hex(0x77716a),TILE);quad({back-.4f,dk+.02f,-pw-.4f},{fo+.3f,dk-.08f,-pw-.4f},{fo+.3f,dk-.08f,pw+.4f},{back-.4f,dk+.02f,pw+.4f},{0,1,0},2);}
  // raking ribs that carry the pyramid's slope down behind the columns
  {Paint p(hex(0xB4AB9B),PAINTWOOD);for(int i=0;i<7;i++){float z=(i-3)*3.03f;V3 a{X(fl)-.55f,fl,z},b{X(fb)-.25f,fb,z},w{0,0,.17f},t{.5f,.32f,0};quad(a-w,a+w,b+w,b-w,{1,.5f,0});quad(a-w-t,a+w-t,b+w-t,b-w-t,{-1,-.5f,0});quad(a-w,a-w-t,b-w-t,b-w,{0,0,-1});quad(a+w,a+w-t,b+w-t,b+w,{0,0,1});}}
  // steps between stepped cheek blocks
  {Paint p(hex(0xA8A092),PAINTWOOD);for(int i=0;i<8;i++){float y=fl-(i)*.178f,x=19.05f+i*.29f;box(x-.02f,x+.29f,y-.5f,y-.0f,-pw+.2f,pw-.2f,3);}}
  for(int i=0;i<6;i++){float z=(i-2.5f)*4.051f;Paint p(hex(0xC9C1B1),PLASTER);box(17.7f,20.15f,-.4f,fl+.02f,z-.82f,z+.82f,.9f);box(17.62f,20.24f,fl-.16f,fl+.03f,z-.9f,z+.9f);box(20.1f,21.5f,-.4f,.74f,z-.82f,z+.82f,.9f);box(20.1f,21.58f,.6f,.76f,z-.9f,z+.9f);
    // bell-capital column with painted bands (values from S36; hues INFER)
    struct Bd{float y0,y1,r0,r1;u32 c;}bd[]={{0,.28f,.72f,.72f,0xBEB4A0},{.28f,1.75f,.50f,.53f,0x55473E},{1.75f,1.95f,.545f,.545f,0xA58A58},{1.95f,2.75f,.53f,.52f,0xC2B9A5},{2.75f,2.9f,.54f,.54f,0x56657A},{2.9f,3.55f,.52f,.51f,0x705147},{3.55f,3.7f,.53f,.53f,0xA58A58},{3.7f,4.25f,.51f,.50f,0xC6BDA9},{4.25f,4.4f,.525f,.525f,0x56657A},{4.4f,5.0f,.50f,.50f,0x55473E}};
    for(auto&b:bd){Paint q(hex(b.c),PLASTER);RY r[]={{b.r0,fl+b.y0},{b.r1,fl+b.y1}};lathe(r,16,col,z);}
    {Paint q(hex(0x8F7F66),BANDED);RY r[]={{.50f,fl+5.f},{.53f,fl+5.15f},{.50f,fl+5.17f},{.56f,fl+5.4f},{.72f,fl+5.66f},{.79f,fl+5.72f},{.76f,fl+5.78f},{.5f,fl+5.80f}};lathe(r,18,col,z);}
    {Paint q(hex(0x6b5a48),PLASTER);box(col-.45f,col+.45f,fl+5.78f,fb+.1f,z-.45f,z+.45f);}
    block(col-.7f,21.5f,z-.85f,z+.85f);
    // staff on the roof deck over each column, with a small boot, cross-piece and pennon
    {Paint q(hex(0x4b423b),PAINTWOOD);RY r[]={{.17f,dk-.1f},{.17f,dk+.5f},{.10f,dk+1.0f},{.05f,dk+8.9f},{.0f,dk+9.05f}};lathe(r,7,fo-.35f,z);rod({fo-.35f,dk+8.2f,z-.3f},{fo-.35f,dk+8.2f,z+.3f},.03f,.03f,4);rod({fo-.35f,dk+7.85f,z-.18f},{fo-.35f,dk+7.85f,z+.18f},.025f,.025f,4);}
    Rng rr{(u32)(k*17+i*5+3)};if(rr.f()<.55f){Col cs[]={hex(0x9C3F2F),hex(0x3E5F8C),hex(0xC79A3E),hex(0xD9D2C0)};flag(fo-.35f,dk+8.8f,z,1.15f,.55f,cs[(k*5+i*3)%4],WIND);}
  }
  // the hollow (cavetto) cornice with its painted panels, and the plain boarded fascia below it
  float y1=8.62f,y2=8.78f,y3=10.42f; {Paint p(BOARDW,PAINTWOOD);
    quad({fo,fb,-pw-.55f},{fo,fb,pw+.55f},{fo,y1,pw+.55f},{fo,y1,-pw-.55f},{1,0,0},2,-11,0,11,1.2f);
    for(int s=-1;s<=1;s+=2)quad({back+.3f,fb,s*(pw+.55f)},{fo,fb,s*(pw+.55f)},{fo,y1,s*(pw+.55f)},{back+.3f,y1,s*(pw+.55f)},{0,0,(float)s},2,0,0,6,1.2f);
    quad({fo-.3f,fb,-pw},{fo-.3f,fb,pw},{fo-.3f,fb+.8f,pw},{fo-.3f,fb+.8f,-pw},{-1,0,0},2);}
  {Paint p(hex(0x574a40),PAINTWOOD);float w=pw+.55f;rod({fo,(y1+y2)/2,-w},{fo,(y1+y2)/2,w},.12f,.12f,8);for(int s=-1;s<=1;s+=2)rod({back+.3f,(y1+y2)/2,s*w},{fo,(y1+y2)/2,s*w},.12f,.12f,8);
    box(fo-.2f,fo+.46f,y3,dk+.02f,-w-.46f,w+.46f);for(int s=-1;s<=1;s+=2)box(back+.2f,fo-.2f,y3,dk+.02f,min_(s*(w-.2f),s*(w+.46f)),max_(s*(w-.2f),s*(w+.46f)));}
  {Paint p(hex(0xFFFFFF),FASCIA);constexpr int N=6;float w=pw+.55f;auto fx=[&](float t){return .02f+.38f*t*t*t+.02f*t;};
   for(int i=0;i<N;i++){float t0=(float)i/N,t1=(float)(i+1)/N,a=fx(t0),b=fx(t1),h0=mix(y2,y3,t0),h1=mix(y2,y3,t1);V3 n{1,-.6f*t0,0};
     quad({fo+a,h0,-w-a},{fo+a,h0,w+a},{fo+b,h1,w+b},{fo+b,h1,-w-b},n,1e9f,1,t0*.5f,0,t1*.5f);
     for(int s=-1;s<=1;s+=2)quad({back+.3f,h0,s*(w+a)},{fo+a,h0,s*(w+a)},{fo+b,h1,s*(w+b)},{back+.3f,h1,s*(w+b)},{0,-.6f*t0,(float)s},1e9f,s>0?1:0,.5f+t0*.5f,s>0?0:1,.5f+t1*.5f);}
   // winged disc in the middle of the plain fascia
   }
  {float yy=(fb+y1)*.5f;Paint q(hex(0x6E4A3C),PAINTWOOD);for(int s=-1;s<=1;s+=2)for(int j=0;j<7;j++){float z=s*(.35f+j*.23f),h=.40f-.045f*j;box(fo+.01f,fo+.05f,yy-h*.5f+.04f*j,yy+h*.5f+.02f*j,z-.10f,z+.10f);}Paint r(hex(0xB5563C),PAINTWOOD);blob({fo+.04f,yy,0},{.05f,.3f,.3f},10,8);}
  block(-13.2f,13.2f,-13.2f,13.2f);
  for(int s=-1;s<=1;s+=2)block(12.9f,B,min_(s*pw,s*B),max_(s*pw,s*B));
  // raised strip up the south-east face seen in S36 (purpose unknown: INFER a covered light or hatch)
  if(k==0){Paint p(hex(0x65615b),GREYBOARD);float a0=dk+.1f,a1=15.7f;V3 n=norm(out)*.42f;V3 A{X(a0),a0,-5.4f},B2{X(a0),a0,-.5f},C{X(a1),a1,-.5f},D{X(a1),a1,-5.4f};quad(A+n,B2+n,C+n,D+n,out,2,0,a0,5,a1);quad(B2,B2+n,C+n,C,{0,0,1},2);quad(A,A+n,D+n,D,{0,0,-1},2);quad(D,D+n,C+n,C,{0,1,0},2);}
}
// ============ LANDING STAGE, KIOSK, SEATS ============
inline void balustrade(V3 a,V3 b,bool end=true){V3 d=b-a;float L=len(d),yaw=pfAtan2(d.z,d.x);Place p(sub(fr,a.x,a.y,a.z,yaw));Paint q(STAFF2,PLASTER);
  box(0,L,0,.20f,-.16f,.16f,2);box(0,L,.84f,1.0f,-.17f,.17f,2);box(-.24f,.24f,0,1.1f,-.24f,.24f);box(-.29f,.29f,1.1f,1.2f,-.29f,.29f);if(end){box(L-.24f,L+.24f,0,1.1f,-.24f,.24f);box(L-.29f,L+.29f,1.1f,1.2f,-.29f,.29f);}
  int n=(int)((L-.6f)/.27f);for(int i=0;i<n;i++)wantL(BALUSTER,.42f+(L-.84f)*(i+.5f)/n,.2f,0);block(0,L,-.25f,.25f);}
// White slatted settees in long rows (S17, R55): four back slats, four seat slats, plank trestles with a raking back leg and a brace. One unit is 2.44 m, two bays.
struct Pew{float x,z,yaw;}; inline Pew gPew[240]; inline int nPew=0;
inline void pew(float x,float y,float z,float yaw,bool first,bool last){Place f(at(x,y,z,yaw));const u8 g=(u8)(214+18*hash2((int)(x*7),(int)(z*7)));Paint p({g,(u8)(g-5),(u8)(g-17)},PAINTWOOD);constexpr float L=1.21f;auto slat=[&](V3 a,V3 u,V3 v){V3 n=norm(cross(u,v));V3 l{2*L,0,0};V3 q[4]={a,a+u,a+u+v,a+v};V3 m[4]={norm(V3{0,0,0}-v),norm(u),norm(v),norm(V3{0,0,0}-u)};(void)n;for(int i=0;i<4;i++)quad(q[i],q[i]+l,q[(i+1)%4]+l,q[(i+1)%4],m[i]);for(int e=0;e<2;e++)if(e?last:first){V3 o{e*2*L,0,0};quad(q[0]+o,q[1]+o,q[2]+o,q[3]+o,{e?1.f:-1.f,0,0});}};
  for(int i=0;i<4;i++)slat({-L+.008f,.415f+.006f*i,-.20f+i*.125f},{0,.004f,.10f},{0,.024f,0});for(int i=0;i<4;i++){float t=.12f+i*.135f;slat({-L+.008f,.44f+t,-.215f-t*.24f},{0,.088f,-.021f},{0,.004f,.018f});}
  auto plank=[&](float px,V3 a,V3 b,float w){V3 d=norm(b-a),s{0,-d.z*w*.5f,d.y*w*.5f};a.x=b.x=px;V3 o{.02f,0,0};V3 c[4]={a-s,a+s,b+s,b-s};for(int e=-1;e<=1;e+=2)quad(c[0]+o*(float)e,c[1]+o*(float)e,c[2]+o*(float)e,c[3]+o*(float)e,{(float)e,0,0});V3 n=norm(s);quad(c[1]-o,c[1]+o,c[2]+o,c[2]-o,n);quad(c[0]-o,c[0]+o,c[3]+o,c[3]-o,n*-1);};
  for(int k=0;k<(last?3:2);k++){float u=k==0?-L+.03f:k==1?0:L-.03f;plank(u,{0,-.12f,.25f},{0,.42f,.20f},.085f);plank(u,{0,-.12f,-.40f},{0,.42f,-.19f},.085f);plank(u,{0,.40f,-.18f},{0,1.02f,-.335f},.06f);plank(u,{0,.385f,-.24f},{0,.385f,.27f},.07f);plank(u,{0,.05f,-.31f},{0,.36f,.14f},.06f);}}
// Rows along the foot of the mound and the lip of the terrace above it, looking outward. S17 shows the south and east sides, R55 the east;
// the north and west sides, and the exact number of units, are INFER. Rows break for the stairs and the walks and leave gaps to pass through.
// a row from a to b in short runs of one to `most` units, each run a little out of line with the next, as R55 shows them
inline void pewRow(V2 a,V2 b,int most,float lo){V2 d=b-a;float l=len(d);d=d*(1/l);int q=(int)(a.x*13+a.z*7);
  auto fits=[&](V2 c,V2 u){for(int e=-1;e<=1;e++){V2 p=c+u*(e*1.2f);if(planSd(p.x,p.z)<lo)return false;}for(V2 f:{M(619,821),M(700,600)})if(len(c-f)<6.7f)return false;return true;}; // clear of the walks and of the two fountains
  for(float s=.1f;s+2.42f<=l;q++){int n=min_(1+(int)(hash2(q,5)*most),(int)((l-s)/2.42f));float w=n*2.42f,t=(hash2(q,7)-.5f)*.07f,o=(hash2(q,9)-.5f)*.16f,cs=pfCos(t),sn=pfSin(t);V2 u{d.x*cs-d.z*sn,d.x*sn+d.z*cs},m=a+d*(s+w*.5f)+V2{-d.z,d.x}*o;float yaw=pfAtan2(u.z,u.x);bool was=false;
    for(int i=0;i<n;i++){V2 c=m+u*((i-(n-1)*.5f)*2.42f),e=c+u*2.42f;bool ok=fits(c,u),next=i+1<n&&fits(e,u);if(ok){pew(c.x,ground(c.x,c.z),c.z,yaw,!was,!next);{Place f(at(c.x,0,c.z,yaw));block(-1.21f,1.21f,-.36f,.28f);}if(nPew<240)gPew[nPew++]={c.x,c.z,yaw};}was=ok;}
    s+=w+.35f+hash2(q,11)*1.1f;}}
inline void precinct(){Place o(at(0,0,0));nPew=0;
  pewRow({-44,31.2f},{44,31.2f},4,.3f);pewRow({45.5f,30.4f},{50.4f,25.5f},4,-9);pewRow({50.6f,25.f},{50.6f,11.8f},4,-9);pewRow({50.6f,-11.8f},{50.6f,-25.f},4,-9);
  pewRow({44,-31.2f},{5,-31.2f},4,.3f);pewRow({-5,-31.2f},{-44,-31.2f},4,.3f);pewRow({-50.6f,-25},{-50.6f,-10},4,.3f);pewRow({-50.6f,10},{-50.6f,25},4,.3f);
  pewRow({42.7f,21.5f},{42.7f,6.6f},4,-9);pewRow({42.7f,-6.6f},{42.7f,-21.5f},4,-9);pewRow({22,22.9f},{41.5f,22.9f},4,-9);}
inline void bench(float x,float y,float z,float yaw){Place p(at(x,y,z,yaw));Paint q(hex(0xD8D2C2),PAINTWOOD);for(int i=0;i<4;i++)box(-1.05f,1.05f,.42f,.45f,-.22f+i*.125f,-.12f+i*.125f);for(int i=0;i<4;i++)box(-1.05f,1.05f,.55f+i*.115f,.64f+i*.115f,-.30f-i*.03f,-.27f-i*.03f);
  Paint r(IRONC,IRON);for(int s=-1;s<=1;s++){rod({s*.9f,0,.24f},{s*.9f,.43f,.2f},.025f,.025f,5);rod({s*.9f,0,-.32f},{s*.9f,.45f,-.2f},.025f,.025f,5);rod({s*.9f,.4f,-.24f},{s*.9f,1.0f,-.42f},.022f,.022f,5);rod({s*.9f,.62f,-.26f},{s*.9f,.62f,.22f},.02f,.02f,5);rod({s*.9f,.62f,.22f},{s*.9f,.42f,.22f},.02f,.02f,5);}block(-1.1f,1.1f,-.4f,.3f);}
inline void landing(){
  V2 s[]={fromLocal(82.0f,-17.0f),fromLocal(78.4f,-8.6f),fromLocal(78.6f,.4f),fromLocal(82.6f,7.8f)}; // photo-measured bank line
  auto off=[&](int i,float o){V2 a=i?s[i]-s[i-1]:s[1]-s[0],b=i<3?s[i+1]-s[i]:s[3]-s[2];V2 na{a.z,-a.x},nb{b.z,-b.x};float la=len(na),lb=len(nb);na=na*(1/la);nb=nb*(1/lb);V2 m=na+nb;m=m*(1/len(m));float k=1/max_(.4f,dot(m,na));V2 w=local(s[i].x+m.x,s[i].z+m.z),c=local(s[i].x,s[i].z);if(w.x>c.x)k=-k;return s[i]+m*(o*k);}; // + = toward the water
  Paint p(hex(0xCDC5B4),PLASTER);constexpr int N=5;float y[]={1.16f,.93f,.70f,.45f,.18f},o[]={-.1f,.45f,1.0f,1.55f,2.1f};
  for(int k=0;k<N;k++)for(int i=0;i<3;i++){V2 a=off(i,o[k]),b=off(i+1,o[k]),c=off(i,k?o[k-1]:-4.2f),d=off(i+1,k?o[k-1]:-4.2f);quad({a.x,y[k],a.z},{b.x,y[k],b.z},{d.x,y[k],d.z},{c.x,y[k],c.z},{0,1,0},1.6f);
    float lo=k==N-1?-1.2f:y[k+1]-.02f;V3 n{a.x-c.x,0,a.z-c.z};quad({a.x,lo,a.z},{b.x,lo,b.z},{b.x,y[k],b.z},{a.x,y[k],a.z},n,1.6f);
    if(k==0)quad({c.x,.2f,c.z},{d.x,.2f,d.z},{d.x,y[0],d.z},{c.x,y[0],c.z},n*-1);}
  for(int k=1;k<N;k++)for(int e=0;e<2;e++){int i=e?3:0;V2 a=off(i,o[k]),b=off(i,-4.2f);V2 t=s[e?3:0]-s[e?2:1];quad({a.x,-1.2f,a.z},{b.x,-1.2f,b.z},{b.x,y[k],b.z},{a.x,y[k],a.z},{t.x,0,t.z});}
  auto B=[&](float d0,float r0,float d1,float r1){V2 a=fromLocal(d0,r0),b=fromLocal(d1,r1);balustrade({a.x,1.16f,a.z},{b.x,1.16f,b.z});};
  B(79.9f,-8.8f,79.7f,-4.7f);B(79.7f,-4.4f,79.8f,-.72f);B(79.9f,.72f,81.9f,5.0f);
  {V2 q=fromLocal(78.0f,-4.55f);Place f(at(q.x,0,q.z,CAMYAW));box(-.3f,.3f,-.8f,2.32f,-.3f,.3f);box(-.38f,.38f,2.32f,2.45f,-.38f,.38f);}
  {V2 q=fromLocal(79.2f,-6.9f);bench(q.x,1.16f,q.z,PI*.5f+CAMYAW+.03f);}
}
inline void kiosk(){V2 c=fromLocal(97.5f,-16.9f);float g=ground(c.x,c.z);Place f(at(c.x,g,c.z,PI*.5f-CAMYAW+PI*.0f));
  Paint p(hex(0x9A8F7E),PAINTWOOD);box(-3.2f,3.2f,-.3f,.22f,-2.6f,2.6f);
  {Paint q(BOARDW,PAINTWOOD);for(int i=0;i<4;i++)for(int j=0;j<3;j++)if(i==0||i==3||j==0||j==2){float x=-3+i*2.f,z=-2.4f+j*2.4f;box(x-.08f,x+.08f,.2f,2.75f,z-.08f,z+.08f);}}
  {Paint q(hex(0x6f5b49),PAINTWOOD);for(int s=-1;s<=1;s+=2){box(-3,3,.2f,1.1f,min_(s*2.4f,s*2.1f),max_(s*2.4f,s*2.1f));box(-3.15f,3.15f,1.1f,1.17f,min_(s*2.6f,s*1.95f),max_(s*2.6f,s*1.95f));}for(int s=-1;s<=1;s+=2)box(min_(s*3.f,s*2.7f),max_(s*3.f,s*2.7f),.2f,1.1f,-2.4f,2.4f);}
  // flared, tented roof: four swept faces
  {Paint q(hex(0x6B625A),TILE);float w[]={4.25f,2.9f,1.55f,.75f,.38f,.14f},h[]={2.62f,3.2f,3.75f,4.35f,5.0f,5.55f};for(int k=0;k<5;k++)for(int s=0;s<4;s++){Place r(sub(fr,0,0,0,s*PI/2));float a=w[k],b=w[k+1],ka=s&1?.82f:1.f,kb=s&1?1.f:.82f;float x0=a*(s&1?1.f:.82f),x1=b*(s&1?1.f:.82f);quad({-a*ka,h[k],x0},{a*ka,h[k],x0},{b*ka,h[k+1],x1},{-b*ka,h[k+1],x1},{0,.7f,1},2);(void)kb;}
    quad({-4.2f,2.6f,-3.45f},{4.2f,2.6f,-3.45f},{4.2f,2.6f,3.45f},{-4.2f,2.6f,3.45f},{0,-1,0},2);rod({0,5.4f,0},{0,6.0f,0},.12f,.02f,6);}
  {Paint q(hex(0xD9D0BC),PAINTWOOD);Mat m=gM;gM=PAINTWOOD;box(-2.1f,2.1f,3.05f,3.55f,-3.0f,-2.95f);gM=m;} // sign board (lettering WINCHESTER HAMS carried by the decal texture)
  {Paint q(hex(0xFFFFFF),FLAG);quad({2.1f,3.05f,-3.02f},{-2.1f,3.05f,-3.02f},{-2.1f,3.55f,-3.02f},{2.1f,3.55f,-3.02f},{0,0,-1},1e9f,4,0,5,1);}
  block(-3.2f,3.2f,-2.6f,2.6f);
  auto B=[&](float d0,float r0,float d1,float r1){V2 a=fromLocal(d0,r0),b=fromLocal(d1,r1);Place w({});balustrade({a.x,1.5f,a.z},{b.x,1.5f,b.z});};B(90.5f,-15.9f,90.5f,-10.6f);
}
// ============ COMMERCE, EDUCATION, K. OF P., FLAGSTAFF ============
inline void domeOn(float x,float z,float y,float r,float h,Col c,Mat m,int seg=28){Paint p(c,m);RY q[9];for(int i=0;i<9;i++){float a=PI*.5f*i/8;q[i]={r*pfCos(a)+.001f,y+h*pfSin(a)};}latheN(q,9,seg,x,z);}
inline void commerce(){float g=3.4f;Place f(at(-208,g,0));Paint p(STAFF,PLASTER);
  float dx=57.8f,dz=.55f;box(dx-11,dx+11,17,20.2f,dz-11,dz+11,5);RY b[]={{10.4f,20.2f},{10.4f,21.f},{9.6f,21.2f},{9.6f,22.9f},{9.9f,23.0f},{9.9f,23.3f},{0,23.3f}};lathe(b,36,dx,dz);
  {Paint q(hex(0xB9B0A0),PLASTER);RY c[]={{6.4f,23.3f},{6.4f,31.2f}};lathe(c,28,dx,dz);}
  for(int i=0;i<18;i++){float a=2*PI*i/18;RY c[]={{.52f,23.3f},{.42f,23.6f},{.36f,30.2f},{.56f,30.9f},{.56f,31.2f}};lathe(c,9,dx+8.6f*pfCos(a),dz+8.6f*pfSin(a));}
  RY e[]={{6.2f,31.2f},{9.3f,31.2f},{9.3f,32.1f},{9.8f,32.3f},{9.9f,32.8f},{9.2f,32.9f},{9.0f,33.2f}};lathe(e,36,dx,dz);domeOn(dx,dz,33.1f,9.0f,4.8f,hex(0x8d8578),TILE,36);
  RY l[]={{3.5f,37.8f},{3.5f,38.5f},{2.9f,38.6f}};lathe(l,18,dx,dz);for(int i=0;i<8;i++){float a=2*PI*(i+.5f)/8;RY c[]={{.24f,38.5f},{.2f,42.2f}};lathe(c,7,dx+2.7f*pfCos(a),dz+2.7f*pfSin(a));}RY m[]={{2.2f,42.2f},{3.3f,42.2f},{3.3f,42.7f},{2.6f,42.9f}};lathe(m,18,dx,dz);domeOn(dx,dz,42.8f,2.7f,1.8f,hex(0x8d8578),TILE,18);
  {Paint w(BOARDW,PAINTWOOD);rod({dx,44.4f,dz},{dx,50.f,dz},.1f,.05f,6);}flag(dx,49.8f,dz,3.1f,1.9f,hex(0x9C3F2F),WIND);
}
inline void education(){Place f(at(-54.1f,2.9f,-98.3f,-.245f));Paint p(STAFF,PLASTER);
  for(int k=0;k<4;k++){Place q(sub(fr,0,0,0,k*PI/2));Place w(sub(fr,0,0,21.95f));arcadeWall(-21.95f,21.95f,0,11.4f,9,2.5f,1.3f,6.6f,true,.6f,hex(0x474640));for(int i=0;i<=9;i++){float x=-21.95f+i*43.9f/9;box(x-.42f,x+.42f,0,11.f,0,.38f);box(x-.55f,x+.55f,10.2f,11.f,0,.5f);}
    box(-22.5f,22.5f,11.f,12.1f,-.3f,1.f);box(-22.2f,22.2f,12.1f,13.0f,-.2f,.2f);
    box(-6.8f,6.8f,0,12.6f,.2f,2.6f,4);{Place v(sub(fr,0,0,2.65f));arcadeWall(-6.8f,6.8f,0,12.6f,3,2.7f,.2f,7.2f,true,1.2f,hex(0x2b2926));for(int i=0;i<=3;i++){float x=-6.8f+i*4.53f;RY c[]={{.6f,0},{.5f,.4f},{.42f,10.f},{.66f,10.8f}};lathe(c,10,x,.6f);}box(-7.5f,7.5f,11.f,12.6f,-.4f,1.5f);box(-7,7,12.6f,14.6f,-2.f,.6f,4);}
    box(-22.6f,-17.6f,0,13.9f,-4.6f,.5f,4);box(-22.9f,-17.3f,13.9f,14.6f,-4.9f,.8f);{Paint w(BOARDW,PAINTWOOD);rod({-20,14.6f,-2},{-20,19.5f,-2},.06f,.03f,5);}flag(-20,19.4f,-2,1.7f,1.f,hex(0x35527E),WIND);}
  {Paint t(SLATE,ROOF);hip(-21,21,-21,21,11.6f,4.2f,18);}
  block(-24,24,-24,24);}
inline void kofp(){Place f(at(6.9f,2.4f,-126.1f,.3f));Paint p(STAFF,PLASTER);box(-5.5f,5.5f,0,6.f,-5.5f,5.5f,3);for(int k=0;k<4;k++){Place q(sub(fr,0,0,0,k*PI/2));Place w(sub(fr,0,0,5.55f));arcadeWall(-5.5f,5.5f,0,6.f,3,2.f,.6f,3.6f,true,.5f,hex(0x3a3a36));box(-6,6,5.6f,6.3f,-.3f,.6f);box(-2.4f,2.4f,0,5.4f,0,2.f);box(-2.8f,2.8f,5.4f,6.f,0,2.4f);}
  RY b[]={{4.6f,6.2f},{4.6f,7.8f},{4.9f,7.9f},{4.9f,8.2f}};lathe(b,24,0,0);domeOn(0,0,8.2f,4.7f,3.9f,hex(0x8a5a42),TILE,24);RY l[]={{.8f,12.f},{.7f,13.2f},{1.f,13.3f},{.1f,14.3f}};lathe(l,10,0,0);block(-6,6,-6,6);}
inline void flagstaff(){Place f(at(-63.4f,3.6f,72.6f,.3f));Paint p(hex(0x6d6760),IRON);float H=45;constexpr int N=16;auto w=[&](int i){return mix(2.1f,.82f,(float)i/N);};
  for(int i=0;i<N;i++){float y0=H*i/N,y1=H*(i+1)/N,a=w(i),b=w(i+1);for(int k=0;k<4;k++){Place q(sub(fr,0,0,0,k*PI/2));rod({a,y0,a},{b,y1,b},.13f,.13f,4);rod({-a,y0,a},{b,y1,b},.055f,.055f,4);rod({a,y0,a},{-b,y1,b},.055f,.055f,4);rod({-b,y1,b},{b,y1,b},.07f,.07f,4);}}
  box(-1.3f,1.3f,H,H+.2f,-1.3f,1.3f);for(int k=0;k<4;k++){Place q(sub(fr,0,0,0,k*PI/2));rod({-1.25f,H+1.1f,1.25f},{1.25f,H+1.1f,1.25f},.05f,.05f,4);rod({1.25f,H,1.25f},{1.25f,H+1.1f,1.25f},.06f,.06f,4);}
  {Paint q(hex(0xD8D2C4),PAINTWOOD);rod({0,H-4,0},{0,73.4f,0},.30f,.10f,8);blob({0,73.6f,0},{.28f,.28f,.28f},8,6);}flag(0,72.6f,0,7.2f,4.3f,hex(0xffffff),WIND,true);}
// ============ NEGRO BUILDING (S37, S07) ============
inline void negroBuilding(){ // west front on the lake, facing -X. Local +z = out toward the lake.
  Place f(at(186.6f,2.15f,-122.6f,PI/2)); Paint p(STAFF,PLASTER); constexpr float L=40.2f; Col g=hex(0x4b4a45);
  box(-L,L,-.8f,.35f,-22.6f,.5f,6);
  for(int s=-1;s<=1;s+=2){float a=s>0?11.2f:-34.4f,b=s>0?34.4f:-11.2f;
    arcadeWall(a,b,.3f,8.3f,5,2.9f,5.25f,5.75f,true,.45f,g);           // lunettes above
    for(int i=0;i<5;i++){float x=mix(a,b,(i+.5f)/5);{Paint q(g,GLASS);quad({x-1.45f,2.1f,.03f},{x+1.45f,2.1f,.03f},{x+1.45f,4.75f,.03f},{x-1.45f,4.75f,.03f},{0,0,1});}Paint q(BOARDW,PAINTWOOD);for(int k=0;k<=6;k++)box(x-1.47f+k*.48f-.03f,x-1.47f+k*.48f+.03f,2.1f,4.75f,.03f,.08f);for(int k=0;k<=5;k++)box(x-1.47f,x+1.47f,2.1f+k*.53f-.025f,2.1f+k*.53f+.025f,.03f,.08f);box(x-1.6f,x+1.6f,1.9f,2.1f,0,.2f);}
    for(int i=0;i<=5;i++){float x=mix(a,b,i/5.f);box(x-.24f,x+.24f,.3f,7.9f,0,.18f);}
    float e0=s>0?34.4f:-L,e1=s>0?L:-34.4f;box(e0,e1,.3f,8.6f,-2,.55f,3);{Paint q(g,GLASS);float m=(e0+e1)/2;quad({m-1.5f,2.1f,.57f},{m+1.5f,2.1f,.57f},{m+1.5f,4.75f,.57f},{m-1.5f,4.75f,.57f},{0,0,1});Paint r(BOARDW,PAINTWOOD);for(int k=0;k<=6;k++)box(m-1.52f+k*.5f-.03f,m-1.52f+k*.5f+.03f,2.1f,4.75f,.57f,.62f);for(int k=0;k<=5;k++)box(m-1.5f,m+1.5f,2.1f+k*.53f-.025f,2.1f+k*.53f+.025f,.57f,.62f);box(m-.5f,m+.5f,6.1f,7.4f,.55f,.68f);}
    box(min_(e0,a)-(s<0?.4f:0),max_(e1,b)+(s>0?.4f:0),8.2f,8.95f,-.6f,.95f);box(min_(e0,a),max_(e1,b),8.95f,9.7f,-.1f,.35f);
    for(int i=0;i<8;i++){float x=mix(s>0?12.f:-L+.6f,s>0?L-.6f:-12.f,i/7.f);{Paint q(hex(0x5a5048),PAINTWOOD);rod({x,9.7f,.1f},{x,13.2f,.1f},.05f,.03f,5);}Col cs[]={hex(0x9C3F2F),hex(0xD9D2C0),hex(0x35527E)};flag(x,13.1f,.1f,.95f,1.25f,cs[i%3],WIND);}
    for(int i=0;i<46;i++){float x=mix(min_(e0,a),max_(e1,b),(i+.5f)/46);box(x-.10f,x+.10f,7.86f,8.2f,.0f,i%2?.62f:.48f);}
    box(min_(e0,a),max_(e1,b),7.62f,7.78f,0,.22f);box(min_(e0,a),max_(e1,b),.3f,1.05f,0,.24f);box(min_(e0,a),max_(e1,b),8.95f,9.08f,-.1f,.5f);
    for(int i=0;i<=16;i++){float x=mix(min_(e0,a)+.3f,max_(e1,b)-.3f,i/16.f);box(x-.28f,x+.28f,9.0f,9.95f,-.15f,.45f);}
    for(int i=0;i<5;i++){float x=mix(a,b,(i+.5f)/5);box(x-.18f,x+.18f,7.0f,7.62f,0,.26f);box(x-1.62f,x+1.62f,4.82f,5.02f,0,.16f);for(int d=-1;d<=1;d+=2)box(x+d*1.62f-.12f,x+d*1.62f+.12f,2.1f,4.82f,0,.13f);}
    for(int i=0;i<=5;i++){float x=mix(a,b,i/5.f);box(x-.36f,x+.36f,7.1f,7.62f,0,.30f);box(x-.33f,x+.33f,1.05f,1.5f,0,.26f);blob({x,6.2f,.2f},{.16f,.42f,.07f},7,5);}
    // end wall
    {Place q(sub(fr,s*L,0,-11.f,s>0?-PI/2:PI/2));arcadeWall(-11,5,.3f,8.6f,3,2.9f,5.25f,5.75f,true,.45f,g);arcadeWall(5,11,.3f,8.6f,1,1.9f,.35f,3.6f,false,.6f,hex(0x2a2522));box(-11.4f,11.8f,8.2f,8.95f,-.6f,.95f);box(-11,11.4f,8.95f,9.7f,-.1f,.35f);for(int i=0;i<3;i++){float x=-11+16*(i+.5f)/3;Paint r(g,GLASS);quad({x-1.3f,2.1f,.03f},{x+1.3f,2.1f,.03f},{x+1.3f,4.75f,.03f},{x-1.3f,4.75f,.03f},{0,0,1});}}
    // tower
    float t=s*8.9f;box(t-2.3f,t+2.3f,.3f,16.2f,-3.6f,1.3f,2);{Paint q(hex(0xC9A88A),PLASTER);blob({t,11.6f,1.31f},{.45f,1.2f,.05f},8,6);}box(t-1.3f,t+1.3f,4.9f,5.2f,1.3f,1.6f);{Paint q(g,GLASS);quad({t-1.1f,2.0f,1.33f},{t+1.1f,2.0f,1.33f},{t+1.1f,4.8f,1.33f},{t-1.1f,4.8f,1.33f},{0,0,1});}
    box(t-3,t+3,13.2f,13.6f,-4.3f,2.0f);for(int i=0;i<9;i++)box(t-2.2f+i*.55f-.09f,t-2.2f+i*.55f+.09f,12.75f,13.2f,1.3f,1.8f);box(t-2.45f,t+2.45f,8.3f,8.7f,-3.7f,1.5f);for(int d=-1;d<=1;d+=2)box(t+d*2.05f-.25f,t+d*2.05f+.25f,.3f,12.75f,1.3f,1.42f);for(int d=-1;d<=1;d+=2)box(t+d*1.25f-.11f,t+d*1.25f+.11f,1.9f,4.9f,1.3f,1.5f);box(t-2.9f,t+2.9f,13.6f,14.3f,1.7f,1.85f);box(t-2.9f,t+2.9f,13.6f,14.3f,-4.2f,-4.05f);box(t-2.9f,t-2.75f,13.6f,14.3f,-4.2f,1.85f);box(t+2.75f,t+2.9f,13.6f,14.3f,-4.2f,1.85f);
    {Paint q(hex(0x37302a),PAINTWOOD);box(t-1.4f,t+1.4f,14.1f,16.0f,1.3f,1.33f);box(t-2.33f,t-2.3f,14.1f,16.f,-2.6f,.2f);box(t+2.3f,t+2.33f,14.1f,16.f,-2.6f,.2f);}box(t-.12f,t+.12f,14.f,16.f,1.3f,1.5f);
    box(t-3.3f,t+3.3f,16.2f,16.6f,-4.6f,2.3f);RY d0[]={{2.3f,16.6f},{2.3f,17.5f},{2.5f,17.6f}};lathe(d0,18,t,-1.15f);domeOn(t,-1.15f,17.6f,2.4f,2.1f,DOMEC,TILE,20);{Paint q(hex(0x5a5048),PAINTWOOD);rod({t,19.6f,-1.15f},{t,24.f,-1.15f},.07f,.03f,5);}flag(t,23.9f,-1.15f,1.0f,2.0f,hex(0x9C3F2F),WIND);}
  // loggia between the towers: one tall arch, two oculi, paired columns below, an open gallery above
  {float z=-2.6f;Place q(sub(fr,0,0,0));quad({-6.6f,.3f,z-3.f},{6.6f,.3f,z-3.f},{6.6f,8.2f,z-3.f},{-6.6f,8.2f,z-3.f},{0,0,1},1.5f);{Paint d(hex(0x2e2723),PAINTWOOD);box(-1.6f,1.6f,.3f,4.6f,z-3.f,z-2.9f);for(int s=-1;s<=1;s+=2)box(s*4.4f-1.2f,s*4.4f+1.2f,.3f,3.8f,z-3.f,z-2.9f);}
    Place w(sub(fr,0,0,.35f));
    quad({-6.6f,4.5f,0},{-1.75f,4.5f,0},{-1.75f,8.3f,0},{-6.6f,8.3f,0},{0,0,1},1.5f);quad({1.75f,4.5f,0},{6.6f,4.5f,0},{6.6f,8.3f,0},{1.75f,8.3f,0},{0,0,1},1.5f);
    for(int k=0;k<14;k++){float a0=PI*k/14,a1=PI*(k+1)/14;V3 a{1.75f*pfCos(a0),5.2f+1.75f*pfSin(a0),0},b{1.75f*pfCos(a1),5.2f+1.75f*pfSin(a1),0};quad(a,b,{b.x,8.3f,0},{a.x,8.3f,0},{0,0,1});V3 c=a,d=b;c.z=d.z=-.8f;quad(a,b,d,c,{-a.x,5.2f-a.y,0});}
    for(int s=-1;s<=1;s+=2){Paint d(hex(0x2e2723),PAINTWOOD);blob({s*4.2f,6.5f,.01f},{.62f,.62f,.03f},14,8);}
    quad({-6.6f,4.5f,0},{6.6f,4.5f,0},{6.6f,4.5f,-5.5f},{-6.6f,4.5f,-5.5f},{0,-1,0},1.5f);
    float cx[]={-6.2f,-2.75f,-2.0f,2.0f,2.75f,6.2f};for(float x:cx){RY c[]={{.36f,.3f},{.30f,.55f},{.25f,3.8f},{.38f,4.2f},{.38f,4.5f}};lathe(c,12,x,-.3f);block(x-.35f,x+.35f,-.65f,.05f);}
    box(-6.7f,6.7f,8.2f,8.9f,-.5f,.6f);box(-6.7f,6.7f,8.9f,9.7f,.1f,.25f);for(int i=0;i<=4;i++){float x=-6.4f+i*3.2f;RY c[]={{.2f,8.9f},{.18f,11.9f},{.28f,12.1f}};lathe(c,8,x,.1f);}quad({-6.6f,8.8f,-3},{6.6f,8.8f,-3},{6.6f,12.2f,-3},{-6.6f,12.2f,-3},{0,0,1},1.5f);box(-6.7f,6.7f,12.1f,12.6f,-3.2f,.5f);{Paint t(DOMEC,TILE);quad({-6.8f,12.5f,1.0f},{6.8f,12.5f,1.0f},{6.8f,13.9f,-4},{-6.8f,13.9f,-4},{0,1,.3f},4);}}
  // hipped wing roofs and the roof garden pergola set back behind
  {Paint t(hex(0x5d3f35),TILE);hip(-34,-12,-21,-2.5f,9.2f,2.6f,7);hip(12,34,-21,-2.5f,9.2f,2.6f,7);}
  box(-11,11,8.8f,12.6f,-21,-6,4);{Paint w(hex(0xCFC8B8),PAINTWOOD);for(int i=0;i<=10;i++){float x=-19+i*3.8f;for(int s=0;s<2;s++){float z=s?-20.f:-8.f;box(x-.09f,x+.09f,11.2f,15.2f,z-.09f,z+.09f);}box(x-.08f,x+.08f,15.2f,15.45f,-21,-7);}for(int k=0;k<6;k++){float z=-20.6f+k*2.6f;box(-20,20,15.45f,15.6f,z-.07f,z+.07f);}box(-19.5f,19.5f,11.f,11.3f,-20.8f,-7.4f);}
  {Paint t(SLATE,ROOF);quad({-L,8.9f,-22},{L,8.9f,-22},{L,8.9f,0},{-L,8.9f,0},{0,1,0},8);}
  {quad({-L,-.5f,-22},{L,-.5f,-22},{L,9,-22},{-L,9,-22},{0,0,-1},6);}
  for(int i=0;i<4;i++)box(-6.6f,6.6f,-.8f,.33f-i*.16f,.5f+i*.34f,.86f+i*.34f);
  block(-L,-6.7f,-22.6f,1.4f);block(6.7f,L,-22.6f,1.4f);block(-7,7,-22.6f,-5.4f);
}
// ============ RIALTO ============
inline float rialtoTop(float u){float a=abs_(u);return a>17.6f?-9:a<3.4f?5.1f:mix(5.1f,1.75f,(a-3.4f)/14.2f);} // deck height along the bridge
constexpr float RX=159.6f,RZ=-4.7f,RHW=9.4f; // from M01: 35 x 20 m across the narrows
inline void rialto(){Place f(at(RX,0,RZ));Paint p(STAFF,PLASTER);constexpr int N=28;constexpr float R=8.6f;
  auto under=[&](float u){float a=abs_(u);return a<R?-.4f+4.1f*sqrt_(1-a*a/(R*R)):-1.5f;};
  for(int i=0;i<N;i++){float u0=-17.6f+35.2f*i/N,u1=-17.6f+35.2f*(i+1)/N,t0=rialtoTop(u0),t1=rialtoTop(u1),b0=under(u0),b1=under(u1);
    for(int s=-1;s<=1;s+=2)quad({u0,b0,s*RHW},{u1,b1,s*RHW},{u1,t1+.05f,s*RHW},{u0,t0+.05f,s*RHW},{0,0,(float)s},2);
    quad({u0,b0,-RHW},{u1,b1,-RHW},{u1,b1,RHW},{u0,b0,RHW},{0,-1,0},2.5f);}
  // broad low steps
  {Paint q(hex(0xB9AF9C),PLASTER);for(int s=-1;s<=1;s+=2)for(int i=0;i<24;i++){float a=3.4f+14.2f*i/24,b=3.4f+14.2f*(i+1)/24,y=mix(5.1f,1.75f,i/24.f);float x0=min_(s*a,s*b),x1=max_(s*a,s*b);quad({x0,y,-RHW},{x1,y,-RHW},{x1,y,RHW},{x0,y,RHW},{0,1,0},2.5f);quad({s*b,y-.15f,-RHW},{s*b,y-.15f,RHW},{s*b,y,RHW},{s*b,y,-RHW},{(float)s,0,0},4);}box(-3.4f,3.4f,4.6f,5.1f,-RHW,RHW,2);}
  // two rising arcades of small shops, as on the Venetian original (bay count INFER)
  for(int d=-1;d<=1;d+=2){float z=d*6.3f;for(int s=-1;s<=1;s+=2)for(int i=0;i<5;i++){float a=3.6f+i*2.7f,b=a+2.7f,y=rialtoTop(a)+.05f;Place q(sub(fr,s*(a+b)*.5f,0,0));
      for(int g=-1;g<=1;g+=2){Place w(sub(fr,0,0,z+g*2.15f,g>0?0:PI));arcadeWall(-1.35f,1.35f,y-.9f,y+3.9f,1,1.75f,y-.9f,y+1.9f,true,.35f,hex(0x3a332c),false,0);box(-1.4f,1.4f,y+3.6f,y+4.f,-.1f,.35f);}
      Paint t(hex(0x8a6a55),TILE);hip(-1.4f,1.4f,z-2.4f,z+2.4f,y+4.f,.8f,.6f);(void)t;Place e(sub(fr,0,0,0));Paint v(STAFF,PLASTER);quad({s*1.35f,y-1.2f,z-2.15f},{s*1.35f,y-1.2f,z+2.15f},{s*1.35f,y+4,z+2.15f},{s*1.35f,y+4,z-2.15f},{(float)s,0,0},2);quad({-s*1.35f,y-1.2f,z-2.15f},{-s*1.35f,y-1.2f,z+2.15f},{-s*1.35f,y+4,z+2.15f},{-s*1.35f,y+4,z-2.15f},{(float)-s,0,0},2);}
    for(int s=-1;s<=1;s+=2)block(min_(s*3.6f,s*17.1f),max_(s*3.6f,s*17.1f),z-2.2f,z+2.2f);
    for(int s=-1;s<=1;s+=2){domeOn(s*15.7f,z,rialtoTop(14.4f)+4.6f,1.2f,1.1f,DOMEC,TILE,14);}
    Place v(sub(fr,0,0,0));float o=d*(RHW-.15f);for(int s=-1;s<=1;s+=2){V3 a{s*3.4f,5.1f,o},b{s*17.4f,1.8f,o};V3 u{0,.95f,0},t{0,0,.16f};quad(a-t,b-t,b-t+u,a-t+u,{0,0,-1},3);quad(a+t,b+t,b+t+u,a+t+u,{0,0,1},3);quad(a-t+u,b-t+u,b+t+u,a+t+u,{0,1,0},3);}}
  // the raised centre: open pavilion with pyramid roof
  for(int s=-1;s<=1;s+=2)for(int d=-1;d<=1;d+=2){float z=d*6.3f;box(s*3.1f-.45f,s*3.1f+.45f,5.1f,11.f,z-2.4f,z-1.5f,2);box(s*3.1f-.45f,s*3.1f+.45f,5.1f,11.f,z+1.5f,z+2.4f,2);block(s*3.1f-.5f,s*3.1f+.5f,z-2.4f,z-1.5f);block(s*3.1f-.5f,s*3.1f+.5f,z+1.5f,z+2.4f);}
  box(-3.9f,3.9f,11,12.2f,-9.f,9.f,3);{Paint t(DOMEC,TILE);hip(-4.2f,4.2f,-9.2f,9.2f,12.2f,3.6f,4.1f);}{Paint w(hex(0x5a5048),PAINTWOOD);rod({0,15.6f,0},{0,20.f,0},.07f,.03f,5);}flag(0,19.9f,0,2.2f,1.3f,hex(0x35527E),WIND);
}
inline void backdrop(){ // small dark-roofed pavilion right of the pyramid in S36
  V2 b=fromLocal(150,38.9f);Place f(at(b.x,ground(b.x,b.z),b.z,CAMYAW));{Paint q(hex(0x5a5048),PAINTWOOD);for(int s=-1;s<=1;s+=2)for(int d=-1;d<=1;d+=2)rod({s*1.9f,0,d*1.9f},{s*1.9f,2.5f,d*1.9f},.09f,.09f,6);}Paint q(hex(0x413a36),TILE);hip(-2.7f,2.7f,-2.7f,2.7f,2.5f,2.0f,2.6f);}
inline void gondola(){ // about 10.5 m, black hull, raised iron prow; local +x forward, y=0 waterline
  Paint p(hex(0x1d1a19),PAINTWOOD);constexpr int N=22,M=8;auto sec=[&](int i,int j,bool in){float t=(float)i/N*2-1,w=(in?.60f:.70f)*sqrt_(max_(1-abs_(t)*abs_(t)*abs_(t),0.f)),sh=.42f+.95f*(t*t*t*t)*(t>0?1.15f:.95f),b=-.16f+.95f*t*t*t*t+(in?.10f:0),a=PI*j/M;return V3{t*5.2f,mix(sh,b,pfSin(a)),-w*pfCos(a)};};
  for(int in=0;in<2;in++)for(int i=0;i<N;i++)for(int j=0;j<M;j++){V3 a=sec(i,j,in),b=sec(i+1,j,in),c=sec(i+1,j+1,in),d=sec(i,j+1,in);V3 o{0,in?1.f:-.4f,((a.z+c.z)*.5f)*(in?-3.f:3.f)};quad(a,b,c,d,o);}
  for(int s=-1;s<=1;s+=2)for(int i=0;i<N;i++){V3 a=sec(i,s>0?M:0,false),b=sec(i+1,s>0?M:0,false);rod(a,b,.05f,.05f,5);}
  {Paint q(hex(0x5a4632),PAINTWOOD);box(-3.2f,3.0f,.0f,.05f,-.5f,.5f);box(-1.9f,-1.4f,.05f,.36f,-.55f,.55f);box(.6f,1.0f,.05f,.36f,-.55f,.55f);}{Paint q(hex(0x7a2f2a),PAINTWOOD);box(-1.95f,-1.35f,.36f,.44f,-.5f,.5f);box(.58f,1.02f,.36f,.43f,-.5f,.5f);}
  {Paint q(hex(0xA9ABA9),IRON);box(5.15f,5.24f,1.2f,2.15f,-.05f,.05f);for(int i=0;i<5;i++)box(5.24f,5.5f,1.2f+i*.13f,1.27f+i*.13f,-.03f,.03f);box(5.1f,5.5f,2.1f,2.3f,-.04f,.04f);}
}
