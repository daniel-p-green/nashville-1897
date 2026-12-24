// Where visitors stand, sit and stroll. Everything is a function of time, so the same second always shows the same crowd.
#pragma once
#include "people.hpp"
struct Route{int first,n;}; struct Soul{float x,z,yaw,s,off,t0,sp;int route;u8 look,tint;}; // route <0: stays put
constexpr int MAXSOUL=2000; inline V2 gStep[24000]; inline int nStep=0; inline Route gRoute[260]; inline int nRoute=0; inline Soul gSoul[MAXSOUL]; inline int nSoul=0;
inline Inst gFolk[MAXSOUL]; struct Batch{int look,lod,first,n;}; inline Batch gBatch[NLOOK*2]; inline int nBatch=0;
// The main entrance, laid out by eye from plate 46: metres across and out from the middle of the gateway, which way each one faces
// (degrees round from looking straight in, to the right) and which figure. Who they are is a guess; where they press and that they face in is not.
struct Stand{float x,z,turn;u8 look;};
constexpr Stand GATE[]={{-5.0f,7.7f,95,9},{-4.2f,7.95f,-70,0},                                                      // the couple standing apart on the left
  {-2.7f,8.5f,-8,2},{-1.55f,8.7f,12,7},{-1.0f,9.45f,-14,1},{-2.1f,9.7f,22,6},{1.55f,7.2f,-60,11},                    // at the left-hand booth
  {-1.2f,7.0f,105,10},{-.35f,6.6f,-15,0},{.45f,7.0f,-110,6},{1.0f,6.2f,20,8},{-.7f,5.3f,5,7},{.2f,5.0f,115,13},{1.1f,4.9f,-95,4},{1.9f,5.4f,-65,2},{2.3f,6.4f,-20,3},{-1.6f,4.6f,-5,14},{-.3f,3.7f,15,1},{.8f,3.6f,-12,12},{1.8f,4.0f,-25,6},{-1.2f,3.3f,8,16}, // pressing in between the booths
  {2.0f,8.3f,35,5},{2.75f,8.0f,20,14},{3.0f,8.9f,-5,0},{4.0f,8.2f,-10,8},{4.9f,8.3f,-20,0},{5.5f,8.9f,-35,10},      // at the right-hand booth
  {-4.6f,4.3f,40,8},{-.25f,7.7f,70,22},{-4.9f,3.6f,15,15},{5.9f,5.0f,-40,11},{6.3f,4.2f,-75,7},                      // behind the booths
  {-2.9f,0,-4,13},{-2.1f,.3f,10,6},{1.0f,-.2f,-6,9},{1.9f,.2f,14,4},{3.0f,-.5f,-160,2},{.1f,-3.9f,4,11},{-.7f,-3.7f,-9,5}}; // passing between the piers
// The walk by the lake, after plate 42: metres right and ahead from the stop that looks over it. The plate gives the kinds of party and where they gather
// (women alone and with a boy near by, men in pairs, a dense knot at the bridge and another along the water); our ground differs, so the spots are fitted to it.
constexpr Stand WALK[]={{-1.6f,7.4f,-28,3},{-.85f,7.75f,-60,15},{-3.3f,9.5f,75,6},{5.6f,9.0f,-75,8},{4.85f,9.3f,65,9},{.3f,9.6f,-70,13},{-.45f,9.9f,60,8}, // near: a woman and a boy, a woman alone, men in pairs
  {-3.0f,12.0f,18,0},{-2.1f,12.6f,-65,14},{-3.7f,12.8f,80,5},{1.3f,11.55f,75,11},{2.0f,11.3f,5,4},{1.6f,12.3f,-48,7},{-6.9f,14.5f,-80,12},{-8.8f,14.9f,-60,3},{1.45f,10.8f,35,16},{2.5f,11.9f,-95,10}, // by the bridge
  {4.6f,12.0f,12,2},{5.4f,12.7f,-75,12},{6.1f,11.7f,60,6},{6.9f,12.4f,25,1},{7.7f,11.7f,-110,11},{5.3f,10.7f,100,0},{6.4f,10.3f,-85,14},{8.4f,12.4f,14,4},{7.2f,10.4f,-60,22},{4.2f,10.5f,70,13},{8.9f,11.0f,-35,5}, // along the water
  {-9.5f,14.4f,55,13},{-10.3f,14.9f,48,3},{-7.9f,14.5f,70,7},{-12.8f,16.0f,-20,8},{-13.6f,16.3f,150,6},{-15.2f,17.6f,40,10},{-15.9f,18.2f,55,0},{-17.4f,19.4f,20,2},{-18.2f,19.2f,30,14},{-19.0f,20.4f,170,11},{-7.2f,13.6f,30,4},{-6.4f,13.9f,42,21}}; // thinning out along the bank
// Vanity Fair: no photograph shows this lane from here. That people gathered at the show fronts is a guess from what the shows were for.
constexpr Stand LANE[]={{6.3f,14.2f,62,8},{5.6f,14.9f,70,0},{4.9f,15.9f,75,7},{6.4f,15.2f,80,12},{8.0f,12.9f,70,15},{5.7f,16.0f,85,10},{6.5f,16.3f,95,3},{9.0f,14.4f,100,11},{7.5f,11.0f,48,6},{5.2f,17.1f,100,1},{8.1f,14.0f,84,22}, // at the first show front
  {3.4f,18.5f,12,14},{4.25f,18.8f,-70,5},{8.4f,20.6f,40,9},{9.2f,21.2f,30,4},{10.0f,20.5f,60,2},{9.7f,22.2f,75,13},
  {.2f,15.6f,-30,0},{-.6f,15.9f,-18,8},{-1.8f,24.2f,-25,7},{-1.0f,24.7f,-95,10},{-.2f,24.1f,-12,21},
  {7.6f,27.4f,60,11},{8.4f,28.0f,-60,6},{9.3f,27.2f,50,14},{8.9f,29.2f,90,1},{9.9f,28.7f,80,8},{7.3f,28.9f,66,16},{10.2f,30.2f,100,4},{8.0f,30.4f,84,12},
  {2.6f,31.0f,8,3},{3.5f,31.3f,-85,13},{-1.6f,33.5f,-35,2},{-.8f,33.9f,-15,9},{6.2f,35.4f,30,0},{7.0f,36.0f,45,11},{7.9f,35.5f,20,5},{8.6f,36.6f,70,10}};
// The junction of walks by Lily Lake as plate 42 shows it, seen from where it was taken: metres right and ahead of the camera, worked out from where each pair of feet
// stands in the picture (good to about a metre in front, three at the back). Which figure stands for whom is a guess. The woman and the boy in front look at the lens in the plate; ours do not.
// The Official History (Justi 1898, p. 201) prints this same photograph more clearly under the title "Negro Day": it is most likely Emancipation Day, 22 September 1897, when Booker T. Washington spoke.
// The boy in front, the two men at the right and most of the group by the settee are Black, so those figures are too. The book says nearly as many white visitors came, so the crowd is mixed (the balance is INFER).
constexpr Stand PLATE42[]={{-3.5f,8.2f,-52,0},{-2.0f,8.75f,112,3},{-1.53f,8.45f,-62,21},{-2.9f,16.0f,118,8},{-2.2f,15.8f,-108,6},{-2.5f,20.8f,28,13},{-.75f,19.2f,112,12},{-.1f,19.4f,-118,14},{-1.7f,27.0f,-40,9}, // along the left of the walk
  {-8.5f,27.3f,60,11},{-7.0f,27.9f,95,5},{-6.2f,28.6f,-110,7},{-5.6f,27.8f,-70,13},{-5.1f,26.6f,120,3},{-4.45f,25.9f,-80,9},{-3.9f,26.7f,-60,6}, // by the bridge; in the plate 2 to 6 m farther along the same lines, where M01 has lawn
  {5.2f,13.45f,38,11},{5.72f,13.1f,-42,13}, // the two men at the right
  {5.9f,23.6f,120,11},{6.6f,22.6f,-112,7},{7.5f,23.4f,110,3},{8.2f,22.7f,-95,13},{8.0f,24.6f,30,5},{9.0f,23.9f,105,0},{9.8f,23.1f,-100,8},{5.4f,25.2f,75,6},{6.9f,25.8f,20,13},{8.9f,25.9f,-100,7},{10.6f,24.6f,15,11},{7.3f,27.4f,-35,14},{9.9f,26.8f,40,5},{10.9f,22.3f,-60,10},{6.2f,28.3f,5,22}, // the dense knot behind the settee
  {9.6f,20.2f,100,7},{10.3f,20.9f,-85,11},{9.2f,28.7f,20,3},{10.2f,28.8f,-30,13},{10.6f,27.8f,35,0},{4.3f,31.0f,-15,9},{5.1f,31.6f,-55,5}};
// the visitors on top of the grotto mound in plate 42, dark and light figures between the small conifers: degrees round the top, metres in from its edge, turn, look. Their number and places are read from a coarse halftone (INFER).
// The mound is closed to the walker, so these are the only people who stand on ground a visitor cannot reach
struct Crest{float round,in,turn;int look;}; constexpr Crest CREST42[]={{218,.9f,10,3},{211,.9f,-20,13},{203,1.0f,60,9},{190,.8f,0,11},{184,.9f,-60,6},{172,.9f,90,4},{166,1.1f,-70,14},{236,1.0f,-10,2},{243,1.1f,40,10},{128,1.0f,20,12},{120,1.1f,-50,7},{108,1.0f,0,8}};
inline int gLost42=0;inline u32 gTrod[1300*900/32+1]; inline int trodAt(float x,float z){int i=(int)(x+600),j=(int)(z+500);return i<0||j<0||i>=1300||j>=900?-1:j*1300+i;} // square metres that a route crosses
inline void crowdPlan(){ nStep=nRoute=nSoul=0;for(u32&v:gTrod)v=0;Rng r{1897};// nobody in front of the state's name on the Illinois bank
  auto lawn=[](float x,float z){auto&f=gSite[S_ILL];float dx=x-f.x,dz=z-f.z,u=abs_(dx*f.c+dz*f.s),w=dz*f.c-dx*f.s;return u>1.9f&&u<11.5f&&w>7&&w<15.5f;};auto open=[&](float x,float z){return planBase(x,z)<-.45f&&builtSd(x,z)>.9f&&walkable(x,z)&&sdGarden(x,z)>4&&waterSd(x,z)>.35f&&!lawn(x,z);};
  auto add=[&](float x,float z,float yaw,int look,int route=-1,float off=0,float t0=0,float sp=1){if(nSoul>=MAXSOUL)return;float s=isBoy(look)?r.r(.70f,.82f):isGirl(look)?r.r(.64f,.78f):r.r(.955f,1.05f)*(LOOKS[look].kind?1:.955f);gSoul[nSoul++]={x,z,yaw,s,off,t0,sp,route,(u8)look,(u8)r.r(205,255)};};
  auto lady_=[&]{return (int)(r.f()*7.99f);};auto gent_=[&]{return 8+(int)(r.f()*6.99f);};auto child_=[&]{float k=r.f();return k<.25f?LBOY:k<.5f?LBOY2:k<.75f?LGIRL:LGIRL2;};auto grown=[&]{return r.f()<.5f?lady_():gent_();};auto any=[&]{float q=r.f();return q<.47f?lady_():q<.93f?gent_():child_();};
  // no two of a party are the same figure, and only one of them has a parasol up
  auto shade=[](int l){return l==1||l==2||l==5||l==7;};
  // and of ten who might stand here, take the one whose double is farthest off
  auto cast=[&](u8*L,int n,float x,float z){for(int k=0;k<n;k++){float best=-1;for(int t=0;t<10;t++){int l=n==2&&k==1&&r.f()<.6f?(LOOKS[L[0]].kind?lady_():gent_()):n==1?grown():any();float far_=99;for(int j=0;j<k;j++)if(L[j]==l)far_=0;else if(shade(L[j])&&shade(l))far_=min_(far_,1.f);
    for(int i=0;i<nSoul;i++)if(gSoul[i].look==l)far_=min_(far_,len(V2{gSoul[i].x-x,gSoul[i].z-z}));if(far_>best){best=far_;L[k]=(u8)l;}}}};
  auto yawTo=[](float dx,float dz){return pfAtan2(-dx,dz);};
  auto trod=[](float x,float z){for(int k=0;k<9;k++){float e=k<4?1.3f:.95f,b=k*PI*.5f+(k<4?0:PI*.25f);if(k==8)e=0;int c=trodAt(x+e*pfCos(b),z+e*pfSin(b));if(c>=0&&gTrod[c>>5]>>(c&31)&1)return true;}return false;};
  auto roomy=[&](float x,float z,float m){for(int k=0;k<nSoul;k++)if(gSoul[k].route<0&&len(V2{gSoul[k].x-x,gSoul[k].z-z})<m)return false;return true;};
  // is this one looking into the lens of somebody who has just arrived at a stop?
  auto stares=[](float x,float z,float yaw){V2 f{-pfSin(yaw),pfCos(yaw)};for(auto&v:SIGHT){V2 to=M(v[0],v[1])-V2{x,z};float l=len(to);if(l<24&&dot(f,to)>.8f*l)return true;}return false;};
  // keep out from under the nose of somebody who has just arrived
  auto clear_=[](float x,float z){for(auto&v:SIGHT)if(len(M(v[0],v[1])-V2{x,z})<4.6f)return false;return true;};
  auto gap=[](int a,int b){int s=!LOOKS[a].kind+!LOOKS[b].kind;return s==2?.86f:s?.74f:.64f;};
  // a party comes whole or not at all, so that nobody is left talking to a gap
  auto party=[&](const float*px,const float*pz,const float*way,const u8*L,int n){for(int k=0;k<n;k++)if(!open(px[k],pz[k])||trod(px[k],pz[k])||!roomy(px[k],pz[k],.6f))return 0;for(int k=0;k<n;k++)add(px[k],pz[k],way[k],L[k]);return 1;};
  // a party side by side, looking at something, a little turned to one another
  auto watch=[&](float x,float z,V2 at_,int n){V2 d=at_-V2{x,z};d=d*(1/max_(len(d),.01f));u8 L[5];cast(L,n,x,z);float bend=r.r(.05f,.35f),side=-.4f*(n-1);int chat=r.f()<.45f?(int)(r.f()*n*.999f):-1;float px[5],pz[5],way[5];for(int k=0;k<n;k++){float a=(k-(n-1)*.5f),deep=n>2?r.r(-.34f,.34f):r.r(-.12f,.12f);if(k)side+=gap(L[k-1],L[k])+r.r(0,.14f);px[k]=x-d.z*side+d.x*deep;pz[k]=z+d.x*side+d.z*deep;way[k]=yawTo(d.x,d.z)-a*bend*2+r.r(-.25f,.25f)+(k!=chat?0.f:k?-.8f:.8f);}return party(px,pz,way,L,n);};
  // a party in a ring, talking; turned so that nobody faces a stop
  auto talk=[&](float x,float z,int n){u8 L[5];cast(L,n,x,z);float R=.40f+.10f*n,a0=0;for(int t=0;t<14;t++){a0=r.r(0,6.28f);bool bad=false;for(int k=0;k<n;k++){float a=a0+2*PI*k/n*(n==2?.8f:1);bad|=stares(x+R*pfCos(a),z+R*pfSin(a),yawTo(-pfCos(a),-pfSin(a)));}if(!bad)break;}
    float px[5],pz[5],way[5];for(int k=0;k<n;k++){float a=a0+2*PI*k/n*(n==2?.8f:1)+r.r(-.2f,.2f);px[k]=x+R*pfCos(a);pz[k]=z+R*pfSin(a);way[k]=yawTo(-pfCos(a),-pfSin(a))+r.r(-.3f,.3f);}return party(px,pz,way,L,n);};
  // the crowd at the main entrance (plate 46)
  {Place f(gSite[S_ENT]);for(auto&g:GATE){V3 p=W({g.x+r.r(-.12f,.12f),0,g.z+r.r(-.12f,.12f)});if(!walkable(p.x,p.z))continue;float a=g.turn*PI/180;V3 d=Wd({pfSin(a),0,-pfCos(a)});add(p.x,p.z,yawTo(d.x,d.z)+r.r(-.12f,.12f),g.look);}}for(int q=16;q<18;q++){auto&v=SIGHT[q];V2 e=M(v[0],v[1]),d=M(v[2],v[3])-e;d=d*(1/len(d));const Stand*L=q==16?WALK:LANE;int n=q==16?(int)(sizeof(WALK)/sizeof(Stand)):(int)(sizeof(LANE)/sizeof(Stand));
    for(int k=0;k<n;k++){const Stand&g=L[k];float x=e.x+d.x*g.z-d.z*g.x+r.r(-.08f,.08f),z=e.z+d.z*g.z+d.x*g.x+r.r(-.08f,.08f);if(!walkable(x,z)||waterSd(x,z)<.5f||builtSd(x,z)<.5f)continue;float a=g.turn*PI/180;add(x,z,yawTo(d.x*pfCos(a)-d.z*pfSin(a),d.z*pfCos(a)+d.x*pfSin(a))+r.r(-.1f,.1f),g.look);}}
  int gated=nSoul;auto past=[&](float x,float z){for(int k=0;k<gated;k++)if(len(V2{gSoul[k].x-x,gSoul[k].z-z})<1.8f)return false;return waterSd(x,z)>1.3f;};
  // routes: follow the walks, always choosing the smoothest way that keeps clear of the edges
  auto stroll=[&](float x,float z,int most){if(!open(x,z)||!clear_(x,z)||!past(x,z)||planSd(x,z)>-.9f||s36Cone(x,z)||nRoute>=250||nStep>=23800)return;for(int i=0;i<nRoute;i++){V2 q=gStep[gRoute[i].first];if(len(V2{q.x-x,q.z-z})<9)return;}
    int f=nStep;float a=0;{float best=-1;for(int k=0;k<16;k++){float b=k*PI/8,d=0;while(d<30&&open(x+pfCos(b)*d,z+pfSin(b)*d))d+=1;if(d>best){best=d;a=b;}}if(best<8)return;}
    int n=0;while(n<100){gStep[nStep++]={x,z};n++;float bs=1e9f,ba=0;bool ok=false;for(int k=-6;k<=6;k++){float b=a+k*.10f;float cx=pfCos(b),cz=pfSin(b);if(!open(x+cx,z+cz)||!open(x+cx*2.5f,z+cz*2.5f)||!clear_(x+cx,z+cz)||!past(x+cx,z+cz))continue;float c=abs_((float)k)*.10f+max_(0.f,planSd(x+cx*3,z+cz*3)+1.3f)*.5f+(trod(x+cx*2,z+cz*2)?.35f:0.f);if(abs_(floorAt(x+cx,z+cz)-floorAt(x,z))>.35f)continue;if(c<bs){bs=c;ba=b;ok=true;}}if(!ok)break;a=ba;x+=pfCos(a);z+=pfSin(a);if(s36Cone(x,z))break;}
    if(n<26){nStep=f;return;}for(int it=0;it<3;it++)for(int i=1;i+1<n;i++)gStep[f+i]=gStep[f+i]*.5f+(gStep[f+i-1]+gStep[f+i+1])*.25f;gRoute[nRoute]={f,n};for(int i=0;i<n;i++){int c=trodAt(gStep[f+i].x,gStep[f+i].z);if(c>=0)gTrod[c>>5]|=1u<<(c&31);}
    int parties=1+(r.f()<.75f)+(r.f()<.4f)+(most>3);float sp=r.r(.82f,1.12f),from=r.r(0,2.f*n),put[4];int np=0;for(int p=0;p<parties;p++){float t0=from+2.f*n*(p+r.r(0,.45f))/parties,q=r.f();t0-=floor_(t0/(2.f*n))*(2.f*n); // one pace for each walk, so that nobody walks through the party in front

      V2 at_{};{float L=n-1.f,d=t0+6*sp*1.12f;d-=floor_(d/(2*L))*(2*L);bool back=d>L;float e=back?2*L-d:d;int k=(int)clamp(e,0.f,L-1);at_=gStep[f+k];V2 dir=gStep[f+k+1]-at_;if(back)dir=dir*-1;for(auto&v:SIGHT){V2 to=M(v[0],v[1])-at_;float l=len(to);if(l<22&&dot(dir,to)>.45f*l*len(dir)){t0=2*L-d-6*sp*1.12f;t0+=t0<0?2*L:0;break;}}bool full=false;for(int k=0;k<np;k++){float g=abs_(put[k]-t0);full|=min_(g,2*L-g)<2.4f;}if(full)continue;put[np++]=t0;} // near a stop, set out walking away from it, not into the lens
      if(q<.52f){add(at_.x,at_.z,0,lady_(),nRoute,-.36f,t0,sp);add(at_.x,at_.z,0,gent_(),nRoute,.36f,t0+.12f,sp);if(r.f()<.22f)add(at_.x,at_.z,0,child_(),nRoute,0,t0-.95f,sp);}else if(q<.72f){int l=lady_();int m=l;while(m==l||(shade(l)&&shade(m)))m=lady_();add(at_.x,at_.z,0,l,nRoute,-.42f,t0,sp);add(at_.x,at_.z,0,m,nRoute,.42f,t0+.15f,sp);}else add(at_.x,at_.z,0,any(),nRoute,r.r(-.3f,.3f),t0,sp);}nRoute++;};
  // some set out within sight of each stop, the rest anywhere
  for(auto&v:SIGHT){V2 e=M(v[0],v[1]),d=M(v[2],v[3])-e;d=d*(1/len(d));for(int k=0;k<40;k++){float f=r.r(9,34),s=f*r.r(-.55f,.55f);stroll(e.x+d.x*f-d.z*s,e.z+d.z*f+d.x*s,4);}}
  for(int tries=0;tries<9000&&nSoul<680;tries++){float x=r.r(-545,640),z=r.r(-465,385);stroll(x,z,3);}
  // a crush: several parties shoulder to shoulder, all drawn by one thing
  auto mass=[&](float x,float z,V2 at_,int parties){V2 v=at_-V2{x,z};v=v*(15/max_(len(v),.01f));for(int k=0,got=0;k<80&&got<parties;k++){float a=r.r(0,2*PI),q=sqrt_(r.f())*(1.2f+parties*.62f),px=x+q*pfCos(a),pz=z+q*pfSin(a),c=r.f();if(!open(px,pz)||!clear_(px,pz)||trod(px,pz)||!roomy(px,pz,1.25f))continue;
    int n=1+(int)(r.f()*2.4f);V2 w=c<.6f?at_:V2{px,pz}+(c<.8f?V2{-v.z,v.x}:V2{v.z,-v.x});if(c<.35f)got+=talk(px,pz,2+(int)(r.f()*1.6f));else if(!stares(px,pz,yawTo(w.x-px,w.z-pz)))got+=watch(px,pz,w,n);}};
  // two at every stop, a large and a small, on either hand; where water or lawn lies in front, they gather at the foot of what is being looked at
  for(int q=1;q<(int)(sizeof(SIGHT)/sizeof(SIGHT[0]));q++){if(q==16||q==17)continue;auto&v=SIGHT[q];V2 e=M(v[0],v[1]),t=M(v[2],v[3]),d=t-e;d=d*(1/len(d));int hand=r.f()<.5f?-1:1,got=0;
    for(int k=0;k<700&&got<2;k++){float f=r.r(14,40.f),s=r.r(.20f,.60f)*hand*(got?-1:1)*f,x=e.x+d.x*f-d.z*s,z=e.z+d.z*f+d.x*s;if(!open(x,z)||planSd(x,z)>-1.6f||s36Cone(x,z)||!roomy(x,z,4.f))continue;mass(x,z,t,got?3:6);got++;}
    if(got<2)for(int k=0,g=0;k<9000&&g<34;k++){float a=r.r(0,2*PI),R=r.r(0,62.f),x=t.x+R*pfCos(a),z=t.z+R*pfSin(a),b=builtSd(x,z);if(b<1.3f||b>9||!open(x,z)||dot(e-t,V2{x,z}-t)<-6*len(e-t)||s36Cone(x,z)||trod(x,z)||!roomy(x,z,2.4f))continue;g+=r.f()<.5f?talk(x,z,2+(int)(r.f()*2.4f)):watch(x,z,t,1+(int)(r.f()*2.5f));}}
  // leaning on the rails of the footbridges, with the middle left free to walk (plate 42)
  for(int k=0;k<nDeck;k++)if(gDeck[k].kind==0){const Deck&D=gDeck[k];V2 e=D.b-D.a;float L=len(e);V2 u=e*(1/L),o{-u.z,u.x};int s=r.f()<.5f?-1:1;for(float q=L*.2f+r.r(0,1.5f);q<L*.78f;q+=r.r(4.f,6.5f),s=-s){int n=2+(int)(r.f()*2.2f);u8 L2[4];{V2 p=D.a+u*q;cast(L2,n,p.x,p.z);}int chat=(int)(r.f()*n*.99f);float w=0;for(int j=0;j<n;j++){if(j)w+=gap(L2[j-1],L2[j]);if(q+w>L*.9f)break;V2 p=D.a+u*(q+w)+o*(s*(D.hw-.55f));V2 f=j==chat?o*(s*.35f)+u*(j?-1.f:1.f):o*(float)s;add(p.x,p.z,yawTo(f.x,f.z)+r.r(-.4f,.4f),L2[j]);}}}
  // sightseers in the middle distance of every stop: most look at what the stop looks at, some talk, and the middle of the view stays open
  for(int q=0;q<(int)(sizeof(SIGHT)/sizeof(SIGHT[0]));q++){auto&v=SIGHT[q];V2 e=M(v[0],v[1]),t=M(v[2],v[3]),d=t-e;d=d*(1/len(d));int want_=q==16||q==17?0:q?7:3,got=0;for(int k=0;k<900&&got<want_;k++){float f=r.r(7.5f,38.f),s=r.r(.20f,.62f)*(k&1?-1:1)*f,x=e.x+d.x*f-d.z*s,z=e.z+d.z*f+d.x*s;if(!open(x,z)||s36Cone(x,z)||trod(x,z)||!roomy(x,z,2.6f))continue;int n=2+(int)(r.f()*2.4f);float c=r.f();V2 w=t;if(c>.35f){V2 to=t-V2{x,z};to=to*(15/max_(len(to),.01f));w=V2{x,z}+(k&2?V2{-to.z,to.x}:V2{to.z,-to.x});if(stares(x,z,yawTo(w.x-x,w.z-z)))w=t;}got+=c<.60f?watch(x,z,w,n):talk(x,z,n);}}
  // along the water, looking at it (plate 42)
  for(int i=0,got=0;i<20000&&got<56;i++){float x=r.r(-230,330),z=r.r(-330,350),w=waterSd(x,z);if(w>7||w<.8f||!open(x,z)||s36Cone(x,z)||trod(x,z)||!roomy(x,z,4.2f))continue;float h=.8f;V2 g{waterSd(x-h,z)-waterSd(x+h,z),waterSd(x,z-h)-waterSd(x,z+h)};if(len(g)<.2f)continue;V2 to=V2{x,z}+g*(20/len(g));if(stares(x,z,yawTo(g.x,g.z)))continue;got+=watch(x,z,to,1+(int)(r.f()*2.9f));}
  // knots of people talking, thicker near the great doors
  static short knot[1400];int knots=0,knotEnd;
  for(int i=0;i<60000&&nSoul<1780;i++){bool mid=i%4!=0;float x=mid?r.r(-230,330):r.r(-545,640),z=mid?r.r(-330,350):r.r(-465,385);if(!open(x,z)||!clear_(x,z)||s36Cone(x,z)||trod(x,z)||sightSd(x,z)<-4.f&&r.f()<.6f)continue;float b=builtSd(x,z);if(r.f()>(b<16?.55f:.05f)||!roomy(x,z,5.f))continue;int was=nSoul;if(talk(x,z,2+(int)(r.f()*2.6f))&&knots<1400)knot[knots++]=(short)was;}knotEnd=nSoul;
  // half the benches are taken
  for(int i=0;i<gSeats&&nSoul<MAXSOUL-4;i++){if(r.f()<.42f)continue;float x=gSeat[i].x,z=gSeat[i].z,e=.6f;V2 g{planSd(x+e,z)-planSd(x-e,z),planSd(x,z+e)-planSd(x,z-e)};float yaw=pfAtan2(g.x,-g.z);Place f(at(x,0,z,yaw));int n=1+(r.f()<.55f);float o=r.r(-.5f,.1f);for(int k=0;k<n;k++){V3 p=W({o+k*.62f,0,.04f});add(p.x,p.z,yaw,LSIT+((k+i)%4));}}
  // plate 42 comes last, so that it moves nobody elsewhere; whoever would stand or walk through it, or through the new bed, gives way
  {constexpr int N=sizeof(PLATE42)/sizeof(Stand);V2 at_[N];int n=0,who[N];for(int k=0;k<N;k++){V2 p=at42(PLATE42[k].z,PLATE42[k].x);if(!walkable(p.x,p.z)||planSd(p.x,p.z)>-.3f||waterSd(p.x,p.z)<.6f||len(p-SEAT42)<.9f){gLost42++;continue;}who[n]=k;at_[n++]=p;}
   bool gone[260]={};for(int i=0;i<nRoute;i++)for(int j=0;j<gRoute[i].n&&!gone[i];j++){V2 q=gStep[gRoute[i].first+j];if(bed42(q.x,q.z)<1.1f||len(q-SEAT42)<1.6f)gone[i]=true;for(int k=0;k<n&&!gone[i];k++)gone[i]=len(q-at_[k])<1.45f;}
   // a group goes whole, so that nobody is left talking to a gap
   static bool away[MAXSOUL];constexpr int NC=sizeof(CREST42)/sizeof(Crest);V2 top[NC];int nc=0,whoC[NC];for(int k=0;k<NC;k++){V2 p=crestEdge(CREST42[k].round*PI/180,CREST42[k].in);if(len(p-M(698,389.5f))<2.7f||len(p-V2{44.3f,-163.0f})<2.6f||len(p-V2{46.7f,-169.2f})<2.6f){gLost42++;continue;}whoC[nc]=k;top[nc++]=p;}int need=n+4+nc+36;for(int i=0;i<nSoul;i++){const Soul&s=gSoul[i];bool out=false;if(s.route>=0)out=gone[s.route];else if(s.look<LSIT||isBoy(s.look)||isGirl(s.look)){V2 q{s.x,s.z};out=bed42(q.x,q.z)<.3f||len(q-SEAT42)<1.3f;for(int k=0;k<n&&!out;k++)out=len(q-at_[k])<2.1f;}away[i]=out;need-=out;}
   // the total stays as it was: as many more as plate 42 needs leave from the knots farthest from every stop
   while(need>0){int far_=-1;float best=0;for(int k=0;k<knots;k++){const Soul&s=gSoul[knot[k]];if(away[knot[k]])continue;float d=len(EYE42-V2{s.x,s.z});for(auto&v:SIGHT)d=min_(d,len(M(v[0],v[1])-V2{s.x,s.z}));if(d>best){best=d;far_=k;}}if(far_<0)break;for(int i=knot[far_],e=far_+1<knots?knot[far_+1]:knotEnd;i<e;i++){need-=!away[i];away[i]=true;}}
   int m=0;for(int i=0;i<nSoul;i++)if(!away[i]){Soul s=gSoul[i];gSoul[m++]=s;}
   nSoul=m;V2 d=AIM42-EYE42;for(int k=0;k<n;k++){float a=PLATE42[who[k]].turn*PI/180;add(at_[k].x,at_[k].z,yawTo(d.x*pfCos(a)-d.z*pfSin(a),d.z*pfCos(a)+d.x*pfSin(a)),PLATE42[who[k]].look);}
   for(int k=0;k<nc;k++){V2 c{45.f,-165.5f},v=top[k]-c;float a=CREST42[whoC[k]].turn*PI/180;add(top[k].x,top[k].z,yawTo(v.x*pfCos(a)-v.z*pfSin(a),v.z*pfCos(a)+v.x*pfSin(a)),CREST42[whoC[k]].look);}
   // the places left over go to the far shore below the Negro Building, where plate 42 shows a close line of people (places INFER)
   {Rng q{1842};auto free_=[&](float x,float z,int but){if(planSd(x,z)>-.3f||!walkable(x,z)||waterSd(x,z)<.7f||waterSd(x,z)>26||sdGarden(x,z)<3||builtSd(x,z)<1)return false;for(auto&v:SIGHT)if(len(M(v[0],v[1])-V2{x,z})<24)return false;for(int j=0;j<nStep;j++)if(len(gStep[j]-V2{x,z})<1.3f)return false;for(int j=0;j<nSoul;j++)if(j!=but&&gSoul[j].route<0&&len(V2{gSoul[j].x-x,gSoul[j].z-z})<1.4f)return false;return true;};
    for(int i=0;i<9000&&nSoul<1992;i++){float x=q.r(112,176),z=q.r(-165,-80);if(!free_(x,z,-1))continue;V2 c{45.f-x,-165.f-z};float a=yawTo(c.x,c.z)+q.r(-.7f,.7f);add(x,z,a,(int)q.r(2,15.9f));V2 w=c*(1/len(c));x-=w.z*.75f;z+=w.x*.75f;if(nSoul<1992&&free_(x,z,nSoul-1))add(x,z,a+q.r(-.3f,.3f),(int)q.r(2,15.9f));}} // mostly couples looking over the water
   // whoever still looks straight at somebody arriving at a stop turns a little aside
   for(int i=0;i<nSoul;i++){Soul&s=gSoul[i];if(s.route>=0)continue;for(auto&v:SIGHT){V2 e=M(v[0],v[1]),d=M(v[2],v[3])-e,to=e-V2{s.x,s.z},f{-pfSin(s.yaw),pfCos(s.yaw)};float l=len(to);if(l<22&&dot(d,to)<-.6f*len(d)*l&&dot(f,to)>.88f*l){s.yaw+=f.x*to.z-f.z*to.x>0?-.55f:.55f;break;}}}
   Place f(at(SEAT42.x,0,SEAT42.z,SEATYAW42));for(int k=0;k<4;k++){V3 p=W({-.80f+k*.535f,0,.04f});add(p.x,p.z,SEATYAW42,LSIT+(k*3+1)%4);}}}
// place everyone for this instant, nearest detail first; returns how many are drawn. A close-up figure costs as much as eleven distant ones, so only the
// nearest few get it, and somebody facing you comes before somebody with their back to you.
inline int crowdPose(float t,const V3&eye,float reach,float close,bool lone){static Inst tmp[MAXSOUL];static u8 bin[MAXSOUL];int n=0,cnt[NLOOK*2]={};constexpr int MOST=48;float bestD[MOST];int bestI[MOST],nb=0,cap=close>40?MOST:close>=26?28:close>=20?20:12;
  if(!lone)for(int i=0;i<nSoul;i++){const Soul&s=gSoul[i];float x=s.x,z=s.z,yaw=s.yaw;u8 ph=0;
    if(s.route>=0){const Route&R=gRoute[s.route];float L=(float)(R.n-1),d=s.t0+t*s.sp*1.12f;d-=floor_(d/(2*L))*(2*L);bool back=d>L;if(back)d=2*L-d;int k=(int)min_(d,L-1.001f);float f=d-k;const V2*q=gStep+R.first;V2 a=q[k],b=q[k+1],c=q[min_(k+2,R.n-1)];V2 dir=(b-a)*(1-f)+(c-b+(c.x==b.x&&c.z==b.z?b-a:V2{0,0}))*f;float l=max_(len(dir),1e-4f);dir=dir*(1/l);
      float end=min_(d,L-d),off=s.off+(back?-.70f:.70f)*clamp(end*.4f,0.f,1.f);x=mix(a.x,b.x,f)-dir.z*off;z=mix(a.z,b.z,f)+dir.x*off; // keep to the right, and come round in a small loop at the end of the walk
      if(back)dir=dir*-1;yaw=pfAtan2(-dir.x,dir.z)+(back==(d>L*.5f)?-1:1)*PI*.5f*clamp(1-end*1.6f,0.f,1.f);ph=(u8)(1+(i*37)%250);}
    float dx=x-eye.x,dz=z-eye.z,d=sqrt_(dx*dx+dz*dz);if(d>reach)continue;if(d<1.25f){if(d<.35f)continue;float k=(1.25f-d)/d;x+=dx*k;z+=dz*k;}
    int look=s.look;if(d<=close){float key=d*(1.12f+.18f*(-pfSin(yaw)*dx+pfCos(yaw)*dz)/max_(d,.3f));if(nb<cap||key<bestD[nb-1]){int k=nb<cap?nb++:nb-1;for(;k&&key<bestD[k-1];k--){bestD[k]=bestD[k-1];bestI[k]=bestI[k-1];}bestD[k]=key;bestI[k]=n;}}
    tmp[n]={x,floorAt(x,z)+.008f,z,yaw,s.s,s.s,s.s,{s.tint,s.tint,s.tint,ph}};bin[n]=(u8)(look*2+1);n++;}
  for(int k=0;k<nb;k++)bin[bestI[k]]&=0xfe;for(int i=0;i<n;i++)cnt[bin[i]]++;
  int at_[NLOOK*2],o=0;nBatch=0;for(int k=0;k<NLOOK*2;k++){at_[k]=o;if(cnt[k])gBatch[nBatch++]={k/2,k&1,o,cnt[k]};o+=cnt[k];}for(int i=0;i<n;i++)gFolk[at_[bin[i]]++]=tmp[i];return n;}
