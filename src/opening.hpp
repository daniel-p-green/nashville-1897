// The opening: Centennial Park today, then the years run backwards and a ring of time sweeps out from the Parthenon, bringing the fair up behind it.
// Everything here belongs to a second set of shader programs (the same sources with OPENING defined) that is only in use while the sequence plays,
// so ordinary walking runs exactly the programs, passes and uniforms it ran before.
// INFER: today's park is imagined from general knowledge and simplified. It is the 1897 ground with the fair taken away, fewer and older trees and
// narrower paths; no survey, photograph or map of the present park was used. Known: the fair was in 1897; today's Parthenon is a later, permanent
// building in concrete on the same spot, finished in 1931.
#pragma once
static void U4(int p,const char*n,float a,float b,float c,float d);
constexpr float OP_LEN=15.5f,OP_HOLD=2.7f,OP_GO=4.1f,OP_REACH=11.3f; // seconds: today, the light falls, the ring sets out, the ring reaches the gate
static V3 gSun=SUN; static bool opOn=false,opHeld=false; static float opT=0,opTX=.6f,opTY=.35f; static Pose opEnd; static int opProg[4]={-1,-1,-1,-1},opFrame=0;
// the visitor's own lens is kept aside and given back after every frame
static float opEase(float a,float b,float t){float u=clamp((t-a)/(b-a),0,1);return u*u*u*(u*(u*6-15)+10);} // rests at both ends, no jolt
// the ring starts slowly, runs, and is well past the gate before anything there has to be finished
static float opRing(float t){if(t<OP_GO){float k=opEase(OP_HOLD+.3f,OP_GO,t);return -40+k*50;}float u=(t-OP_GO)/(OP_REACH-OP_GO);if(u<1)return 10+426*(.16f*u+.84f*u*u*(1.6f-.6f*u));return 436+(t-OP_REACH)*52+(t-OP_REACH)*(t-OP_REACH)*(t-OP_REACH)*13;}
static float opYear(float t){float u=clamp((t-OP_HOLD-.5f)/(OP_REACH+.5f-OP_HOLD-.5f),0,1);float e=u*u*(3-2*u);e=e*.75f+u*u*.25f;return 2026-129*e;}
static float opNight(float t){return opEase(OP_HOLD,OP_GO+.2f,t)*(1-opEase(OP_REACH-.5f,OP_REACH+1.5f,t));}
// the camera comes down like a crane, from above the trees to the visitor's own eyes
static Pose opPose(float t){float d=t/OP_LEN,k=opEase(4.6f,OP_LEN-1.7f,t),a=opEase(5.4f,OP_LEN-.6f,t);float lead=(1-d)*(1-d);Pose p=opEnd;float fx=-pfCos(p.yaw),fz=pfSin(p.yaw);
  float back=-22*lead*(1-k)+9*opEase(3,9,t)*(1-opEase(8,OP_LEN-.2f,t));p.x-=fx*back;p.z-=fz*back;float side=16*(1-d)*(1-k);p.x+=-pfSin(p.yaw)*side;p.z+=-pfCos(p.yaw)*side;
  p.y+=(58-12.f*d)*(1-k);p.yaw-=.085f*(1-d)*(1-k);p.pitch=mix(-.092f-.045f*(1-opEase(OP_HOLD-.5f,OP_GO+2.5f,t)),p.pitch,a);return p;}
static void opLens(float t){float a=opEase(OP_GO-.6f,OP_REACH+1.4f,t);float nx=opTX,ny=opTY,s=max_(nx*.40f,min_(nx,.18f))/nx,q=s+(1-s)*a;tanX=nx*q;tanY=ny*q;}
static void opSun(float t){float back=(1-opEase(OP_HOLD-.6f,OP_REACH+2.6f,t))*3.3f,el=SE-.30f*opNight(t);float az=pfAtan2(SUN.z,SUN.x)+back,c=pfCos(el);gSun=back==0&&el==SE?SUN:V3{pfCos(az)*c,pfSin(el),pfSin(az)*c};}
static float opTurn(float t){return (1-opEase(OP_HOLD-.6f,OP_REACH+2.6f,t))*3.3f/(2*PI);}
static void opSet(int p){float t=opT,R=opRing(t);U4(p,"uO",R,R>500?95.f:70+R*.06f,opTurn(t),gT);
  float veil=opEase(OP_HOLD+.5f,OP_GO,t)*(1-opEase(OP_REACH+.3f,OP_REACH+2.f,t));U4(p,"uO2",opEase(OP_GO+1.8f,OP_REACH+3.2f,t),opNight(t),veil,1-opEase(OP_REACH+1,OP_LEN-.3f,t));}
static void opSwap(){auto sw=[](int&a,int&b){int t=a;a=b;b=t;};sw(pWorld,opProg[0]);sw(pDepth,opProg[1]);sw(pWater,opProg[2]);sw(pSky,opProg[3]);}
static void opShadows(bool all){nearC={1e9f,0,0};if(all||opFrame%2)midC={1e9f,0,0};if(all||!(opFrame%2))farDone=false;opFrame++;} // the two wide shadow maps take turns
static void opStop(){if(!opOn)return;opOn=opHeld=false;opSwap();gSun=SUN;opShadows(true);cam=opEnd;mode=0;velX=velZ=0;}
static bool opReady(){return opProg[0]>=0||opOn;}
EXPORT(openInit) int openInit(){if(opReady())return 1;static char b[60000];auto mk=[](const char*s,char kind){const char h[]="#define OPENING 1\n";int n=0;for(int i=0;h[i];i++)b[n++]=h[i];b[16]=kind;for(int i=0;s[i]&&n<(int)sizeof b;i++)b[n++]=s[i];return n;};
  static char v[20000];auto make=[&](const char*vs,const char*fs,char kind){int n=mk(vs,kind);for(int i=0;i<n;i++)v[i]=b[i];int m=mk(fs,kind);return gpuProgram(v,n,b,m);};
  opProg[0]=make(VS_WORLD,FS_WORLD,'1');opProg[1]=make(VS_WORLD,FS_DEPTH,'1');opProg[2]=make(VS_WORLD,FS_WATER,'2');opProg[3]=make(VS_SKY,FS_SKY,'2');return opProg[0]>=0?1:-1;}
// begins where the visitor stands, which is also exactly where it ends; hold=1 keeps the first moment on screen
EXPORT(openBegin) void openBegin(int hold){if(!opReady())return;if(opOn){opHeld=hold!=0;return;}opEnd=cam;opEnd.y=floorAt(cam.x,cam.z)+eyeH;velX=velZ=0;mode=5;opSwap();opOn=true;opHeld=hold!=0;opT=0;opFrame=0;opShadows(true);opSun(0);cam=opPose(0);}
EXPORT(openEnd) void openEnd(){opStop();}
EXPORT(openAt) void openAt(float t){if(!opOn)return;if(t>=OP_LEN){opStop();return;}opT=max_(t,0.f);cam=opPose(opT);opSun(opT);opShadows(true);}
EXPORT(openGet) float openGet(int k){switch(k){case 0:return opOn?1:0;case 1:return opT;case 2:return opYear(opT);case 3:return OP_LEN;case 4:return opRing(opT);}return 0;}
static void opTick(float dt){if(!opHeld)opT+=dt;if(opT>=OP_LEN){opStop();return;}cam=opPose(opT);opSun(opT);if(!opHeld)opShadows(false);}
