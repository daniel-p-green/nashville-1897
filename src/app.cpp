// One world, one camera model: the walk, the matched stills and the film rehearsal all go through here.
#include "build.hpp"
#include "shaders.hpp"
constexpr int TEXN=1024,SKYW=4096;
struct Pose{float x,y,z,yaw,pitch;};
constexpr Pose S36{CAMX,CAMY,CAMZ,CAMYAW,0};
static Pose cam=S36,saved=S36; static float velX=0,velZ=0,eyeH=CAMY-1.4245f,gT=0; static bool keys[8]; static float stickX=0,stickY=0,padFast=0;
static int W_=1280,H_=720,mode=0; // 0 walk, 1 boat, 2 compare, 3 film, 4 fixed
static float lensF=FOCAL/(PX_W*.5f),lensCy=(PX_Y0-PX_H*.5f)/FOCAL; // S36 lens: half-width tangent and vertical shift
static float tanX=.6f,tanY=.35f,shiftY=0,rollC=0; static bool freeLens=false; static float boatT=0;static int boatDir=1; static Pose boatFrom; static float filmT=0;
static int pWorld,pDepth,pWater,pSky,pPaint,pSkyGen,pAO,pBlur,pFinal,tAlb,tNrm,tSkyMap,tScene=-1,tAO=-1,tB[4]={-1,-1,-1,-1},scW=0,scH=0,sh2; static M4 SM2; static V3 midC{1e9f,0,0}; static int mWorld,mSky,iAll,sh0,sh1,rt=-1,rtW=0,rtH=0,tMask,tMaskI,tFascia,tSign; static bool farDone=false; static V3 nearC{1e9f,0,0}; static M4 SM0,SM1; static int iGrass,shFar=4096; static bool reflOn=true; static float quality=1;
// picture quality: Low, Standard, High, Film. The page sets the drawing size to match; everything else about a level is here
struct Level{float grass;int nearMap,farMap,folkMap,samples;float refl,folkReach,treeNear,folkNear;};
constexpr Level LEVEL[4]={{.5f,1024,2048,1024,2,.35f,170,.28f,12},{.7f,2048,2048,2048,4,.4f,240,.7f,20},{1,2048,4096,2048,4,.6f,300,1,26},{1.7f,4096,8192,4096,4,1,420,2,48}};
static Level lv=LEVEL[2]; static bool live=false; static int scS=0; static int drawn=0,tris=0;
static bool farJump=true; static bool reach[2]={false,false}; static float walked=0;
constexpr float SE=.6109f; // 35 degrees up, almost due west: read from the lit north flank and shaded east front in S36
static const V3 SUN=norm({-.777f*.8192f,.5736f,-.629f*.8192f});
static const float ISTATE=0;
// ---------------- walking ----------------
static bool deckAt(float x,float z,float&h){if(stepAt(x,z,h))return true;if(abs_(z)<16&&abs_(x)<37.4f){if(abs_(x)<34.75f&&abs_(z)<15.44f){h=EP;return true;}if(x>0&&abs_(z)<2.45f){h=mix(EP,5.25f,(x-34.75f)/2.65f);return true;}} // the temple floor and the steps up to it
  float u=x-RX,v=z-RZ;if(abs_(u)<17.6f&&abs_(v)<RHW-.3f){h=rialtoTop(u);return true;}
  auto pier=[&](V2 c,float yaw,float y){float cs=pfCos(yaw),sn=pfSin(yaw),a=(x-c.x)*cs+(z-c.z)*sn,b=-(x-c.x)*sn+(z-c.z)*cs;return a>-1.6f&&a<1.75f&&abs_(b)<.85f;};
  if(pier(ISLELAND,-.62f,.89f)){h=max_(.89f,ground(x,z));return true;}if(pier(EASTLAND,PI,.99f)){h=max_(.99f,ground(x,z));return true;}
  for(int i=0;i<nDeck;i++){if(deckH(gDeck[i],x,z,h)){float g=ground(x,z);h=max_(h,g);return true;}}return false;}
static float floorAt(float x,float z){float h;if(deckAt(x,z,h))return h;return ground(x,z);}
// things to walk round, sorted into 8 m squares so that a step looks only at its own square
constexpr int OG=170; static int obAt[OG*OG+1],obN=-1; static unsigned short obList[60000];
static int obSq(float v){return (int)clamp((v+680)/8,0,OG-1);}
static void obSort(){obN=nObs;for(int&v:obAt)v=0;auto each=[&](auto f){for(int i=0;i<nObs;i++){const Obs&o=gObs[i];float e=o.hx+o.hz+.5f;int a=obSq(o.x-e),b=obSq(o.x+e),c=obSq(o.z-e),d=obSq(o.z+e);for(int j=c;j<=d;j++)for(int k=a;k<=b;k++)f(j*OG+k,i);}};
  int n=0;each([&](int,int){n++;});if(n>60000){obN=-2;return;}each([&](int q,int){obAt[q+1]++;});for(int q=0;q<OG*OG;q++)obAt[q+1]+=obAt[q];static int to[OG*OG];for(int q=0;q<OG*OG;q++)to[q]=obAt[q];each([&](int q,int i){obList[to[q]++]=(unsigned short)i;});}
EXPORT(walkable) int walkable(float x,float z){float h;bool dk=deckAt(x,z,h);
  if(!dk){h=ground(x,z);if(h<.42f&&!(h>YLOW+.35f&&lowSd(x,z)<12&&waterSd(x,z)>1.f))return 0;
    if(sdGarden(x,z)<3){if(bedSd(x,z)<-.35f)return 0;V2 c=local(x,z);if(len(V2{c.x-4.5f,c.z+1.45f})<.75f)return 0;}
    else{if(sdPoly(BOUND,x,z)>-.6f&&len(V2{x,z}-M(906,968))>30)return 0;if(mainBed(x,z)<-.25f)return 0;}}
  if(obN!=nObs&&obN!=-2)obSort();int sq=obSq(z)*OG+obSq(x),from=obN==-2?0:obAt[sq],upto=obN==-2?nObs:obAt[sq+1];
  for(int k=from;k<upto;k++){const Obs&o=gObs[obN==-2?k:obList[k]];float a=x-o.x,b=z-o.z,e=o.hx+o.hz+.4f;if(abs_(a)>e||abs_(b)>e)continue;float u=a*o.c+b*o.s,v=-a*o.s+b*o.c;if(abs_(u)<o.hx+.28f&&abs_(v)<o.hz+.28f)return 0;}return 1;}
#include "crowd.hpp"
static int iFolk,sh3; static M4 SM3; static bool folkOn=true; static int nFolk=0;
static bool onIsland(){return sdGarden(cam.x,cam.z)<3;}
static V2 boatPath(float t){V2 a{ISLELAND.x+1.9f,ISLELAND.z-1.6f},b{160.5f,-164.f},c{164.5f,-140.f},d{EASTLAND.x-2.9f,EASTLAND.z-1.0f};float s=1-t;return a*(s*s*s)+b*(3*s*s*t)+c*(3*s*t*t)+d*(t*t*t);}
static Pose boatPose(){float t=boatT;t=t*t*(3-2*t);if(boatDir<0)t=1-t;V2 p=boatPath(t),q=boatPath(min_(t+.01f,1.f)),r=boatPath(max_(t-.01f,0.f));V2 d=q-r;return{p.x,0,p.z,pfAtan2(d.z,d.x),0};}
static void step(float dt){
  float f=(keys[0]?1:0)-(keys[1]?1:0)+stickY,r=(keys[3]?1:0)-(keys[2]?1:0)+stickX;float l=sqrt_(f*f+r*r);if(l>1){f/=l;r/=l;}
  float sp=(keys[4]||padFast>.5f)?4.2f:1.6f; if(keys[5])cam.yaw-=dt*1.1f;if(keys[6])cam.yaw+=dt*1.1f;
  float cy=pfCos(cam.yaw),sy=pfSin(cam.yaw);float tx=(-cy*f-sy*r)*sp,tz=(sy*f-cy*r)*sp;float k=1-1/(1+dt*9);velX+=(tx-velX)*k;velZ+=(tz-velZ)*k;
  float mx=velX*dt,mz=velZ*dt;int n=(int)(sqrt_(mx*mx+mz*mz)/.08f)+1;float x0=cam.x,z0=cam.z;
  for(int i=0;i<n;i++){float a=mx/n,b=mz/n;auto ok=[&](float x,float z){return walkable(x,z)&&abs_(floorAt(x,z)-floorAt(cam.x,cam.z))<.45f;};if(ok(cam.x+a,cam.z+b)){cam.x+=a;cam.z+=b;}else if(ok(cam.x+a,cam.z))cam.x+=a;else if(ok(cam.x,cam.z+b))cam.z+=b;
    else{float m=sqrt_(a*a+b*b);bool done=false;for(int s=-1;s<=1&&!done;s+=2){float q=s*.9f,ca=pfCos(q),sa=pfSin(q),aa=(a*ca-b*sa)*.6f,bb=(a*sa+b*ca)*.6f;if(m>1e-6f&&ok(cam.x+aa,cam.z+bb)){cam.x+=aa;cam.z+=bb;done=true;}}if(!done){velX*=.5f;velZ*=.5f;}}}
  walked+=len(V2{cam.x-x0,cam.z-z0}); float want_=floorAt(cam.x,cam.z)+eyeH; cam.y+=(want_-cam.y)*(1-1/(1+dt*8));}
// ---------------- film: two honest walking shots from the same world ----------------
static Pose film(float t){ // shot A 0-9 s on the garden island; cut; shot B 9-20 s along the east bank
  auto ease=[](float u){return u<0?0.f:u;};
  if(t<9){float s=t<4.2f?0:(t-4.2f);float a=1.2f;float d=s<a?1.3f*s*s/(2*a):1.3f*(s-a*.5f);// 1.3 m/s after easing in
    V2 p0=fromLocal(0,0),p1=fromLocal(5.4f,-.15f);V2 dir=p1-p0;dir=dir*(1/len(dir));Pose p{p0.x+dir.x*d,0,p0.z+dir.z*d,CAMYAW,0};p.y=floorAt(p.x,p.z)+eyeH;return p;}
  // one smooth curve through three points on the bank, walked at a constant 1.32 m/s
  constexpr int N=600;static float px_[N+1],pz_[N+1],pl[N+1];static bool have=false;if(!have){auto B=[](float z){float x=156;while(shore(x,z)<3.f&&x<190)x+=.02f;return V2{x,z};};V2 A=B(-99),M=B(-91.5f),C=B(-84);V2 Q=M*2.f-(A+C)*.5f;float l=0;
    for(int i=0;i<=N;i++){float t2=(float)i/N,q=1-t2;V2 p=A*(q*q)+Q*(2*q*t2)+C*(t2*t2);px_[i]=p.x;pz_[i]=p.z;if(i)l+=len(V2{px_[i]-px_[i-1],pz_[i]-pz_[i-1]});pl[i]=l;}have=true;}
  float d=min_(ease(t-9)*1.32f,pl[N]);int i=0;while(i<N-1&&pl[i+1]<d)i++;float w=clamp((d-pl[i])/max_(pl[i+1]-pl[i],1e-5f),0,1);float x=mix(px_[i],px_[i+1],w),z=mix(pz_[i],pz_[i+1],w);
  Pose p{x,0,z,0,0};float g=0;for(int k=-6;k<=6;k++){int j=(int)clamp(i+k*12,0,N);g+=ground(px_[j],pz_[j]);}p.y=g/13+eyeH;
  V2 aim{12.f,-34.f};p.yaw=pfAtan2(aim.z-z,-(aim.x-x));p.pitch=.012f;return p;}
// ---------------- camera matrices ----------------
struct View{M4 vp;V3 r,u,f,eye;};
static View makeView(const Pose&p,bool mirror){float cy=pfCos(p.yaw),sy=pfSin(p.yaw),cp=pfCos(p.pitch),sp=pfSin(p.pitch);V3 f{-cy*cp,sp,sy*cp},r{-sy,0,-cy},u=cross(r,f);if(u.y<0)u=u*-1;
  if(rollC!=0){float a=pfCos(rollC),b=pfSin(rollC);V3 r2=r*a+u*b;u=u*a-r*b;r=r2;}
  V3 e{p.x,p.y,p.z};float n=.08f,fa=4200;M4 v{{r.x,u.x,-f.x,0,r.y,u.y,-f.y,0,r.z,u.z,-f.z,0,-dot(r,e),-dot(u,e),dot(f,e),1}};
  M4 pr{};pr.m[0]=1/tanX;pr.m[5]=1/tanY;pr.m[9]=-shiftY/tanY;pr.m[10]=-(fa+n)/(fa-n);pr.m[11]=-1;pr.m[14]=-2*fa*n/(fa-n);
  if(mirror){M4 m{{1,0,0,0,0,-1,0,0,0,0,1,0,0,0,0,1}};v=mul(v,m);}return{mul(pr,v),r,u,f,e};}
#include "opening.hpp"
static M4 ortho(V3 c,float half,float depth,int px){V3 f=gSun*-1,r=norm(cross(f,{0,1,0})),u=cross(r,f);float t=2*half/px;float a=dot(r,c),b=dot(u,c);a=floor_(a/t)*t;b=floor_(b/t)*t;float d=dot(f,c);return{{r.x/half,u.x/half,f.x/depth,0,r.y/half,u.y/half,f.y/depth,0,r.z/half,u.z/half,f.z/depth,0,-a/half,-b/half,-d/depth,1}};}
static void U4(int p,const char*n,float a,float b,float c,float d){float v[]={a,b,c,d};gpuVec(p,n,slen(n),v,1);} static void UM(int p,const char*n,const M4&m){gpuMat(p,n,slen(n),m.m,1);}
// Visitors arrive after the grounds do. Nobody is drawn until all are here; then they fade in together, so no one pops up beside you.
static float folkT=-1; static bool folkHere=false;
static void folkDraw(int prog,bool near){if(!folkHere)return;float hide=1-(gT-folkT)/1.5f;if(hide>0)U4(prog,"uNew",min_(hide,1.f),0,0,0);if(opOn)opSet(prog);for(int i=0;i<nBatch;i++){const Batch&b=gBatch[i];int l=near?b.lod:1;Body r=gBody[b.look][l];if(!r.count)r=gBody[b.look][1-l];if(!r.count)continue;gpuDraw(r.mesh,0,r.count,iFolk,b.first,b.n);drawn++;tris+=r.count/3*b.n;}if(hide>0)U4(prog,"uNew",0,0,0,0);}
static void draw(const Range&r,int first=0,int n=1){if(!r.count||!n)return;gpuDraw(mWorld,r.first,r.count,first<0?iGrass:iAll,first<0?-1-first:first,n);drawn++;tris+=r.count/3*n;}
static void scene(int prog,const Pose&p,int pass){ // pass 0 main, 1 reflection, 2 near shadow, 3 far shadow, 4 middle shadow
  if(opOn)opSet(prog);U4(prog,"uObj",0,0,0,0);float cy=pfCos(p.yaw),sy=pfSin(p.yaw),cp=pfCos(p.pitch),sp=pfSin(p.pitch);V3 F{-cy*cp,sp,sy*cp};float th=sqrt_(tanX*tanX+(tanY+abs_(shiftY))*(tanY+abs_(shiftY)));float cosk=1/sqrt_(1+th*th),sink=sqrt_(1-cosk*cosk);
  auto seen=[&](float x,float y,float z,float r){V3 d{x-p.x,y-p.y,z-p.z};float l2=dot(d,d);if(l2<r*r)return true;float fd=dot(d,F),lat=sqrt_(max_(0.f,l2-fd*fd));return lat*cosk-fd*sink<r;};
  // neighbouring chunks are drawn as one range where they touch
  int a0=-1,a1=0;auto flush=[&]{if(a0>=0)draw({a0,a1-a0});a0=-1;};for(int i=0;i<nChunk;i++){const Chunk&c=gChunk[i];float dx=c.x-p.x,dz=c.z-p.z,d=sqrt_(dx*dx+dz*dz);bool on=pass==3?true:pass==2?d<66+c.r:pass==4?d<230+c.r:seen(c.x,c.y,c.z,c.r)&&!(pass==1&&d>c.r+(lv.treeNear<.5f?380.f:c.ground?500.f:1e9f));if(!on){flush();continue;}if(a0>=0&&a1==c.first)a1=c.first+c.count;else{flush();a0=c.first;a1=c.first+c.count;}}flush();
  if(pass<3&&len(V2{p.x-CAMX,p.z-CAMZ})<120)draw(rPlants);if(pass!=3)draw(rFlags);int fl=pass>1?1:0;
  for(int i=0;i<nCell;i++){const Cell&c=gCell[i];const Proto&q=gProto[c.kind];float dx=c.x-p.x,dz=c.z-p.z,d=sqrt_(dx*dx+dz*dz);bool tree=c.kind>=TREE0&&c.kind<=TREE3,card=tree||c.kind==SHRUB||c.kind==TUFT||c.kind>=CONIFER;
    if(pass==3){if(!tree&&c.kind!=SHRUB&&c.kind!=PALM)continue;}
    else if(pass==4){if(c.kind==TUFT||c.kind==FOLIAGE||(c.kind>=BLOOM&&c.kind<=EDGING)||c.kind==LILYPAD||d>190+c.r)continue;}
    else if(pass==2){if((c.kind==TUFT&&d>9)||d>62+c.r)continue;}
    else{float rg=q.range*(c.kind==TUFT?quality:1);if(lv.treeNear<.5f&&(c.kind==SHRUB||pass==1))rg=min_(rg,pass==1?(c.kind==SHRUB||c.kind==CONIFER?40.f:200.f):220.f);if(d-c.r>rg)continue;if(pass==1&&(c.kind==TUFT||c.kind==BALUSTER))continue;if(pass==1&&c.kind==FOLIAGE&&d>40)continue;
      if(!seen(c.x,p.y,c.z,c.r+(tree?8.f:2.f)))continue;}
    int cnt=c.count;if(c.kind==TUFT||c.kind==FOLIAGE){float nearD=max_(0.f,d-c.r);float k=c.kind==TUFT?clamp(1.25f-nearD/16,.16f,1.f):clamp(1.5f-nearD/60,.45f,1.f);cnt=min_(c.count,max_(1,(int)(cnt*k*(pass==0?quality:quality*.6f))));}Range mr=q.mesh;if(tree){if(pass==3||(pass==4&&d-c.r>40)||d-c.r>(pass==1?60.f:120.f)*lv.treeNear)mr=gProto[c.kind-TREE0+TREEF0].mesh;else if(d-c.r>45*lv.treeNear||pass==1)mr.count=(int)(mr.count*.62f)/3*3;}if(card&&pass<2)gpuState(1,2);draw(mr,c.first,cnt);if(card&&pass<2)gpuState(1,0);}
  (void)fl;
  if(pass==0){gpuState(1,2);if(opOn)U4(prog,"uObj",0,-.5f*smooth(5,11,p.y-ground(p.x,p.z)),0,0);for(int k=0;k<GN*GN;k++){const GCell&g=gGrass[k];if(!g.n)continue;float x=(g.ix+.5f)*GCS,z=(g.iz+.5f)*GCS,d=len(V2{x-p.x,z-p.z});if(!seen(x,p.y-1.5f,z,GCS*.75f)||p.y-ground(p.x,p.z)>12)continue;float q=clamp(1.3f-max_(0.f,d-5)/17,.10f,1.f)*quality;q=min_(q,1.f);draw(gProto[TUFT].mesh,-1-k*GCAP,(int)(g.n*q));}gpuState(1,0);}
  if(pass<3){Pose b=mode==1?boatPose():Pose{ISLELAND.x+1.9f,0,ISLELAND.z-1.6f,-1.15f,0};if(mode!=1&&(reach[1]&&!onIsland()))b={EASTLAND.x-2.9f,0,EASTLAND.z-1.0f,PI*.5f,0};U4(prog,"uObj",b.x,.02f+.018f*pfSin(gT*1.3f),b.z,b.yaw);draw(rBoat);U4(prog,"uObj",0,0,0,0);}}
// the eye opens in the shade of the temple hall and closes again outside
static float gEye=1;
static void common(int p,const View&v,bool mirror){U4(p,"uCam",v.eye.x,mirror?-v.eye.y:v.eye.y,v.eye.z,mirror?1.f:0.f);U4(p,"uSun",gSun.x,gSun.y,gSun.z,gEye);if(opOn)opSet(p);U4(p,"uTime",gT,1.05f/lv.nearMap,1.3f/shFar,reflOn?1.f:0.f);UM(p,"uSM0",SM0);UM(p,"uSM1",SM1);UM(p,"uSM2",SM2);UM(p,"uSM3",SM3);gpuBind(10,sh3);gpuBind(14,tSkyMap);gpuBind(15,sh2);}
static void colour(const Pose&p,int target,int w,int h,bool refl){View v=makeView(p,refl);gpuPass(target,w,h,.7f,.75f,.8f);
  gpuUse(pSky);{V3 e=v.eye;(void)e;common(pSky,v,refl);U4(pSky,"uR",v.r.x,refl?v.r.y:v.r.y,v.r.z,tanX);U4(pSky,"uU",v.u.x,v.u.y,v.u.z,tanY);U4(pSky,"uF",v.f.x,v.f.y,v.f.z,-shiftY);if(refl){ // mirrored view: same rays with y flipped in the shader
     }gpuState(0,0);gpuBind(0,sh0);gpuBind(1,sh1);gpuDraw(mSky,0,6,iAll,0,1);}
  gpuState(1,0);gpuUse(pWorld);common(pWorld,v,refl);UM(pWorld,"uVP",v.vp);U4(pWorld,"uClip",refl?1.f:0.f,0,0,0);gpuBind(2,tMask);gpuBind(3,tMaskI);gpuBind(4,tFascia);gpuBind(5,tSign);gpuBind(7,tAlb);gpuBind(8,tNrm);scene(pWorld,p,refl?1:0);if(nFolk)folkDraw(pWorld,!refl);
  if(!refl){gpuUse(pWater);common(pWater,v,false);UM(pWater,"uVP",v.vp);U4(pWater,"uRes",(float)w,(float)h,1.f/w,1.f/h);U4(pWater,"uObj",0,0,0,0);gpuBind(6,rt);draw(rWater);draw(rLow);}}
static void quad_(int p,int target,int w,int h,float a,float b,float c,float d){gpuPass(target,w,h,0,0,0);gpuUse(p);U4(p,"uRes",(float)w,(float)h,1.f/w,1.f/h);U4(p,"uP",a,b,c,d);gpuState(0,0);}
static void quadDraw(){gpuDraw(mSky,0,6,iAll,0,1);}
// contact shading, glow and grade; everything the eye does after the light has landed
static void finish(){ int hw=max_(scW/2,1),hh=max_(scH/2,1);float it=1/tanY;(void)it;
  if(quality>=.5f){quad_(pAO,tAO,hw,hh,tanX,tanY,shiftY,0);gpuBind(11,tScene+1);quadDraw();}
  int bw=max_(scW/4,1),bh=max_(scH/4,1),cw=max_(scW/16,1),ch=max_(scH/16,1);
  quad_(pBlur,tB[0],bw,bh,1.f/bw,0,1,0);gpuBind(10,tScene);quadDraw();quad_(pBlur,tB[1],bw,bh,0,1.f/bh,0,0);gpuBind(10,tB[0]);quadDraw();
  quad_(pBlur,tB[2],cw,ch,1.3f/cw,0,0,0);gpuBind(10,tB[1]);quadDraw();quad_(pBlur,tB[3],cw,ch,0,1.3f/ch,0,0);gpuBind(10,tB[2]);quadDraw();
  quad_(pFinal,-1,W_,H_,.10f,1.f/hw,1.f/hh,gT-floor_(gT));gpuBind(10,tScene);gpuBind(11,tScene+1);gpuBind(12,tAO);gpuBind(13,tB[1]);gpuBind(9,tB[3]);quadDraw();}
static void render(const Pose&p){drawn=tris=0;{bool up=p.y>EP&&p.y<EP+14;float in=up?smooth(26.5f,19.f,abs_(p.x))*smooth(10.6f,9.6f,abs_(p.z)):0,porch=up?smooth(35.5f,31.f,abs_(p.x))*smooth(16.f,13.5f,abs_(p.z)):0,to=mix(1+.7f*porch,4.3f,in);static float was=0;float d=clamp(gT-was,0.f,.1f);was=gT;gEye=farJump||mode==4?to:gEye+(to-gEye)*(1-1/(1+d*1.6f));}float aspect=(float)W_/H_;
  if(!freeLens){float hw=1/lensF,hh=PX_H*.5f/FOCAL;tanY=hh;tanX=hh*aspect;if(tanX<hw){tanX=hw;tanY=hw/aspect;}shiftY=-lensCy;}
  // shadows: the sun is fixed, so the far map renders once and the near map only as you move
  if(!farDone){SM1=ortho({44,0,-30},690,900,shFar);gpuPass(sh1,shFar,shFar,0,0,0);gpuUse(pDepth);gpuBind(7,tAlb);UM(pDepth,"uVP",SM1);U4(pDepth,"uTime",0,0,0,0);gpuState(1,1);scene(pDepth,p,3);farDone=true;}
  {float cy=pfCos(p.yaw),sy=pfSin(p.yaw);V3 c{p.x-cy*13,1,p.z+sy*13};if(len(c-nearC)>3.f){nearC=c;SM0=ortho(c,27,140,lv.nearMap);gpuPass(sh0,lv.nearMap,lv.nearMap,0,0,0);gpuUse(pDepth);gpuBind(7,tAlb);UM(pDepth,"uVP",SM0);U4(pDepth,"uTime",0,0,0,0);gpuState(1,1);scene(pDepth,p,2);}}
  {float cy=pfCos(p.yaw),sy=pfSin(p.yaw);V3 c{p.x-cy*62,2,p.z+sy*62};if(len(c-midC)>14.f){midC=c;SM2=ortho(c,118,420,lv.nearMap);gpuPass(sh2,lv.nearMap,lv.nearMap,0,0,0);gpuUse(pDepth);gpuBind(7,tAlb);UM(pDepth,"uVP",SM2);U4(pDepth,"uTime",0,0,0,0);gpuState(1,1);scene(pDepth,Pose{c.x,p.y,c.z,p.yaw,0},4);}}
  // visitors: one buffer of places, and a small shadow map of their own that is redrawn as they move
  {bool lone=!folkOn||mode==2||mode==3;nFolk=crowdPose(gT,{p.x,p.y,p.z},p.y>14?max_(520.f,lv.folkReach):lv.folkReach,lv.folkNear,lone);if(nFolk)gpuInstanceWrite(iFolk,0,gFolk,nFolk*(int)sizeof(Inst));float cy=pfCos(p.yaw),sy=pfSin(p.yaw);SM3=ortho({p.x-cy*30,1,p.z+sy*30},40,160,lv.folkMap);gpuPass(sh3,lv.folkMap,lv.folkMap,0,0,0);gpuUse(pDepth);gpuBind(7,tAlb);UM(pDepth,"uVP",SM3);U4(pDepth,"uTime",gT,0,0,0);U4(pDepth,"uObj",0,0,0,0);gpuState(1,1);if(nFolk)folkDraw(pDepth,true);}
  // grass cells follow the visitor
  {int gx=(int)floor_(p.x/GCS),gz=(int)floor_(p.z/GCS),bud=farJump?GN*GN:2;for(int rr=0;rr<=GN/2;rr++)for(int j=-rr;j<=rr;j++)for(int i=-rr;i<=rr;i++){if(max_(abs_((float)i),abs_((float)j))!=rr||!bud)continue;int x=gx+i,z=gz+j;int k=((x%GN)+GN)%GN+GN*(((z%GN)+GN)%GN);GCell&g=gGrass[k];if(g.ix==x&&g.iz==z&&g.n>=0)continue;int n=grassCell(x,z);if(n)gpuInstanceWrite(iGrass,k*GCAP,gBlade,n*(int)sizeof(Inst));g={x,z,n};bud--;}farJump=false;}
  {auto vis=[&](float x,float z,float r){float dx=x-p.x,dz=z-p.z,d=sqrt_(dx*dx+dz*dz);if(d>r+420)return false;if(d<r)return true;float cy=pfCos(p.yaw),sy=pfSin(p.yaw),fd=-cy*dx+sy*dz,lat=sqrt_(max_(0.f,d*d-fd*fd)),c=1/sqrt_(1+tanX*tanX);return lat*c-fd*sqrt_(1-c*c)<r;};reflOn=vis(110,-90,190)||vis(-35,-200,62)||vis(150,345,62);}
  int rw=max_((int)(W_*lv.refl),1),rh=max_((int)(H_*lv.refl),1);if(rt<0||rw!=rtW||rh!=rtH){rt=gpuTarget(rw,rh,rt<0?0:-rt);rtW=rw;rtH=rh;}
  if(reflOn)colour(p,rt,rw,rh,true);
  if(tScene<0||scW!=W_||scH!=H_||scS!=lv.samples){scW=W_;scH=H_;scS=lv.samples;tScene=gpuScene(W_,H_,scS);auto T=[&](int&t,int d){t=gpuTarget(max_(W_/d,1),max_(H_/d,1),t<0?3:-t);};T(tAO,2);T(tB[0],4);T(tB[1],4);T(tB[2],16);T(tB[3],16);}
  colour(p,-2,W_,H_,false);gpuResolve();finish();}
// ---------------- interface used by the page, the capture tool and the tests ----------------
EXPORT(appParts) int appParts(){return 8;}
EXPORT(appInit) int appInit(int part){if(part<6){buildPart(part);return gOverflow?-1:1;}
  if(part==6){pWorld=gpuProgram(VS_WORLD,slen(VS_WORLD),FS_WORLD,slen(FS_WORLD));pDepth=gpuProgram(VS_WORLD,slen(VS_WORLD),FS_DEPTH,slen(FS_DEPTH));pWater=gpuProgram(VS_WORLD,slen(VS_WORLD),FS_WATER,slen(FS_WATER));pSky=gpuProgram(VS_SKY,slen(VS_SKY),FS_SKY,slen(FS_SKY));auto post=[](const char*f,int n){return gpuProgram(VS_SKY,slen(VS_SKY),f,n);};pPaint=post(FS_PAINT,slen(FS_PAINT));pSkyGen=post(FS_SKYGEN,slen(FS_SKYGEN));pAO=post(FS_AO,slen(FS_AO));pBlur=post(FS_BLUR,slen(FS_BLUR));pFinal=post(FS_FINAL,slen(FS_FINAL));return pWorld>=0&&pDepth>=0&&pWater>=0&&pSky>=0?1:-1;}
  mWorld=gpuMesh(gV,nV*(int)sizeof(Vtx),gI,nI);static Vtx q[6];float xy[]={-1,-1,1,-1,1,1,-1,-1,1,1,-1,1};static u32 qi[]={0,1,2,3,4,5};for(int i=0;i<6;i++){q[i]={};q[i].p[0]=xy[i*2];q[i].p[1]=xy[i*2+1];}mSky=gpuMesh(q,sizeof q,qi,6);
  iAll=gpuInstances(gInst,nInst*(int)sizeof(Inst));sh0=gpuTarget(lv.nearMap,lv.nearMap,1);sh1=gpuTarget(shFar,shFar,1);{static Inst z[GN*GN*GCAP];iGrass=gpuInstances(z,sizeof z);for(auto&g:gGrass)g.n=-1;}tMask=gpuTexture(MW,MKH,gMask,0);tMaskI=gpuTexture(IW,IW,gMaskI,0);tFascia=gpuTexture(FW,FH,gFascia,0);tSign=gpuTexture(TW,TH,gSign,0);farDone=false;nearC=midC={1e9f,0,0};rt=-1;tScene=tAO=-1;for(int&t:tB)t=-1;sh2=gpuTarget(lv.nearMap,lv.nearMap,1);sh3=gpuTarget(lv.folkMap,lv.folkMap,1);live=true;crowdPlan();iFolk=gpuInstances(gFolk,sizeof gFolk);
  // paint the surfaces, then the sky
  tAlb=gpuArray(TEXN,NSURF);tNrm=gpuArray(TEXN,NSURF);gpuUse(pPaint);gpuState(0,0);for(int l=0;l<NSURF;l++){gpuLayer(tAlb,l,TEXN);gpuUse(pPaint);U4(pPaint,"uP",(float)l,(float)TEXN,0,0);gpuDraw(mSky,0,6,iAll,0,1);}gpuMips(tAlb);
  for(int l=0;l<NSURF;l++){gpuLayer(tNrm,l,TEXN);gpuBind(7,tAlb);U4(pPaint,"uP",(float)l,(float)TEXN,1,0);gpuDraw(mSky,0,6,iAll,0,1);}gpuMips(tNrm);
  tSkyMap=gpuTarget(SKYW,1024,2);gpuPass(tSkyMap,SKYW,1024,0,0,0);gpuUse(pSkyGen);U4(pSkyGen,"uSun",SUN.x,SUN.y,SUN.z,1);gpuState(0,0);gpuDraw(mSky,0,6,iAll,0,1);gpuMips(tSkyMap);return 1;}
// photographed surfaces: one picture each, three squares high (colour; slope x, slope y, roughness; height, crevice), made by `shoreline pack`
static u8 scanBuf[TEXN*TEXN*12]; EXPORT(scanPtr) u8* scanPtr(){return scanBuf;}
EXPORT(scanLayer) void scanLayer(int l){if(l<0||l>=NSURF)return;static u8 t[TEXN*TEXN*4];constexpr int N=TEXN*TEXN;const u8*a=scanBuf,*b=a+N*4,*c=b+N*4;
  for(int i=0;i<N;i++){t[i*4]=a[i*4];t[i*4+1]=a[i*4+1];t[i*4+2]=a[i*4+2];t[i*4+3]=c[i*4];}gpuLayerWrite(tAlb,l,TEXN,t);for(int i=0;i<N;i++){t[i*4]=b[i*4];t[i*4+1]=b[i*4+1];t[i*4+2]=b[i*4+2];t[i*4+3]=c[i*4+1];}gpuLayerWrite(tNrm,l,TEXN,t);}
EXPORT(scanDone) void scanDone(){gpuMips(tAlb);gpuMips(tNrm);}
static u8 aoBuf[MAXV];
EXPORT(worldMesh) int worldMesh(){return mWorld;}
// the visitors arrive in their own file, one figure at a time, any time after the world is up: put the bytes at aoPtr, then call this. Returns its corners, or -1
EXPORT(folkShow) void folkShow(int fade){folkHere=true;folkT=fade?gT:gT-9;}
EXPORT(folkAdd) int folkAdd(int bytes){int k=bytes>0&&bytes<=(int)sizeof aoBuf?folkUnpack(aoBuf,bytes):-1;if(k<0)return -1;gBody[k/2][k&1]={gpuMesh(fV,fNV*(int)sizeof(Vtx),fI,fNI),fNI};return fNV;}
EXPORT(aoCount) int aoCount(){return nBaked;}
EXPORT(aoPtr) u8* aoPtr(){return aoBuf;}
EXPORT(aoApply) int aoApply(int n,u32 h){if(n!=nBaked||h!=meshHash())return 0;for(int i=0;i<n;i++)gV[i].c[3]=aoBuf[i];return 1;}
EXPORT(worldHash) u32 worldHash(){return meshHash();}
EXPORT(resize) void resize(int w,int h){W_=max_(w,1);H_=max_(h,1);}
// change level at any time; maxMap is the largest texture the card takes
EXPORT(setLevel) void setLevel(int n,int maxMap){Level o=lv;lv=LEVEL[n<0?0:n>3?3:n];lv.farMap=min_(lv.farMap,maxMap);lv.nearMap=min_(lv.nearMap,maxMap);lv.folkMap=min_(lv.folkMap,maxMap);quality=lv.grass;shFar=lv.farMap;if(!live)return;
  if(o.nearMap!=lv.nearMap){gpuTarget(lv.nearMap,lv.nearMap,-sh0);gpuTarget(lv.nearMap,lv.nearMap,-sh2);nearC=midC={1e9f,0,0};}if(o.farMap!=lv.farMap){gpuTarget(shFar,shFar,-sh1);farDone=false;}if(o.folkMap!=lv.folkMap)gpuTarget(lv.folkMap,lv.folkMap,-sh3);}
EXPORT(setCrowd) void setCrowd(int n){folkOn=n!=0;} EXPORT(crowdCount) int crowdCount(){return nSoul;} EXPORT(crowdGet) float crowdGet(int i,int k){const Soul&s=gSoul[i];return k==0?s.x:k==1?s.z:k==2?(float)s.route:(float)s.look;}
EXPORT(planAt) float planAt(float x,float z){return planSd(x,z);} EXPORT(groundAt) float groundAt(float x,float z){return floorAt(x,z);}
// the paper map is drawn from the same plan the ground is built from: r walks, g water, b height, a inside the fence
constexpr int MPW=1260,MPH=945;static u8 mapBuf[MPW*MPH*4];
EXPORT(mapPixels) u8* mapPixels(){for(int j=0;j<MPH;j++)for(int i=0;i<MPW;i++){float x=-580+i+.5f,z=-490+j+.5f;u8*o=mapBuf+(j*MPW+i)*4;bool wet=(x>-110&&x<230&&z>-320&&z<150)||(z>290&&x>60&&x<240);/* as in the ground mask */ auto sd=[](float d){return(u8)clamp(128-d*32,0,255);};o[0]=sd(pathSd(x,z));o[1]=sd(max_(min_(wet?waterSd(x,z):16.f,lowSd(x,z)),-min_(sdGarden(x,z),sdGrotto(x,z))));o[2]=0;o[3]=sd(sdPoly(BOUND,x,z));}return mapBuf;}
EXPORT(siteCount) int siteCount(){return NSITE;}
EXPORT(siteGet) float siteGet(int i,int k){const Site&s=SITE[i];const Frame&f=gSite[i];switch(k){case 0:return f.x;case 1:return f.y;case 2:return f.z;case 3:return pfAtan2(f.s,f.c);case 4:return s.hx;case 5:return s.hz;}return 0;}
EXPORT(key) void key(int k,int d){if(k>=0&&k<8)keys[k]=d;}
EXPORT(stick) void stick(float x,float y){stickX=x;stickY=y;}
EXPORT(look) void look(float dx,float dy){if(mode==2||mode==3||mode==5)return;cam.yaw+=dx;cam.pitch=clamp(cam.pitch+dy,-1.25f,1.1f);if(cam.yaw>PI)cam.yaw-=2*PI;if(cam.yaw<-PI)cam.yaw+=2*PI;}
EXPORT(action) int action(int a){ // 0 return to S36, 1 begin compare, 2 end compare, 3 board/skip boat, 4 film, 5 stop film
  if(a==0){cam=S36;velX=velZ=0;mode=0;freeLens=false;rollC=0;reach[1]=false;return 1;}
  if(a==1&&mode!=2){saved=cam;boatDir=mode==1?boatDir:boatDir;saved=mode==1?S36:cam;cam=S36;velX=velZ=0;mode=2;return 1;}
  if(a==2&&mode==2){cam=saved;mode=0;return 1;}
  if(a==3){if(mode==1){boatT=1;return 1;}if(mode!=0)return 0;float d0=len(V2{cam.x-ISLELAND.x,cam.z-ISLELAND.z}),d1=len(V2{cam.x-EASTLAND.x,cam.z-EASTLAND.z});if(d0<3.2f)boatDir=1;else if(d1<3.6f)boatDir=-1;else return 0;mode=1;boatT=0;velX=velZ=0;return 1;}
  if(a==4){mode=3;filmT=0;return 1;}if(a==5&&mode==3){cam=S36;mode=0;return 1;}return 0;}
EXPORT(nearBoat) int nearBoat(){if(mode==1)return 3;if(mode!=0)return 0;if(len(V2{cam.x-ISLELAND.x,cam.z-ISLELAND.z})<3.2f)return 1;if(len(V2{cam.x-EASTLAND.x,cam.z-EASTLAND.z})<3.6f)return 2;return 0;}
EXPORT(tick) void tick(float dt){dt=clamp(dt,0,.1f);gT+=dt;if(mode==0)step(dt);
  if(mode==1){float y0=boatPose().yaw;boatT+=dt/24.f;if(boatT>=1){V2 p=boatDir>0?V2{EASTLAND.x+1.3f,EASTLAND.z}:V2{ISLELAND.x-.6f,ISLELAND.z+.5f};reach[1]=boatDir>0;mode=0;cam.x=p.x;cam.z=p.z;cam.y=floorAt(p.x,p.z)+eyeH;}else{Pose b=boatPose();cam.x=b.x-.4f*pfCos(b.yaw);cam.z=b.z-.4f*pfSin(b.yaw);cam.y=1.22f+.02f*pfSin(gT*1.3f);(void)y0;}}
  if(mode==3){filmT+=dt;cam=film(min_(filmT,20.f));}if(mode==5)opTick(dt);}
EXPORT(frame) void frame(){if(!opOn){render(cam);return;}opTX=tanX;opTY=tanY;opLens(opT);render(cam);tanX=opTX;tanY=opTY;}
// arriving somewhere else: whoever was hurrying a moment ago stands still here
EXPORT(setPose) void setPose(float x,float y,float z,float yaw,float pitch){farJump=true;velX=velZ=0;cam={x,y<-50?floorAt(x,z)+eyeH:y,z,yaw,pitch};}
// after the page has had to build the world again: `over` is where the gondola was last left; t from 0 to 1 puts you back aboard, that far across
EXPORT(resumeBoat) void resumeBoat(int over,int dir,float t){reach[1]=over!=0;if(t>=0&&t<1){mode=1;boatDir=dir<0?-1:1;boatT=t;velX=velZ=0;}}
EXPORT(setMode) void setMode(int m){opStop();mode=m;}
EXPORT(setLens) void setLens(float tx,float ty,float sy,float roll){freeLens=tx>0;if(freeLens){tanX=tx;tanY=ty;shiftY=sy;}rollC=roll;}
EXPORT(setTime) void setTime(float t){gT=t;} EXPORT(filmPose) void filmPose(float t){mode=3;filmT=t;cam=film(t);}
EXPORT(get) float get(int k){switch(k){case 0:return cam.x;case 1:return cam.y;case 2:return cam.z;case 3:return cam.yaw;case 4:return cam.pitch;case 5:return(float)mode;case 6:return tanX;case 7:return tanY;case 8:return shiftY;case 9:return(float)drawn;case 10:return(float)tris;case 11:return walked;case 12:return(float)nV;case 13:return(float)(nI/3);case 14:return(float)nInst;case 15:return filmT;case 16:return floorAt(cam.x,cam.z);case 17:return boatT;case 18:return(float)boatDir;case 19:return reach[1]?1.f:0.f;}return 0;}
#include "sound.hpp"
