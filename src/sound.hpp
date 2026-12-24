// Everything the visitor hears, made here from noise and arithmetic: no recordings. Included at the end of app.cpp, so it sees the walk and the crowd.
// The page (web/sound.js) asks for short mono pieces, plays them, and moves them with the camera. Levels, places and choices are all decided in this file.
//
// What the 1897 sources support (../Research): a band stand (M01; R p.252 "Band stand 1,287.00"; R p.247 "two band stands"), "the sweet strains of the band down by
// the Rialto" (G p.71), "the air trembling with melody from some unseen source" heard from a gondola (G p.24), fountains (R p.255; G pp.68, 79), the entrance water wheel, gondolas,
// flags and crowds. How any of it sounded is INFER: every level, every bird, the surfaces, and the music. No tune played at the fair is imitated.
#pragma once
namespace snd{
constexpr int BLK=512,NSLOT=16; inline float out[BLK]; // slots 0-11 run on for ever, 12-15 make one short sound at a time
enum Kind{WIND,LEAVES,CROWD,WATER,LAP,FLAGS,BANDK,STEP,BIRD,OAR,ROOM};
// ---------------- small tools ----------------
inline float ex2(float x){x=clamp(x,-40,40);float f=floor_(x),r=x-f;union{int i;float v;}u;u.i=((int)f+127)<<23;return u.v*(1+r*(.6931472f+r*(.2402265f+r*(.0555041f+r*.0096181f))));}
inline float decay(float sec,float sr){return ex2(-1.442695f/(sec*sr));} // falls to 1/e in sec
inline float tabS[1025]; inline bool tabOK=false;
inline float sn(float p){p-=floor_(p);float f=p*1024;int i=(int)f;return tabS[i]+(tabS[i+1]-tabS[i])*(f-i);} // sine, p in turns
struct Ns{u32 s;float w(){s^=s<<13;s^=s>>17;s^=s<<5;return (float)(int)s*4.6566129e-10f;}float f(){return w()*.5f+.5f;}float r(float a,float b){return a+(b-a)*f();}};
struct Svf{float g=.1f,k=1,a1=0,a2=0,a3=0,x=0,y=0;void set(float hz,float q,float sr){g=pfTan(PI*min_(hz/sr,.45f));k=1/q;a1=1/(1+g*(g+k));a2=g*a1;a3=g*a2;}
  void run(float v,float&lo,float&bp){float v3=v-y,b=a1*x+a2*v3,l=y+a2*x+a3*v3;x=2*b-x;y=2*l-y;lo=l;bp=b;}float low(float v){float l,b;run(v,l,b);return l;}float band(float v){float l,b;run(v,l,b);return b*k;}}; // band has gain 1 at its centre
struct Wob{float a=.5f,b=.5f,t=1;float go(Ns&r,float step){t+=step;if(t>=1){t-=floor_(t);a=b;b=r.f();}float u=t*t*(3-2*t);return a+(b-a)*u;}}; // slow wander, 0 to 1, step = how much of a stretch passes
struct Bub{float p,d,dd,a,k;}; // one bubble or ring: a sine that may rise and always dies away
struct Talker{float ph,f0,bend,amp,to,F[3],G[3],lp,left,rest,lvl,hush;int syl;bool laugh;Svf f[3];};
struct Voice{int kind,n,len,p;float sr,q;Ns r;Svf f[8];Wob w[8];float e[8],m[8];Bub b[20];Talker t[6];};
inline Voice V[NSLOT];
inline void bubble(Voice&v,float hz,float a,float sec,float rise){for(auto&b:v.b)if(b.a<1e-4f){b={0,hz/v.sr,1+rise/v.sr,a,decay(sec,v.sr)};return;}}
inline float bubbles(Voice&v){float s=0;for(auto&b:v.b)if(b.a>1e-4f){b.p+=b.d;b.d*=b.dd;b.a*=b.k;s+=sn(b.p)*b.a;}return s;}
// ---------------- beds that never repeat ----------------
inline void wind(Voice&v,float*o,int n){for(int i=0;i<n;i++){if(!(v.n++&31)){float s=32/v.sr;v.f[0].set(210*ex2(v.w[0].go(v.r,s*.21f)*1.4f-.4f),.55f,v.sr);v.f[1].set(560*ex2(v.w[1].go(v.r,s*.33f)*1.2f-.4f),1.1f,v.sr);float g=v.w[2].go(v.r,s*.4f);v.e[0]+=(.35f+.65f*g*g-v.e[0])*.05f;v.e[1]+=(.6f+.4f*v.w[3].go(v.r,s*.27f)-v.e[1])*.05f;}
  o[i]=v.f[0].band(v.r.w())*.62f*v.e[1]+v.f[1].band(v.r.w())*.45f*v.e[0];}}
inline void leaves(Voice&v,float*o,int n){constexpr float HZ[5]={2100,2950,4100,5700,7800},A[5]={.8f,1,.95f,.7f,.42f};for(int i=0;i<n;i++){if(!(v.n++&63)){float s=64/v.sr;float all=v.w[5].go(v.r,s*.55f);for(int k=0;k<5;k++){if(v.n<70)v.f[k].set(HZ[k]*v.r.r(.93f,1.07f),1.5f,v.sr);float g=v.w[k].go(v.r,s*(1.3f+k*.37f));v.e[k]+=((.12f+g*g*(.4f+.6f*all))*A[k]-v.e[k])*.12f;}}
  float s=0;for(int k=0;k<5;k++){float x=v.r.w()*.5f;if(v.r.f()<1500/v.sr){float a=v.r.f();x+=a*a*4.4f*(v.r.s&1?1:-1);}s+=v.f[k].band(x)*v.e[k];}o[i]=s*.26f;}}
// talk with no words in it: each talker strings together random vowels at a talking pace, and nothing chooses which come next
inline void crowd(Voice&v,float*o,int n){constexpr float VOW[7][3]={{700,1150,2500},{560,1700,2500},{420,1950,2600},{310,2150,2850},{510,900,2450},{380,950,2300},{610,1300,2500}};
  for(int i=0;i<n;i++){if(!(v.n&63)){for(int k=0;k<6;k++){Talker&t=v.t[k];float s=64/v.sr;bool her=k&1;if(!v.n){t={};t.ph=v.r.f();t.f0=her?v.r.r(178,232):v.r.r(98,138);t.rest=v.r.r(0,2.5f);t.lvl=v.r.r(.45f,1);t.bend=1;for(int j=0;j<3;j++)t.F[j]=t.G[j]=VOW[0][j];}
      if(t.rest>0){t.rest-=s;t.to=0;if(t.rest<=0){t.syl=4+(int)(v.r.f()*v.r.f()*24);t.left=0;t.laugh=v.r.f()<.05f;t.hush=v.r.r(.5f,1);if(t.laugh)t.syl=4+(int)(v.r.f()*4);}}
      else{t.left-=s;if(t.left<=0){if(t.syl--<=0){t.rest=v.r.r(.35f,1)*v.r.r(.5f,2.6f);t.to=0;}else{t.left=t.laugh?v.r.r(.16f,.21f):v.r.r(.12f,.29f);int q=t.laugh?0:(int)(v.r.f()*6.99f);for(int j=0;j<3;j++)t.G[j]=VOW[q][j]*(her?1.15f:1)*v.r.r(.94f,1.06f);t.amp=v.r.r(.55f,1)*t.hush;t.bend+=(v.r.r(.86f,1.2f)*(t.laugh?1.28f:1)-t.bend)*.6f;}}
        t.to=t.rest>0?0:t.left>(t.laugh?.09f:.055f)?t.amp:t.amp*.12f;}
      t.lp+=(t.to-t.lp)*.10f;for(int j=0;j<3;j++){t.F[j]+=(t.G[j]-t.F[j])*.11f;t.f[j].set(t.F[j],j?9.f:6.f,v.sr);}}}
    v.n++;float s=0;for(Talker&t:v.t){if(t.lp<.002f)continue;float d=t.f0*t.bend/v.sr;t.ph+=d;if(t.ph>=1)t.ph-=1;float x=1-2*t.ph;if(t.ph<d){float u=t.ph/d;x+=u+u-u*u-1;}else if(t.ph>1-d){float u=(t.ph-1)/d;x-=u*u+u+u+1;}x=(x*.55f+v.r.w()*(t.laugh?.22f:.10f))*t.lp*t.lvl;s+=t.f[0].band(x)+t.f[1].band(x)*.8f+t.f[2].band(x)*.4f;}o[i]=s*1.15f;}}
// falling water; q = how heavy, 0 a garden jet, 1 a mill flume
inline void water(Voice&v,float*o,int n){float h=1-.42f*v.q;for(int i=0;i<n;i++){if(!(v.n++&63)){float s=64/v.sr;constexpr float HZ[4]={480,1250,2900,6200};for(int k=0;k<4;k++){v.f[k].set(HZ[k]*h*(.85f+.3f*v.w[k].go(v.r,s*(.9f+k*.5f))),.75f,v.sr);v.e[k]+=(.55f+.45f*v.w[4+k].go(v.r,s*(2.1f+k*1.3f))-v.e[k])*.2f;}}
  float x=v.r.w();if(v.r.f()<95/v.sr){float a=v.r.f();bubble(v,v.r.r(420,2600)*h,.03f+.16f*a*a*a,v.r.r(.004f,.016f),v.r.r(4,22));}
  o[i]=(v.f[0].band(x)*v.e[0]*(.20f+.5f*v.q)+v.f[1].band(x)*v.e[1]*.24f+v.f[2].band(x)*v.e[2]*.20f+v.f[3].band(x)*v.e[3]*.12f+bubbles(v))*.62f;}}
inline void lap(Voice&v,float*o,int n){for(int i=0;i<n;i++){if(!(v.n++&31)){float s=32/v.sr;if((v.m[6]-=s)<0){v.m[6]=v.r.r(.7f,2.4f);int k=v.m[7]>.5f?1:0;v.m[7]=1-v.m[7];v.m[k]=0;v.m[2+k]=v.r.r(.35f,1);v.m[4+k]=v.r.r(.3f,.75f);}
      for(int k=0;k<2;k++){v.m[k]+=s;float t=v.m[k]/v.m[4+k],e=v.m[2+k]>0?(t<1?t*t*(3-2*t):pfExpN((t-1)*.95f)):0;v.e[k]+=(e*v.m[2+k]-v.e[k])*(e*v.m[2+k]<v.e[k]?.010f:.03f);v.f[k].set(420+900*v.e[k],.7f,v.sr);}}
  float x=v.r.w(),e=v.e[0]+v.e[1];if(v.r.f()<(1.2f+20*e*e)/v.sr)bubble(v,v.r.r(340,1250),v.r.r(.02f,.11f)*(.3f+e),v.r.r(.012f,.034f),v.r.r(2,11));o[i]=(v.f[0].band(x)*v.e[0]+v.f[1].band(x)*v.e[1])*.55f+bubbles(v)*.8f;}}
inline void flags(Voice&v,float*o,int n){for(int i=0;i<n;i++){if(!(v.n++&31)){float s=32/v.sr,g=v.w[0].go(v.r,s*.45f);if((v.m[0]-=s)<0){v.m[0]=v.r.r(.07f,.3f)/(.35f+g);float a=v.r.f();v.m[1]=(.15f+.85f*a*a)*(.25f+.75f*g);v.m[2]=decay(v.r.r(.016f,.05f),v.sr);v.f[0].set(v.r.r(320,1250),1.0f,v.sr);}
      if((v.m[3]-=s)<0){v.m[3]=v.r.r(4,15);bubble(v,v.r.r(1900,2500),.05f,.05f,0);bubble(v,v.r.r(3300,4100),.03f,.03f,0);}}
  v.m[1]*=v.m[2];v.e[0]+=(v.m[1]-v.e[0])*.0085f;float x=v.r.w();o[i]=v.f[0].band(x)*v.e[0]*2.3f+v.f[1].band(x)*v.e[0]*1.7f+bubbles(v)*.5f;}}
#include "march.hpp"
// ---------------- single sounds, each made once and played once ----------------
// a footstep: q = 0 gravel, 1 grass, 2 planks, 3 stone, plus .5 when hurrying. heel first, then the ball of the foot
inline void step(Voice&v,float*o,int n){int g=(int)v.q;bool fast=v.q-g>.3f;Ns&r=v.r;float sr=v.sr;
  if(!v.p){float*m=v.m;m[0]=fast?r.r(.055f,.085f):r.r(.10f,.155f);m[1]=r.r(.8f,1.1f);m[2]=r.r(.45f,.85f);m[3]=r.r(.75f,1.25f);m[4]=0;m[5]=r.r(.8f,1.2f);
    if(g==0){float hz[4]={1250,2150,3500,5400};for(int k=0;k<4;k++)v.f[k].set(hz[k]*r.r(.8f,1.25f),2.2f,sr);v.f[4].set(r.r(120,190),.7f,sr);}
    if(g==1){v.f[0].set(r.r(1500,2300),.8f,sr);v.f[1].set(r.r(3300,4800),.9f,sr);v.f[4].set(r.r(85,130),.7f,sr);}
    if(g==2)v.f[4].set(r.r(240,340),.7f,sr);if(g==3){v.f[0].set(r.r(1500,2100),1.4f,sr);v.f[1].set(r.r(3200,4300),1.2f,sr);v.f[4].set(r.r(150,210),.7f,sr);}}
  float*m=v.m;for(int i=0;i<n;i++,v.p++){float t=v.p/sr,u=t-m[0];auto hit=[&](float s,float at,float dc){return s<0?0.f:s<at?s/at:pfExpN((s-at)/dc);};
    if(v.p==1||(u>=0&&m[4]==0&&v.p>1)){float a=v.p==1?m[1]:m[2]*.7f;if(v.p>1)m[4]=1;
      if(g==2){float b=r.r(88,128)*(v.p>1?1.12f:1);constexpr float R[8]={1,2.31f,3.86f,5.9f,8.8f,13.1f,19.f,27.f},A[8]={.34f,.30f,.22f,.15f,.12f,.09f,.07f,.04f},D[8]={.075f,.05f,.036f,.022f,.013f,.008f,.005f,.004f};for(int k=0;k<8;k++)bubble(v,b*R[k]*r.r(.94f,1.06f),A[k]*a*r.r(.7f,1.2f),D[k]*r.r(.8f,1.3f),0);}
      if(g==3){bubble(v,r.r(980,1300),.10f*a,.007f,0);bubble(v,r.r(2100,2700),.09f*a,.005f,0);bubble(v,r.r(3600,4300),.05f*a,.003f,0);bubble(v,r.r(92,118),.24f*a,.022f,0);}}
    float x=r.w(),dc=x-m[6];m[6]=x;float e1=hit(t,.004f,.028f)*m[1],e2=hit(u,.006f,.035f)*m[2],s=0;
    if(g==0){float d=hit(t,.012f,.045f)*m[1]+hit(u,.03f,.062f)*1.15f*m[2];s=v.f[4].low(x)*(e1+.6f*e2)*1.5f;for(int k=0;k<4;k++){float y=x*.05f*d;if(r.f()<d*760*m[5]/sr){float a=r.f();y+=(.35f+3.6f*a*a*a*a)*(r.s&1?1:-1)*(.35f+.65f*d);}s+=v.f[k].band(y)*(k==0?1.f:k==3?.62f:.9f);}}
    else if(g==1){float d=hit(t,.03f,.05f)*m[1]*.7f+hit(u,.05f,.07f)*m[2];float y=x*d*.20f;if(r.f()<d*260/sr)y+=r.r(-1.5f,1.5f);s=v.f[4].low(x)*(e1+.7f*e2)*2.1f+v.f[0].band(y)+v.f[1].band(y)*.6f*m[3];}
    else if(g==2)s=v.f[4].low(x)*(e1+.6f*e2)*.5f+dc*(e1*e1*.10f+e2*e2*.05f)+bubbles(v);
    else{float d=hit(u-.01f,.03f,.035f)*.10f*m[3];s=v.f[4].low(x)*(e1+.5f*e2)*.6f+v.f[0].band(x)*(e1*.14f+d*.5f)+v.f[1].band(x)*(e1*.08f+d*.5f)+bubbles(v);}
    m[7]+=(s-m[7])*(240/sr);s-=m[7];float end=(v.len-v.p)/(sr*.03f);o[i]=s*(fast?.62f:.5f)*min_(end,1.f);}}
// birds of middle Tennessee, from general knowledge of their songs (which birds, and where, INFER). a song is a list of whistled notes
struct Note{float t,d,f0,f1,bow,a,buzz;}; inline Note song[72]; inline int nSong=0;
inline int birdSong(Voice&v){Ns&r=v.r;nSong=0;float t=.02f;auto N=[&](float d,float a,float b,float bow,float amp,float gap,float buzz=0){if(nSong<72)song[nSong++]={t,d,a,b,bow,amp,buzz};t+=d+gap;};int who=(int)(r.f()*5.99f);float k=r.r(.94f,1.06f);
  if(who==0){int a=2+(int)(r.f()*2),b=3+(int)(r.f()*5);for(int i=0;i<a;i++)N(r.r(.30f,.36f),4000*k,2050*k,-.3f,.9f,.09f);for(int i=0;i<b;i++)N(.115f,1900*k,3300*k,.4f,.8f,.055f);} // cardinal
  else if(who==1){int m=3+(int)(r.f()*3);for(int j=0;j<m;j++){int rep=3+(int)(r.f()*3),parts=1+(int)(r.f()*2.99f);float d[3],a[3],b[3],w[3],z[3];for(int q=0;q<parts;q++){d[q]=r.r(.05f,.15f);a[q]=r.r(1900,4300);b[q]=clamp(a[q]*r.r(.62f,1.5f),1700,5200);w[q]=r.r(-.4f,.4f);z[q]=r.f()<.25f?r.r(50,90):0;}for(int i=0;i<rep;i++){for(int q=0;q<parts;q++)N(d[q],a[q],b[q],w[q],.75f,.025f,z[q]);t+=.05f;}t+=r.r(.12f,.4f);}} // mockingbird: a figure several times, then another
  else if(who==2){int m=3+(int)(r.f()*2);float a=r.r(3000,3700)*k,b=r.r(2000,2500)*k,c=r.r(2700,3100)*k;for(int i=0;i<m;i++){N(.075f,a,b,.3f,.9f,.018f);N(.07f,b,c,-.2f,.8f,.018f);N(.085f,c,b*.95f,.2f,.7f,.045f);}} // Carolina wren
  else if(who==3){int m=4+(int)(r.f()*4);for(int i=0;i<m;i++){float a=r.r(2000,2900);N(r.r(.13f,.2f),a,a*r.r(.75f,1.35f),r.r(-.3f,.3f),.8f,.05f);N(r.r(.12f,.2f),a*r.r(.9f,1.25f),a*r.r(.75f,1.1f),r.r(-.3f,.3f),.7f,r.r(.16f,.42f));}} // robin
  else if(who==4){int m=3+(int)(r.f()*7);for(int i=0;i<m;i++)N(r.r(.05f,.09f),r.r(3300,4100),r.r(4300,5000),r.r(.2f,.7f),r.r(.5f,.9f),r.r(.16f,.7f),r.f()<.3f?120:0);} // house sparrow
  else{N(.42f,440*k,500*k,.1f,.5f,.02f);N(.26f,600*k,480*k,.35f,.7f,.42f);for(int i=0;i<3;i++)N(.52f,470*k,452*k,.03f,.75f,.4f);} // mourning dove
  return(int)((t+.12f)*v.sr);}
inline void bird(Voice&v,float*o,int n){for(int i=0;i<n;i++,v.p++){float t=v.p/v.sr;int k=(int)v.m[1];while(k<nSong&&t>song[k].t+song[k].d){k++;v.m[1]=(float)k;}if(k>=nSong||t<song[k].t){o[i]=0;continue;}const Note&q=song[k];float u=(t-q.t)/q.d,hz=mix(q.f0,q.f1,u)*(1+q.bow*u*(1-u));if(q.buzz>0)hz*=1+.05f*sn(t*q.buzz);v.m[0]+=hz/v.sr;v.m[0]-=floor_(v.m[0]);float e=sn(clamp(u,0,1)*.5f);e=e*(2-e)*q.a;o[i]=(sn(v.m[0])+.07f*sn(v.m[0]*2))*e*.42f;}}
// one stroke of the gondola's oar: the lock creaks, the blade turns in the water
inline void oar(Voice&v,float*o,int n){Ns&r=v.r;float sr=v.sr;if(!v.p){v.m[0]=r.r(27,41);v.m[1]=r.r(.75f,1.2f);v.f[0].set(r.r(420,560),9,sr);v.f[1].set(r.r(860,1150),8,sr);}
  for(int i=0;i<n;i++,v.p++){float t=v.p/sr,s=0,c=t<.42f?sn(t/.84f)*.8f:0,x=r.w();if(!(v.p&31)){float u=clamp((t-.3f)/1.3f,0,1);v.f[2].set(380+900*u*(1-u)*4*.6f*v.m[1],.8f,sr);}
    float hz=v.m[0]*(1+.9f*t)*v.m[1];v.m[2]+=hz/sr;float im=0;if(v.m[2]>=1){v.m[2]-=1;im=r.r(.5f,1.3f)*c;}s+=v.f[0].band(im*5)+v.f[1].band(im*3.4f);
    float u=clamp((t-.3f)/1.35f,0,1),e=u*(1-u)*4;e*=e;s+=v.f[2].low(x)*e*.5f;if(r.f()<(30*e)/sr)bubble(v,r.r(320,1250),r.r(.03f,.12f)*e,r.r(.012f,.03f),r.r(3,14));s+=bubbles(v);o[i]=s*.7f;}}
// the answer of a place: q 0 open ground with a few far walls, 1 under a roof
inline void room(Voice&v,float*o,int n){float sr=v.sr;if(!v.p)v.f[0].set(v.q>.5f?3600:2300,.6f,sr);for(int i=0;i<n;i++,v.p++){float t=v.p/sr,x=0;if(v.q>.5f)x=v.r.w()*pfExpN(t/.19f)*(t<.006f?0:1);else{float d=pfExpN(t/.33f);x=v.r.w()*d*.35f*smooth(.03f,.2f,t);if(v.r.f()<34/sr&&t>.035f)x+=v.r.w()*9*d;}o[i]=v.f[0].low(x)*smooth(0,.05f,(v.len-v.p)/sr);}}
inline void run(int slot,int n){Voice&v=V[slot];switch(v.kind){case WIND:wind(v,out,n);break;case LEAVES:leaves(v,out,n);break;case CROWD:crowd(v,out,n);break;case WATER:water(v,out,n);break;case LAP:lap(v,out,n);break;case FLAGS:flags(v,out,n);break;case BANDK:march(out,n);break;
  case STEP:step(v,out,n);break;case BIRD:bird(v,out,n);break;case OAR:oar(v,out,n);break;case ROOM:room(v,out,n);break;}}
// ---------------- where things are ----------------
// what is underfoot: the faces of steps, porches and floors a visitor can stand on, found once in small pieces after entry; elsewhere the painted ground decides
constexpr int FTW=2520,FTH=1890;inline u8 foot[FTW*FTH/4+1];inline int footAt=-1;
inline void footSet(int i,int j,int k){if(i<0||j<0||i>=FTW||j>=FTH)return;int c=j*FTW+i;foot[c>>2]=(u8)((foot[c>>2]&~(3<<(c&3)*2))|k<<(c&3)*2);}
inline bool footBuild(int tris){if(footAt<0)footAt=rStatic.first;int end=rStatic.first+rStatic.count;for(;tris-->0&&footAt<end;footAt+=3){const Vtx&A=gV[gI[footAt]];if(A.n[1]<100||A.mat==GROUND||A.mat==GLASS||A.mat==GLOBE||A.mat==LEAF)continue;const Vtx&B=gV[gI[footAt+1]],&C=gV[gI[footAt+2]];float ax=B.p[0]-A.p[0],az=B.p[2]-A.p[2],bx=C.p[0]-A.p[0],bz=C.p[2]-A.p[2],det=ax*bz-az*bx;if(abs_(det)<.03f)continue;
    float x0=min_(A.p[0],min_(B.p[0],C.p[0])),x1=max_(A.p[0],max_(B.p[0],C.p[0])),z0=min_(A.p[2],min_(B.p[2],C.p[2])),z1=max_(A.p[2],max_(B.p[2],C.p[2]));if(x1-x0>45||z1-z0>45)continue;float cx=(A.p[0]+B.p[0]+C.p[0])/3,cy=(A.p[1]+B.p[1]+C.p[1])/3,cz=(A.p[2]+B.p[2]+C.p[2])/3;if(abs_(cy-ground(cx,cz))>1.5f)continue;int kind=A.mat==PAINTWOOD||A.mat==CLAP?1:2;
    for(int j=(int)((z0-MZ0)*2);j<=(int)((z1-MZ0)*2);j++)for(int i=(int)((x0-MX0)*2);i<=(int)((x1-MX0)*2);i++){float x=MX0+(i+.5f)*.5f,z=MZ0+(j+.5f)*.5f,u=((x-A.p[0])*bz-(z-A.p[2])*bx)/det,w=((z-A.p[2])*ax-(x-A.p[0])*az)/det;if(u<-.02f||w<-.02f||u+w>1.02f)continue;if(abs_(A.p[1]+u*(B.p[1]-A.p[1])+w*(C.p[1]-A.p[1])-ground(x,z))<.16f)footSet(i,j,kind);}}return footAt<end;}
inline int underfoot(float x,float z){float h;if(stepAt(x,z,h))return 3;if(deckAt(x,z,h))return 2;int i=(int)((x-MX0)*2),j=(int)((z-MZ0)*2);if(i>=0&&j>=0&&i<FTW&&j<FTH){int c=j*FTW+i,k=foot[c>>2]>>((c&3)*2)&3;if(k)return k==1?2:3;}
  if(sdGarden(x,z)<2){i=(int)((x-IX0)/ISZ*IW);j=(int)((z-IZ0)/ISZ*IW);return i>=0&&j>=0&&i<IW&&j<IW&&gMaskI[(j*IW+i)*4]<=128?0:1;}
  i=(int)((x-MX0)/MSX*MW);j=(int)((z-MZ0)/MSZ*MKH);return i>=0&&j>=0&&i<MW&&j<MKH&&gMask[(j*MW+i)*4]<=128?0:1;}
inline float shoreDist(float x,float z){float w=waterSd(x,z);if(w<0){float a=min_(sdGarden(x,z),sdGrotto(x,z));w=a<0?-a:0;}return min_(w,max_(0.f,lowSd(x,z)));} // metres to the nearest water, 0 on a bridge or in the boat
// ---------------- the mix: twelve beds and the single sounds ----------------
struct Mix{float gain,pan,cut,send;}; // send = how much of it the surroundings give back
enum{B_WINDL,B_WINDR,B_LEAFL,B_LEAFR,B_CROWD,B_CROWD2,B_CROWD3,B_LAP,B_FOUNT,B_FALL,B_FLAG,B_BAND,NBED};
inline float mixOut[NBED*4+8]; inline float evOut[8*6]; inline float clock_=0,lastG=-1,lastW=0,acc=0,pace=0,birdIn=2.5f,oarIn=.6f,roof=0;inline int foot_=0,stepsMade=0;inline Ns wr{1897};
inline V2 ears(){return{pfSin(cam.yaw),pfCos(cam.yaw)};} // minus the direction of the right ear
inline float side(float x,float z){V2 e=ears();float a=x-cam.x,b=z-cam.z,l=sqrt_(a*a+b*b);return l<.01f?0:-(a*e.x+b*e.z)/max_(l,2.5f);}
inline float gust(float t){return clamp(.62f*vnoise(t*.085f,3.7f)+.38f*vnoise(t*.27f,9.1f),0,1);} // 0 a lull, 1 a fresh breeze
constexpr V2 STAND=M(768,596),FOUNT[2]={M(619,821),M(700,600)};
inline V2 wheelAt(){V2 a=M(873,914.5f),b=M(886,901),d=b-a;d=d*(1/len(d));return a+d*5.f+V2{-d.z,d.x};}
inline void place(int k,float gain,float pan,float cut,float send){float*m=mixOut+k*4;m[0]=gain;m[1]=clamp(pan,-1,1)*.82f;m[2]=cut;m[3]=send;}
inline void mix_(){float x=cam.x,z=cam.z,up=max_(0.f,cam.y-floorAt(x,z)-eyeH),g=gust(clock_);
  // trees near by, and on which side
  float tr=0,ts=0;for(int k=TREE0;k<=TREE2;k++){const Inst*q=gInst+gProto[k].inst0;for(int i=0;i<gProto[k].count;i++){float a=q[i].x-x,b=q[i].z-z,d=a*a+b*b;if(d>3600)continue;float w=q[i].sx/(1+d*.012f);tr+=w;ts+=w*side(q[i].x,q[i].z);}}
  float wat=shoreDist(x,z),open=smooth(14,0,wat),leaf=tr/(tr+2.2f)*(1-.35f*open),lean=tr>.01f?clamp(ts/tr,-1,1)*.5f:0;
  float sway=.5f+.5f*pfSin(gT*1.7f+x*.6f+z*.4f); // the beat the drawn grass leans to
  float wd=.10f+.34f*g*g+.05f*open+.008f*min_(up,40.f);place(B_WINDL,wd,-.9f,1500+3000*g,0);place(B_WINDR,wd,.9f,1500+3000*g,0);
  float lf=leaf*(.24f+3.4f*g*sqrt_(g))*(.86f+.14f*sway);place(B_LEAFL,lf*(1-lean),-.8f,11000,0);place(B_LEAFR,lf*(1+lean),.8f,11000,0);
  // visitors: three directions, each as loud as the people in it
  {float e[3]={},sx[3]={},sz[3]={},ds[3]={};for(int i=0;i<nFolk;i++){float a=gFolk[i].x-x,b=gFolk[i].z-z,d=sqrt_(a*a+b*b);if(d>110)continue;float w=1/(1+d*d*.045f);int s=(int)clamp((pfAtan2(b,a)/PI+1)*1.5f,0,2);e[s]+=w;sx[s]+=w*a;sz[s]+=w*b;ds[s]+=w*d;}
   for(int s=0;s<3;s++){float n=sqrt_(e[s]),d=e[s]>0?ds[s]/e[s]:50;place(B_CROWD+s,.46f*n/(1+.22f*n),e[s]>0?side(x+sx[s]/e[s],z+sz[s]/e[s]):0,clamp(4300-48*d,900,4300),.12f+.010f*min_(d,40.f));}}
  // the lake's edge, softly, from the nearest bank
  {float e=1.2f,a=shoreDist(x+e,z)-shoreDist(x-e,z),b=shoreDist(x,z+e)-shoreDist(x,z-e);float n=.95f/(1+wat*wat*.055f+wat*.12f)*(.75f+.35f*g);if(wat>26)n=0;if(mode==1)n=.95f;place(B_LAP,n,wat<.1f?0:side(x-a*5,z-b*5)*min_(1.f,wat*.4f),clamp(5200-150*wat,1500,5200),.04f);}
  {float best=1e9f;V2 f=FOUNT[0];for(V2 q:FOUNT)if(len(q-V2{x,z})<best){best=len(q-V2{x,z});f=q;}float d=max_(best,5.f);place(B_FOUNT,d>95?0:9.5f/(d+3)*smooth(95,55,d),side(f.x,f.z),clamp(11500-125*d,1800,11500),.05f);
   V2 w=wheelAt();d=max_(len(w-V2{x,z}),4.f);place(B_FALL,d>90?0:9.f/(d+3)*smooth(90,50,d),side(w.x,w.z),clamp(8000-95*d,1200,8000),.08f);}
  {float best=1e9f;int f=-1;for(int i=0;i<nFlags;i++){if(gFlags[i].w<1.1f)continue;V3 d=gFlags[i].p-V3{x,cam.y,z};float l=len(d)/(gFlags[i].us?1.7f:1);if(l<best){best=l;f=i;}}float n=f<0||best>42?0:9.f/(best+3)*(.18f+.9f*g)*smooth(42,24,best);place(B_FLAG,n,f<0?0:side(gFlags[f].p.x,gFlags[f].p.z),clamp(6000-90*best,1500,6000),.05f);}
  // the band: never nearer than 34 m in the ear, because no players are drawn on the stand
  {float d=max_(len(STAND-V2{x,z}),34.f);place(B_BAND,d>330?0:20.f/d*smooth(330,190,d),side(STAND.x,STAND.z)*smooth(4,34,len(STAND-V2{x,z})),500+4300*pfExpN(d/95),.25f+.0032f*min_(d,200.f));}
  float h;float u=x-RX,w=z-RZ;roof+=((abs_(u)<13&&abs_(w)<RHW?1:builtSd(x,z)<3?.28f:sdGrotto(x,z)<-4?.3f:0)-roof)*.12f;(void)h; // under the Rialto's roof, against a wall, among the rocks
  float*m=mixOut+NBED*4;m[0]=roof;int f=underfoot(x,z);m[1]=f==0?4:2;m[2]=f==1?4:2;m[3]=f==2?4:1;m[4]=f==3?4:1;m[5]=2;m[6]=mode==1||nearBoat()?2:0;m[7]=g;}
// ---------------- moments: footsteps, birds, the oar ----------------
constexpr float HEARD[4]={2.f,2.1f,1.3f,2.6f}; // how far each surface is lifted so that your own steps stand clear of the air around you
inline int events(float dt){int n=0;auto ev=[&](int type,float gain,float pan,float cut,float send,float rate){if(n<8){float*e=evOut+n++*6;e[0]=(float)type;e[1]=gain;e[2]=clamp(pan,-1,1)*.82f;e[3]=cut;e[4]=send;e[5]=rate;}};
  clock_+=dt;float d=walked-lastW;lastW=walked;if(d<0||d>1)d=0;if(dt>0)pace+=(d/dt-pace)*min_(1.f,dt*9);
  if(mode==0&&pace>.12f){float hurry=smooth(1.9f,3.8f,pace),stride=mix(.70f,1.22f,hurry);if(acc<0)acc=stride*.6f;acc+=d;if(acc>=stride){acc-=stride;foot_^=1;stepsMade++;int on=underfoot(cam.x,cam.z);ev(on+(hurry>.5f?10:0),HEARD[on]*(.66f+.24f*hurry)*wr.r(.82f,1.12f),foot_?.09f:-.09f,16000,.10f,wr.r(.95f,1.05f));}}
  else if(acc>=0){if(acc>.28f&&mode==0){stepsMade++;int on=underfoot(cam.x,cam.z);ev(on,HEARD[on]*.36f*wr.r(.8f,1.1f),foot_?-.09f:.09f,9000,.10f,wr.r(.94f,1.02f));}acc=-1;}
  // the three people walking nearest put a foot down when their drawn legs do
  int near_[3]={-1,-1,-1};float nd[3]={110,110,110};if(lastG>=0&&gT>lastG&&gT-lastG<.2f)for(int i=0;i<nFolk;i++){if(!gFolk[i].c[3])continue;float a=gFolk[i].x-cam.x,b=gFolk[i].z-cam.z,q=a*a+b*b;if(q>=nd[2])continue;int k=2;for(;k&&q<nd[k-1];k--){nd[k]=nd[k-1];near_[k]=near_[k-1];}nd[k]=q;near_[k]=i;}
  for(int j=0;j<3;j++){if(near_[j]<0)continue;const Inst&p=gFolk[near_[j]];float q=nd[j];float o=p.c[3]/255.f*61;if(floor_((lastG*5.15f+o)/PI-.5f)==floor_((gT*5.15f+o)/PI-.5f))continue;float l=sqrt_(q);int on=underfoot(p.x,p.z);ev(on,HEARD[on]*.36f/(1+l*.45f)*wr.r(.7f,1.1f),side(p.x,p.z),clamp(8200-560*l,2200,8000),.08f,wr.r(.92f,1.1f));}
  lastG=gT;
  if((birdIn-=dt)<0){birdIn=wr.r(2.5f,1)*wr.r(1.6f,5.5f)+1.2f;int seen=0;V3 at_{};for(int k=TREE0;k<=TREE2;k++){const Inst*q=gInst+gProto[k].inst0;for(int i=0;i<gProto[k].count;i++){float a=q[i].x-cam.x,b=q[i].z-cam.z,l=a*a+b*b;if(l<100||l>75*75)continue;if(wr.f()*++seen<1)at_={q[i].x,q[i].sx*7,q[i].z};}}
    if(seen){float l=len(at_-V3{cam.x,cam.y-1.5f,cam.z});ev(4,5.2f/(l+7),side(at_.x,at_.z),clamp(9500-75*l,3200,9500),.12f+.006f*l,wr.r(.96f,1.04f));}else birdIn=4;}
  if(mode==1){if((oarIn-=dt)<0){oarIn=wr.r(2.5f,3.1f);ev(5,.55f,-.35f,7000,.05f,wr.r(.94f,1.06f));}}else oarIn=.7f;
  return n;}
}
EXPORT(soundBeds) int soundBeds(){return snd::NBED;}
// open a slot; returns the length in samples of a single sound, 0 for a bed
EXPORT(soundOpen) int soundOpen(int slot,int kind,int seed,float sr,float q){using namespace snd;if(slot<0||slot>=NSLOT)return -1;if(!tabOK){for(int i=0;i<=1024;i++)tabS[i]=pfSin(2*PI*i/1024.f);tabOK=true;}Voice&v=V[slot];v={};v.kind=kind;v.sr=sr;v.q=q;v.r.s=hash((u32)seed*2654435761u+kind*7919u)|1;for(int i=0;i<8;i++){v.w[i].a=v.r.f();v.w[i].b=v.r.f();v.w[i].t=v.r.f();}
  if(kind==FLAGS)v.f[1].set(105,.8f,sr);if(kind==BANDK)marchOpen(sr,(u32)seed);if(kind==STEP){constexpr float L[4]={.46f,.42f,.5f,.3f};v.len=(int)(L[(int)q&3]*sr);}if(kind==BIRD)v.len=birdSong(v);if(kind==OAR)v.len=(int)(1.75f*sr);if(kind==ROOM)v.len=(int)((q>.5f?.95f:1.5f)*sr);return v.len;}
EXPORT(soundRender) float* soundRender(int slot,int n){snd::run(slot,clamp((float)n,0,snd::BLK));return snd::out;}
EXPORT(soundMix) float* soundMix(){snd::mix_();return snd::mixOut;}
EXPORT(soundTick) int soundTick(float dt){return snd::events(dt);}
EXPORT(soundEvents) float* soundEvents(){return snd::evOut;}
EXPORT(soundPrep) int soundPrep(int tris){return snd::footBuild(tris);}
EXPORT(underfoot) int underfoot(float x,float z){return snd::underfoot(x,z);}
EXPORT(soundWalked) void soundWalked(float metres){walked+=metres;} // for a recorded walk, where the camera is placed and not walked
EXPORT(soundSteps) int soundSteps(){return snd::stepsMade;}
