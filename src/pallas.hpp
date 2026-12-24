// Enid Yandell's Pallas Athena, and the bandstand near it.
// EVIDENCE. E and W: "Miss Enid Yandell's colossal statue", 40 to 41 feet high with its pedestal, modelled after the Pallas de Velletri; another
// notice gives the figure itself as 25 feet. T PDF 14, first and fourth pictures: right arm raised, left forearm held out, helmet, a mantle rolled
// across the waist, and a square pedestal with cut corners, dentilled cornice and spreading foot. E: it faced the State House, which is east.
// INFER: the back, the face, what the left hand held (nothing is shown in it), and every single fold.
// Plate R46 shows a helmeted figure with the same raised arm over the main entrance; that it was the same model is INFER.
#pragma once
#include "sculpt.hpp"
inline void pallas(V3 o,float H,float fine){auto T=[&](V3 a,V3 b,float r0,float r1,float k,float fold=0,float n=0,float flat=1,V3 w={0,0,1},bool cap=false){clay(o+a*H,o+b*H,r0*H,r1*H,k*H,fold*H,n,flat,w,cap);};
  Stance p=standing();p.hip={.012f,.53f,0};p.neck={0,.805f,0};p.head={.012f,.905f,.016f};p.look={.30f,-.22f,1};p.turn=0;p.hand[0]={-.300f,.925f,.05f};p.eb[0]={-.7f,-1,-.1f};p.hand[1]={.215f,.585f,.165f};p.eb[1]={.35f,-1,-.35f};const int D=TOP|FEM|FINE|NOLEGS;body(p,o,H,D);
  T({0,.58f,0},{.0f,.006f,.005f},.088f,.128f,.02f,.021f,15,.88f,{0,0,1},true);                      // the long under-robe, in straight folds to the ground
  T({.004f,.60f,0},{.012f,.215f,.008f},.106f,.139f,.010f,.007f,7,.90f,{0,0,1},true);                // the mantle round the hips and knees
  T({0,.76f,.004f},{0,.612f,.006f},.090f,.116f,.012f,.016f,15,.84f,{0,0,1},true);                   // the overfold from the shoulders to the waist
  for(int s=-1;s<=1;s+=2){T({s*.105f,.795f,-.012f},{s*.140f,.615f,-.008f},.040f,.060f,.016f,.014f,8,.8f,{0,0,1},true);T({s*.045f,.045f,.115f},{s*.055f,.016f,.165f},.024f,.018f,.012f);}
  {V3 a{-.112f,.582f,.03f},b{-.045f,.565f,.106f},c{.05f,.578f,.108f},d{.120f,.612f,.035f};for(int i=0;i<3;i++){V3 u{0,.024f*(i-1),-.005f*abs_(i-1.f)};T(a+u,b+u,.018f,.021f,.008f,.003f,5);T(b+u,c+u,.021f,.021f,.008f,.003f,5);T(c+u,d+u,.021f,.017f,.008f,.003f,5);}} // rolled at the waist
  for(int i=0;i<9;i++){float t=i/8.f,y=.556f-.040f*i,q=.101f+.020f*t;V3 l{.108f+.014f*t,y+.022f,.040f},m{.030f,y-.030f-.03f*t,q},n{-.055f,y-.085f-.04f*t,q-.012f},r{-.110f-.014f*t,y-.115f-.045f*t,.035f};T(l,m,.007f,.0105f,.016f);T(m,n,.0105f,.0095f,.016f);T(n,r,.0095f,.006f,.016f);} // folds sweep down to her right
  T({.125f,.60f,.045f},{.142f,.27f,.055f},.020f,.034f,.014f,.010f,6,1,{0,0,1},true);                 // the end of it hangs from her left hip
  for(int r=0;r<2;r++)for(int i=0;i<9;i++){float a=(i-4)*.30f;T({(.088f-.012f*r)*pfSin(a),.772f-.022f*r-.020f*pfCos(a),.070f+.022f*pfCos(a)},{(.090f-.012f*r)*pfSin(a),.764f-.022f*r-.020f*pfCos(a),.074f+.022f*pfCos(a)},.0105f,.008f,.004f);} // the scaled collar
  T({0,.735f,.105f},{0,.735f,.112f},.017f,.013f,.004f);
  cast(H*fine,-2.f,-1e9f,o.y,.30f,.72f);
  headClay(p,o,H,D);{V3 f=norm(p.look),r=norm(cross(V3{0,1,0},f)),u=cross(f,r),c=p.head; // the helmet is pushed back off the face, its brow and nose-guard standing clear above the hair
    T(c-f*.030f+u*.040f,c-f*.006f+u*.054f,.055f,.047f,.004f);T(c+f*.030f+u*.064f-r*.022f,c+f*.030f+u*.064f+r*.022f,.0165f,.0165f,.010f);T(c+f*.036f+u*.066f,c+f*.066f+u*.052f,.013f,.007f,.008f,0,0,.6f,u);T(c+f*.020f+u*.104f,c-f*.030f+u*.112f,.007f,.010f,.006f);T(c-f*.030f+u*.112f,c-f*.090f+u*.062f,.010f,.009f,.006f);T(c-f*.090f+u*.062f,c-f*.096f-u*.020f,.009f,.005f,.006f);
    for(int s=-1;s<=1;s+=2)T(c-f*.030f-u*.005f+r*(s*.040f),c-f*.040f-u*.070f+r*(s*.052f),.020f,.012f,.008f,.004f,6);} // hair to the shoulders
  cast(H*fine*.42f,-2.f,-1e9f,-1e9f,.30f,.80f);}
// a square block with its corners cut off, from half width w0 at y0 to w1 at y1
inline void cutBlock(float w0,float w1,float k,float y0,float y1,bool lid=true){V3 a[8],b[8];for(int i=0;i<8;i++){float q=PI/2*(i/2),c=pfCos(q),s=pfSin(q),e=i%2?1.f:-1.f;auto at_=[&](float w,float y){float x=w,z=e*(w-k);return V3{x*c-z*s,y,x*s+z*c};};a[i]=at_(w0,y0);b[i]=at_(w1,y1);}
  for(int i=0;i<8;i++){int j=(i+1)%8;V3 m=(a[i]+a[j])*.5f;V3 n=norm(V3{m.x,0,m.z});quad(a[j],a[i],b[i],b[j],n,2);if(lid){V3 c{0,y1,0};tri(vert(b[i],{0,1,0},b[i].x,b[i].z),vert(c,{0,1,0},0,0),vert(b[j],{0,1,0},b[j].x,b[j].z));}}}
inline void athena(){Place f(at(81.7f,ground(81.7f,-2.5f),-2.5f,-PI/2));Paint p(STAFF,PLASTER);
  box(-3.0f,3.0f,-.4f,.18f,-3.0f,3.0f,2);box(-2.65f,2.65f,.18f,.42f,-2.65f,2.65f,2);cutBlock(2.45f,2.40f,.62f,.42f,.70f);cutBlock(2.32f,2.05f,.60f,.70f,1.12f);cutBlock(2.02f,2.02f,.58f,1.12f,1.22f);
  cutBlock(1.93f,1.87f,.56f,1.22f,3.72f);cutBlock(1.94f,1.98f,.57f,3.72f,3.84f);cutBlock(2.06f,2.06f,.58f,3.98f,4.10f);cutBlock(1.95f,1.95f,.57f,3.84f,3.98f,false);for(int k=0;k<4;k++){Place q(sub(fr,0,0,0,k*PI/2));for(int i=0;i<12;i++)box(-1.32f+.24f*i-.06f,-1.32f+.24f*i+.06f,3.86f,3.98f,1.9f,2.03f);}
  cutBlock(2.14f,2.26f,.62f,4.10f,4.24f);cutBlock(1.86f,1.80f,.54f,4.24f,4.80f);cutBlock(1.55f,1.50f,.46f,4.80f,4.95f);
  pallas({0,4.95f,0},7.62f,.0086f);block(-3.0f,3.0f,-3.0f,3.0f);}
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
