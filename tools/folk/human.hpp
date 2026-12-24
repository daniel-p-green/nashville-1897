// Reads the MakeHuman base mesh and shape files (CC0 1.0) and turns them into one person: shape, expression, hands, head pose.
// Runs offline, on this computer only. Nobody here is a real person: every face is a blend of generic shapes with invented numbers.
#pragma once
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <functional>
#include <thread>
#include <mutex>
#include <array>
#include <atomic>
#include "../../src/geo.hpp"
using std::vector; using std::string;
struct Target{vector<int> i;vector<V3> d;float top=0;};
struct Source{string dir;vector<V3> v;vector<std::array<int,4>> f;vector<string> g;vector<int> fg;std::map<string,Target> t;std::mutex m;
  bool load(const string&d){dir=d;FILE*F=fopen((d+"/3dobjs/base.obj").c_str(),"r");if(!F)return false;char l[512];int cur=-1;while(fgets(l,512,F)){if(l[0]=='v'&&l[1]==' '){V3 p;sscanf(l+2,"%f %f %f",&p.x,&p.y,&p.z);v.push_back(p);}else if(l[0]=='g'){char n[200];sscanf(l+2,"%199s",n);g.push_back(n);cur=(int)g.size()-1;}else if(l[0]=='f'){std::array<int,4> q{-1,-1,-1,-1};int k=0;for(char*s=strtok(l+2," \n");s&&k<4;s=strtok(nullptr," \n"))q[k++]=atoi(s)-1;f.push_back(q);fg.push_back(cur);}}fclose(F);return v.size()>19000;}
  const Target&target(const string&n){std::lock_guard<std::mutex> k(m);auto it=t.find(n);if(it!=t.end())return it->second;Target&T=t[n];FILE*F=fopen((dir+"/targets/"+n+".target").c_str(),"r");if(!F){fprintf(stderr,"missing shape file %s\n",n.c_str());exit(2);}char l[256];while(fgets(l,256,F)){int i;V3 d;if(l[0]!='#'&&sscanf(l,"%d %f %f %f",&i,&d.x,&d.y,&d.z)==4){T.i.push_back(i);T.d.push_back(d);T.top=std::max(T.top,len(d));}}fclose(F);return T;}};
inline Source SRC;
struct M3{V3 a,b,c;V3 operator*(V3 p)const{return a*p.x+b*p.y+c*p.z;}}; // columns
inline M3 mul(const M3&A,const M3&B){return{A*B.a,A*B.b,A*B.c};}
inline M3 about(V3 u,float t){u=norm(u);float c=cosf(t),s=sinf(t),k=1-c;return{{c+u.x*u.x*k,u.y*u.x*k+u.z*s,u.z*u.x*k-u.y*s},{u.x*u.y*k-u.z*s,c+u.y*u.y*k,u.z*u.y*k+u.x*s},{u.x*u.z*k+u.y*s,u.y*u.z*k-u.x*s,c+u.z*u.z*k}};}
inline M3 basis(V3 x,V3 y,V3 z){return{x,y,z};} inline M3 trans(const M3&A){return{{A.a.x,A.b.x,A.c.x},{A.a.y,A.b.y,A.c.y},{A.a.z,A.b.z,A.c.z}};}
inline float sm(float a,float b,float x){float t=(x-a)/(b-a);t=t<0?0:t>1?1:t;return t*t*(3-2*t);}
struct Shape{string n;float w;};
struct Who{bool w;float age;/*0 child 1 young 2 old*/float afr,asn;float muscle,weight;/* -1..1 */vector<Shape> s;float yaw,tilt,nod;};
constexpr int NBODY=13380;
struct Human{vector<V3> p;float scale=1;V3 off{};bool woman=false;
  V3 joint(const string&n)const{static std::map<string,vector<int>> J;static std::mutex m;std::lock_guard<std::mutex> k(m);auto&q=J[n];if(q.empty()){std::set<int> s;for(size_t i=0;i<SRC.f.size();i++)if(SRC.g[SRC.fg[i]]=="joint-"+n)for(int a:SRC.f[i])if(a>=0)s.insert(a);q.assign(s.begin(),s.end());if(q.empty()){fprintf(stderr,"no joint %s\n",n.c_str());exit(2);}}V3 c{};for(int i:q)c=c+p[i];return c*(1.f/q.size());}
  void add(const string&n,float w){if(fabsf(w)<1e-4f)return;const Target&T=SRC.target(n);for(size_t k=0;k<T.i.size();k++)p[T.i[k]]=p[T.i[k]]+T.d[k]*w;}
  void both(const string&n,float w){add(n.substr(0,n.find('/')+1)+"l-"+n.substr(n.find('/')+1),w);add(n.substr(0,n.find('/')+1)+"r-"+n.substr(n.find('/')+1),w);}
  void build(const Who&q,float height){p=SRC.v;woman=q.w;const char*G=q.w?"female":"male";const char*A[]={"child","young","old"};float cau=1-q.afr-q.asn;
    auto age=[&](int a){float x=1-fabsf(q.age-a);return x>0?x:0;};auto macro=[&](const string&n){return "macrodetails/"+n;};
    for(int a=0;a<3;a++){float k=age(a);if(k<=0)continue;string e=string("-")+G+"-"+A[a];add(macro("african"+e),q.afr*k);add(macro("asian"+e),q.asn*k);add(macro("caucasian"+e),cau*k);
      const char*Mn[]={"minmuscle","averagemuscle","maxmuscle"},*Wn[]={"minweight","averageweight","maxweight"};for(int i=0;i<3;i++)for(int j=0;j<3;j++){float a1=1-fabsf(q.muscle-(i-1)),b1=1-fabsf(q.weight-(j-1));if(a1>0&&b1>0)add(macro(string("universal")+e+"-"+Mn[i]+"-"+Wn[j]),a1*b1*k);}}
    for(auto&s:q.s){if(s.n.find("+")==s.n.find('/')+1){string r=s.n;r.erase(r.find('+'),1);both(r,s.w);}else if(s.n[0]=='@'){string u=s.n.substr(1);add("expression/units/caucasian/"+u,s.w*cau);add("expression/units/african/"+u,s.w*q.afr);add("expression/units/asian/"+u,s.w*q.asn);}else add(s.n,s.w);}
    if(q.age<.5f){V3 nk=joint("neck"),hd=joint("head");for(auto&x:p){float w=sm(nk.y-.15f,hd.y+.25f,x.y);if(w>0&&fabsf(x.x)<2.f)x=x+(x-hd)*(.22f*w);}}
    float lo=1e9f,hi=-1e9f;for(int i=0;i<NBODY;i++){lo=std::min(lo,p[i].y);hi=std::max(hi,p[i].y);}scale=height/(hi-lo);V3 o{0,lo,0};for(auto&x:p)x=(x-o)*scale;
    float cz=jointZ().z+.012f;for(auto&x:p)x.z-=cz;}
  V3 jointZ()const{return (joint("l-shoulder")+joint("r-shoulder"))*.5f;}
};
