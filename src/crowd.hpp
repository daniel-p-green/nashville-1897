// Where visitors stand, sit and stroll. Everything is a function of time, so the same second always shows the same crowd.
#pragma once
#include "people.hpp"
struct Route{int first,n;}; struct Soul{float x,z,yaw,s,off,t0,sp;int route;u8 look,tint;}; // route <0: stays put
constexpr int MAXSOUL=2000; inline V2 gStep[24000]; inline int nStep=0; inline Route gRoute[260]; inline int nRoute=0; inline Soul gSoul[MAXSOUL]; inline int nSoul=0;
inline Inst gFolk[MAXSOUL]; struct Batch{int look,lod,first,n;}; inline Batch gBatch[NLOOK*2]; inline int nBatch=0;
// The main entrance, laid out by eye from plate 46: metres across and out from the middle of the gateway, which way each one faces
// (degrees round from looking straight in, to the right) and which figure. Who they are is a guess; where they press and that they face in is not.
struct Stand{float x,z,turn;u8 look;};
constexpr Stand GATE[]={{-6.7f,7.6f,35,9},{-5.7f,7.9f,-30,0},                                                      // the couple standing apart on the left
  {-2.7f,8.5f,-8,2},{-1.55f,8.7f,12,7},{-.85f,9.9f,-14,1},{-.15f,9.5f,-30,6},{-3.6f,8.3f,25,11},                    // at the left-hand booth
  {-1.2f,7.0f,10,10},{-.35f,6.6f,-15,0},{.45f,7.0f,-50,5},{1.0f,6.2f,20,8},{-.7f,5.3f,5,7},{.2f,5.0f,-10,13},{1.1f,4.9f,30,4},{1.9f,5.4f,-65,2},{2.3f,6.4f,-20,3},{-1.6f,4.6f,-5,14},{-.3f,3.7f,15,1},{.8f,3.6f,-12,12},{1.8f,4.0f,-25,6},{-1.2f,3.3f,8,16}, // pressing in between the booths
  {2.0f,8.3f,35,1},{2.75f,8.0f,20,14},{3.0f,8.9f,-5,0},{4.0f,8.2f,-10,8},{4.9f,8.3f,-20,5},{5.5f,8.9f,-35,10},      // at the right-hand booth
  {-4.6f,4.3f,40,8},{-5.3f,4.9f,75,3},{-4.9f,3.6f,15,15},{5.9f,5.0f,-40,11},{6.3f,4.2f,-75,7},                      // behind the booths
  {-2.9f,0,-4,13},{-2.1f,.3f,10,6},{1.0f,-.2f,-6,9},{1.9f,.2f,14,4},{3.0f,-.5f,-160,2},{.1f,-3.9f,4,11},{-.7f,-3.7f,-9,5}}; // passing between the piers
inline u32 gTrod[1300*900/32+1]; inline int trodAt(float x,float z){int i=(int)(x+600),j=(int)(z+500);return i<0||j<0||i>=1300||j>=900?-1:j*1300+i;} // square metres that a route crosses
inline void crowdPlan(){ nStep=nRoute=nSoul=0;for(u32&v:gTrod)v=0;Rng r{1897};auto open=[&](float x,float z){return planSd(x,z)<-.45f&&builtSd(x,z)>.9f&&walkable(x,z)&&sdGarden(x,z)>4;};
  auto add=[&](float x,float z,float yaw,int look,int route=-1,float off=0,float t0=0,float sp=1){if(nSoul>=MAXSOUL)return;float s=isBoy(look)?r.r(.70f,.82f):isGirl(look)?r.r(.64f,.78f):r.r(.955f,1.05f)*(LOOKS[look].kind?1:.955f);gSoul[nSoul++]={x,z,yaw,s,off,t0,sp,route,(u8)look,(u8)r.r(205,255)};};
  auto lady_=[&]{return (int)(r.f()*7.99f);};auto gent_=[&]{return 8+(int)(r.f()*6.99f);};auto child_=[&]{float k=r.f();return k<.25f?LBOY:k<.5f?LBOY2:k<.75f?LGIRL:LGIRL2;};auto any=[&]{float q=r.f();return q<.47f?lady_():q<.93f?gent_():child_();};
  // no two of a party are the same figure, and only one of them has a parasol up
  auto shade=[](int l){return l==0||l==2||l==5||l==6;};
  auto cast=[&](u8*L,int n){for(int k=0;k<n;k++)for(int t=0;t<12;t++){L[k]=(u8)(n==2&&k==1&&r.f()<.6f?(LOOKS[L[0]].kind?lady_():gent_()):any());bool same=false;for(int j=0;j<k;j++)same|=L[j]==L[k]||(shade(L[j])&&shade(L[k]));if(!same)break;}};
  auto yawTo=[](float dx,float dz){return pfAtan2(-dx,dz);};
  auto trod=[](float x,float z){for(int k=0;k<5;k++){int c=trodAt(x+(k==1)*.7f-(k==2)*.7f,z+(k==3)*.7f-(k==4)*.7f);if(c>=0&&gTrod[c>>5]>>(c&31)&1)return true;}return false;};
  auto roomy=[&](float x,float z,float m){for(int k=0;k<nSoul;k++)if(gSoul[k].route<0&&len(V2{gSoul[k].x-x,gSoul[k].z-z})<m)return false;return true;};
  // is this one looking into the lens of somebody who has just arrived at a stop?
  auto stares=[](float x,float z,float yaw){V2 f{-pfSin(yaw),pfCos(yaw)};for(auto&v:SIGHT){V2 to=M(v[0],v[1])-V2{x,z};float l=len(to);if(l<24&&dot(f,to)>.8f*l)return true;}return false;};
  // keep out from under the nose of somebody who has just arrived
  auto clear_=[](float x,float z){for(auto&v:SIGHT)if(len(M(v[0],v[1])-V2{x,z})<4.6f)return false;return true;};
  // a party side by side, looking at something, a little turned to one another
  auto watch=[&](float x,float z,V2 at_,int n){V2 d=at_-V2{x,z};d=d*(1/max_(len(d),.01f));u8 L[5];cast(L,n);float bend=r.r(.05f,.35f);int chat=r.f()<.45f?(int)(r.f()*n*.999f):-1;for(int k=0;k<n;k++){float a=(k-(n-1)*.5f),w=.74f,deep=n>2?r.r(-.34f,.34f):r.r(-.12f,.12f),px=x-d.z*a*w+d.x*deep+r.r(-.08f,.08f),pz=z+d.x*a*w+d.z*deep+r.r(-.08f,.08f);if(open(px,pz)&&!trod(px,pz))add(px,pz,yawTo(d.x,d.z)-a*bend*2+r.r(-.25f,.25f)+(k!=chat?0.f:k?-.8f:.8f),L[k]);}};
  // a party in a ring, talking; turned so that nobody faces a stop
  auto talk=[&](float x,float z,int n){u8 L[5];cast(L,n);float R=.40f+.10f*n,a0=0;for(int t=0;t<14;t++){a0=r.r(0,6.28f);bool bad=false;for(int k=0;k<n;k++){float a=a0+2*PI*k/n*(n==2?.8f:1);bad|=stares(x+R*pfCos(a),z+R*pfSin(a),yawTo(-pfCos(a),-pfSin(a)));}if(!bad)break;}
    for(int k=0;k<n;k++){float a=a0+2*PI*k/n*(n==2?.8f:1)+r.r(-.2f,.2f),px=x+R*pfCos(a),pz=z+R*pfSin(a);if(open(px,pz)&&!trod(px,pz))add(px,pz,yawTo(-pfCos(a),-pfSin(a))+r.r(-.3f,.3f),L[k]);}};
  // routes: follow the walks, always choosing the smoothest way that keeps clear of the edges
  auto stroll=[&](float x,float z,int most){if(!open(x,z)||!clear_(x,z)||planSd(x,z)>-.9f||s36Cone(x,z)||nRoute>=250||nStep>=23800)return;for(int i=0;i<nRoute;i++){V2 q=gStep[gRoute[i].first];if(len(V2{q.x-x,q.z-z})<9)return;}
    int f=nStep;float a=0;{float best=-1;for(int k=0;k<16;k++){float b=k*PI/8,d=0;while(d<30&&open(x+pfCos(b)*d,z+pfSin(b)*d))d+=1;if(d>best){best=d;a=b;}}if(best<8)return;}
    int n=0;while(n<100){gStep[nStep++]={x,z};n++;float bs=1e9f,ba=0;bool ok=false;for(int k=-6;k<=6;k++){float b=a+k*.10f;float cx=pfCos(b),cz=pfSin(b);if(!open(x+cx,z+cz)||!open(x+cx*2.5f,z+cz*2.5f)||!clear_(x+cx,z+cz))continue;float c=abs_((float)k)*.10f+max_(0.f,planSd(x+cx*3,z+cz*3)+1.3f)*.5f;if(abs_(floorAt(x+cx,z+cz)-floorAt(x,z))>.35f)continue;if(c<bs){bs=c;ba=b;ok=true;}}if(!ok)break;a=ba;x+=pfCos(a);z+=pfSin(a);if(s36Cone(x,z))break;}
    if(n<26){nStep=f;return;}for(int it=0;it<3;it++)for(int i=1;i+1<n;i++)gStep[f+i]=gStep[f+i]*.5f+(gStep[f+i-1]+gStep[f+i+1])*.25f;gRoute[nRoute]={f,n};for(int i=0;i<n;i++){int c=trodAt(gStep[f+i].x,gStep[f+i].z);if(c>=0)gTrod[c>>5]|=1u<<(c&31);}
    int parties=1+(r.f()<.75f)+(r.f()<.4f)+(most>3);for(int p=0;p<parties;p++){float t0=r.r(0,2.f*n),sp=r.r(.82f,1.12f),q=r.f();
      {float L=n-1.f,d=t0+6*sp*1.12f;d-=floor_(d/(2*L))*(2*L);bool back=d>L;float e=back?2*L-d:d;int k=(int)clamp(e,0.f,L-1);V2 at_=gStep[f+k],dir=gStep[f+k+1]-at_;if(back)dir=dir*-1;for(auto&v:SIGHT){V2 to=M(v[0],v[1])-at_;float l=len(to);if(l<22&&dot(dir,to)>.45f*l*len(dir)){t0=2*L-d-6*sp*1.12f;t0+=t0<0?2*L:0;break;}}} // near a stop, set out walking away from it, not into the lens
      if(q<.52f){add(0,0,0,lady_(),nRoute,-.31f,t0,sp);add(0,0,0,gent_(),nRoute,.31f,t0+.12f,sp);if(r.f()<.22f)add(0,0,0,child_(),nRoute,-.80f,t0-.3f,sp);}else if(q<.72f){int l=lady_();add(0,0,0,l,nRoute,-.33f,t0,sp);add(0,0,0,(l+1+(int)(r.f()*5.9f))%8,nRoute,.33f,t0+.15f,sp);}else add(0,0,0,any(),nRoute,r.r(-.3f,.3f),t0,sp);}nRoute++;};
  // some set out within sight of each stop, the rest anywhere
  for(auto&v:SIGHT){V2 e=M(v[0],v[1]),d=M(v[2],v[3])-e;d=d*(1/len(d));for(int k=0;k<40;k++){float f=r.r(9,34),s=f*r.r(-.55f,.55f);stroll(e.x+d.x*f-d.z*s,e.z+d.z*f+d.x*s,4);}}
  for(int tries=0;tries<9000&&nSoul<680;tries++){float x=r.r(-545,640),z=r.r(-465,385);stroll(x,z,3);}
  // the crowd at the main entrance (plate 46)
  {Place f(gSite[S_ENT]);for(auto&g:GATE){V3 p=W({g.x+r.r(-.12f,.12f),0,g.z+r.r(-.12f,.12f)});if(!walkable(p.x,p.z))continue;float a=g.turn*PI/180;V3 d=Wd({pfSin(a),0,-pfCos(a)});add(p.x,p.z,yawTo(d.x,d.z)+r.r(-.12f,.12f),g.look);}}
  // a crush: several parties shoulder to shoulder, all drawn by one thing
  auto mass=[&](float x,float z,V2 at_,int parties){for(int k=0,got=0;k<60&&got<parties;k++){float a=r.r(0,2*PI),q=sqrt_(r.f())*(1.2f+parties*.62f),px=x+q*pfCos(a),pz=z+q*pfSin(a);if(!open(px,pz)||!clear_(px,pz)||!roomy(px,pz,1.15f))continue;watch(px,pz,at_,1+(int)(r.f()*2.4f));got++;}};
  for(int q=1;q<(int)(sizeof(SIGHT)/sizeof(SIGHT[0]));q++){auto&v=SIGHT[q];V2 e=M(v[0],v[1]),t=M(v[2],v[3]),d=t-e;d=d*(1/len(d));for(int k=0,got=0;k<500&&got<(q==16?3:1);k++){float f=r.r(15,40.f),s=r.r(.24f,.60f)*(r.f()<.5f?-1:1)*f,x=e.x+d.x*f-d.z*s,z=e.z+d.z*f+d.x*s;if(!open(x,z)||planSd(x,z)>-1.6f||s36Cone(x,z)||!roomy(x,z,4.f))continue;mass(x,z,t,q==16?6:5);got++;}}
  // leaning on the rails of the footbridges, with the middle left free to walk (plate 42)
  for(int k=0;k<nDeck;k++)if(gDeck[k].kind==0){const Deck&D=gDeck[k];V2 e=D.b-D.a;float L=len(e);V2 u=e*(1/L),o{-u.z,u.x};for(int s=-1;s<=1;s+=2)for(float q=L*.22f+r.r(0,1.5f);q<L*.8f;q+=r.r(1.9f,4.2f)){int n=1+(r.f()<.5f);u8 L2[2];cast(L2,n);for(int j=0;j<n;j++){V2 p=D.a+u*(q+j*.7f)+o*(s*(D.hw-.52f));add(p.x,p.z,yawTo(o.x*s,o.z*s)+r.r(-.45f,.45f),L2[j]);}}}
  // sightseers in the middle distance of every stop: most look at what the stop looks at, some talk, and the middle of the view stays open
  for(int q=0;q<(int)(sizeof(SIGHT)/sizeof(SIGHT[0]));q++){auto&v=SIGHT[q];V2 e=M(v[0],v[1]),t=M(v[2],v[3]),d=t-e;d=d*(1/len(d));int want_=q?7:3,got=0;for(int k=0;k<900&&got<want_;k++){float f=r.r(7.5f,38.f),s=r.r(.13f,.66f)*(r.f()<.5f?-1:1)*f,x=e.x+d.x*f-d.z*s,z=e.z+d.z*f+d.x*s;if(!open(x,z)||s36Cone(x,z)||trod(x,z)||!roomy(x,z,2.6f))continue;int n=2+(int)(r.f()*2.4f);if(r.f()<.62f)watch(x,z,t,n);else talk(x,z,n);got++;}}
  // along the water, looking at it (plate 42)
  for(int i=0,got=0;i<20000&&got<56;i++){float x=r.r(-230,330),z=r.r(-330,350),w=waterSd(x,z);if(w>7||w<.8f||!open(x,z)||s36Cone(x,z)||trod(x,z)||!roomy(x,z,4.2f))continue;float h=.8f;V2 g{waterSd(x-h,z)-waterSd(x+h,z),waterSd(x,z-h)-waterSd(x,z+h)};if(len(g)<.2f)continue;V2 to=V2{x,z}+g*(20/len(g));if(stares(x,z,yawTo(g.x,g.z)))continue;watch(x,z,to,1+(int)(r.f()*2.9f));got++;}
  // knots of people talking, thicker near the great doors
  for(int i=0;i<60000&&nSoul<1780;i++){bool mid=i%4!=0;float x=mid?r.r(-230,330):r.r(-545,640),z=mid?r.r(-330,350):r.r(-465,385);if(!open(x,z)||!clear_(x,z)||s36Cone(x,z)||trod(x,z)||sightSd(x,z)<-4.f&&r.f()<.6f)continue;float b=builtSd(x,z);if(r.f()>(b<16?.55f:.05f)||!roomy(x,z,5.f))continue;talk(x,z,2+(int)(r.f()*2.6f));}
  // half the benches are taken
  for(int i=0;i<gSeats&&nSoul<MAXSOUL-4;i++){if(r.f()<.42f)continue;float x=gSeat[i].x,z=gSeat[i].z,e=.6f;V2 g{planSd(x+e,z)-planSd(x-e,z),planSd(x,z+e)-planSd(x,z-e)};float yaw=pfAtan2(g.x,-g.z);Place f(at(x,0,z,yaw));int n=1+(r.f()<.55f);float o=r.r(-.5f,.1f);for(int k=0;k<n;k++){V3 p=W({o+k*.62f,0,.04f});add(p.x,p.z,yaw,LSIT+((k+i)%4));}}}
// place everyone for this instant, nearest detail first; returns how many are drawn. A close-up figure costs as much as eleven distant ones, so only the
// nearest few get it, and somebody facing you comes before somebody with their back to you.
inline int crowdPose(float t,const V3&eye,float reach,float close,bool lone){static Inst tmp[MAXSOUL];static u8 bin[MAXSOUL];int n=0,cnt[NLOOK*2]={};constexpr int MOST=48;float bestD[MOST];int bestI[MOST],nb=0,cap=close>40?MOST:close>=26?28:close>=20?20:12;
  if(!lone)for(int i=0;i<nSoul;i++){const Soul&s=gSoul[i];float x=s.x,z=s.z,yaw=s.yaw;u8 ph=0;
    if(s.route>=0){const Route&R=gRoute[s.route];float L=(float)(R.n-1),d=s.t0+t*s.sp*1.12f;d-=floor_(d/(2*L))*(2*L);bool back=d>L;if(back)d=2*L-d;int k=(int)min_(d,L-1.001f);float f=d-k;const V2*q=gStep+R.first;V2 a=q[k],b=q[k+1],c=q[min_(k+2,R.n-1)];V2 dir=(b-a)*(1-f)+(c-b+(c.x==b.x&&c.z==b.z?b-a:V2{0,0}))*f;float l=max_(len(dir),1e-4f);dir=dir*(1/l);
      float end=min_(d,L-d),off=s.off+(back?-.55f:.55f)*clamp(end*.4f,0.f,1.f);x=mix(a.x,b.x,f)-dir.z*off;z=mix(a.z,b.z,f)+dir.x*off; // keep to the right, and come round in a small loop at the end of the walk
      if(back)dir=dir*-1;yaw=pfAtan2(-dir.x,dir.z)+(back==(d>L*.5f)?-1:1)*PI*.5f*clamp(1-end*1.6f,0.f,1.f);ph=(u8)(1+(i*37)%250);}
    float dx=x-eye.x,dz=z-eye.z,d=sqrt_(dx*dx+dz*dz);if(d>reach)continue;if(d<1.25f){if(d<.35f)continue;float k=(1.25f-d)/d;x+=dx*k;z+=dz*k;}
    int look=s.look;if(d<=close){float key=d*(1.12f+.18f*(-pfSin(yaw)*dx+pfCos(yaw)*dz)/max_(d,.3f));if(nb<cap||key<bestD[nb-1]){int k=nb<cap?nb++:nb-1;for(;k&&key<bestD[k-1];k--){bestD[k]=bestD[k-1];bestI[k]=bestI[k-1];}bestD[k]=key;bestI[k]=n;}}
    tmp[n]={x,floorAt(x,z)+.008f,z,yaw,s.s,s.s,s.s,{s.tint,s.tint,s.tint,ph}};bin[n]=(u8)(look*2+1);n++;}
  for(int k=0;k<nb;k++)bin[bestI[k]]&=0xfe;for(int i=0;i<n;i++)cnt[bin[i]]++;
  int at_[NLOOK*2],o=0;nBatch=0;for(int k=0;k<NLOOK*2;k++){at_[k]=o;if(cnt[k])gBatch[nBatch++]={k/2,k&1,o,cnt[k]};o+=cnt[k];}for(int i=0;i<n;i++)gFolk[at_[bin[i]]++]=tmp[i];return n;}
