// Parts shared by the fair's buildings: orders, entablatures, pediments, domes, roofs, awnings, sculpture, small furniture.
#pragma once
#include "world.hpp"
#include "letters.hpp"
constexpr Col CREAM=hex(0xE6DEC9),IVORY=hex(0xEAE5D8),WARM=hex(0xDDD0B4),GLASSD=hex(0x3f403c),DOORD=hex(0x3a2b20),YDOME=hex(0xC09A48),SHINGLE=hex(0x6a6058),REDW=hex(0x7d3b2c),TIMB=hex(0x7a6a55),LOGC=hex(0x6d5a44),CANV=hex(0xE4DDC8);
constexpr Col FL_R=hex(0x9C3F2F),FL_B=hex(0x35527E),FL_W=hex(0xD9D2C0),FL_G=hex(0xB98D43);
inline Col vary2(float k){auto v=(u8)clamp(205*k,0,255);return{v,v,v};}
enum Order{DORIC,IONIC,PIER,SLIM};
inline void col(float x,float z,float r,float y0,float y1,Order o,bool solid=true){float h=y1-y0;
  if(o==PIER){box(x-r,x+r,y0+.18f*r,y1-r*.9f,z-r,z+r,3);box(x-r*1.16f,x+r*1.16f,y0,y0+.5f*r,z-r*1.16f,z+r*1.16f);box(x-r*1.12f,x+r*1.12f,y1-r*.95f,y1-r*.5f,z-r*1.12f,z+r*1.12f);box(x-r*1.28f,x+r*1.28f,y1-r*.5f,y1,z-r*1.28f,z+r*1.28f);}
  else{int sg=r>.4f?16:r>.22f?12:8;RY s[]={{r*1.32f,y0+.3f*r},{r*1.34f,y0+.52f*r},{r*1.08f,y0+.62f*r},{r*1.16f,y0+.8f*r},{r,y0+.95f*r},{r*.985f,y0+h*.35f},{r*.94f,y0+h*.62f},{r*.84f,y1-1.55f*r},{r*.95f,y1-1.5f*r},{r*.95f,y1-1.38f*r},{r*.86f,y1-1.32f*r},{r*.88f,y1-.95f*r},{r*1.18f,y1-.45f*r}};
    lathe(s,sg,x,z);if(o!=SLIM||r>.2f)box(x-r*1.4f,x+r*1.4f,y0,y0+.32f*r,z-r*1.4f,z+r*1.4f);box(x-r*1.25f,x+r*1.25f,y1-.45f*r,y1,z-r*1.25f,z+r*1.25f);
    if(o==IONIC)for(int s2=-1;s2<=1;s2+=2){rod({x+s2*r*1.12f,y1-.78f*r,z-r*1.12f},{x+s2*r*1.12f,y1-.78f*r,z+r*1.12f},r*.40f,r*.40f,10);for(int e=-1;e<=1;e+=2)blob({x+s2*r*1.12f,y1-.78f*r,z+e*r*1.12f},{r*.37f,r*.37f,r*.1f},8,4);}}
  if(solid)block(x-r,x+r,z-r,z+r);}
// solid middle of a building, set back behind recessed arcades so the openings read as openings
inline void core(float x0,float x1,float y0,float y1,float z0,float z1,float ix,float iz,float e=6){box(x0+ix,x1-ix,y0,y1-.06f,z0+iz,z1-iz,e);float px=max_(ix,.3f);if(iz>0)for(int s=0;s<2;s++)for(int d=0;d<2;d++){float a=s?x1-px:x0,b=d?z1-iz:z0;box(a,a+px,y0,y1,b,b+iz);}box(x0,x1,y1-.06f,y1,z0,z1,e);}
inline void beam(V3 a,V3 b,float w,float h){V3 d=b-a;float l=sqrt_(d.x*d.x+d.z*d.z);V3 s{-d.z/l*w*.5f,0,d.x/l*w*.5f},u{0,h,0};quad(a-s,b-s,b-s+u,a-s+u,s*-1);quad(a+s,b+s,b+s+u,a+s+u,s);quad(a-s+u,b-s+u,b+s+u,a+s+u,{0,1,0});quad(a-s,b-s,b+s,a+s,{0,-1,0});quad(a-s,a+s,a+s+u,a-s+u,d*-1);quad(b-s,b+s,b+s+u,b-s+u,d);}
inline void colRow(float x0,float x1,float z,int n,float r,float y0,float y1,Order o,bool solid=true){for(int i=0;i<n;i++)col(n>1?mix(x0,x1,(float)i/(n-1)):(x0+x1)*.5f,z,r,y0,y1,o,solid);}
// architrave, frieze and cornice all round a rectangle (solid: the inside is never seen)
inline void entab(float x0,float x1,float z0,float z1,float y,float h,float p,int dent=0){box(x0-p*.12f,x1+p*.12f,y,y+h*.36f,z0-p*.12f,z1+p*.12f,4);box(x0,x1,y+h*.36f,y+h*.70f,z0,z1,4);
  box(x0-p*.5f,x1+p*.5f,y+h*.70f,y+h*.80f,z0-p*.5f,z1+p*.5f,5);box(x0-p,x1+p,y+h*.80f,y+h,z0-p,z1+p,5);
  if(dent){float d=h*.11f;auto run=[&](float a,float b,float w,bool alongX){int n=(int)((b-a)/(d*2.6f));for(int i=0;i<n;i++){float t=mix(a,b,(i+.5f)/n);if(alongX)box(t-d*.5f,t+d*.5f,y+h*.58f,y+h*.70f,w-p*.32f,w+p*.32f);else box(w-p*.32f,w+p*.32f,y+h*.58f,y+h*.70f,t-d*.5f,t+d*.5f);}};
    if(dent&1)run(x0,x1,z1,true);if(dent&2)run(x0,x1,z0,true);if(dent&4){run(z0,z1,x1,false);run(z0,z1,x0,false);}}}
// gabled end: roof from z0 (back) to z1 (front), front tympanum at z1
inline void gable(float x0,float x1,float z0,float z1,float y,float h,Col roof,bool back=true,float t=.42f,Mat rm=ROOF){float m=(x0+x1)*.5f;V3 a{x0,y,z0},b{x0,y,z1},c{m,y+h,z1},d{m,y+h,z0},e{x1,y,z0},f{x1,y,z1};
  {Paint p(roof,rm);V3 u{0,t,0};quad(a+u,b+u,c+u,d+u,{-1,1,0},5);quad(e+u,f+u,c+u,d+u,{1,1,0},5);}
  for(int k=0;k<(back?2:1);k++){float z=k?z0:z1,s=k?-1.f:1.f;u32 i=vert({x0,y,z-s*t*1.1f},{0,0,s}),j=vert({x1,y,z-s*t*1.1f},{0,0,s}),l=vert({m,y+h,z-s*t*1.1f},{0,0,s});tri(i,j,l);
    for(int d2=-1;d2<=1;d2+=2){float w=d2<0?x0:x1;V3 A{w,y,z},B{m,y+h,z},C{m,y+h,z-s*t*1.2f},D{w,y,z-s*t*1.2f},u{0,t,0};quad(A,B,B+u,A+u,{0,0,s},4);quad(A,B,C,D,{0,-1,0},4);quad(A+u,B+u,C+u,D+u,{0,1,0},4);}}}
inline void stairs(float x0,float x1,float y1,float y0,float z,float run=.32f){int n=(int)((y1-y0)/.165f+.5f);if(n<1)n=1;for(int i=0;i<n;i++){float y=y1-(i+1)*(y1-y0)/n;box(x0,x1,y0-.4f,y+(y1-y0)/n-.0f*i,z+i*run,z+(i+1)*run+.02f,4);}}
inline void balus(float x0,float x1,float y,float z,float h=.95f,int bays=0){int n=bays?bays:max_(1,(int)(abs_(x1-x0)/3.4f+.5f));box(x0,x1,y,y+.16f*h,z-.13f,z+.13f,4);box(x0,x1,y+h*.84f,y+h,z-.15f,z+.15f,4);
  for(int i=0;i<=n;i++){float x=mix(x0,x1,(float)i/n);box(x-.19f,x+.19f,y,y+h*1.06f,z-.19f,z+.19f);if(i<n){float w=(x1-x0)/n;int k=(int)(abs_(w)/.3f)-1;for(int j=0;j<k;j++)wantL(BALUSTER,x+w*(j+1)/(k+1),y+.16f*h,z,h);}}}
inline void urn(float x,float y,float z,float s,Col c=IVORY,bool plant=false){Paint p(c,PLASTER);RY r[]={{.34f*s,y},{.34f*s,y+.12f*s},{.14f*s,y+.2f*s},{.12f*s,y+.36f*s},{.32f*s,y+.52f*s},{.42f*s,y+.8f*s},{.47f*s,y+.98f*s},{.38f*s,y+1.0f*s},{.0f,y+.94f*s}};lathe(r,12,x,z);if(plant){V3 q=W({x,y+.9f*s,z});want(FOLIAGE,q.x,q.y,q.z,x*3+z,1.3f*s);}}
// draped standing figure for pedestals and rooflines: sculpture, simplified
inline void statue(float x,float y,float z,float h,u32 seed,Col c=IVORY,bool arm=true){Paint p(c,PLASTER);Rng r{seed};float s=h/2.f;RY d[]={{.36f*s,y},{.33f*s,y+.35f*s},{.25f*s,y+.95f*s},{.27f*s,y+1.18f*s},{.21f*s,y+1.28f*s},{.27f*s,y+1.5f*s},{.24f*s,y+1.62f*s},{.09f*s,y+1.68f*s},{.08f*s,y+1.76f*s}};lathe(d,12,x,z);
  for(int i=0;i<9;i++){float a=2*PI*i/9+r.f()*.3f;rod({x+.33f*s*pfCos(a),y,z+.33f*s*pfSin(a)},{x+.22f*s*pfCos(a),y+1.2f*s,z+.22f*s*pfSin(a)},.055f*s,.03f*s,4);}
  blob({x,y+1.88f*s,z},{.12f*s,.15f*s,.13f*s},9,6);blob({x,y+1.95f*s,z-.03f*s},{.14f*s,.11f*s,.15f*s},8,5);
  if(arm){float k=r.f()<.5f?-1.f:1.f;rod({x+k*.24f*s,y+1.58f*s,z},{x+k*.42f*s,y+1.72f*s,z+.12f*s},.075f*s,.06f*s,6);rod({x+k*.42f*s,y+1.72f*s,z+.12f*s},{x+k*.46f*s,y+2.1f*s,z+.16f*s},.06f*s,.045f*s,6);rod({x-k*.24f*s,y+1.58f*s,z},{x-k*.33f*s,y+1.15f*s,z+.1f*s},.075f*s,.055f*s,6);}}
inline void ribDome(float x,float z,float y,float r,float h,int ribs,Col c,Col rib,float fin=1,int seg=36){domeOn(x,z,y,r,h,c,TILE,seg);Paint p(rib,PAINTWOOD);for(int i=0;i<ribs;i++){float a=2*PI*i/ribs;V3 q{x+r*pfCos(a),y,z+r*pfSin(a)};for(int k=1;k<=6;k++){float b=PI*.47f*k/6;V3 w{x+r*pfCos(b)*pfCos(a),y+h*pfSin(b),z+r*pfCos(b)*pfSin(a)};rod(q,w,.075f*fin+.012f*r,.075f*fin+.012f*r,5);q=w;}}
  if(fin>0){RY l[]={{.13f*r,y+h*.98f},{.12f*r,y+h+.10f*r},{.15f*r,y+h+.11f*r},{.05f*r,y+h+.2f*r},{.02f*r,y+h+.3f*r}};lathe(l,10,x,z);}}
inline void pole(float x,float y,float z,float h,Col c,float fw=1.7f,bool us=false){{Paint w(hex(0xD8D2C4),PAINTWOOD);rod({x,y,z},{x,y+h,z},.045f+.004f*h,.03f,6);blob({x,y+h+.07f,z},{.09f,.09f,.09f},6,4);}flag(x,y+h-.1f,z,fw,fw*.6f,c,WIND,us);}
inline void awning(float x0,float x1,float y,float z,float drop,float out,Col c){Paint p(c,FLAG);V3 a{x0,y,z},b{x1,y,z},d{x1,y-drop,z+out},e{x0,y-drop,z+out};quad(a,b,d,e,{0,1,.6f},1e9f,9,0,9,1);u32 i=vert(a,{-1,0,0},9,0),j=vert(e,{-1,0,0},9,0),k=vert({x0,y-drop,z},{-1,0,0},9,0);tri(i,j,k);i=vert(b,{1,0,0},9,0);j=vert(d,{1,0,0},9,0);k=vert({x1,y-drop,z},{1,0,0},9,0);tri(i,j,k);}
inline void sash(float cx,float w,float y0,float y1,float z,int nx,int ny,Col g=GLASSD){{Paint q(g,GLASS);quad({cx-w/2,y0,z},{cx+w/2,y0,z},{cx+w/2,y1,z},{cx-w/2,y1,z},{0,0,1});}Paint p(BOARDW,PAINTWOOD);for(int i=0;i<=nx;i++){float x=cx-w/2+w*i/nx,t=(i==0||i==nx)?.09f:.035f;box(x-t,x+t,y0,y1,z,z+.06f);}for(int j=0;j<=ny;j++){float y=mix(y0,y1,(float)j/ny),t=(j==0||j==ny)?.09f:.035f;box(cx-w/2,cx+w/2,y-t,y+t,z,z+.065f);}}
// a field sunk behind the face of a door: bevelled edges, then a raised panel or a pane of glass
inline void sunk(float x0,float x1,float y0,float y1,float z,float d,bool glass,Col g=GLASSD){float b=d*.7f,q=z-d;auto ring=[&](float a0,float a1,float c0,float c1,float z0,float t,float z1){quad({a0,c0,z0},{a1,c0,z0},{a1-t,c0+t,z1},{a0+t,c0+t,z1},{0,z0-z1,t});quad({a0,c1,z0},{a1,c1,z0},{a1-t,c1-t,z1},{a0+t,c1-t,z1},{0,z1-z0,t});quad({a0,c0,z0},{a0,c1,z0},{a0+t,c1-t,z1},{a0+t,c0+t,z1},{z0-z1,0,t});quad({a1,c0,z0},{a1,c1,z0},{a1-t,c1-t,z1},{a1-t,c0+t,z1},{z1-z0,0,t});};
  ring(x0,x1,y0,y1,z,b,q);x0+=b;x1-=b;y0+=b;y1-=b;if(glass){Paint p(g,GLASS);quad({x0,y0,q},{x1,y0,q},{x1,y1,q},{x0,y1,q},{0,0,1});return;}
  float m=min_(min_(x1-x0,y1-y0)*.16f,.07f),r=d*.6f;quad({x0,y0,q},{x1,y0,q},{x1,y1,q},{x0,y1,q},{0,0,1});ring(x0+m,x1-m,y0+m,y1-m,q+.002f,m*.8f,q+r);quad({x0+m*1.8f,y0+m*1.8f,q+r},{x1-m*1.8f,y0+m*1.8f,q+r},{x1-m*1.8f,y1-m*1.8f,q+r},{x0+m*1.8f,y1-m*1.8f,q+r},{0,0,1});}
// one framed leaf, its face at z: two stiles, a deep bottom rail, a lock rail at hand height, panels between. nx panels across; the top row may be glazed
inline void leafFace(float x0,float x1,float y0,float y1,float z,int nx,bool glazed,float k=1,float d=.045f){float h=y1-y0,st=min_(.125f*k,(x1-x0)*.16f),mid=y0+min_(h*.40f,.98f*k),ys[6]={y0+.24f*k,mid-.075f*k};int n=1;float t=mid+.075f*k,top=y1-.13f*k;int up=top-t>1.45f*k?2:1;for(int i=0;i<up;i++){ys[n*2]=mix(t,top,(float)i/up)+(i?.05f*k:0);ys[n*2+1]=mix(t,top,(i+1.f)/up)-(i+1<up?.05f*k:0);n++;}
  auto face=[&](float a,float b,float c,float e){quad({a,c,z},{b,c,z},{b,e,z},{a,e,z},{0,0,1});};face(x0,x0+st,y0,y1);face(x1-st,x1,y0,y1);float px0=x0+st,px1=x1-st,mu=st*.8f,pw=(px1-px0-mu*(nx-1))/nx,y=y0;for(int i=0;i<n;i++){face(px0,px1,y,ys[i*2]);y=ys[i*2+1];for(int j=0;j<nx;j++){float a=px0+j*(pw+mu);if(j)face(a-mu,a,ys[i*2],y);sunk(a,a+pw,ys[i*2],y,z,d,glazed&&i==n-1);}}face(px0,px1,y,y1);}
// Doorway: moulded frame, stone threshold, panelled leaves with brass furniture, and a glazed light over them when the opening is tall. Small cabin doors are
// ledged planks on strap hinges. R48 and R56 show dark plain doors in pale frames under the porticoes; panelling, glazing and handles are the ordinary joinery of 1897: INFER
inline void door(float cx,float w,float y0,float y1,float z,Col c=DOORD){float h=y1-y0,a=cx-w/2,b=cx+w/2;Col wood{(u8)min_(c.r*1.95f,255.f),(u8)min_(c.g*1.85f,255.f),(u8)min_(c.b*1.75f,255.f)};
  if(w<1.45f&&h<2.35f){Paint p(wood,PAINTWOOD);int n=(int)(w/.19f)+1;float s=w/n;for(int i=0;i<n;i++)box(a+i*s+.006f,a+(i+1)*s-.006f,y0+.03f,y1,z-.03f,z+.03f+.006f*(i%2));{Paint q(IRONC,IRON);for(int k=0;k<2;k++){float y=mix(y0,y1,k?.80f:.20f);box(a+.02f,a+w*.62f,y-.03f,y+.03f,z+.03f,z+.05f);}box(b-.17f,b-.13f,y0+h*.46f,y0+h*.58f,z+.03f,z+.085f);}}
  else{float bar=.13f,lh=h>3.05f?clamp(h*.68f,2.35f,3.7f):h,f=z+.075f;int n=w>1.45f?2:1;Paint p(wood,PAINTWOOD);
    for(int i=0;i<n;i++){float x0=a+w*i/n+(i?.050f:0),x1=a+w*(i+1)/n-(i+1<n?.050f:0);leafFace(x0,x1,y0+.05f,y0+lh,f,x1-x0>1.25f?2:1,w>1.45f&&w<2.9f&&h>2.6f,clamp(lh/2.6f,.8f,1.25f));
      Paint q(hex(0x5E4C2C),IRON);float kx=n==1?x1-.085f:i?x0+.075f:x1-.075f,ky=y0+1.02f;box(kx-.028f,kx+.028f,ky-.13f,ky+.13f,f,f+.008f);blob({kx,ky+.02f,f+.05f},{.034f,.034f,.026f},7,4);}
    if(n==2){{Paint g(hex(0x15110d),PLASTER);box(cx-.05f,cx+.05f,y0+.05f,y0+lh,f-.06f,f-.03f);}box(cx-.034f,cx+.034f,y0+.05f,y0+lh,f-.02f,f+.030f);}
    if(lh<h){float t0=y0+lh+bar,th=y1-t0;box(a,b,y0+lh,t0,z,f+.03f);if(th>.12f){int nx=max_(2,(int)(w/.62f+.5f)),ny=th>1.15f?2:1;{Paint g(GLASSD,GLASS);quad({a,t0,z+.02f},{b,t0,z+.02f},{b,y1,z+.02f},{a,y1,z+.02f},{0,0,1});}for(int i=0;i<=nx;i++){float x=mix(a,b,(float)i/nx),t=i==0||i==nx?.06f:.02f;box(max_(x-t,a),min_(x+t,b),t0,y1,z,z+.06f);}for(int j=0;j<=ny;j++){float y=mix(t0,y1,(float)j/ny),t=j==0||j==ny?.05f:.02f;box(a,b,max_(y-t,t0),min_(y+t,y1),z,z+.055f);}}}}
  // frame in two steps with a cap, standing proud of the wall so the leaves lie in a real shadow
  float fw=clamp(w*.085f,.12f,.24f);for(int s=-1;s<=1;s+=2){float e=s<0?a:b;box(min_(e,e+s*fw),max_(e,e+s*fw),y0,y1+fw,z-.1f,z+.17f);box(min_(e+s*fw*.62f,e+s*fw*1.12f),max_(e+s*fw*.62f,e+s*fw*1.12f),y0,y1+fw*1.12f,z-.1f,z+.215f);}
  box(a,b,y1,y1+fw,z-.1f,z+.17f);box(a-fw*.62f,b+fw*.62f,y1+fw*.62f,y1+fw*1.12f,z-.1f,z+.215f);if(w>1.45f)box(a-fw*1.6f,b+fw*1.6f,y1+fw*1.12f,y1+fw*1.12f+.09f,z-.1f,z+.30f);
  {Paint t(STONE,PLASTER);box(a-fw*.4f,b+fw*.4f,y0-.05f,y0+.05f,z-.05f,z+.27f);}}
inline void panel(float x0,float x1,float y0,float y1,float z,float t=.12f,float d=.07f){box(x0,x1,y0,y0+t,z,z+d);box(x0,x1,y1-t,y1,z,z+d);box(x0,x0+t,y0,y1,z,z+d);box(x1-t,x1,y0,y1,z,z+d);}
inline void cartouche(float x,float y,float z,float s){blob({x,y,z},{.42f*s,.6f*s,.10f},10,7);for(int i=0;i<8;i++){float a=2*PI*i/8;blob({x+.52f*s*pfCos(a),y+.74f*s*pfSin(a),z},{.2f*s,.2f*s,.09f},6,4);}}
// a plain gabled or hipped house used for context buildings: always marked INFER in the ledger
inline void lampAt(int k,float x,float z){want(k,x,ground(x,z),z,x,1);}
inline void logWalls(float hx,float hz,float h){Paint p(LOGC,BARK);int n=(int)(h/.3f);for(int i=0;i<n;i++){float y=.15f+i*.3f;for(int s=-1;s<=1;s+=2){rod({-hx-.25f,y,s*hz},{hx+.25f,y,s*hz},.155f,.15f,7);rod({s*hx,y+.15f,-hz-.25f},{s*hx,y+.15f,hz+.25f},.155f,.15f,7);}}}
