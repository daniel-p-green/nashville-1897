// Where visitors stand, sit and stroll. Everything is a function of time, so the same second always shows the same crowd.
#pragma once
#include "people.hpp"
struct Route{int first,n;}; struct Soul{float x,z,yaw,s,off,t0,sp;int route;u8 look,tint;}; // route <0: stays put
constexpr int MAXSOUL=1700; inline V2 gStep[24000]; inline int nStep=0; inline Route gRoute[260]; inline int nRoute=0; inline Soul gSoul[MAXSOUL]; inline int nSoul=0;
inline Inst gFolk[MAXSOUL]; struct Batch{int look,lod,first,n;}; inline Batch gBatch[NLOOK*2]; inline int nBatch=0;
inline void crowdPlan(){ nStep=nRoute=nSoul=0;Rng r{1897};auto open=[&](float x,float z){return planSd(x,z)<-.45f&&builtSd(x,z)>.9f&&walkable(x,z)&&sdGarden(x,z)>4;};
  auto add=[&](float x,float z,float yaw,int look,int route=-1,float off=0,float t0=0,float sp=1){if(nSoul>=MAXSOUL)return;float s=isBoy(look)?r.r(.70f,.82f):isGirl(look)?r.r(.64f,.78f):r.r(.955f,1.05f)*(LOOKS[look].kind?1:.955f);gSoul[nSoul++]={x,z,yaw,s,off,t0,sp,route,(u8)look,(u8)r.r(205,255)};};
  auto lady_=[&]{return (int)(r.f()*7.99f);};auto gent_=[&]{return 8+(int)(r.f()*6.99f);};auto any=[&]{float q=r.f();return q<.47f?lady_():q<.93f?gent_():q<.965f?(q<.947f?LBOY:LBOY2):q<.982f?LGIRL:LGIRL2;};
  // routes: follow the walks, always choosing the smoothest way that keeps clear of the edges
  for(int tries=0;tries<9000&&nSoul<760&&nRoute<250&&nStep<23800;tries++){float x=r.r(-545,640),z=r.r(-465,385);if(!open(x,z)||planSd(x,z)>-.9f||s36Cone(x,z))continue;bool near=false;for(int i=0;i<nRoute&&!near;i++){V2 q=gStep[gRoute[i].first];near=len(V2{q.x-x,q.z-z})<9;}if(near)continue;
    int f=nStep;float a=r.r(0,2*PI);{float best=-1;for(int k=0;k<16;k++){float b=k*PI/8,d=0;while(d<30&&open(x+pfCos(b)*d,z+pfSin(b)*d))d+=1;if(d>best){best=d;a=b;}}if(best<8)continue;}
    int n=0;while(n<100){gStep[nStep++]={x,z};n++;float bs=1e9f,ba=0;bool ok=false;for(int k=-6;k<=6;k++){float b=a+k*.10f;float cx=pfCos(b),cz=pfSin(b);if(!open(x+cx,z+cz)||!open(x+cx*2.5f,z+cz*2.5f))continue;float c=abs_((float)k)*.10f+max_(0.f,planSd(x+cx*3,z+cz*3)+1.3f)*.5f;if(abs_(floorAt(x+cx,z+cz)-floorAt(x,z))>.35f)continue;if(c<bs){bs=c;ba=b;ok=true;}}if(!ok)break;a=ba;x+=pfCos(a);z+=pfSin(a);if(s36Cone(x,z))break;}
    if(n<26){nStep=f;continue;}for(int it=0;it<3;it++)for(int i=1;i+1<n;i++)gStep[f+i]=gStep[f+i]*.5f+(gStep[f+i-1]+gStep[f+i+1])*.25f;gRoute[nRoute]={f,n};
    int parties=1+(r.f()<.75f)+(r.f()<.4f);for(int p=0;p<parties;p++){float t0=r.r(0,2.f*n),sp=r.r(.82f,1.12f),q=r.f();
      {float L=n-1.f,d=t0+6*sp*1.12f;d-=floor_(d/(2*L))*(2*L);bool back=d>L;float e=back?2*L-d:d;int k=(int)clamp(e,0.f,L-1);V2 at_=gStep[f+k],dir=gStep[f+k+1]-at_;if(back)dir=dir*-1;for(auto&v:SIGHT){V2 to=M(v[0],v[1])-at_;float l=len(to);if(l<22&&dot(dir,to)>.45f*l*len(dir)){t0=2*L-d-6*sp*1.12f;t0+=t0<0?2*L:0;break;}}} // near a stop, set out walking away from it, not into the lens
if(q<.52f){add(0,0,0,lady_(),nRoute,-.31f,t0,sp);add(0,0,0,gent_(),nRoute,.31f,t0+.12f,sp);if(r.f()<.22f){float k=r.f();add(0,0,0,k<.25f?LBOY:k<.5f?LBOY2:k<.75f?LGIRL:LGIRL2,nRoute,-.86f,t0-.3f,sp);}}else if(q<.72f){{int l=lady_();add(0,0,0,l,nRoute,-.33f,t0,sp);add(0,0,0,(l+1+(int)(r.f()*5.9f))%8,nRoute,.33f,t0+.15f,sp);}}else add(0,0,0,any(),nRoute,r.r(-.5f,.5f),t0,sp);}nRoute++;}
  // knots of people talking, thicker near the great doors
  for(int i=0;i<60000&&nSoul<1430;i++){bool mid=i&1;float x=mid?r.r(-230,330):r.r(-545,640),z=mid?r.r(-330,350):r.r(-465,385);if(!open(x,z)||s36Cone(x,z)||sightSd(x,z)<-4.f&&r.f()<.6f)continue;float b=builtSd(x,z);if(r.f()>(b<16?.55f:.05f))continue;bool near=false;for(int k=0;k<nSoul&&!near;k++)if(gSoul[k].route<0)near=len(V2{gSoul[k].x-x,gSoul[k].z-z})<6.5f;if(near)continue;int n=2+(int)(r.f()*2.6f);float a0=r.r(0,6.28f),R=.42f+.10f*n;for(int k=0;k<n;k++){float a=a0+2*PI*k/n+r.r(-.25f,.25f),px=x+R*pfCos(a),pz=z+R*pfSin(a);if(!open(px,pz))continue;add(px,pz,pfAtan2(pfCos(a),-pfSin(a))+r.r(-.3f,.3f),any());}}
  // a queue at the two ticket booths (R46)
  {Place f(gSite[S_ENT]);for(int s=-1;s<=1;s+=2)for(int k=0;k<7;k++){V3 p=W({s*(4.4f+(k%2)*.7f)+r.r(-.3f,.3f),0,9.0f+k*.95f});if(walkable(p.x,p.z)){V3 d=Wd({0,0,-1});add(p.x,p.z,pfAtan2(-d.x,d.z)+r.r(-.4f,.4f),any());}}}
  // half the benches are taken
  for(int i=0;i<gSeats&&nSoul<MAXSOUL-4;i++){if(r.f()<.42f)continue;float x=gSeat[i].x,z=gSeat[i].z,e=.6f;V2 g{planSd(x+e,z)-planSd(x-e,z),planSd(x,z+e)-planSd(x,z-e)};float yaw=pfAtan2(g.x,-g.z);Place f(at(x,0,z,yaw));int n=1+(r.f()<.55f);float o=r.r(-.5f,.1f);for(int k=0;k<n;k++){V3 p=W({o+k*.62f,0,.04f});add(p.x,p.z,yaw,LSIT+((k+i)%4));}}}
// place everyone for this instant, nearest detail first; returns how many are drawn
inline int crowdPose(float t,const V3&eye,float reach,float close,bool lone){static Inst tmp[MAXSOUL];static u8 bin[MAXSOUL];int n=0,cnt[NLOOK*2]={};
  if(!lone)for(int i=0;i<nSoul;i++){const Soul&s=gSoul[i];float x=s.x,z=s.z,yaw=s.yaw;u8 ph=0;
    if(s.route>=0){const Route&R=gRoute[s.route];float L=(float)(R.n-1),d=s.t0+t*s.sp*1.12f;d-=floor_(d/(2*L))*(2*L);bool back=d>L;if(back)d=2*L-d;int k=(int)min_(d,L-1.001f);float f=d-k;const V2*q=gStep+R.first;V2 a=q[k],b=q[k+1],c=q[min_(k+2,R.n-1)];V2 dir=(b-a)*(1-f)+(c-b+(c.x==b.x&&c.z==b.z?b-a:V2{0,0}))*f;float l=max_(len(dir),1e-4f);dir=dir*(1/l);x=mix(a.x,b.x,f)-dir.z*s.off;z=mix(a.z,b.z,f)+dir.x*s.off;if(back)dir=dir*-1;yaw=pfAtan2(-dir.x,dir.z);ph=(u8)(1+(i*37)%250);}
    float dx=x-eye.x,dz=z-eye.z,d=sqrt_(dx*dx+dz*dz);if(d>reach)continue;if(d<1.25f){if(d<.35f)continue;float k=(1.25f-d)/d;x+=dx*k;z+=dz*k;}
    int look=s.look,lod=d>close;tmp[n]={x,floorAt(x,z)+.008f,z,yaw,s.s,s.s,s.s,{s.tint,s.tint,s.tint,ph}};bin[n]=(u8)(look*2+lod);cnt[look*2+lod]++;n++;}
  int at_[NLOOK*2],o=0;nBatch=0;for(int k=0;k<NLOOK*2;k++){at_[k]=o;if(cnt[k])gBatch[nBatch++]={k/2,k&1,o,cnt[k]};o+=cnt[k];}for(int i=0;i<n;i++)gFolk[at_[bin[i]]++]=tmp[i];return n;}
