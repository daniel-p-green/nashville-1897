// Small freestanding base: math, platform interface, storage. No standard library, so the same
// translation unit builds natively and as wasm32 with plain clang + wasm-ld (no Emscripten).
#pragma once
#include <stdint.h>
#include <stddef.h>
#ifdef __wasm__
#define IMPORT(n) __attribute__((import_module("env"), import_name(#n)))
#define EXPORT(n) extern "C" __attribute__((export_name(#n)))
#else
#define IMPORT(n)
#define EXPORT(n) extern "C"
#endif
extern "C" {
IMPORT(pfLog) void pfLog(const char*,int,float);
// GPU: a deliberately tiny surface, implemented once over OpenGL 4.1 and once over WebGL2.
IMPORT(gpuProgram) int gpuProgram(const char* vs,int vl,const char* fs,int fl);
IMPORT(gpuMesh) int gpuMesh(const void* v,int vbytes,const void* i,int icount);
IMPORT(gpuInstances) int gpuInstances(const void* d,int bytes);
IMPORT(gpuInstanceWrite) void gpuInstanceWrite(int inst,int first,const void* d,int bytes);
IMPORT(gpuTexture) int gpuTexture(int w,int h,const void* rgba,int repeat);
IMPORT(gpuTarget) int gpuTarget(int w,int h,int kind);               // 0 colour+depth, 1 shadow, 2 colour with mips, 3 colour; negative id = resize
IMPORT(gpuArray) int gpuArray(int size,int layers);                       // mipmapped, repeating texture array the engine paints itself
IMPORT(gpuLayer) void gpuLayer(int tex,int layer,int size);               // draw into one layer of it
IMPORT(gpuMips) void gpuMips(int tex);
IMPORT(gpuLayerWrite) void gpuLayerWrite(int tex,int layer,int size,const void* rgba);
IMPORT(gpuScene) int gpuScene(int w,int h,int samples);                               // multisampled scene; returns its resolved colour, depth is the next id
IMPORT(gpuResolve) void gpuResolve();
IMPORT(gpuPass) void gpuPass(int target,int w,int h,float r,float g,float b); // target -1 = screen, -2 = scene
IMPORT(gpuUse) void gpuUse(int prog);
IMPORT(gpuBind) void gpuBind(int unit,int tex);
IMPORT(gpuVec) void gpuVec(int prog,const char* name,int len,const float* v,int n4);
IMPORT(gpuMat) void gpuMat(int prog,const char* name,int len,const float* m,int n);
IMPORT(gpuState) void gpuState(int depthWrite,int flags);           // 1 polygon offset, 2 alpha to coverage
IMPORT(gpuDraw) void gpuDraw(int mesh,int first,int count,int inst,int instFirst,int instCount);
}
using u8=uint8_t; using u32=uint32_t;
#ifdef __wasm__
namespace std{template<class E>class initializer_list{const E*b;size_t n;constexpr initializer_list(const E*x,size_t k):b(x),n(k){}public:constexpr initializer_list():b(nullptr),n(0){}constexpr size_t size()const{return n;}constexpr const E*begin()const{return b;}constexpr const E*end()const{return b+n;}};} // freestanding wasm has no library copy
extern "C" { inline void* memset(void*d,int c,size_t n){auto p=(u8*)d;while(n--)*p++=(u8)c;return d;} inline void* memcpy(void*d,const void*s,size_t n){auto p=(u8*)d;auto q=(const u8*)s;while(n--)*p++=*q++;return d;} }
#else
#include <string.h>
#endif
// Own trig: identical bits natively and in wasm, so baked light always matches the generated mesh.
inline float pfSin(float a){double x=a;const double T=6.283185307179586;x-=T*(double)(long long)(x/T);if(x>T/2)x-=T;if(x<-T/2)x+=T;if(x>T/4)x=T/2-x;if(x<-T/4)x=-T/2-x;
 double s=x*x;return (float)(x*(1+s*(-1./6+s*(1./120+s*(-1./5040+s*(1./362880-s/39916800))))));}
inline float pfCos(float a){return pfSin((float)((double)a+1.5707963267948966));}
inline float pfTan(float a){return pfSin(a)/pfCos(a);}
inline float pfAtan2(float y,float x){double ax=x<0?-x:x,ay=y<0?-y:y;if(ax+ay<1e-12)return 0;bool sw=ay>ax;double t=sw?ax/ay:ay/ax;bool h=t>.41421356;if(h)t=(t-1)/(t+1);double s=t*t;
 double r=t*(1+s*(-1./3+s*(1./5+s*(-1./7+s*(1./9+s*(-1./11+s*(1./13-s/15)))))));if(h)r+=.7853981633974483;if(sw)r=1.5707963267948966-r;if(x<0)r=3.141592653589793-r;return (float)(y<0?-r:r);}
constexpr float PI=3.14159265358979f;
inline float sqrt_(float a){return __builtin_sqrtf(a);} inline float floor_(float a){return __builtin_floorf(a);} inline float abs_(float a){return __builtin_fabsf(a);}
template<class T> constexpr T min_(T a,T b){return a<b?a:b;} template<class T> constexpr T max_(T a,T b){return a>b?a:b;}
inline float clamp(float x,float a,float b){return x<a?a:x>b?b:x;} inline float mix(float a,float b,float t){return a+(b-a)*t;}
inline float smooth(float a,float b,float x){float t=clamp((x-a)/(b-a),0,1);return t*t*(3-2*t);}
struct V2{float x,z;}; struct V3{float x,y,z;};
inline V3 operator+(V3 a,V3 b){return{a.x+b.x,a.y+b.y,a.z+b.z};} inline V3 operator-(V3 a,V3 b){return{a.x-b.x,a.y-b.y,a.z-b.z};} inline V3 operator*(V3 a,float s){return{a.x*s,a.y*s,a.z*s};}
inline V2 operator+(V2 a,V2 b){return{a.x+b.x,a.z+b.z};} inline V2 operator-(V2 a,V2 b){return{a.x-b.x,a.z-b.z};} inline V2 operator*(V2 a,float s){return{a.x*s,a.z*s};}
inline float dot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;} inline float dot(V2 a,V2 b){return a.x*b.x+a.z*b.z;}
inline V3 cross(V3 a,V3 b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V3 a){return sqrt_(dot(a,a));} inline float len(V2 a){return sqrt_(dot(a,a));}
inline V3 norm(V3 a){float l=len(a);return l>1e-9f?a*(1/l):V3{0,1,0};}
struct M4{float m[16];};
inline M4 mul(const M4&a,const M4&b){M4 r;for(int c=0;c<4;c++)for(int i=0;i<4;i++){float s=0;for(int k=0;k<4;k++)s+=a.m[k*4+i]*b.m[c*4+k];r.m[c*4+i]=s;}return r;}
inline u32 hash(u32 x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;x^=x>>16;return x;}
struct Rng{u32 s;float f(){s=hash(s+0x9e3779b9U);return (s&0xffffff)/16777216.f;}float r(float a,float b){return a+(b-a)*f();}};
inline float hash2(int x,int y){return (hash((u32)x*73856093U^(u32)y*19349663U)&0xffff)/65535.f;}
inline float vnoise(float x,float y){float fx=floor_(x),fy=floor_(y);int ix=(int)fx,iy=(int)fy;float u=x-fx,v=y-fy;u=u*u*(3-2*u);v=v*v*(3-2*v);
 return mix(mix(hash2(ix,iy),hash2(ix+1,iy),u),mix(hash2(ix,iy+1),hash2(ix+1,iy+1),u),v);}
inline float fbm(float x,float y){return vnoise(x,y)*.55f+vnoise(x*2.1f+7,y*2.1f+3)*.29f+vnoise(x*4.3f+1,y*4.3f+9)*.16f;}
inline int slen(const char*s){int n=0;while(s[n])n++;return n;}
inline float pfExpN(float x){if(x>12)return 0;float y=1/(1+x*.0625f*(1+x*.03125f*(1+x*.0208333f)));y*=y;y*=y;y*=y;return y*y;} // e^-x, x>=0
