// Buildings remade from three photographs: Education and Hygiene (S39, S33), the Knights of Pythias pavilion (S29, S39, R45),
// the Commerce halls and their slim corner towers (S39, S16, M01) and the grotto island's castle (S29, R42, R45).
// Which numbers were measured and which are INFER is set out in evidence/ledger.md. Included at the end of fair.hpp.
#pragma once
inline void westLeaves(); // plants.hpp
inline void education(){Place f(gSite[S_EDU]);Paint p(STAFF,PLASTER);const Col g=hex(0x474640);constexpr float R=24,F=.9f,E=9,C=11.4f,T=13; // four like fronts, 157 ft square
  auto pil=[&](float x){box(x-.52f,x+.52f,-.8f,1.5f,0,.36f);box(x-.42f,x+.42f,1.5f,8.4f,0,.26f);box(x-.52f,x+.52f,8.4f,E,0,.38f);};
  for(int k=0;k<4;k++){Place q(sub(fr,0,0,0,k*PI/2));Place w(sub(fr,0,0,R));
    box(20.95f,R,-.8f,E,-3.05f,0,3);
    for(int s=-1;s<=1;s+=2){float a=s>0?13.95f:-20.95f,b=s>0?20.95f:-13.95f;arcadeWall(a,b,-.8f,E,2,2.3f,3.5f,6.9f,true,.45f,g);
      for(int i=0;i<2;i++){float x=s*(15.7f+3.5f*i);box(x-1.45f,x+1.45f,3.2f,3.5f,0,.26f);box(x-1.15f,x+1.15f,2.0f,3.0f,0,.07f);box(x-.17f,x+.17f,7.95f,8.7f,0,.22f);for(int e=-1;e<=1;e+=2)box(x+e*1.36f-.21f,x+e*1.36f+.21f,6.68f,6.95f,0,.2f);}
      box(s>0?9.6f:-13.95f,s>0?13.95f:-9.6f,-.8f,E,-3.6f,0,3);pil(s*10.7f);pil(s*12.4f);pil(s*22.05f);pil(s*23.45f);
      box(s>0?9.6f:-R,s>0?R:-9.6f,-.8f,.5f,0,.2f,5);}
    // the open loggia: five bays, doors in the second and fourth
    box(-9.6f,9.6f,-1,F,-3.6f,.75f,4);for(int i=0;i<5;i++){float x=-7.68f+3.84f*i;bool d=i&1;Place v(sub(fr,0,0,-3.6f));arcadeWall(x-1.92f,x+1.92f,F,E,1,2.2f,d?4.9f:3.2f,6.7f,true,.3f,g);if(d)door(x,2.1f,F,4.5f,.03f);else box(x-1.3f,x+1.3f,2.95f,3.2f,0,.2f);}
    for(int i=0;i<4;i++)col(-5.79f+3.86f*i,-.35f,.40f,F,E,IONIC,false);for(int s=-1;s<=1;s+=2)col(s*9.2f,-.35f,.40f,F,E,IONIC,false);
    box(-9.7f,9.7f,E-.02f,E+.4f,-3.7f,0,4);stairs(-9.4f,9.4f,F,-.4f,.75f,.36f);
    // entablature, parapet, and the blocks that stand on it
    entab(-R-.1f,R+.1f,-.9f,.12f,E,C-E,.85f,1);box(-R,R,C,T-.18f,-.55f,-.12f,6);box(-R-.05f,R+.05f,T-.18f,T,-.65f,-.02f,6);
    box(20.4f,R,C,14.45f,-3.6f,0);box(20.2f,R+.2f,14.45f,14.7f,-3.8f,.2f);panel(20.9f,23.5f,12.0f,14.0f,0);
    for(int s=-1;s<=1;s+=2){float x=s*11.9f;box(x-1.8f,x+1.8f,C,14.45f,-1.9f,0);box(x-2,x+2,14.45f,14.7f,-2.1f,.2f);panel(x-1.35f,x+1.35f,12.0f,14.0f,0);}
    box(-3.5f,3.5f,C,14.1f,-1.7f,.02f);box(-3.7f,3.7f,14.1f,14.35f,-1.9f,.2f);box(-2.5f,2.5f,14.35f,15.1f,-1.6f,-.1f);panel(-2.9f,2.9f,11.9f,13.7f,.02f);
    statue(0,15.1f,-.85f,1.8f,(u32)k+511);if(k&1)statue(22.2f,14.7f,-1.8f,2.2f,(u32)k+521); // figures stand on the south-west and north-east corners in S39; none on the north-west one
    {Paint t(SLATE,ROOF);quad({-23.4f,C+.1f,-.6f},{23.4f,C+.1f,-.6f},{11.6f,13.7f,-12.2f},{-11.6f,13.7f,-12.2f},{0,1,.2f},6);}}
  // the long low lantern storey
  box(-12,12,12.6f,15.55f,-11,11,6);for(int k=0;k<4;k++){float hx=k&1?11.f:12.f,hz=k&1?12.f:11.f;Place q(sub(fr,0,0,0,k*PI/2));box(-hx,hx,13.5f,13.85f,hz,hz+.12f,6);const float x[]={-9.7f,-8.55f,-7.4f,-4.5f,-1.15f,0,1.15f,4.5f,7.4f,8.55f,9.7f};for(float c:x)sash(c*(k&1?.92f:1.f),.92f,14.0f,15.3f,hz+.02f,1,1,g);}
  box(-12.5f,12.5f,15.55f,15.85f,-11.5f,11.5f,6);{Paint t(SLATE,ROOF);hip(-12.4f,12.4f,-11.4f,11.4f,15.85f,.7f,9);}
  block(-R,R,-R,R);
  {V2 c{-114.9f,-131.f};float y=ground(c.x,c.z);Place v(at(c.x,y,c.z,.2f));{Paint t(hex(0x6f665a),ROOF);hip(-3.75f,3.75f,-3.f,3.f,2.6f,1.4f,2.2f);}for(int i=0;i<4;i++)for(int d=-1;d<=1;d+=2)rod({-3.2f+i*2.13f,-.3f,d*2.5f},{-3.2f+i*2.13f,2.65f,d*2.5f},.08f,.07f,6);box(-3.4f,3.4f,-.4f,.12f,-2.7f,2.7f);box(-2.2f,2.2f,.1f,1.05f,-.6f,.6f);block4(3.4f,2.7f);} // the small hip-roofed pavilion on the lawn north-west of it
  {fr={};Paint w(hex(0x6b5d4b),BARK);for(V3 c:{V3{-138.7f,13,-130.4f},V3{-152.4f,8,-96.5f}}){float g=ground(c.x,c.z);rod({c.x,g-.5f,c.z},{c.x,g+c.y,c.z},.15f,.10f,7);for(int j=0;j<2;j++)rod({c.x-.9f,g+c.y-.5f-.6f*j,c.z},{c.x+.9f,g+c.y-.5f-.6f*j,c.z},.05f,.05f,5);if(nObs<4400)gObs[nObs++]={c.x,c.z,1,0,.16f,.16f};}} // the two poles S39 shows
}
inline void kofp(){Place f(gSite[S_KP]);Paint p(STAFF,PLASTER);const Col g=hex(0x3a3a36);constexpr float R=6.9f,H=5.4f;
  core(-R,R,-.8f,H,-R,R,.4f,.4f,4);for(int k=0;k<4;k++){Place q(sub(fr,0,0,0,k*PI/2));Place w(sub(fr,0,0,R));arcadeWall(-R,R,-.8f,H,k==2?3:4,1.35f,.9f,3.9f,false,.35f,g);int n=k==2?3:4;for(int i=0;i<=n;i++){float x=mix(-R+.3f,R-.3f,(float)i/n);box(x-.3f,x+.3f,-.8f,H,0,.2f);}
    for(int i=0;i<n;i++){float x=mix(-R,R,(i+.5f)/n);box(x-.9f,x+.9f,4.0f,4.25f,0,.25f);box(x-.85f,x+.85f,.7f,.9f,0,.2f);}
    box(-R-.35f,R+.35f,H-.35f,H,-.4f,.4f,4);box(-R-.5f,R+.5f,H,H+.22f,-.4f,.6f,4);box(-R,R,H+.2f,H+1.15f,-.35f,0,4);box(-R-.1f,R+.1f,H+1.15f,H+1.32f,-.45f,.1f,4);
    if(k==1||k==3){Paint s(hex(0x4a4238),PAINTWOOD);for(int i=0;i<5;i++){float a=PI/2+i*2*PI/5,b=a+4*PI/5;beam({.5f*pfCos(a),H+.62f+.45f*pfSin(a)-.05f,.03f},{.5f*pfCos(b),H+.62f+.45f*pfSin(b)-.05f,.03f},.05f,.10f);}}}
  // pedimented porch toward the lake
  {Place q(sub(fr,0,0,-R,PI));box(-4.2f,4.2f,-1,.5f,0,3.0f,4);colRow(-3.6f,3.6f,2.5f,4,.32f,.5f,4.3f,DORIC);for(int s=-1;s<=1;s+=2)box(s*3.6f-.35f,s*3.6f+.35f,.5f,4.3f,0,.4f);entab(-4,4,-.2f,2.9f,4.3f,1.2f,.45f);gable(-4.5f,4.5f,-.4f,3.3f,5.5f,1.9f,hex(0xB9B09E),true,.34f);door(0,1.9f,.5f,3.5f,.12f);stairs(-3.4f,3.4f,.5f,-.3f,3.0f,.34f);}
  RY b[]={{5.5f,H+.2f},{5.5f,H+1.3f},{5.15f,H+1.4f},{5.15f,H+3.0f},{5.6f,H+3.1f},{5.6f,H+3.4f},{5.1f,H+3.45f}};lathe(b,32,0,0);{Paint d(g,GLASS);for(int i=0;i<16;i++){float t=2*PI*i/16;Place v(sub(fr,5.17f*pfCos(t),0,5.17f*pfSin(t),t-PI/2));quad({-.42f,H+1.7f,0},{.42f,H+1.7f,0},{.42f,H+2.7f,0},{-.42f,H+2.7f,0},{0,0,1});}}
  ribDome(0,0,H+3.45f,5.0f,3.1f,16,hex(0x8F8779),hex(0xE4DDCB),0);RY l[]={{.75f,H+6.3f},{.7f,H+6.6f},{.5f,H+6.7f},{.5f,H+7.5f},{.75f,H+7.6f},{.4f,H+8.0f},{.08f,H+8.4f},{0,H+9.4f}};lathe(l,14,0,0);block4(R+.3f,R+.3f);block(-4.2f,4.2f,-R-3.f,-R);fr={};westLeaves();}
// Commerce (S16, R40, R41, M01, S39): arcaded halls, slim domed corner towers, a pedimented east portico with Mercury, and the west annex. The drum and dome stay in world.hpp, where S36 fixed them.
inline void westCommerce(){Place f(at(-208,3.4f,0));Paint p(IVORY,PLASTER);constexpr float X0=35.6f,X1=74.4f,Z0=-78.f,Z1=86,H=10.2f,T=16.8f;
  auto side=[&](float cx,float cz,float yaw,float L,float h,int n,float w,float spring,bool aw){Place q(sub(fr,cx,0,cz,yaw));arcadeWall(-L,L,-.6f,h,n,w,1.3f,spring,true,.55f,GLASSD);
    for(int i=0;i<=n;i++){float x=mix(-L,L,(float)i/n);box(x-.38f,x+.38f,-.6f,h-1.5f,0,.26f);box(x-.46f,x+.46f,h-2.0f,h-1.6f,0,.34f);box(x-.48f,x+.48f,-.6f,.5f,0,.36f);}
    for(int i=0;i<n;i++){float x=mix(-L,L,(i+.5f)/n);box(x-w*.5f-.12f,x+w*.5f+.12f,1.08f,1.3f,0,.24f);box(x-.2f,x+.2f,spring+w*.5f-.1f,spring+w*.5f+.62f,0,.22f);u32 k=hash((u32)(i*31+(int)cx*7+(int)cz*3+(int)(yaw*9)+900));if(aw&&k%5<2)awning(x-w*.5f,x+w*.5f,spring+.2f,.1f,1.7f+.1f*(k>>8&7),1.1f,CANV);}
    box(-L,L,-.6f,.35f,0,.3f,6);box(-L,L,h-1.5f,h-1.0f,0,.3f,6);box(-L,L,h-1.0f,h-.45f,0,.2f,6);box(-L-.3f,L+.3f,h-.45f,h-.2f,-.3f,.6f,6);box(-L-.5f,L+.5f,h-.2f,h+.1f,-.3f,.9f,6);int m=(int)(L*2/.62f);for(int i=0;i<m;i++){float x=mix(-L,L,(i+.5f)/m);box(x-.11f,x+.11f,h-.68f,h-.45f,.2f,.5f);}};
  for(int s=-1;s<=1;s+=2){float za=s<0?-69.f:19.5f,zb=s<0?-19.5f:Z1-.6f,m=(za+zb)/2,L=(zb-za)/2;core(X0,X1,-.6f,H,za,zb,.57f,.57f,7);for(int d=-1;d<=1;d+=2){float u=s>0&&d>0?zb-8.f:zb,o=(u-za)/2;if(s>0&&d<0){u=zb-8.f;o=(u-za)/2;}side(d>0?X1:X0,(za+u)/2,d>0?-PI/2:PI/2,o,H,(int)(2*o/5.f),3.3f,5.4f,true);}
    {Paint t(SLATE,ROOF);box(X0-.2f,X1+.2f,H,H+.16f,za,zb,8);}box(X0+8,X1-8,H+.1f,H+3.1f,za,zb,6);for(int d=-1;d<=1;d+=2){Place q(sub(fr,d>0?X1-8:X0+8,0,m,d>0?-PI/2:PI/2));for(int i=0,n=(int)(L*2/2.6f);i<n;i++)sash(mix(-L,L,(i+.5f)/n),1.7f,H+.9f,H+2.4f,.02f,3,2);box(-L,L,H+2.8f,H+3.2f,0,.4f,8);}gable(X0+7.4f,X1-7.4f,za,zb,H+3.1f,2.2f,SLATE,true);
    for(int d=-1;d<=1;d+=2){Place q(sub(fr,d>0?X1:X0,0,m,d>0?-PI/2:PI/2));box(-L,L,H+.1f,H+1.0f,-.4f,-.05f,6);box(-L,L,H+1.0f,H+1.15f,-.5f,.05f,6);int n=(int)(2*L/5.f);for(int i=0;i<=n;i++){float x=mix(-L+.4f,L-.4f,(float)i/n);box(x-.42f,x+.42f,H+.1f,H+1.3f,-.5f,.08f);}} // parapet and its piers (S39, S16)
    {Place q(sub(fr,(X0+X1)/2,0,0));for(int i=0;i<3;i++)pole(18.6f,H+.1f,mix(za+4,zb-4,i/2.f),5.5f,i&1?FL_B:FL_R,1.9f);}}
  // corner towers: every size measured on the north-east one through the solved S39 camera (proof in the ledger); the two southern ones repeat it (INFER)
  for(int i=0;i<3;i++){const float cx[]={70.7f,70.7f,X0+3.7f},cz[]={-74.24f,Z1-4.2f,Z1-4.2f};Place c(sub(fr,cx[i],0,cz[i]));constexpr float R=4.245f,B=11.6f,E=17.9f,T=19.5f;const Col RF=hex(0xB4AB99);core(-R,R,-.6f,T,-R,R,.45f,.45f,4);
    for(int k=0;k<4;k++){Place q(sub(fr,0,0,0,k*PI/2));Place v(sub(fr,0,0,R));arcadeWall(-R,R,-.6f,H-.6f,1,3.3f,1.3f,5.4f,true,.44f,GLASSD);arcadeWall(-R,R,H-.6f,E,1,3.9f,12.1f,15.4f,true,.44f,hex(0xBDB6A6),false,.12f);
      for(int e=-1;e<=1;e+=2)for(int j=0;j<2;j++){float x=e*(2.72f+.95f*j);box(x-.36f,x+.36f,-.6f,.9f,0,.34f);box(x-.29f,x+.29f,.9f,H-1.5f,0,.22f);box(x-.37f,x+.37f,H-1.5f,H-1.05f,0,.32f);box(x-.36f,x+.36f,B,B+.75f,0,.34f);box(x-.29f,x+.29f,B+.75f,E-.5f,0,.22f);box(x-.38f,x+.38f,E-.5f,E-.05f,0,.34f);}
      {Paint c(hex(0x9C9488),PAINTWOOD);constexpr float z=-.42f;quad({-1.95f,12.1f,z},{1.95f,12.1f,z},{1.95f,15.4f,z},{-1.95f,15.4f,z},{0,0,1});for(int j=0;j<8;j++){float a=PI*j/8,b=PI*(j+1)/8;V3 o{0,0,1};u32 u=vert({0,15.4f,z},o),v=vert({1.95f*pfCos(a),15.4f+1.95f*pfSin(a),z},o),w=vert({1.95f*pfCos(b),15.4f+1.95f*pfSin(b),z},o);tri(u,v,w);}} // pale behind the bars in S39, so blinds or cloth rather than dark glass
      box(-.24f,.24f,17.2f,E,0,.3f);box(-2.15f,2.15f,11.85f,12.1f,0,.3f);box(-R-.1f,R+.1f,H-1.05f,H-.3f,0,.3f);box(-R-.55f,R+.55f,H-.3f,H+.1f,-.3f,.6f);box(-R-.15f,R+.15f,H+.1f,B,-.2f,.2f);
      box(-R-.1f,R+.1f,E-.05f,E+.85f,-.2f,.26f);for(int j=0;j<15;j++){float x=-R+.2f+j*(2*R-.4f)/14;box(x-.12f,x+.12f,E+.62f,E+.85f,.2f,.52f);}box(-R-.62f,R+.62f,E+.85f,E+1.15f,-.4f,.64f);box(-R-.8f,R+.8f,E+1.15f,T,-.4f,.82f);
      gable(-R-.8f,R+.8f,-R+.2f,.85f,T,1.8f,RF,false,.3f);if((k+i)&1)awning(-1.65f,1.65f,5.6f,.1f,1.9f,1.2f,CANV);}
    RY b[]={{3.85f,T+.3f},{3.85f,T+1.75f},{4.14f,T+1.85f},{4.14f,T+2.1f}};lathe(b,32,0,0);domeOn(0,0,T+2.1f,4.0f,2.8f,hex(0xCFC6B4),TILE,32);RY l[]={{.6f,T+4.75f},{.5f,T+5.1f},{.16f,T+5.4f},{0,T+6.1f}};lathe(l,12,0,0);
    block4(R+.4f,R+.4f);}
  // middle block and the portico
  core(X0,X1,-.6f,T+.6f,-19.5f,19.5f,.57f,.57f,6);for(int d=-1;d<=1;d+=2)for(int s=-1;s<=1;s+=2){float a=s*15.3f;Place q(sub(fr,d>0?X1:X0,0,a,d>0?-PI/2:PI/2));for(int l=0;l<2;l++)arcadeWall(-4.2f,4.2f,l?H:-.6f,l?T+.6f:H,1,2.7f,l?H+1.1f:1.3f,l?H+3.3f:5.4f,true,.55f,GLASSD);box(-4.2f,4.2f,H-1.2f,H+.1f,0,.4f);for(int e=-1;e<=1;e+=2)box(e*3.8f-.42f,e*3.8f+.42f,-.6f,T-1,0,.3f);box(-4.4f,4.4f,T-1,T+.2f,0,.4f);box(-4.6f,4.6f,T+.2f,T+.7f,-.4f,1.0f);}
  {Place q(sub(fr,X0,0,0,PI/2));arcadeWall(-11.1f,11.1f,-.6f,T+.6f,3,3.4f,1.3f,8.4f,true,.55f,GLASSD);box(-11.2f,11.2f,T+.2f,T+.7f,-.4f,1.0f);}
  {Paint t(SLATE,ROOF);box(X0-.1f,X1+.1f,T+.6f,T+.8f,-19.6f,19.6f,8);}balus(X0+1,X1-1,T+.8f,19.2f,1.0f,9);balus(X0+1,X1-1,T+.8f,-19.2f,1.0f,9);
  {Place q(sub(fr,X1,0,0,-PI/2));box(-11.2f,11.2f,-1.4f,0,-1,13.4f,5);box(-11.1f,11.1f,0,14.2f,-1,7.3f,5);{Place v(sub(fr,0,0,9.2f));arcadeWall(-11.1f,11.1f,0,14.2f,3,4.0f,.02f,8.0f,true,1.6f,GLASSD,false,0);for(int i=-1;i<=1;i++){door(i*7.4f,2.6f,0,4.0f,-1.45f);{Paint b(BOARDW,PAINTWOOD);box(i*7.4f-2,i*7.4f+2,4.2f,4.5f,-1.6f,-1.35f);}}
      for(int i=0;i<4;i++){float x=-9.9f+i*6.6f;col(x-(i==0?.75f:i==3?-.75f:.55f)*0,1.55f,.72f,0,12.9f,DORIC);}for(int i=0;i<4;i++){float x=-9.9f+i*6.6f;box(x-.8f,x+.8f,0,12.9f,0,.32f);}}
    for(int e=-1;e<=1;e+=2){Place v(sub(fr,e*11.1f,0,4.1f,e>0?-PI/2:PI/2));arcadeWall(-5.1f,5.1f,0,14.2f,2,2.6f,1.6f,7.8f,true,.05f,GLASSD);box(-5.1f,5.1f,12.9f,14.2f,0,.3f);}
    entab(-11.5f,11.5f,-1,11.7f,12.9f,2.9f,1.1f,1);gable(-12.6f,12.6f,-1,12.8f,15.8f,4.1f,SLATE,true,.5f);cartouche(0,17.2f,12.35f,1.5f);for(int e=-1;e<=1;e+=2){cartouche(e*3.4f,16.9f,12.3f,.9f);cartouche(e*6.2f,16.6f,12.3f,.6f);}
    box(-.8f,.8f,20.1f,21.0f,11.2f,12.8f);statue(0,21,12.f,3.6f,77,hex(0x9a8a5e));stairs(-10.4f,10.4f,0,-2.1f,13.4f,.4f);block(-11.2f,11.2f,-1,9.3f);for(int e=-1;e<=1;e+=2){box(e*10.9f-.6f,e*10.9f+.6f,-2.4f,.6f,13.2f,17.6f);urn(e*10.9f,.6f,16.6f,1.5f,IVORY,true);}}
  // the open north-west porch, column by column from S39: front at z -81.4, columns at x 45, 48, 55.5 and 59.5, pedestals 2.1 m, columns to 8.2 m, cornice 9.1 m. The lettering on its pediment cannot be read, so it is left blank
  {side(55.3f,Z1-.6f,0,11.2f,H,4,3.3f,5.4f,false);side(51.03f,-69,PI,15.43f,H,5,3.3f,5.4f,false);constexpr float Z=-81.4f;box(44,60.6f,-.6f,.28f,-82.3f,-69,4);
    auto ped=[&](float x,float z,float hx,float hz){box(x-hx-.12f,x+hx+.12f,.28f,.62f,z-hz-.12f,z+hz+.12f);box(x-hx,x+hx,.62f,1.85f,z-hz,z+hz);box(x-hx-.13f,x+hx+.13f,1.85f,2.1f,z-hz-.13f,z+hz+.13f);block(x-hx,x+hx,z-hz,z+hz);};
    auto c=[&](float x,float z){col(x,z,.40f,2.1f,8.2f,IONIC,false);};
    ped(45.6f,Z+.65f,1.15f,1.2f);c(45.05f,Z);c(46.25f,Z);c(45.05f,Z+1.25f);ped(48.9f,Z,.58f,.58f);c(48.9f,Z);ped(55.3f,Z,.58f,.58f);c(55.3f,Z);ped(59.0f,Z,1.15f,.58f);c(58.45f,Z);c(59.6f,Z);
    ped(45.05f,-73.9f,.58f,1.15f);c(45.05f,-74.5f);c(45.05f,-73.3f);
    box(44.5f,60.4f,8.2f,8.85f,-81.95f,-80.85f,4);box(44.5f,45.6f,8.2f,8.85f,-81.0f,-69,4);box(43.95f,60.6f,8.85f,9.1f,-82.5f,-69,4);
    box(44.7f,60.4f,9.1f,10.35f,-81.8f,-81.35f,4);box(44.7f,45.15f,9.1f,10.35f,-81.4f,-69,4);box(44.55f,60.5f,10.35f,10.5f,-81.95f,-81.2f,4);box(44.55f,45.3f,10.35f,10.5f,-81.4f,-69,4);
    for(int e=0;e<2;e++){float x=e?55.3f:48.9f;box(x-.5f,x+.5f,9.1f,11.2f,-82.0f,-81.2f);box(x-.62f,x+.62f,11.2f,11.4f,-82.12f,-81.1f);}
    V3 q{48.5f,11.4f,-81.65f};for(int k=1;k<=20;k++){float t=k/20.f,x=mix(48.5f,55.7f,t),y=11.4f+1.55f*pfSin(PI*t);V3 e{x,y,-81.65f};quad({q.x,10.4f,-81.8f},{x,10.4f,-81.8f},{x,y,-81.8f},{q.x,q.y,-81.8f},{0,0,-1});quad({q.x,10.4f,-81.4f},{x,10.4f,-81.4f},{x,y,-81.4f},{q.x,q.y,-81.4f},{0,0,1});beam(q,e,.72f,.22f);q=e;}
    RY f[]={{.34f,12.9f},{.2f,13.2f},{.28f,13.6f},{.1f,13.9f},{0,14.2f}};lathe(f,10,52.1f,-81.6f);
    {Paint t(SLATE,ROOF);box(45.1f,60.4f,9.1f,9.25f,-81.4f,-69,4);}}
  block(X0-1.2f,X1+1.2f,-70,Z1+1.2f);block(66.2f,75.3f,-78.8f,-69);block(-11,X0,-23,39);
  // west annex for the foreign exhibits
  {constexpr float A=-10,B=X0,C=-22,D=38,h=8.6f;core(A,B,-.6f,h,C,D,.57f,.57f,7);side(A,(C+D)/2,PI/2,(D-C)/2,h,11,3.0f,4.6f,true);side((A+B)/2,D,0,(B-A)/2,h,8,3.0f,4.6f,true);side((A+B)/2,C,PI,(B-A)/2,h,8,3.0f,4.6f,false);Paint t(SLATE,ROOF);hip(A,B,C,D,h+.1f,4.6f,20);}
}
// the grotto island: a planted rock mound, a slim two-stage castle tower with its flag, an awning-roofed deck beside it, a refreshment pavilion, the grotto mouth and a rustic gate (S29, R42, R45)
constexpr float CASTLEYAW=.742f;
inline void westCastle(){Rng r{77};auto G=[](V2 v){return ground(v.x,v.z);};const V2 m=M(692,395),t=M(698,389.5f);const Col RK=hex(0x6c665a),ST=hex(0xBDB4A2);
  {Paint p(RK,ROCK);fr={};for(int i=0;i<44;i++){float a=r.r(0,2*PI),q=.42f+.63f*r.f();V2 c{m.x+13*q*pfCos(a),m.z+11.5f*q*pfSin(a)};if(sdGrotto(c.x,c.z)>-1.6f||len(c-t)<3.4f)continue;float s=r.r(.4f,.9f);blob({c.x,G(c)-.05f*s,c.z},{r.r(.9f,1.5f)*s,r.r(.7f,1.2f)*s,r.r(.9f,1.5f)*s},9,6,.36f,i);}}
  {Place b(at(m.x,0,m.z,0));block4(8.5f,7.5f);} // walkers keep to the ring path round the rock
  // the tower
  // Eight-sided. The Official History (Justi 1898), p. 107, shows four faces whose widths, 60:140:150:60, are those of a regular octagon seen corner on; one doorway opens near the right-hand edge of a face
  // in both that picture and S29, and the turn that suits both is good to about 10 degrees. Corner to corner 4.3 and 2.6 m, stages 5.7 and 2.95 m (S29; Justi agrees within 5%).
  {float y=G(t);Place f(at(t.x,y-.3f,t.z,CASTLEYAW));Paint p(ST,PLASTER);auto oct=[&](float r0,float y0,float r1,float y1){for(int k=0;k<8;k++){float a=PI/8+k*PI/4,b=a+PI/4;quad({r0*pfCos(a),y0,r0*pfSin(a)},{r0*pfCos(b),y0,r0*pfSin(b)},{r1*pfCos(b),y1,r1*pfSin(b)},{r1*pfCos(a),y1,r1*pfSin(a)},norm(V3{pfCos((a+b)/2),(r0-r1)/max_(y1-y0,.01f)*.92f,pfSin((a+b)/2)}),2);}};auto lid=[&](float R,float y){for(int k=0;k<8;k+=2){float a=PI/8+k*PI/4;quad({0,y,0},{R*pfCos(a),y,R*pfSin(a)},{R*pfCos(a+PI/4),y,R*pfSin(a+PI/4)},{R*pfCos(a+PI/2),y,R*pfSin(a+PI/2)},{0,1,0},2);}};
    
    oct(2.32f,-2.5f,2.32f,.35f);oct(2.32f,.35f,2.17f,.42f);oct(2.17f,.42f,2.17f,5.0f);
    oct(1.31f,5.6f,1.31f,8.2f);Paint band(hex(0xADA28E),PLASTER);oct(2.17f,4.98f,2.42f,5.7f);lid(2.42f,5.7f);oct(1.31f,8.18f,1.46f,8.66f);lid(1.46f,8.66f);
    for(int k=0;k<8;k++){Place v(sub(fr,0,0,0,k*PI/4));auto crown=[&](float R,float y,float w){float h=.3827f*R,a=.9239f*R;for(int i=0;i<3;i++){float u=h*(-.72f+.72f*i);box(u-w,u+w,y-.02f,y+.3f,a-.2f,a-.005f);}};crown(2.42f,5.7f,.15f);crown(1.46f,8.66f,.095f);
      Paint d(hex(0x211d1a),PAINTWOOD);if(k==1)box(-.09f,.49f,5.7f,6.9f,1.15f,1.23f);if(k==0)box(-.42f,.42f,.3f,2.3f,1.95f,2.03f);}
    pole(.0f,8.66f,0,5.8f,FL_R,3.3f);block4(2.05f,2.05f);}
  // a fence of rough poles round the edge of the top, some standing much taller than the rail (Justi p. 107, S29; their number and places INFER)
  {Rng q{107};fr={};Paint p(hex(0x5d4f40),BARK);V3 last{};bool had=false;float d=0;V2 was{};for(int i=0;i<=360;i++){V2 v=crestEdge(i*PI/180,.45f);if(i)d+=len(v-was);was=v;if(i&&d<1.25f&&i<360)continue;d=0;
      if(len(v-t)<2.9f||len(v-V2{44.3f,-163.0f})<3.4f||len(v-V2{46.7f,-169.2f})<2.6f){had=false;continue;}float g=G(v);V3 b{v.x,g,v.z};bool tall=q.f()<.17f;rod({b.x,g-.3f,b.z},{b.x+q.r(-.1f,.1f)*(tall?2:1),g+(tall?q.r(2.0f,2.9f):q.r(.95f,1.15f)),b.z+q.r(-.1f,.1f)*(tall?2:1)},.05f,.035f,5);
      if(had&&len(V2{b.x-last.x,b.z-last.z})<2.2f){for(float h:{.45f,.9f})rod({last.x,last.y+h+q.r(-.06f,.06f),last.z},{b.x,b.y+h+q.r(-.06f,.06f),b.z},.035f,.03f,5);rod({last.x,last.y+(q.f()<.5f?.1f:.88f),last.z},{b.x,b.y+.5f,b.z},.028f,.025f,4);}last=b;had=true;}}
  // hut and deck on the shoulder of the mound, to the tower's right as S29 sees them
  {V2 h{t.x-3.6f,t.z-1.2f};Place f(at(h.x,G(h),h.z,.75f));Paint p(ST,PLASTER);box(-1.5f,1.5f,-1.5f,2.0f,-1.2f,1.2f);Paint t2(hex(0xC9BFA8),ROOF);hip(-1.9f,1.9f,-1.6f,1.6f,2.0f,1.1f,1.5f);}
  {V2 h{44.3f,-163.0f};Place f(at(h.x,G(h)+.5f,h.z,2.36f));{Paint p(hex(0x8a7c64),PAINTWOOD);box(-4.6f,4.6f,-.2f,0,-2.2f,2.2f,3);for(int i=0;i<5;i++)for(int d=-1;d<=1;d+=2)rod({-4.4f+i*2.2f,-3,d*2.f},{-4.4f+i*2.2f,2.7f,d*2.f},.08f,.07f,6);for(int d=-1;d<=1;d+=2)for(int j=1;j<=2;j++)rod({-4.4f,j*.48f,d*2.f},{4.4f,j*.48f,d*2.f},.035f,.035f,4);}// striped awning, nearly flat, with a dark scalloped valance (S29; colours INFER)
   for(int i=0;i<16;i++){float a=-4.8f+.6f*i,b=a+.6f;Paint c(i&1?hex(0x9a8d78):hex(0x4a3f35),CLOTH);for(int d=-1;d<=1;d+=2)quad({a,2.75f,d*2.5f},{b,2.75f,d*2.5f},{b,3.1f,0},{a,3.1f,0},{0,1,.15f*d},2);}
   {Paint c(hex(0x3a312a),CLOTH);auto hang=[&](V3 a,V3 b,V3 n,int k){for(int i=0;i<k;i++){V3 p=a+(b-a)*((float)i/k),q=a+(b-a)*((i+1.f)/k),w=(q-p)*.25f,y{0,-.24f,0},z{0,-.38f,0};quad(p+y,q+y,q,p,n,2);quad(p+w+z,q-w+z,q+y,p+y,n,2);}};for(int d=-1;d<=1;d+=2){hang({-4.8f,2.76f,d*2.5f},{4.8f,2.76f,d*2.5f},{0,0,(float)d},24);hang({d*4.8f,2.76f,-2.5f},{d*4.8f,2.76f,2.5f},{(float)d,0,0},12);}}}
  {V2 h=M(677,389);Place f(at(h.x,G(h),h.z,.7f));{Paint p(hex(0x6f5f48),PAINTWOOD);box(-3,3,-2.8f,1.05f,-1.7f,1.7f);for(int i=0;i<4;i++)for(int d=-1;d<=1;d+=2)rod({-2.9f+i*1.93f,1,d*1.6f},{-2.9f+i*1.93f,2.6f,d*1.6f},.07f,.07f,6);}// a dark counter front with a row of pale rings, and a white cloth hung from the eaves (S29)
   {Paint k(hex(0x3b3128),PAINTWOOD);box(-3.04f,3.04f,.12f,.98f,-1.74f,1.74f);}{Paint w(hex(0xd9d2c2),PAINTWOOD);box(-3.12f,3.12f,.98f,1.09f,-1.82f,1.82f);auto ring=[&](V3 c,V3 u){for(int k=0;k<10;k++){float a=PI*k/5,b=PI*(k+1)/5;rod(c+u*(.25f*pfCos(a))+V3{0,.25f*pfSin(a),0},c+u*(.25f*pfCos(b))+V3{0,.25f*pfSin(b),0},.035f,.035f,4);}};for(int d=-1;d<=1;d+=2){for(int i=0;i<8;i++)ring({-2.59f+i*.74f,.55f,d*1.76f},{1,0,0});for(int i=0;i<4;i++)ring({d*3.06f,.55f,-1.11f+i*.74f},{0,0,1});}}
   {Paint c(hex(0xd8d2c4),CLOTH);for(int d=-1;d<=1;d+=2){quad({-3.5f,1.95f,d*2.2f},{3.5f,1.95f,d*2.2f},{3.5f,2.62f,d*2.2f},{-3.5f,2.62f,d*2.2f},{0,0,(float)d},2);quad({d*3.5f,1.95f,-2.2f},{d*3.5f,1.95f,2.2f},{d*3.5f,2.62f,2.2f},{d*3.5f,2.62f,-2.2f},{(float)d,0,0},2);}}Paint t2(hex(0x4d463d),ROOF);hip(-3.7f,3.7f,-2.4f,2.4f,2.6f,1.5f,2.3f);block4(3,1.7f);}
  // the grotto mouth, facing the main bridge, with dark blue water inside; its rock arch is DOCUMENTED, its depth INFER
  {V2 h=M(676.5f,398);Place f(at(h.x,G(h)-.3f,h.z,PI/2-.1f));{Paint p(RK,ROCK);arcadeWall(-2.2f,2.2f,-1,3.6f,1,3.0f,.1f,1.7f,true,2.6f,hex(0x1b3552),false,0);box(-2.2f,2.2f,3.3f,3.6f,-4,0,2);for(int s=-1;s<=1;s+=2)box(s*1.85f-.35f,s*1.85f+.35f,-1,3.4f,-4,-.02f,2);for(int i=0;i<26;i++){float a=PI*i/25;blob({2.75f*pfCos(a),.9f+2.7f*pfSin(a),r.r(-.5f,.1f)},{r.r(.45f,.8f),r.r(.4f,.7f),.6f},8,6,.36f,i+300);}for(int i=0;i<17;i++){float a=PI*i/16;blob({1.74f*pfCos(a),1.70f+1.74f*pfSin(a),.05f},{r.r(.36f,.46f),r.r(.34f,.44f),.26f},7,5,.36f,i+340);}for(int s=-1;s<=1;s+=2)for(int i=0;i<4;i++)blob({s*1.80f,i*.55f,.04f},{r.r(.28f,.4f),r.r(.3f,.4f),.24f},7,5,.36f,i+s+360);}{Paint w(hex(0x2d4f78),GLASS);quad({-1.5f,.36f,-2.5f},{1.5f,.36f,-2.5f},{1.5f,.36f,.0f},{-1.5f,.36f,.0f},{0,1,0});}block(-3.4f,3.4f,-4,.1f);}
  {V2 h=M(664.8f,397.6f);Place f(at(h.x,G(h),h.z,-.78f));Paint p(hex(0x6d5a44),BARK);for(int s=-1;s<=1;s+=2){for(int e=0;e<2;e++)rod({s*(1.8f+.5f*e),-.5f,0},{s*(1.8f+.5f*e),3.0f,0},.10f,.08f,6);rod({s*1.8f,.4f,0},{s*2.3f,2.4f,0},.05f,.05f,5);block(s*2.05f-.4f,s*2.05f+.4f,-.15f,.15f);}for(int k=0;k<10;k++){float a=PI*k/10,b=PI*(k+1)/10;for(int e=0;e<2;e++){float R=1.8f+.5f*e;rod({R*pfCos(a),3+R*.55f*pfSin(a),0},{R*pfCos(b),3+R*.55f*pfSin(b),0},.09f,.09f,6);}rod({1.8f*pfCos(a),3+.99f*pfSin(a),0},{2.3f*pfCos(b),3+1.265f*pfSin(b),0},.045f,.045f,4);}}
}
