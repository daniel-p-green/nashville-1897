// The Parthenon's sculpture: pediment, metopes, corner beasts, palmette.
// EVIDENCE. East end: S17 (Keystone view from the south-east, read at full size) shows every pediment figure from the south
// side and S36 shows the same group from the north side; positions below are read off S17 along the cornice, corner to corner.
// The first seven east metopes from the south are legible; the next seven are fighting groups with a horse body in some.
// South flank: S17, man against centaur in most fields. West end: only S39, a distant view. It shows a crowded pediment with an
// animal-like form left of centre and one long diagonal figure in the middle, much like the east, and leaning fighting groups in
// all fourteen metopes, so the east composition is repeated there: INFER. North flank: no legible photograph, INFER.
// Names (Athena, Poseidon...) follow the west pediment at Athens, which this group copies; faces, drapery and hands are INFER.
#pragma once
#include "sculpt.hpp"
inline float gCoarse=1; // the west pediment is cast in a coarser mesh: only a distant photograph shows it
inline float gThin=0; // thinnest tube the mesh can carry; metope limbs are thickened to it
inline Cast done(float h,float back=-.8f,float zmin=-1e9f,float tol=.40f,float turn=.62f){if(gThin>0)for(int i=0;i<nClay;i++){gClay[i].r0=max_(gClay[i].r0,gThin);gClay[i].r1=max_(gClay[i].r1,gThin);}return cast(h*gCoarse,back,zmin,0.f,tol,turn);}
inline void pediment(){ // x to the viewer's right from the axis, y up from the shelf, z out from the red ground; shelf about 1.15 deep
  auto F=[&](float x,float z,float H,const Stance&p,int dress,V3 look={0,0,0}){Stance q=p;if(dot(look,look)>0)q.look=look;dress|=FINE;body(q,{x,0,z},H,dress,(u32)(x*37+900));done(H*(H>3.6f?.0135f:.0165f));headClay(q,{x,0,z},H,dress);done(H*.0085f,-.55f,-1e9f,.36f,.66f);};
  {Stance p=reclining();F(-10.6f,.50f,2.55f,p,NUDE,{.7f,-.1f,1});}
  {Stance p=mirror(crouching());p.hand[1]={.20f,.36f,.10f};p.eb[1]={.2f,-1,.3f};F(-8.95f,.42f,2.45f,p,NUDE,{.6f,-.1f,1});}
  {Stance p=crouching();p.hip.y=.26f;p.neck={.06f,.53f,.04f};p.head={.10f,.635f,.055f};p.hand[0]={-.20f,.42f,.12f};p.eb[0]={-.5f,-1,.2f};F(-8.35f,.62f,2.45f,p,LAP|TOP|FEM,{.7f,-.1f,1});}
  {Stance p=seated();F(-7.45f,.48f,2.45f,p,LAP|TOP|FEM|ROCKSEAT);}
  {Stance p=standing();p.hand[1]={.30f,.76f,.12f};p.eb[1]={.2f,-1,.1f};F(-6.75f,.86f,1.42f,p,NUDE,{1,.1f,.6f});}
  {Stance p=standing();p.hip={-.05f,.52f,0};p.neck={.10f,.76f,.03f};p.head={.17f,.85f,.05f};p.hand[0]={.34f,.56f,.16f};p.hand[1]={.37f,.52f,.06f};p.eb[0]=p.eb[1]={-.2f,-1,.1f};p.turn=.9f;p.foot[0]={-.10f,.05f,.04f};p.foot[1]={.05f,.05f,.0f};Stance q=p;for(V3*v:{&q.hip,&q.neck,&q.head,&q.hand[0],&q.hand[1],&q.foot[0],&q.foot[1]})v->y+=.13f;F(-5.85f,.52f,2.42f,q,SKIRT|TOP|FEM,{1,-.1f,.5f});}
  {Stance p=standing();p.hand[0]={-.12f,.60f,.12f};p.hand[1]={.26f,.62f,.08f};p.eb[1]={.3f,-1,.0f};F(-5.05f,.20f,2.50f,p,SKIRT|TOP|FEM,{1,0,.6f});}
  { // the chariot: a low car with one spoked wheel in view, and its pole
    float cx=-6.05f,cy=.43f,z=.92f,R=.40f;constexpr int N=18;for(int i=0;i<N;i++){float a=2*PI*i/N,b=2*PI*(i+1)/N;rod({cx+R*pfCos(a),cy+R*pfSin(a),z},{cx+R*pfCos(b),cy+R*pfSin(b),z},.05f,.05f,6);}for(int i=0;i<4;i++){float a=PI*(i+.5f)/4;rod({cx-R*pfCos(a),cy-R*pfSin(a),z},{cx+R*pfCos(a),cy+R*pfSin(a),z},.03f,.03f,5);}blob({cx,cy,z+.02f},{.09f,.09f,.08f},9,5);
    box(-6.45f,-5.05f,.24f,.36f,.30f,.84f);clay({-5.20f,.40f,.44f},{-5.02f,.98f,.44f},.10f,.13f,.05f,0,0,1);clay({-6.2f,.40f,.80f},{-5.2f,.40f,.80f},.07f,.07f,.05f);clay({-6.1f,.62f,.80f},{-5.1f,.98f,.78f},.05f,.05f,.16f);clay({-5.75f,.55f,.80f},{-5.2f,.70f,.78f},.12f,.17f,.10f,0,0,.35f);done(.05f);rod({-5.1f,.34f,.6f},{-3.6f,.95f,.62f},.045f,.04f,6);}
  horse({-3.82f,0,.60f},1.10f);clay({-3.72f,1.25f,.56f},{-3.70f,.02f,.56f},.13f,.24f,.05f,.02f,7);done(.052f); // S17 shows the broad prop under the belly
  {Stance p=standing();p.hand[0]={-.17f,.795f,.13f};p.eb[0]={-1,-.5f,.2f};p.hand[1]={.185f,.49f,.06f};p.foot[1]={.075f,.042f,.07f};F(-2.24f,.36f,3.38f,p,SKIRT|TOP|FEM,{.8f,0,1});}
  { // low relief between the two gods, read as the olive tree
    Rng r{1897};clay({-1.55f,0,.10f},{-1.42f,1.5f,.10f},.17f,.11f,.10f,.02f,5);clay({-1.42f,1.5f,.10f},{-1.62f,2.5f,.10f},.10f,.05f,.06f);clay({-1.42f,1.5f,.10f},{-1.18f,2.35f,.10f},.09f,.05f,.06f);for(int i=0;i<13;i++){float t=i*2.4f,q=.13f*sqrt_((float)i);float x=-1.42f+q*pfCos(t)*.95f,y=2.42f+q*pfSin(t);clay({x,y,.05f},{x+.05f*pfCos(t),y+.07f,.12f},.17f,.13f,.025f,.030f,7,.8f);}done(.05f,-.3f,.0f);}
  {Stance p=standing();p.hip={-.05f,.505f,.0f};p.neck={.0f,.785f,-.01f};p.head={-.01f,.893f,.012f};p.foot[0]={-.235f,.042f,.09f};p.foot[1]={.125f,.042f,.045f};p.kb[0]={-.5f,.3f,1};p.kb[1]={.9f,.2f,.6f};p.hand[0]={-.245f,.50f,.10f};p.eb[0]={-1,.1f,-.1f};p.hand[1]={.31f,.70f,-.02f};p.eb[1]={.2f,-1,-.1f};p.turn=.12f;F(-.36f,.66f,3.80f,p,BEARD,{-.75f,.0f,1});}
  { // the second beast rears toward the centre; its hindquarters are a scaled coil, with a broad fin or wing
    V3 o{.98f,0,.56f};float s=1.10f;auto T=[&](V3 a,V3 b,float r0,float r1,float k,float fold=0,float n=0){clay(o+a*s,o+b*s,r0*s,r1*s,k*s,fold*s,n);};
    T({-.02f,1.52f,0},{.06f,1.12f,0},.33f,.34f,.12f);T({.06f,1.12f,0},{.22f,.62f,.02f},.34f,.31f,.10f);T({.22f,.62f,.02f},{.66f,.30f,.06f},.31f,.25f,.10f,.012f,9);T({.66f,.30f,.06f},{1.12f,.24f,.10f},.25f,.16f,.08f,.012f,9);T({1.12f,.24f,.10f},{1.38f,.46f,.10f},.16f,.09f,.06f,.01f,7);T({1.38f,.46f,.10f},{1.30f,.74f,.10f},.09f,.05f,.05f);T({1.30f,.72f,.10f},{1.10f,.88f,.12f},.06f,.03f,.03f);T({1.30f,.72f,.10f},{1.48f,.90f,.12f},.06f,.03f,.03f);
    horseFront(o,s,{.02f,1.74f,0},{-.14f,2.56f,.0f},{-.56f,2.16f,.07f});leg(o,s,{-.10f,1.45f,.15f},{-.62f,1.52f,.20f},{-.84f,1.16f,.20f},{-.86f,1.04f,.20f},.17f);leg(o,s,{-.10f,1.40f,-.13f},{-.58f,1.22f,-.12f},{-.70f,.80f,-.12f},{-.70f,.68f,-.12f},.17f);
    clay(o+V3{.20f,1.36f,.30f},o+V3{.78f,1.70f,.36f},.27f,.33f,.05f,0,0,.24f,{0,0,1});clay(o+V3{.78f,1.70f,.36f},o+V3{1.26f,2.02f,.38f},.33f,.07f,.05f,0,0,.24f,{0,0,1});for(int i=0;i<4;i++)clay(o+V3{.42f+.03f*i,1.62f-.12f*i,.40f},o+V3{1.16f-.10f*i,1.98f-.19f*i,.43f},.065f,.045f,.02f,0,0,.5f,{0,0,1}); // one broad blade, the feathers only grooves in it
    done(.054f);}
  {Stance p=standing();p.hand[0]={-.30f,.66f,.08f};p.eb[0]={-.4f,-1,0};p.hand[1]={.18f,.52f,.10f};F(1.72f,.24f,3.42f,p,NOLEGS|TOP|FEM,{-.7f,-.05f,1});}
  {Stance p=mirror(seated());p.hip.y=.33f;p.neck={.03f,.61f,.0f};p.head={.03f,.715f,.01f};p.hand[0]={-.24f,.50f,.14f};F(2.86f,.50f,3.90f,p,LAP|ROCKSEAT,{-.8f,0,1});}
  {Stance p=mirror(seated());p.neck={-.03f,.58f,.03f};p.head={-.02f,.685f,.05f};F(4.12f,.44f,3.52f,p,LAP|TOP|FEM|ROCKSEAT,{-.2f,-.1f,1});}
  {Stance p=standing();p.hand[0]={-.17f,.72f,.08f};p.eb[0]={-1,-.6f,0};F(4.62f,.88f,1.55f,p,NUDE,{-.6f,.1f,1});}
  {Stance p=seated();p.neck={-.03f,.585f,.0f};p.head={-.02f,.69f,.01f};p.hand[0]={-.10f,.42f,.17f};F(5.18f,.40f,3.18f,p,LAP|TOP|FEM|ROCKSEAT,{-.5f,0,1});}
  {Stance p=mirror(seated());p.neck={.06f,.575f,.0f};p.head={.075f,.68f,.015f};p.hand[1]={.24f,.32f,.02f};p.eb[1]={1,-.2f,-.3f};F(6.52f,.50f,2.80f,p,LAP|ROCKSEAT,{-.8f,0,1});}
  {Stance p=seated();p.hip.y=.27f;p.neck={-.02f,.55f,.02f};p.head={-.02f,.655f,.03f};F(7.62f,.44f,2.50f,p,LAP|TOP|FEM|ROCKSEAT,{-.7f,-.1f,1});}
  {Stance p=mirror(crouching());F(8.86f,.52f,2.45f,p,LAP,{-.8f,0,1});}
  {Stance p=mirror(reclining());F(10.35f,.48f,2.60f,p,LAP|TOP|FEM,{-.8f,0,1});}
}
// a metope group, x across the opening (1.28 wide), y up from its sill, z from the frieze face
constexpr int NMET=12;
inline Cast metopeGroup(int k){constexpr float H=1.12f;gThin=.030f;auto F=[&](float x,const Stance&p,int d,V3 look={0,0,0},float h=H,float z=.0f){Stance q=p;if(dot(look,look)>0)q.look=look;body(q,{x,0,z},h,d,(u32)(k*9+3));};
  Cast all{nV,0,nI,0,fr};auto D=[&]{done(.036f,-.22f,-.11f,.50f,.55f);};auto end=[&]{all.v1=nV;all.i1=nI;gThin=0;return all;};
  auto centaur=[&](float x,bool rear){float a=rear?.20f:0;auto L=[&](V3 p,V3 q,V3 r){clay(p,q,.060f,.034f,.03f);clay(q,r,.032f,.026f,.015f);clay(r,r+V3{.02f,-.01f,0},.032f,.034f,.01f);};
    clay({x-.40f,.50f-a*.4f,.0f},{x-.02f,.55f+a*.3f,.0f},.135f,.130f,.05f,0,0,.85f);clay({x-.42f,.47f-a*.4f,.02f},{x-.42f,.42f-a*.4f,.02f},.13f,.11f,.05f);clay({x,.56f+a*.3f,0},{x+.03f,.70f+a*.4f,.01f},.12f,.08f,.06f);
    L({x-.42f,.40f-a*.3f,.05f},{x-.48f,.22f,.05f},{x-.42f,.03f,.05f});L({x-.40f,.40f-a*.3f,-.03f},{x-.36f,.22f,-.03f},{x-.28f,.03f,-.03f});
    if(rear){L({x+.02f,.56f,.05f},{x+.22f,.60f,.07f},{x+.28f,.42f,.07f});L({x+.02f,.52f,-.03f},{x+.18f,.46f,-.03f},{x+.25f,.28f,-.03f});}else{L({x+.02f,.48f,.05f},{x+.10f,.28f,.06f},{x+.04f,.03f,.06f});L({x,.48f,-.03f},{x-.03f,.26f,-.03f},{x-.08f,.03f,-.03f});}
    clay({x-.53f,.52f-a*.4f,.02f},{x-.58f,.24f,.02f},.034f,.030f,.03f);
    Stance p=lunging();p.hip={0,.0f,0};p.neck={.05f,.275f,.01f};p.head={.10f,.37f,.03f};p.hand[0]={-.14f,.42f,.06f};p.hand[1]={.29f,.22f,.05f};p.eb[0]={-.8f,-.2f,.1f};body(p,{x+.03f,.68f+a*.4f,.0f},.98f,NUDE|NOLEGS|BEARD,5);};
  if(k==0){Stance p=standing();p.hand[0]={-.13f,.90f,.05f};p.eb[0]={-1,-.3f,0};F(-.27f,p,SKIRT|TOP|FEM,{.4f,0,1});D();p=standing();p.hand[0]={-.06f,.60f,.12f};F(.27f,p,SKIRT|TOP|FEM,{-.6f,0,1});D();}
  if(k==1){Stance p=lunging();p.neck={.03f,.76f,.01f};p.head={.05f,.865f,.02f};p.hand[0]={-.13f,.50f,.08f};p.hand[1]={.20f,.62f,.08f};F(-.21f,p,NUDE|BEARD,{1,0,.7f},1.12f,.05f);D();p=standing();F(-.00f,p,SKIRT|TOP,{1,0,.8f},1.10f,-.07f);D();p=standing();p.hand[0]={-.17f,.66f,.07f};F(.33f,p,SKIRT|TOP|FEM,{-.7f,0,1});D();}
  if(k==2){Stance p=reclining();p.hip={0,.10f,.03f};p.neck={-.08f,.36f,.0f};p.head={-.09f,.47f,.02f};p.hand[0]={-.17f,.045f,.05f};p.hand[1]={.05f,.62f,.05f};p.foot[0]={.45f,.045f,.09f};p.foot[1]={.36f,.045f,.0f};p.eb[0]={-1,0,0};p.eb[1]={.6f,-.5f,.2f};p.kb[0]={.1f,.8f,.6f};p.kb[1]={.1f,1,.1f};p.turn=.1f;F(-.34f,p,NUDE,{.6f,.4f,1},1.12f,.03f);D();p=mirror(lunging());p.neck={-.02f,.77f,.0f};p.head={-.05f,.875f,.01f};p.hand[0]={-.32f,.80f,.05f};p.hand[1]={.16f,.52f,.05f};p.eb[1]={1,.2f,0};p.foot[0]={-.10f,.13f,.10f};p.foot[1]={.18f,.042f,.0f};F(.25f,p,NUDE,{-1,-.3f,.7f});D();}
  if(k==3){Stance p=standing();p.hand[0]={-.14f,.55f,.04f};p.eb[0]={-1,.1f,-.1f};p.hand[1]={.17f,.66f,.02f};F(-.24f,p,NUDE|BEARD,{.7f,0,1});D();p=standing();p.hand[1]={.10f,.68f,.12f};p.eb[1]={1,-.4f,0};F(.23f,p,SKIRT|TOP|FEM,{-.4f,0,1});D();}
  if(k==4)for(int i=0;i<3;i++){Stance p=standing();p.foot[0]={-.10f,.042f,-.01f};p.foot[1]={.10f,.042f,.06f};p.turn=.35f;p.hand[0]={-.05f+.04f*i,.60f,.12f};p.hand[1]={.15f,.78f-.1f*i,.08f};F(-.38f+.37f*i,p,SKIRT|TOP|FEM,{1,0,.6f+.3f*i},1.12f,i==1?-.04f:.03f);D();}
  if(k==5){Stance p=standing();p.hand[0]={-.02f,.62f,.13f};p.hand[1]={.10f,.52f,.13f};F(-.26f,p,SKIRT|TOP|FEM,{.3f,0,1});D();p=standing();p.hand[0]={-.10f,.70f,.10f};p.foot[1]={.12f,.042f,.03f};F(.26f,p,SKIRT|TOP|FEM,{.8f,0,.8f});D();}
  if(k==6){clay({-.46f,.0f,.0f},{-.46f,.46f,.0f},.095f,.085f,.02f);clay({-.55f,.50f,.0f},{-.37f,.50f,.0f},.055f,.055f,.03f);D();Stance p=standing();p.hand[0]={-.24f,.62f,.09f};p.eb[0]={-.6f,-1,0};F(-.12f,p,SKIRT|TOP|FEM,{-.8f,-.2f,1});D();p=standing();p.hand[0]={.0f,.68f,.12f};F(.34f,p,SKIRT|TOP|FEM,{-.7f,0,1});D();}
  if(k==7){centaur(-.02f,false);D();Stance p=mirror(lunging());p.hand[0]={-.25f,.80f,.04f};p.neck={.02f,.755f,.0f};p.head={.0f,.86f,.01f};p.foot[0]={-.11f,.042f,.08f};p.foot[1]={.14f,.042f,-.02f};F(.36f,p,NUDE,{0,0,0},1.12f,.04f);D();}
  if(k==8){centaur(.0f,true);D();Stance p=mirror(lunging());p.hip={.0f,.30f,0};p.neck={.03f,.58f,.0f};p.head={.0f,.69f,.02f};p.foot[0]={-.20f,.042f,.08f};p.foot[1]={.12f,.042f,-.02f};p.hand[0]={-.18f,.72f,.05f};p.hand[1]={.14f,.32f,.06f};F(.38f,p,NUDE,{0,0,0},1.12f,.03f);D();}
  if(k==9){Stance p=lunging();F(-.23f,p,NUDE,{0,0,0},1.12f,.04f);D();p=mirror(lunging());p.hip={.02f,.30f,.0f};p.neck={.08f,.57f,.0f};p.head={.06f,.68f,.02f};p.hand[0]={-.12f,.76f,.06f};p.hand[1]={.24f,.30f,.03f};p.eb[1]={1,.2f,0};F(.25f,p,NUDE,{-1,.3f,.7f},1.10f,-.03f);D();}
  if(k==10){Stance p=lunging();p.neck={.13f,.70f,.02f};p.head={.17f,.795f,.04f};p.hand[0]={.24f,.60f,.13f};F(-.20f,p,NUDE|BEARD,{1,-.1f,.7f},1.14f,.05f);D();p=mirror(lunging());p.neck={-.10f,.72f,.0f};p.head={-.11f,.825f,.02f};p.hand[1]={.10f,.88f,.03f};p.eb[1]={1,.1f,0};F(.20f,p,NUDE,{-1,-.1f,.7f},1.14f,-.05f);D();}
  if(k==11){ // rider: a horse at a canter with a man astride, another going down before it
    clay({-.34f,.50f,.0f},{.10f,.58f,.0f},.135f,.130f,.05f,0,0,.85f);clay({.12f,.62f,.0f},{.27f,.86f,.0f},.11f,.065f,.06f,0,0,.8f);clay({.27f,.88f,.0f},{.42f,.76f,.02f},.062f,.038f,.03f);clay({.25f,.93f,.02f},{.25f,.97f,.02f},.026f,.024f,.02f);auto L=[&](V3 p,V3 q,V3 r){clay(p,q,.060f,.034f,.03f);clay(q,r,.032f,.026f,.015f);};
    L({-.38f,.42f,.05f},{-.46f,.24f,.05f},{-.36f,.03f,.05f});L({-.34f,.42f,-.03f},{-.30f,.24f,-.03f},{-.20f,.03f,-.03f});L({.10f,.50f,.05f},{.30f,.46f,.07f},{.32f,.28f,.07f});L({.08f,.48f,-.03f},{.24f,.36f,-.03f},{.36f,.24f,-.03f});clay({-.47f,.54f,.02f},{-.56f,.28f,.02f},.034f,.030f,.03f);D();
    Stance p=lunging();p.hip={0,.60f,.03f};p.neck={.03f,.86f,.03f};p.head={.06f,.955f,.045f};p.foot[0]={.02f,.24f,.16f};p.foot[1]={.03f,.25f,-.02f};p.kb[0]={.8f,.2f,.5f};p.hand[0]={-.15f,.98f,.05f};p.hand[1]={.22f,.76f,.07f};F(-.10f,p,NUDE,{0,0,0},1.0f,.0f);D();p=mirror(reclining());F(.36f,p,NUDE,{-.6f,.5f,1},.80f,.04f);D();}
  return end();}
// seated winged beast on its slab, facing +x (S17 left corner in profile: upright forelegs, low haunches, wing swept up and back)
inline Cast beast(){constexpr float B=1.45f;auto T=[&](V3 a,V3 b,float r0,float r1,float k,float fl=1,V3 w={0,0,1}){clay(a*B,b*B,r0*B,r1*B,k*B,0,0,fl,w);};
  T({-.26f,.24f,0},{-.18f,.30f,0},.22f,.21f,.08f);T({-.20f,.32f,0},{.06f,.62f,0},.20f,.17f,.10f);T({.06f,.60f,0},{.11f,.90f,0},.17f,.11f,.07f);
  for(int s=-1;s<=1;s+=2){T({.09f,.56f,s*.09f},{.16f,.10f,s*.10f},.078f,.050f,.04f);T({.16f,.07f,s*.10f},{.27f,.05f,s*.10f},.054f,.044f,.03f);T({-.24f,.24f,s*.13f},{.0f,.12f,s*.17f},.14f,.08f,.05f);T({-.02f,.06f,s*.17f},{.13f,.05f,s*.17f},.052f,.042f,.03f);
    T({-.04f,.66f,s*.14f},{-.34f,.98f,s*.24f},.13f,.165f,.04f,.30f);T({-.34f,.98f,s*.24f},{-.72f,1.29f,s*.31f},.165f,.050f,.05f,.42f);for(int i=0;i<3;i++)T({-.20f-.05f*i,.76f+.02f*i,s*(.23f+.01f*i)},{-.62f+.10f*i,1.14f-.13f*i,s*(.30f-.01f*i)},.040f,.026f,.012f,.6f);}
  T({.10f,1.02f,0},{.05f,1.06f,0},.145f,.150f,.03f);T({.02f,.98f,0},{-.02f,.84f,0},.13f,.13f,.05f);T({.19f,1.03f,0},{.22f,1.02f,0},.092f,.085f,.02f);T({.27f,.985f,0},{.30f,.98f,0},.058f,.050f,.02f);T({-.44f,.16f,.02f},{-.56f,.30f,.08f},.05f,.035f,.03f);T({-.56f,.30f,.08f},{-.46f,.46f,.10f},.035f,.04f,.02f);
  return cast(.044f,-2,-1e9f,0);}
// a lion lying with raised head, facing +x. T PDF 14, first picture, shows three on the blocks of the east stair, too small for more than mass and mane;
// the pose of the legs, the face and the tail are INFER
inline Cast lion(){auto T=[&](V3 a,V3 b,float r0,float r1,float k,float fold=0,float n=0,float fl=1){clay(a,b,r0,r1,k,fold,n,fl);};
  T({-.82f,.33f,0},{-.50f,.38f,0},.29f,.31f,.08f);T({-.50f,.38f,0},{.22f,.46f,0},.28f,.33f,.10f);T({.20f,.50f,0},{.40f,.84f,0},.35f,.33f,.07f,.030f,11);T({.40f,.86f,0},{.50f,.98f,0},.30f,.25f,.05f,.028f,11);
  T({.48f,1.03f,0},{.63f,1.02f,0},.185f,.165f,.03f);T({.64f,1.10f,0},{.88f,.985f,0},.062f,.042f,.025f);T({.68f,.905f,0},{.805f,.905f,0},.060f,.036f,.02f); // skull, bridge of the nose, chin
  for(int i=0;i<17;i++){float a=-2.55f+5.1f*i/16,c=pfCos(a),q=pfSin(a),w=(i&1)*.05f;T({.50f,1.01f+.19f*c,.19f*q},{.30f-w,.90f+(.40f+w)*c,(.36f+w)*q},.066f,.012f,.014f,.010f,3);} // locks of the mane round the face
  for(int s=-1;s<=1;s+=2){T({.70f,.965f,s*.050f},{.860f,.948f,s*.042f},.080f,.056f,.012f);T({.885f,.978f,0},{.880f,.970f,s*.030f},.034f,.026f,.008f);T({.655f,1.105f,s*.045f},{.690f,1.085f,s*.135f},.040f,.030f,.015f);T({.60f,.965f,s*.115f},{.69f,.935f,s*.100f},.075f,.060f,.03f);
    }
  for(int k=0;k<4;k++)for(int j=0;j<5+(k&1);j++){float z=(j-(4+(k&1))*.5f)*.125f,y=.82f-.13f*k,x=.40f-(.84f-y)*.59f+sqrt_(max_(.01f,.118f-z*z));T({x-.05f,y,z},{x-.055f,y-.19f,z*1.12f+(j&1?.02f:-.02f)},.058f,.012f,.014f,.008f,3);} // locks down the chest
  for(int s=-1;s<=1;s+=2){T({.24f,.34f,s*.22f},{.52f,.13f,s*.24f},.17f,.115f,.06f);T({.52f,.12f,s*.24f},{1.02f,.10f,s*.23f},.110f,.088f,.03f);for(int k=0;k<4;k++)T({1.00f,.095f,s*.23f+(k-1.5f)*.052f},{1.135f-.018f*abs_(k-1.5f),.052f,s*.23f+(k-1.5f)*.058f},.050f,.036f,.003f);
    T({-.66f,.32f,s*.20f},{-.38f,.22f,s*.32f},.25f,.15f,.06f);T({-.44f,.11f,s*.37f},{-.04f,.09f,s*.39f},.105f,.085f,.04f);T({.54f,1.18f,s*.155f},{.53f,1.235f,s*.175f},.050f,.036f,.012f);dent({.735f,1.045f,s*.080f},{.725f,1.040f,s*.115f},.030f,.022f,.012f);T({.705f,1.045f,s*.090f},{.708f,1.044f,s*.092f},.026f,.026f,.004f);dent({.76f,.905f,s*.115f},{.93f,.905f,0},.013f,.011f,.005f);}
  T({-1.02f,.22f,.05f},{-.92f,.08f,.34f},.055f,.045f,.03f);T({-.92f,.08f,.34f},{-.50f,.07f,.52f},.045f,.040f,.03f);T({-.50f,.07f,.52f},{-.36f,.08f,.53f},.070f,.045f,.03f);dent({.93f,.965f,0},{.92f,.90f,0},.010f,.010f,.006f);
  return cast(.024f,-2,-1e9f,0,.10f,.30f);}
// the palmette at the peak: S17 shows a solid leaf, half again as tall as wide, toothed all round its edge, a small raised motif
// up the middle, on a wide base that scrolls out at both sides. The ribs running to the teeth are INFER. Facing +z
inline Cast palmette(){clay({0,.74f,-.02f},{0,1.18f,-.02f},.37f,.38f,.03f,0,0,.20f);constexpr int N=19;
  for(int i=0;i<N;i++){float t=((float)i/(N-1)-.5f)*2.24f,u=abs_(t),d=t<0?-1.f:1.f;V3 o,n;if(u<.61f){float a=u/.39f;n={pfSin(a),pfCos(a),0};o={n.x*.38f,1.18f+n.y*.38f,0};}else{n={.93f,.36f,0};o={.38f-(u-.61f)*.10f,1.18f-(u-.61f),0};}
    o.x*=d;n.x*=d;V3 c{o.x*.16f,.56f+(o.y-.56f)*.34f,.055f};clay(c,{o.x*.90f,o.y-(n.y*.04f),.045f},.022f,.040f,.010f,0,0,.8f);clay({o.x*.90f,o.y-n.y*.04f,.03f},{o.x+n.x*.055f,o.y+n.y*.055f,.015f},.044f,.026f,.010f,0,0,.9f);}
  clay({0,.52f,.06f},{0,.98f,.07f},.070f,.030f,.02f);clay({0,.52f,0},{0,.66f,0},.20f,.26f,.05f,0,0,.36f);
  for(int s=-1;s<=1;s+=2){V3 q{s*.10f,.50f,.02f};for(int i=1;i<=9;i++){float a=i*.62f,r=.17f*(1-i*.085f);V3 p{s*(.42f-pfCos(a)*r),.36f-pfSin(a)*r*.95f,.03f};clay(q,p,.055f,.05f,.015f);q=p;}clay({s*.42f,.36f,.0f},{s*.40f,.36f,.0f},.13f,.13f,.03f,0,0,.5f);}
  clay({-.46f,.14f,0},{.46f,.14f,0},.12f,.12f,.04f,0,0,.95f);return cast(.036f,-2,-1e9f,0);}
// Machinery Hall's little pediments (S23, R45 show a few small figures, too distant to name): standing, seated, reclining. INFER
inline Cast smallPediment(){Cast all{nV,0,nI,0,fr};for(int s=-1;s<=1;s+=2)for(int i=1;i<=3;i++){Stance p=i==1?standing():i==2?seated():reclining();if(i==1)p.hand[1]={.24f,.70f,.10f};if(s>0)p=mirror(p);float H=i==1?1.42f:i==2?1.50f:1.55f;gThin=.03f;body(p,{s*(i==1?1.05f:i==2?2.55f:4.35f),0,0},H,i==1?SKIRT|TOP|FEM:i==2?LAP|TOP|FEM|ROCKSEAT:LAP|(s<0?0:TOP|FEM),(u32)(i*7+s));done(.07f,-.5f,-.25f,.5f,.5f);gThin=0;}all.v1=nV;all.i1=nI;return all;}
