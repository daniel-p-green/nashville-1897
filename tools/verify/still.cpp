#include <unistd.h>
// One harness for any version of the world: compiled against a checkpoint's sources and against today's, it takes the same pictures from the same places at the same moment.
// usage: still JOBS W H        LEVEL=0..3 picks the picture level (2 High, 3 Film)
// OUTBASE is the folder the names in JOBS are taken from. JOBS lines:  still OUT x y z yaw pitch tanX tanY shift roll     y = -99 stands on the ground
//              stop OUT mapx mapy lookx looky eye pitch half-width     as in tools/tourlist.mjs
//              record OUT.csv FPS SECONDS                        walks the route in route.txt with the engine's own walking, and writes down the camera
//              film OUT.mp4 CAMERA.csv FPS                       replays a recorded camera, 1:1 pixels, no scaling
#define main native_main
#include "native.cpp"
#undef main
#include <sstream>
#include <fstream>
static std::string at_(const std::string&p){const char*b=getenv("OUTBASE");return p[0]=='/'||!b?p:std::string(b)+"/"+p;}  // job lists hold plain names, so folders may contain spaces
struct Way{float x,z,tx,tz,secs;std::string name;};
int main(int n,char**a){ if(n<4)return 2;int W=atoi(a[2]),H=atoi(a[3]);
  for(int i=0;i<6;i++)if(appInit(i)<0)return 3;
  bool light=loadAO(getenv("AO")?getenv("AO"):access("web/ao.z",0)==0?"web/ao.z":"web/ao.bin");
  if(!SDL_Init(SDL_INIT_VIDEO))return 1;SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,4);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_CORE);SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,24);
  SDL_Window*w=SDL_CreateWindow("verify",64,64,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);if(!SDL_GL_CreateContext(w))return 1;
  int lv=getenv("LEVEL")?atoi(getenv("LEVEL")):2;setLevel(lv,16384);if(appInit(6)<0||appInit(7)<0)return 4;
#ifdef HAS_BOUNCE
  applyBounce();
#endif
  loadScans("web/scans");printf("world %08x  vertices %d  level %d  baked light %s\n",meshHash(),nV,lv,light?"yes":"MISSING");if(!light)return 5;
  std::ifstream jobs(a[1]);std::string line;while(std::getline(jobs,line)){std::istringstream s(line);std::string cmd,out;s>>cmd>>out;if(cmd.empty()||cmd[0]=='#')continue;
    if(cmd=="stop"){float v[7];for(float&q:v)s>>q;V2 e=M(v[0],v[1]),t=M(v[2],v[3]);setTime(6);setMode(4);setPose(e.x,-99,e.z,pfAtan2(t.z-e.z,-(t.x-e.x)),v[5]);if(v[4]>0)setPose(e.x,get(16)+v[4],e.z,get(3),v[5]);setLens(v[6],v[6]*H/W,0,0);save(at_(out),grab(W,H),W,H);printf("stop %s\n",out.c_str());}
    // people OUT mapx mapy distance half-width: the two or more people standing still nearest that place, seen from in front of one of them
    if(cmd=="people"){float v[4];for(float&q:v)s>>q;V2 e=M(v[0],v[1]);int b=-1,b2=-1;float bd=1e9f;for(int i=0;i<nSoul;i++){auto&p=gSoul[i];if(p.route>=0||p.look>=LSIT||isBoy(p.look)||isGirl(p.look))continue;float d=hypotf(p.x-e.x,p.z-e.z);if(d>=bd)continue;int m=-1;float n=1.6f;for(int k=0;k<nSoul;k++)if(k!=i&&gSoul[k].route<0&&hypotf(gSoul[k].x-p.x,gSoul[k].z-p.z)<n){n=hypotf(gSoul[k].x-p.x,gSoul[k].z-p.z);m=k;}if(m<0)continue;float c=pfCos(p.yaw+.5f),q=pfSin(p.yaw+.5f);if(!walkable(p.x-q*v[2],p.z+c*v[2]))continue;bd=d;b=i;b2=m;}
      if(b<0){printf("people %s  NOBODY FOUND\n",out.c_str());continue;}auto&p=gSoul[b];auto&o=gSoul[b2];float x=(p.x*2+o.x)/3,z=(p.z*2+o.z)/3,ex=p.x-pfSin(p.yaw+.5f)*v[2],ez=p.z+pfCos(p.yaw+.5f)*v[2];setTime(6);setMode(4);setPose(ex,-99,ez,pfAtan2(z-ez,-(x-ex)),-.06f);setLens(v[3],v[3]*H/W,0,0);save(at_(out),grab(W,H),W,H);printf("people %s  %.0f m from the place asked for\n",out.c_str(),bd);}
    if(cmd=="still"){float v[9];for(float&q:v)s>>q;setTime(6);setMode(4);setPose(v[0],v[1],v[2],v[3],v[4]);setLens(v[5],v[6],v[7],v[8]);save(at_(out),grab(W,H),W,H);printf("still %s  ground %.2f  walkable %d\n",out.c_str(),get(16),(int)walkable(v[0],v[2]));}
    if(cmd=="record"){int fps;std::string route;s>>fps>>route;std::vector<Way> r;{std::ifstream f(at_(route));std::string l;while(std::getline(f,l)){if(l.empty()||l[0]=='#')continue;std::istringstream q(l);Way p;q>>p.name>>p.x>>p.z>>p.tx>>p.tz>>p.secs;V2 e=M(p.x,p.z),t=M(p.tx,p.tz);p.x=e.x;p.z=e.z;p.tx=t.x;p.tz=t.z;r.push_back(p);}}
      // each part starts at its own place and walks forward with the W key held, turning gently toward the wanted direction
      FILE*c=fopen(at_(out).c_str(),"w");fprintf(c,"part,time_s,x,y,z,yaw,pitch\n");float T=0;for(auto&p:r){setMode(0);setTime(6+T);setPose(p.x,-99,p.z,pfAtan2(p.tz-p.z,-(p.tx-p.x)),.045f);float d0=get(11);key(0,1);for(int i=0;i<(int)(p.secs*fps+.5f);i++){tick(1.f/fps);T+=1.f/fps;fprintf(c,"%s,%.4f,%.4f,%.4f,%.4f,%.5f,%.5f\n",p.name.c_str(),T,get(0),get(1),get(2),get(3),get(4));}key(0,0);for(int i=0;i<30;i++)tick(1/30.f);printf("walked %s: %.1f m\n",p.name.c_str(),get(11)-d0);}fclose(c);}
    if(cmd=="film"){std::string path;int fps;s>>path>>fps;std::ifstream f(at_(path));std::string l;std::getline(f,l);char c[1400];snprintf(c,1400,"ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s %dx%d -r %d -i - -c:v h264_videotoolbox -b:v 40M -pix_fmt yuv420p -movflags +faststart \"%s\"",W,H,fps,at_(out).c_str());FILE*p=popen(c,"w");int k=0;std::string part;while(std::getline(f,l)){for(char&q:l)if(q==',')q=' ';std::istringstream q(l);std::string nm;float t,x,y,z,yaw,pit;q>>nm>>t>>x>>y>>z>>yaw>>pit;setTime(6+t);setMode(4);
        // same standing height above this version's own ground
        setPose(x,y,z,yaw,pit);setLens(.84f,.84f*H/W,0,0);auto g=grab(W,H);fwrite(g.data(),1,g.size(),p);k++;}int rc=pclose(p);printf("film %s  %d frames %dx%d  encoder %d\n",out.c_str(),k,W,H,rc);}}
  return 0;}
