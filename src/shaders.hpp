// GLSL shared by OpenGL 4.1 and WebGL2; the platform prepends the version/precision header.
#pragma once
#include "paint.hpp"
// ================ THE OPENING (src/opening.hpp) ================
// Compiled only into the second set of programs, which has OPENING defined: 1 for the world and its shadows, 2 for water and sky. The ordinary programs contain none of it.
// uO: radius of the ring, depth of the building zone behind it, turn of the sky, seconds.  uO2: how far the 1897 sky has come, how dark it is, strength of the dust, reserve
#define OPEN_U R"(
#ifdef OPENING
uniform vec4 uO; uniform vec4 uO2;
float oB(vec2 a){ return (uO.x-length(a))/uO.y; } // 0 as the ring arrives, 1 when the ground behind it is finished
#endif
)"
#define OPEN_VS OPEN_U R"(
#if defined(OPENING) && OPENING==1
out vec4 vO; // progress here, height as a share of the whole, 1 = stands in both years, how far it is still held above its place
#endif
)"
#define OPEN_RISE R"(
#if defined(OPENING) && OPENING==1
 { bool put=dot(iP.xz,iP.xz)>1e-4; vec2 an=put?iP.xz:p.xz; float b=oB(an); vO=vec4(9.,0.,0.,0.);
  if(vM==7){}
  else if(!put&&((abs(p.x)<37.&&abs(p.z)<18.)||(p.x>42.95&&p.x<51.&&abs(p.z)<11.6)||(abs(p.x)<3.6&&abs(p.z)<29.5)))vO.z=1.; // the Parthenon stands in both years
  else if(put&&(vM==6||vM==19)){ float h=fract(sin(dot(iP.xz,vec2(12.98,78.23)))*43758.5),t=h<.30?0.:1.15+.5*fract(h*7.); p=iP.xyz+(p-iP.xyz)*mix(t,1.,smoothstep(-.05,.95,b)); } // trees go back to their younger size
  else if(put&&(vM==5||vM==18||vM==20))p=iP.xyz+(p-iP.xyz)*smoothstep(.0,.55,b);
  else { bool man=vM==21||vM==22; float hn=man?clamp((p.y-iP.y)/2.,0.,1.)*.62:1.-exp(-max(p.y-(put?iP.y:0.),0.)/21.); float u=clamp(1.-(b-(.68*hn+.10))/.30,0.,1.); vO=vec4(b,hn,man?2.:0.,man?0.:u*u*u*2.6); p.y+=vO.w; if(put&&b<0.)p=iP.xyz; } }
#endif
)"
#define OPEN_FS R"(
#if defined(OPENING) && OPENING==1
in vec4 vO; float oh(vec3 p){ return fract(sin(dot(p,vec3(12.9898,78.233,37.719)))*43758.5453); }
// how long ago this piece was set in place; below zero it is not here yet. Walls go up course by course, a block at a time
float oAge(){ if(vO.x>8.)return 9.; if(vO.z>1.5)return vO.x-vO.y*.9-.10*oh(floor(vec3(vUV*7.,1.)))-.05; vec3 q=vec3(vW.x,vW.y-vO.w,vW.z)*vec3(.62,1.35,.62); float r=floor(q.y); q.xz+=.5*mod(r,2.); return vO.x-vO.y*.72-.17*oh(floor(q))-.03*oh(floor(q*6.)); }
#endif
)"
#define OPEN_GONE R"(
#if defined(OPENING) && OPENING==1
 float oA=oAge(); if(oA<0.)discard;
#endif
)"
#define OPEN_TODAY R"(
#if defined(OPENING) && OPENING==1
 oHot=exp(-oA*11.); if(vO.z>.5&&vO.z<1.5)c=mix(vec3(dot(c,vec3(.33)))*vec3(.80,.70,.55),c,clamp(oB(vW.xz)*2.+.1,0.,1.)); // tan concrete today, white staff then
#endif
)"
#define OPEN_PATHS R"(
#if defined(OPENING) && OPENING==1
   { float k=smoothstep(.02,.55,oB(vW.xz)); ps=mix(abs(ps+1.7)-.95,ps,k); bs=mix(4.,bs,k); }
#endif
)"
#define OPEN_LOOK R"(
#ifdef OPENING
float oHot=0.;
vec3 oOut(vec3 c){ return mix(vec3(dot(c,vec3(.25,.6,.15))),c,.72)*mix(vec3(.80,.83,.85),vec3(.90,.97,1.05),uO2.y)*mix(vec3(1.),vec3(.085,.135,.27),uO2.y); }
vec3 oHeaven(vec3 c,vec3 d){ vec3 h=normalize(vec3(-uCam.x,30.,-uCam.z)); float a=acos(clamp(dot(d,h),-1.,1.))/3.1416; return mix(oOut(c),c,smoothstep(0.,.40,uO2.x*1.4-a)); }
// the ring itself: a standing wall of lit dust, solved exactly along the line of sight, so walls, trees and water cut through it
vec3 oVeil(vec3 c,vec3 w){ if(uO2.z<=0.)return c; vec3 o=uCam.xyz,v=w-o; float L=length(v),A=dot(v.xz,v.xz),B=dot(o.xz,v.xz); vec3 e=vec3(0.); float T=1.;
 for(int i=0;i<3;i++){ float R=uO.x-float(i*i)*5.-float(i)*3.; if(R<=1.)continue; float C=dot(o.xz,o.xz)-R*R,D=B*B-A*C; if(D<=0.)continue; D=sqrt(D);
  for(int j=0;j<2;j++){ float t=(-B+(j==0?-D:D))/A; if(t<=0.||t>=1.)continue; vec3 p=o+v*t; if(p.y<-3.)continue; float y=max(p.y,0.); float g=atan(p.z,p.x)*max(uO.x,30.); 
   float n=vn(vec2(g*.030+float(i)*9.,y*.055-uO.w*.22))*.65+vn(vec2(g*.085+3.,y*.13-uO.w*.45+float(i)*5.))*.35; float H=mix(3.5,13.,smoothstep(15.,170.,uO.x))*(.45+1.1*n*n);
   float cs=D/(sqrt(A)*R),k=min(1./max(cs,.01),3.2)*smoothstep(0.,.34,cs); float a=(1.-exp(-(i==0?.62:.30)*k*(.35+n)*exp(-y/H)))*smoothstep(0.,16.,t*L)*uO2.z;
   vec3 q=mix(vec3(.62,.44,.29),vec3(2.7,2.10,1.36),exp(-y/(H*.40))*(i==0?1.:.5)); e+=T*a*q; T*=1.-a*.62; } }
 return c*T+e; }
#endif
)"
#define OPEN_HAZE R"(
#ifdef OPENING
vec3 oLate(vec3 c,vec3 w){ vec3 v=w-uCam.xyz; float d=length(v),f=1.-exp(-d/3400.-d*d/9.0e6); vec3 h=normalize(vec3(v.x,.06*d,v.z)); float r=length(w.xz)-uO.x,k=smoothstep(4.,-16.,r); vec3 a=c;
 c=mix(oOut(a),a,k)+a*vec3(4.2,2.5,1.1)*uO2.z*exp(-abs(r)/(r>0.?24.:34.))*mix(.35,1.,uO2.y)+a*vec3(2.6,1.7,.8)*oHot*mix(.3,1.,uO2.y)+vec3(.30,.17,.06)*oHot;
 c=mix(c,oHeaven(skyL(h,6.)*vec3(.84,.92,1.),h),f*mix(.62,.92,k)); return oVeil(c,w); }
#define haze oLate
#endif
)"
#define OPEN_WATER R"(
#ifdef OPENING
 { float r=length(vW.xz)-uO.x; c=mix(oOut(c),c,smoothstep(4.,-16.,r)); c=pow(tone(oVeil(vec3(0.),vW)),vec3(2.2))+c; }
#endif
)"
#define OPEN_SKY R"(
#ifdef OPENING
 { float k=smoothstep(.0,.03,uO.z); c-=vec3(9.,7.6,5.4)*disc*k; disc*=1.-k; } c=oVeil(oHeaven(c,d),uCam.xyz+d*6000.);
#endif
)"
// ================ end of the opening ================
static const char VS_WORLD[]=R"(
layout(location=0) in vec3 aP; layout(location=1) in vec3 aN; layout(location=2) in float aMat; layout(location=3) in vec4 aC; layout(location=4) in vec2 aUV;
layout(location=5) in vec4 iP; layout(location=6) in vec3 iS; layout(location=7) in vec4 iC; layout(location=8) in vec4 aE; out vec4 vE;
uniform mat4 uVP; uniform vec4 uObj; uniform vec4 uTime;
)" OPEN_VS R"(
out vec3 vW; out vec3 vN; out vec4 vC; out vec2 vUV; flat out int vM;
void main(){ vec3 q=aP,m=aN; vM=int(aMat+.5); 
 if(vM==21||vM==22||(vM==3&&iC.a<.999&&aP.y<2.6)){ int L=int(floor(aUV.x/8.)); float aw=1.; if(vM==3)L=0; if(L>31){ aw=float(L-(L>63?63:31))/32.; L=L>63?4:3; } bool go=iC.a>.001; float t=uTime.x,ph=go?t*5.15+iC.a*61.:0.; float s=go?sin(ph+((L==2||L==3)?3.14159:0.)):0.;
  if(L==1||L==2){ if(q.y<.50&&go){ float k=.80*max(0.,sin(ph+(L==2?3.14159:0.)-1.75)),c=cos(k),e=sin(k); vec2 r=vec2(q.y-.49,q.z); q.y=.49+r.x*c-r.y*e; q.z=r.y*c+r.x*e; m=vec3(m.x,m.y*c-m.z*e,m.z*c+m.y*e); } float a=.40*s,c=cos(a),e=sin(a); vec2 r=vec2(q.y-.93,q.z); q.y=.93+r.x*c+r.y*e; q.z=r.y*c-r.x*e; m=vec3(m.x,m.y*c+m.z*e,m.z*c-m.y*e); }
  else if(L==3||L==4){ float a=aw*(.34*s+.05*sin(t*.9+iP.x)),c=cos(a),e=sin(a); vec2 r=vec2(q.y-1.39,q.z); q.y=1.39+r.x*c+r.y*e; q.z=r.y*c-r.x*e; m=vec3(m.x,m.y*c+m.z*e,m.z*c-m.y*e); }
  else if(L==5&&go){ float h=clamp(1.-q.y,0.,1.); q.z+=h*h*(q.z>0.?.10*abs(sin(ph)):-.05*abs(cos(ph))); q.x+=h*.035*sin(ph)*(.4+.6*smoothstep(-.2,.2,q.z)); }
  if(go){ q.y+=.014*cos(2.*ph)-.006; if(L!=1&&L!=2)q.x+=.012*sin(ph); q.z+=.03*max(q.y-.9,0.); } else { q.x+=.010*q.y*sin(t*.55+iP.x*3.+iP.z); q.z+=.008*q.y*sin(t*.43+iP.z*2.); } }
 vec3 p=q*iS; float c=cos(iP.w),s=sin(iP.w); p=vec3(p.x*c-p.z*s,p.y,p.x*s+p.z*c)+iP.xyz; vec3 n=m/iS; n=vec3(n.x*c-n.z*s,n.y,n.x*s+n.z*c);
 float oc=cos(uObj.w),os=sin(uObj.w); p=vec3(p.x*oc-p.z*os,p.y,p.x*os+p.z*oc)+uObj.xyz; n=vec3(n.x*oc-n.z*os,n.y,n.x*os+n.z*oc);
)" OPEN_RISE R"(
 if(vM==8&&aUV.x<4.){ float u=clamp(aUV.x-2.,0.,1.); float a=u*(aUV.x<4.?.55:.12); float ph=uTime.x*3.4-u*7.+p.x*.3; p+=vec3(.4*sin(ph*.7),.25*sin(ph*1.1+1.),sin(ph))*a; n=normalize(n+vec3(0,.0,0)+vec3(.55*cos(ph),.2*cos(ph*1.1),0.)*u); }
 if(vM==8&&aUV.x>5.5){ float u=aUV.x-6.; float ph=uTime.x*5.-u*4.+iP.x+p.x+p.z; p+=vec3(.0,.10*sin(ph*1.2),.16*sin(ph))*u; }
 // a light summer breeze: tall plants lean together from the foot, bark and leaf alike, and leaves flutter on top of that
 if(iS.y>0.&&uTime.x>0.&&(vM==5||vM==19||vM==6)&&(iP.x!=0.||vM==5)){ float t=uTime.x,gu=.6+.4*sin(t*.23+iP.x*.031+iP.z*.017); float h=max(p.y-iP.y,0.); if(iP.x!=0.)p.xz+=vec2(.00075,.00050)*h*h*gu*(.55+sin(t*.83+iP.x*.35+iP.z*.21)+.35*sin(t*1.57+iP.z*.5));
  if(vM!=6){ float l=clamp(aP.y,0.,1.4); float w=sin(t*1.7+p.x*.6+p.z*.4)+.5*sin(t*3.1+p.z*1.3); vec3 f=vec3(sin(t*2.9+p.x*3.1+p.y*2.3),sin(t*3.7+p.z*3.7+p.x*1.9),sin(t*3.3+p.y*3.3+p.z*2.1)); if(vM==5)p.xz+=vec2(.014,.009)*w*l; else p+=f*.011*l*gu; } }
 vE=aE; vW=p; vN=n; vC=aC*vec4((vM==19&&aUV.x>=4.)?vec3(dot(iC.rgb,vec3(.3,.5,.2))*.45+.55):iC.rgb,1.); vC.a=(vM==21||vM==22)?aC.a:(vM==3&&iC.a<.999)?.9:aC.a*iC.a; vUV=aUV; if((vM==21||vM==22)&&aUV.x<48.||aUV.x>=64.&&vM==21)vUV.x=mod(aUV.x,8.); gl_Position=uVP*vec4(p,1.); }
)";
static const char FS_DEPTH[]=R"(
in vec3 vW; in vec3 vN; in vec4 vC; in vec2 vUV; flat in int vM; out vec4 o; uniform sampler2DArray uAlb; uniform vec4 uNew; // x: share of the visitors not yet faded in
)" OPEN_U OPEN_FS R"(
// leaves let part of the light by, so a crown shades itself and the grass softly instead of like a wall
void main(){
 if(uNew.x>0.&&fract(sin(dot(floor(gl_FragCoord.xy),vec2(12.9898,78.233)))*43758.5453)<uNew.x)discard;
)" OPEN_GONE R"(
 if(vM==19){ float k=floor(vUV.x*.5); if(texture(uAlb,vec3(vUV.x-k*2.,vUV.y,10.+min(k,1.))).a<.40)discard; vec3 q=floor(vW*11.); if(vW.y-floor(vW.y)>=0.&&fract(sin(dot(q,vec3(12.9898,78.233,37.719)))*43758.5453)<.46)discard; } o=vec4(1.); }
)";
// The sky is painted once, clouds and all, into a panorama; everything that reflects or is lit by the sky reads it back.
#define SKYMAP R"(
const vec3 SUNC=vec3(4.55,3.86,2.92);
vec3 skyL(vec3 d,float lod){ vec2 u=vec2(atan(d.z,d.x)*.15915494+.5,sqrt(clamp(d.y,0.,1.))*.996+.002); 
#ifdef OPENING
 u.x-=uO.z;
#endif
 vec3 t=textureLod(uSky,u,lod).rgb; return t*t*3.2; }
)"
static const char FS_SKYGEN[]=R"(
in vec2 vQ; out vec4 o; uniform vec4 uSun;
float hh(vec3 p){ uvec3 q=uvec3(ivec3(p)+ivec3(70000))*uvec3(1597334673u,3812015801u,2798796415u); uint n=(q.x^q.y^q.z)*1597334673u; n^=n>>15; n*=2246822519u; n^=n>>13; return float(n)*(1./4294967295.); }
float n3(vec3 p){ vec3 i=floor(p),f=fract(p); f=f*f*(3.-2.*f); return mix(mix(mix(hh(i),hh(i+vec3(1,0,0)),f.x),mix(hh(i+vec3(0,1,0)),hh(i+vec3(1,1,0)),f.x),f.y),mix(mix(hh(i+vec3(0,0,1)),hh(i+vec3(1,0,1)),f.x),mix(hh(i+vec3(0,1,1)),hh(i+vec3(1,1,1)),f.x),f.y),f.z); }
float f3(vec3 p){ return n3(p)*.52+n3(p*2.07+3.1)*.27+n3(p*4.19+7.7)*.14+n3(p*8.7+1.3)*.07; }
const float B=1250.,T=2550.;
float dens(vec3 p,bool fine){ float h=(p.y-B)/(T-B); if(h<0.||h>1.)return 0.; vec2 q=p.xz*.00023; float big=n3(vec3(q*.55+4.7,2.))*.62+n3(vec3(q*1.9+1.3,5.))*.38; float cell=n3(vec3(q*4.2,9.)); float cov=smoothstep(.50,.80,big+.20*cell); float top=mix(.22,1.,smoothstep(.0,1.,cov)); float shape=smoothstep(.0,.07,h)*smoothstep(top,top*.45,h); float d=cov*shape; if(d<=.001)return 0.; float e=fine?f3(p*vec3(.0021,.0026,.0021)):n3(p*.0021)*.6+.2; d=d*1.55-(1.-smoothstep(.15,.80,e))*1.02; return clamp(d*2.1,0.,1.); }
void main(){ vec2 u=vQ*.5+.5; float a=(u.x-.5)*6.2831853; float y=((u.y-.002)/.996); y=y*y; float r=sqrt(max(1.-y*y,0.)); vec3 d=vec3(cos(a)*r,y,sin(a)*r); float s=max(dot(d,uSun.xyz),0.);
 vec3 z=vec3(.066,.182,.520),m=vec3(.250,.500,.960),h=vec3(1.02,1.16,1.27); float k=1.-exp(-y*2.3); vec3 c=mix(m,z,smoothstep(.0,.95,k)); c=mix(h,c,1.-exp(-y*8.5)); c+=vec3(1.,.82,.58)*(.09*pow(s,5.)+.26*pow(s,36.)+.7*pow(s,420.));
 // thin high cirrus
 vec2 q=d.xz/(y+.10); float w=f3(vec3(q*vec2(.55,2.6)+f3(vec3(q*.7,1.))*1.7,3.)); c=mix(c,vec3(1.45,1.50,1.56),smoothstep(.50,.86,w)*.24*smoothstep(.06,.4,y));
 if(y>.010){ float t0=B/y,t1=min(T/y,t0+9000.); float near=smoothstep(62000.,20000.,t0); if(near>0.){ const int N=44; float dt=(t1-t0)/float(N),t=t0+dt*hh(vec3(gl_FragCoord.xy,3.)); float tr=1.; vec3 acc=vec3(0.); float ph=mix(.72,1.9,pow(s,7.)); 
  for(int i=0;i<N&&tr>.02;i++,t+=dt){ vec3 p=d*t; float dn=dens(p,true); if(dn<.004)continue; float l=0.; float st=95.; vec3 g=p; for(int j=0;j<5;j++){ g+=uSun.xyz*st; l+=dens(g,j<2)*st; st*=1.55; } float hgt=clamp((p.y-B)/(T-B),0.,1.); float sunT=exp(-l*.0052)*.80+exp(-l*.0011)*.20; float powd=1.-.55*exp(-dn*6.); vec3 li=vec3(3.05,2.78,2.42)*sunT*ph*powd+mix(vec3(.40,.47,.58),vec3(.66,.80,1.02),hgt); float ab=1.-exp(-dn*dt*.0125); acc+=tr*ab*li; tr*=1.-ab; }
  float fade=near*smoothstep(.010,.055,y); vec3 cc=acc+c*tr; float hz=1.-exp(-t0/30000.); cc=mix(cc,mix(c,h,.35),hz*(1.-tr)); c=mix(c,cc,fade); } }
 c=mix(vec3(.94,1.03,1.09),c,smoothstep(-.01,.10,y)*.75+.25); o=vec4(sqrt(clamp(c/3.2,0.,1.))+(hh(vec3(gl_FragCoord.xy,1.))-.5)/255.,1.); }
)";
#define COMMON R"(
uniform vec4 uCam; uniform vec4 uSun; uniform vec4 uTime; uniform highp sampler2DShadow uSh0; uniform highp sampler2DShadow uSh1; uniform highp sampler2DShadow uSh2; uniform mat4 uSM0; uniform mat4 uSM1; uniform mat4 uSM2; uniform mat4 uSM3; uniform highp sampler2DShadow uSh3; uniform sampler2D uSky;
)" OPEN_U R"(
float h21(vec2 p){ uvec2 q=uvec2(ivec2(floor(p))+ivec2(400000))*uvec2(1597334673u,3812015801u); uint n=(q.x^q.y)*1597334673u; n^=n>>15; n*=2246822519u; n^=n>>13; return float(n)*(1./4294967295.); }
float vn(vec2 p){ vec2 i=floor(p),f=fract(p); f=f*f*(3.-2.*f); return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y); }
float fbm(vec2 p){ return vn(p)*.53+vn(p*2.13+7.1)*.28+vn(p*4.31+3.7)*.19; }
)" SKYMAP R"(
#define PCF(S,P,E,Z) { float r=0.; for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){ float w=float((2-abs(i))*(2-abs(j))); r+=w*texture(S,vec3(P.xy+vec2(i,j)*E,P.z-Z)); } return r/16.; }
float folk(vec3 w,vec3 n){ vec3 p=(uSM3*vec4(w+n*.035,1.)).xyz*.5+.5; vec2 e=abs(p.xy-.5); if(max(e.x,e.y)>.49||p.z>1.)return 1.; float r=0.; for(int i=0;i<4;i++)r+=texture(uSh3,vec3(p.xy+(vec2(i&1,i>>1)-.5)*(1.6/2048.),p.z-.0006)); return r*.25; }
float shade(vec3 w,vec3 n){ vec3 p=(uSM0*vec4(w+n*.030,1.)).xyz*.5+.5; vec2 e=abs(p.xy-.5); if(max(e.x,e.y)<.485&&p.z<1.)PCF(uSh0,p,uTime.y,.0005)
 p=(uSM2*vec4(w+n*.10,1.)).xyz*.5+.5; e=abs(p.xy-.5); if(max(e.x,e.y)<.49&&p.z<1.)PCF(uSh2,p,uTime.y,.0007)
 p=(uSM1*vec4(w+n*.26,1.)).xyz*.5+.5; if(any(lessThan(p,vec3(.005)))||any(greaterThan(p,vec3(.995))))return 1.; PCF(uSh1,p,uTime.z,.0009) }
float shadow(vec3 w,vec3 n){ return shade(w,n)*folk(w,n); }
bool gIn=false; // in the hall the eye opens; the daylight outside gains only part of that, as an eye that takes in both would have it
vec3 tone(vec3 c){ c=max(c,0.)*.47*(gIn?uSun.w:pow(uSun.w,.45)); c=clamp((c*(2.51*c+.03))/(c*(2.43*c+.59)+.14),0.,1.); return pow(c,vec3(1./2.2)); }
)" OPEN_LOOK R"(
vec3 haze(vec3 c,vec3 w){ vec3 v=w-uCam.xyz; float d=length(v); float f=1.-exp(-d/3400.-d*d/9.0e6); vec3 dir=v/max(d,.01); return mix(c,skyL(normalize(vec3(dir.x,.06,dir.z)),6.)*vec3(.84,.92,1.),f*.92); }
)" OPEN_HAZE R"(
// light arriving from the whole sky and from sunlit ground, by direction
vec3 ambient(vec3 n){ vec3 up=vec3(.66,.76,1.10),hz=vec3(.74,.72,.76),gd=vec3(.50,.38,.25); vec3 a=n.y>0.?mix(hz,up,n.y):mix(hz,gd,-n.y); a=mix(a,a*.5+gd*.62,.42*(1.-abs(n.y))); float s=dot(normalize(n+vec3(0.,.001,0.)),normalize(vec3(uSun.x,.25,uSun.z))); return a*(.94+.20*s)*1.34; }
)"
static const char FS_WORLD[]=COMMON R"(
in vec3 vW; in vec3 vN; in vec4 vC; in vec2 vUV; in vec4 vE; flat in int vM; out vec4 o;
uniform vec4 uClip; uniform vec4 uNew; uniform sampler2D uMask; uniform sampler2D uMaskI; uniform sampler2D uFascia; uniform sampler2D uSign; uniform sampler2DArray uAlb; uniform sampler2DArray uNrm;
vec3 gN; vec3 tC; vec4 tN; float tH; vec3 dX,dY;
)" OPEN_FS R"(
// lay a painted surface on the plane spanned by T and B
void lay(float L,vec2 uv,vec2 gx,vec2 gy,vec3 T,vec3 B,float w,inout vec3 nn){ vec4 a=textureGrad(uAlb,vec3(uv,L),gx,gy),n=textureGrad(uNrm,vec3(uv,L),gx,gy); vec2 q=n.xy*2.-1.; tC+=a.rgb*a.rgb*w; tH+=a.a*w; tN+=vec4(0.,0.,n.zw)*w; nn+=(T*q.x+B*q.y)*w; }
void flatS(float L,vec2 p,float s,vec3 T,vec3 B,float k){ tC=vec3(0.);tN=vec4(0.);tH=0.; vec3 nn=vec3(0.); vec2 u=p*s; lay(L,u,dFdx(u),dFdy(u),T,B,1.,nn); gN=normalize(gN+nn*k); }
void triS(float L,vec3 p,float s,float k){ tC=vec3(0.);tN=vec4(0.);tH=0.; vec3 nn=vec3(0.); vec3 w=pow(abs(gN),vec3(7.)); w=max(w-.012,0.); w/=w.x+w.y+w.z; p*=s; vec3 a=dX*s,b=dY*s;
 if(w.x>0.)lay(L,p.zy,a.zy,b.zy,vec3(0,0,1),vec3(0,1,0),w.x,nn); if(w.y>0.)lay(L,p.xz,a.xz,b.xz,vec3(1,0,0),vec3(0,0,1),w.y,nn); if(w.z>0.)lay(L,p.xy,a.xy,b.xy,vec3(1,0,0),vec3(0,1,0),w.z,nn); gN=normalize(gN+nn*k); }
float seg2(vec2 p,vec2 a,vec2 b){ vec2 d=b-a; return length(p-a-d*clamp(dot(p-a,d)/dot(d,d),0.,1.)); }
vec3 bump(vec3 n,float a,float b){ vec3 r1=cross(dY,n),r2=cross(n,dX); float det=dot(dX,r1); vec3 g=sign(det)*(a*r1+b*r2); return normalize(abs(det)*n-g); }
float ggx(vec3 N,vec3 V,vec3 L,float r){ vec3 H=normalize(V+L); float nh=max(dot(N,H),0.),nv=max(dot(N,V),.02),nl=max(dot(N,L),0.),a=r*r,a2=a*a; float d=nh*nh*(a2-1.)+1.; float k=(r+1.)*(r+1.)*.125; return a2/(3.1416*d*d)*.25/((nv*(1.-k)+k)*(nl*(1.-k)+k)); }
vec3 envR(vec3 R,float lod){ vec3 s=skyL(vec3(R.x,max(R.y,.01),R.z),lod); return mix(vec3(.085,.095,.060)+.10*s,s,smoothstep(-.03,.10+lod*.03,R.y)); }
void main(){
 if(uClip.x>.5&&vW.y<-.03)discard; if(uNew.x>0.&&fract(sin(dot(floor(gl_FragCoord.xy),vec2(12.9898,78.233)))*43758.5453)<uNew.x)discard;
 dX=dFdx(vW); dY=dFdy(vW); vec3 V=normalize(uCam.xyz-vW); vec3 G=normalize(vN); gN=G; float dist=length(uCam.xyz-vW); vec3 c=pow(vC.rgb,vec3(2.2)); float ao=vC.a,rough=.85,f0=.04,cav=1.,trans=0.,hgt=0.,glow=0.,alpha=1.,wrap=0.,skin=0.; vec3 emis=vec3(0.),hT=vec3(0.); bool soft=false;
)" OPEN_GONE OPEN_TODAY R"(
 float px=max(length(dX),length(dY));
 // round shapes: patterns are laid from a direction held in 15 degree steps, or a normal that turns with every pixel would spin them into rings
 vec3 Gs=G; bool rnd_=false; { vec3 fw=fwidth(G); if(fw.x+fw.y+fw.z>4e-6){ rnd_=true; float st=.2617994,az=floor(atan(G.z,G.x)/st+.5)*st,el=floor(asin(clamp(G.y,-1.,1.))/st+.5)*st; Gs=vec3(cos(el)*cos(az),sin(el),cos(el)*sin(az)); } }
 vec3 Tw=abs(Gs.y)>.985?vec3(1,0,0):normalize(vec3(-Gs.z,0.,Gs.x)); vec3 Bw=cross(Gs,Tw); if(Bw.y<0.)Bw=-Bw; vec2 fl=vec2(dot(vW,Tw),dot(vW,Bw));
 vec2 wall=abs(G.x)>abs(G.z)?vec2(vW.z,vW.y):vec2(vW.x,vW.y); if(abs(G.y)>.8&&!(rnd_&&(vM==0||vM==12)))wall=vW.xz;
 if(vM==24){ emis=vec3(.92,.97,1.05)*mix(.82,1.06,fbm(vW.xz*.9))*mix(.75,1.,smoothstep(.0,.06,min(fract(vW.x*1.35),fract(vW.z*1.35)))); c=vec3(.5); }
 else if(vM==25){ // a varnished canvas as most visitors see most of them: land, sea or a sitter in brown light. Not any real painting
   vec2 q=vUV; float sd=vC.r*91.+vC.b*37.,ty=vC.g,k1=h21(vec2(sd,1.)),k2=h21(vec2(sd,2.)),k3=h21(vec2(sd,3.)),k4=h21(vec2(sd,4.)),k5=h21(vec2(sd,5.)); float br=fbm(q*vec2(46.,60.)+sd)*.5+.5*fbm(q*vec2(17.,70.)+sd),wb=fbm(q*7.+sd)-.5,wf=fbm(q*26.+sd)-.5; vec3 a;
   if(ty<.5){ float hz=.26+.30*k1; vec3 lo=mix(vec3(.60,.52,.36),vec3(.62,.36,.18),k2),hi=mix(vec3(.20,.27,.34),vec3(.17,.16,.16),k3); float cd=smoothstep(.40,.72,fbm(vec2(q.x*2.2+wb*.4,q.y*4.5)+sd)); a=mix(lo,hi,smoothstep(hz,hz+.55,q.y+wb*.10)); a=mix(a,mix(lo*1.18,hi*.62,k4),cd*.62);
     if(k5<.30){ vec3 w=mix(hi*.75,lo*.72,smoothstep(.0,hz,q.y)*.8); w*=mix(.72,1.35,smoothstep(.42,.66,fbm(vec2(q.x*7.,q.y*46.)+sd))); a=mix(a,w,smoothstep(hz+.004,hz-.004,q.y)); float sx=.3+.7*k4,sh=.13+.12*k3; vec2 u=vec2(q.x-sx,q.y-hz+.03); float sail=smoothstep(.006,-.006,abs(u.x+u.y*.10)-(sh-u.y)*.42)*step(.02,u.y)*smoothstep(sh,sh-.02,u.y); a=mix(a,mix(vec3(.42,.36,.26),vec3(.12,.09,.07),step(.5,k2)),sail*.85); a*=1.-.7*smoothstep(.055,.035,abs(u.x))*smoothstep(.016,.006,abs(u.y-.008)); }
     else { float h1=hz+.13*(fbm(vec2(q.x*2.1+sd,3.))-.4),h2=hz-.06+.16*(fbm(vec2(q.x*2.7+sd,7.))-.5); a=mix(a,mix(vec3(.17,.20,.20),lo,.30),smoothstep(h1+.014,h1-.014,q.y)); vec3 gr=mix(vec3(.070,.066,.026),vec3(.23,.165,.065),fbm(q*vec2(4.,13.)+sd)); a=mix(a,gr,smoothstep(h2+.012,h2-.02,q.y)); if(k4<.5){ float cx=.62+.22*sin(q.y*7.+sd)*(hz-q.y)*3.; a=mix(a,mix(lo,hi,.35)*.8,smoothstep(.02+.30*(h2-q.y),.01+.24*(h2-q.y),abs(q.x-cx))*smoothstep(h2-.03,h2-.05,q.y)); }
       float m=0.; for(int i=0;i<3;i++){ float f=float(i),x=-.05+1.5*h21(vec2(sd,11.+f)),r=.10+.17*h21(vec2(sd,21.+f)); vec2 u=(q-vec2(x,h2+r*.85))*vec2(1.25,.90); m=max(m,smoothstep(.10,-.06,length(u)-r+wb*.34+wf*.16)); m=max(m,smoothstep(.010,.004,abs(q.x-x+wb*.03))*step(q.y,h2+r)*step(h2-.10,q.y)); } a=mix(a,mix(vec3(.030,.034,.014),vec3(.105,.095,.032),smoothstep(-.1,.3,wf+wb)),m*.94); } }
   else { float cx=.37+(k1-.5)*.14,hy=.60+.10*k2,sz=.82+.42*k3; vec2 p=(q-vec2(cx,hy))/sz; a=mix(vec3(.030,.021,.014),vec3(.135,.095,.055),smoothstep(.75,.05,length(p-vec2(.16,-.04))+wb*.25)); vec3 cl=k4<.60?vec3(.022,.018,.017):k4<.8?vec3(.27,.22,.16):vec3(.115,.035,.028); float sl=p.x*(k5<.5?1.:-1.); float bod=length(vec2(p.x*1.45-.02,(p.y+.62)*.86)); a=mix(a,cl*mix(.35,1.9,smoothstep(.12,-.22,sl+wb*.35))*mix(.7,1.4,wf+.5),smoothstep(.47,.40,bod+wb*.05));
     float hd=length(p*vec2(1.36,1.)); vec3 fl2=mix(vec3(.44,.27,.165),vec3(.085,.045,.027),smoothstep(-.035,.055,sl+wb*.05)); a=mix(a,vec3(.028,.018,.012),smoothstep(.140,.100,length((p-vec2(.012,.030))*vec2(1.15,1.))+wb*.05)*.95); a=mix(a,fl2,smoothstep(.108,.082,hd+wb*.02)*smoothstep(.095,.050,p.y+wb*.03)); a=mix(a,vec3(.40,.35,.27),smoothstep(.040,.018,length((p-vec2(.0,-.135))*vec2(.9,1.6)))*step(.35,k5)*.8); a=mix(a,fl2*.75,smoothstep(.055,.030,length((p-vec2(-.06,-.44))*vec2(.8,1.6))+wb*.06)*.8); }
   c=a*mix(.70,1.26,br)*vec3(1.02,.95,.80); rough=.42; f0=.040; gN=normalize(G+(vec3(br)-.5)*.02); }
 else if(vM==26){ float m=fbm(vW.xy*31.+vW.zz*27.),u=vUV.x,b=.5+.5*sin(u*150.),l=.62+.16*sin(u*52.)*sin(vUV.y*46.+.6),in1=smoothstep(.030,.020,vUV.y),e=mix(l,b,in1),k=smoothstep(.016,.004,max(length(dX),length(dY))); c*=mix(.62,1.16,m)*mix(.92,mix(.72,1.10,e),k); f0=.16; rough=.44; cav=mix(.8,1.,m); }
 else if(vM==23){ // staff or gypsum, newly cast and smooth: matt, off-white, a little grey where water has sat and dust in the hollows
   triS(0.,vW,1.3,.13); float m=fbm(wall*.8+3.),m2=fbm(wall*vec2(2.6,.5)+9.); c*=mix(vec3(.93),tC*.98,.22)*mix(.94,1.03,m); cav=mix(1.,tN.w,.35); rough=.86; c=mix(c,c*vec3(.93,.88,.79),smoothstep(.55,.9,m2)*.22); c*=mix(vec3(.80,.76,.69),vec3(1.),smoothstep(.12,.70,ao)); }
 else if(vM==0||vM==12){ // cast staff
   float band=vM==12?mix(.62,1.18,smoothstep(-.3,.4,sin(atan(vN.z,vN.x)*8.))):1.; triS(0.,vW,.42,.55); vec3 t1=tC; float r1=tN.z,c1=tN.w; float m=fbm(wall*.42+3.),m2=fbm(wall*vec2(2.3,.36)+9.); c*=t1*band*.70; cav=c1; rough=r1;
   c*=mix(.80,1.10,m)*mix(.90,1.05,m2); c=mix(c,c*vec3(.90,.82,.68),smoothstep(.50,.86,m2)*.34);
   // sides carry rain streaks and tops carry dirt; the two blend, or sculpture is cut into hard patches where it turns
   float sd=1.-smoothstep(.52,.80,abs(G.y)),tp=smoothstep(.52,.88,G.y); if(sd>0.){ float run=vn(vec2(wall.x*3.1,wall.y*.22+3.))*.6+vn(vec2(wall.x*11.,wall.y*.40))*.4; c*=1.-vec3(.12,.145,.18)*smoothstep(.52,.86,run)*(1.-.5*smoothstep(.02,.2,px))*sd; }
   if(tp>0.){ float mt=m; if(rnd_)mt=fbm(vW.xz*.42+3.); c*=mix(vec3(1.),mix(vec3(.62,.60,.54),vec3(.94),smoothstep(.25,.7,mt)),tp); }
   c*=mix(vec3(.84,.80,.73),vec3(1.),smoothstep(.10,.60,ao)); }
 else if(vM==1||vM==15){ float H=vM==1?.293:.135; float b=vW.y/H,bi=floor(b),bf=fract(b); float along=fl.x; float seg=floor(along/4.3+h21(vec2(bi,3.))*7.); float t=h21(vec2(bi,seg)); vec2 q=vec2(along+t*13.,vW.y+t*7.); flatS(4.,q,.62,Tw,vec3(0,1,0),.35); float k=smoothstep(H*.5,H*.06,px); c*=tC*.92*mix(1.,mix(.80,1.10,t),.35+.65*k); cav=tN.w; rough=tN.z; 
   float lap=vM==15?smoothstep(.0,.16,bf):smoothstep(.0,.07,bf)*smoothstep(1.,.965,bf); c*=mix(.93,mix(.34,1.,lap),k); hgt=(vM==15?bf*.014:lap*.010)*k; float jt=smoothstep(.006,.0,abs(fract(along/4.3+h21(vec2(bi,3.))*7.)-.5)-.494); c*=1.-.45*jt*k; 
   float run=vn(vec2(along*2.7,vW.y*.25)); c*=mix(.78,1.08,fbm(vec2(along*.21,vW.y*.27)))*(1.-.16*smoothstep(.5,.9,run)); c*=mix(vec3(.80,.76,.70),vec3(1.),smoothstep(.1,.6,ao)); }
 else if(vM==2&&dot(G,V)<0.){ gN=-gN; flatS(13.,fl.yx,.55,Bw,Tw,.55); c*=tC*mix(.70,1.,fbm(wall*1.7)); cav=tN.w; rough=.62; } // the boarded underside
 else if(vM==2){ float u=fract(fl.x/.31); float rr=smoothstep(.0,.16,u)*smoothstep(1.,.84,u); float k=smoothstep(.085,.025,px); float row=fract(fl.y/.42),rk=smoothstep(.0,.10,row); triS(0.,vW,.9,.25); float id=h21(vec2(floor(fl.x/.31),floor(fl.y/.42))); c*=tC*mix(.90,mix(.40,1.08,rr)*mix(.62,1.,rk)*mix(.78,1.14,id),k); c*=mix(.72,1.12,fbm(vW.xz*.45)); hgt=(sin(u*3.14159)*.035+(1.-row)*.02)*k; rough=.72; }
 else if(vM==3){ if(G.y<-.9)flatS(13.,fl.yx,.55,Bw,Tw,.55); else if(G.y>.9)flatS(14.,fl.yx,.5,Bw,Tw,.6); else flatS(4.,fl,.9,Tw,Bw,.30); c*=tC*mix(.84,1.06,fbm(wall*1.7)); cav=tN.w; rough=.52+.2*(1.-tH); c*=mix(vec3(.82,.78,.72),vec3(1.),smoothstep(.1,.6,ao)); }
 else if(vM==4){ c*=mix(.72,1.12,fbm(wall*5.)); rough=.38+.25*fbm(wall*3.); f0=.055; }
 else if(vM==5){ float fd=dot(gN,V); if(fd<0.)gN=vUV.x>=2.?-gN:normalize(gN-V*fd*1.15); soft=true; trans=.62; rough=.48; if(vUV.x>=2.){ float t=vUV.x-2.,q=abs(vUV.y*2.-1.); float vein=smoothstep(.035,.0,q)+.55*smoothstep(.09,.0,abs(fract((t-q*.55)*7.)-.5))*(1.-q*.5); c*=mix(1.,1.30,clamp(vein,0.,1.)); c*=mix(.72,1.12,fbm(vUV*9.+vW.xz)); float rot=fbm(vUV*vec2(5.,7.)+vW.xz*2.); c=mix(c,vec3(.15,.105,.05),smoothstep(.80,.98,rot*.72+q*.24+t*.14)); rough=.50; } }
 else if(vM==6){ vec2 q=vec2(vUV.x*2.,vW.y*.42); vec3 T=normalize(vec3(-G.z,0.,G.x)+1e-4),B=vec3(0,1,0); if(vUV.y>=3.9){ q=vec2(vUV.x*2.,vUV.y*.62); vec2 ux=dFdx(q),uy=dFdy(q); T=normalize(dX*uy.y-dY*ux.y+1e-7); B=normalize(dY*ux.x-dX*uy.x+1e-7); } flatS(3.,q,1.,T,B,1.35); vec3 bk=mix(vec3(dot(tC,vec3(.33))),tC,.45)*2.3; if(vUV.y>=3.9){ float up=vUV.y-4.; bk*=mix(.72,1.12,fbm(vec2(q.x*1.3,vW.y*.55))); float mo=smoothstep(.62,.30,up)*smoothstep(.35,.62,fbm(vW.xz*5.+vW.y*2.)+.10*G.y); bk=mix(bk,vec3(.30,.40,.13)*(.5+tH),mo*.60); bk=mix(bk,vec3(.95,.98,.86)*(.45+.6*tH),smoothstep(.60,.74,fbm(vec2(q.x*4.,vW.y*2.6)))*.28); bk*=mix(.62,1.,smoothstep(-.02,.22,up)); } c*=bk; cav=tN.w; rough=.95; }
 else if(vM==7){ 
   vec4 m=texture(uMask,(vW.xz-vec2(-580.,-490.))/vec2(1260.,945.)); float ps=(m.r*255.-128.)/32.,bs=(m.g*255.-128.)/14.,lk=(m.b*255.-128.)/8.; vec2 iu=(vW.xz-vec2(112.,-180.))/50.; bool isl=all(greaterThan(iu,vec2(.01)))&&all(lessThan(iu,vec2(.8,.99)))&&lk<-3.; if(isl){ m=texture(uMaskI,iu); ps=(m.r*255.-128.)/64.; bs=(m.g*255.-128.)/64.; lk=(m.b*255.-128.)/32.; }
)" OPEN_PATHS R"(
   vec2 w=vW.xz; float n1=fbm(w*1.7),n2=fbm(w*7.3+3.),big=fbm(w*.11+5.),mid=fbm(w*.47+1.); float far=clamp(1.-vC.r,0.,1.); vec3 T=vec3(1,0,0),B=vec3(0,0,1); mat2 R=mat2(.829,.559,-.559,.829);
   flatS(2.,w,.62,T,B,1.); vec3 gc=tC; float gh=tH; vec3 gn=gN; float gr=tN.z,ga=tN.w; gN=G; flatS(2.,R*w,.145,T,B,.6); gc=mix(gc,tC,.42); 
   // bluegrass: tone that changes from the blade to the acre. A clump-sized grain is chosen by distance, so that a lawn 60 m off still has a surface
   vec3 dry=vec3(1.30,1.06,.98),lush=vec3(.83,.86,1.0); float gf=clamp(.16/max(px,1e-4),.55,9.),go=log2(gf),g0=exp2(floor(go)); float gn1=mix(fbm(w*g0+7.),fbm(w*g0*2.+7.),fract(go)); float lawnp=smoothstep(.15,1.6,ps);
   vec3 grass=mix(vec3(dot(gc,vec3(.3,.6,.1))),gc,.84)*vec3(.80,.735,.78)*mix(lush,dry,smoothstep(.34,.70,big*.55+mid*.45)*.70)*mix(.78,1.16,n1)*mix(.76,1.24,smoothstep(.25,.75,gn1));
   vec2 mw=R*w+vec2(1.3*fbm(w*.05),0.); float swath=smoothstep(-.35,.35,sin(mw.x*2.9)); grass*=mix(vec3(1.),mix(vec3(.90,.93,.95),vec3(1.08,1.06,1.02),swath),smoothstep(.5,.06,px)*lawnp*.85); // the mower's swaths, about a yard wide, up one way and down the other
   float clv=smoothstep(.56,.66,fbm(w*.31+53.)+.10*(n1-.5)); grass=mix(grass,gc*vec3(.68,.76,.86)*mix(.85,1.15,n2),clv*.75); { vec2 cq=w*9.; vec2 ci=floor(cq); float ch=h21(ci); vec2 cd=fract(cq)-.5-.3*(vec2(h21(ci+3.),h21(ci+7.))-.5); grass=mix(grass,vec3(.46,.44,.36),clv*step(.80,ch)*smoothstep(.15,.09,length(cd))*smoothstep(.035,.008,px)); } // white clover
   float worn=smoothstep(1.5,.1,ps+(n1-.5)*1.1)*smoothstep(.30,.62,fbm(w*.6+13.)); grass=mix(grass,grass*vec3(1.22,1.02,.92),worn*.8); grass=mix(grass,vec3(.175,.135,.082)*(.6+.8*n2),max(smoothstep(.74,.92,fbm(w*.8+21.))*.34,worn*smoothstep(.45,.75,n2*.6+n1*.4)*.60));
   gN=G; flatS(1.,w,.55,T,B,1.); vec3 vc=tC; float vh=tH,vr=tN.z,va=tN.w; vec3 vnn=gN; gN=G; flatS(1.,R*w,.13,T,B,.35); vc=mix(vc,tC,.38); vec3 grav=vc*.62*mix(.70,1.12,mid)*mix(.88,1.08,n1); 
   float rut=smoothstep(.34,.05,abs(abs(ps+2.0+(n1-.5)*.5)-.78)); grav*=1.-.24*rut*smoothstep(.25,.7,fbm(w*.21+2.)); grav=mix(grav,vec3(.125,.095,.060),smoothstep(.58,.84,fbm(w*2.1+11.))*.42); float damp=smoothstep(.60,.80,fbm(w*.33+31.)); grav*=1.-.38*damp;
   float e=ps+(n2-.5)*.62+(n1-.5)*.42+(gh-vh)*.16; float pk=1.-smoothstep(-.07,.09,e); c=mix(grass,grav,pk); hgt=((n1-.5)*.055+(gn1-.5)*.16/gf)*(1.-pk)*(1.-far); gN=normalize(mix(gn,vnn,pk)); rough=mix(gr,vr-.25*damp,pk); cav=mix(ga,va,pk); c*=1.-.36*exp(-e*e*30.)*smoothstep(.3,.03,px); 
   float bd=1.-smoothstep(-.38,-.10,bs+(n2-.5)*.3); if(bd>0.){ gN=mix(gN,G,bd); flatS(7.,w,.8,T,B,bd); c=mix(c,tC*1.1,bd); rough=mix(rough,.96,bd); cav=mix(cav,tN.w,bd); }
   float wy=vW.y+((m.a*255.-128.)/8.<9.&&vW.y<-1.2?2.4:0.); float wet=1.-smoothstep(.03,.42,wy+(n1-.5)*.18); c=mix(c,vec3(.080,.060,.038)*mix(.7,1.2,n2),wet*.92); rough=mix(rough,.30,wet);
   trans=.0; soft=pk<.5; if(far>.01){ // fields with hedges, and woods where the mesh says so
     float hn=fbm(w*.021); vec2 hq=R*w/vec2(165.,118.)+.5*fbm(w*.004+3.); vec2 hf=fract(hq); float ht=h21(floor(hq)),he=min(min(hf.x,1.-hf.x)*1.4,min(hf.y,1.-hf.y)); vec3 fld=ht<.46?vec3(.090,.112,.044):ht<.70?vec3(.185,.165,.085):ht<.84?vec3(.128,.098,.062):vec3(.062,.092,.034);
     float hw=max(smoothstep(.40,.50,vC.g+(hn-.5)*.45),smoothstep(.045,.02,he+(n1-.5)*.02)*.9),cr=fbm(w*.10); vec3 hill=mix(fld*mix(.8,1.2,big),vec3(.034,.052,.020)*mix(.45,1.75,smoothstep(.25,.75,cr)),hw); c=mix(c,hill,far); if(far>.5){ gN=G; cav=1.; hgt=hw*cr*7.*smoothstep(9.,2.,px); } } }
 else if(vM==8){ if(dot(gN,V)<0.)gN=-gN; trans=.5; if(vUV.x<4.){ vec2 u=vec2(vUV.x-2.,vUV.y); float st=floor(u.y*13.); vec3 rd=vec3(.42,.045,.05),wh=vec3(.72,.70,.64); c=mod(st,2.)<.5?rd:wh; if(u.x<.40&&u.y<7./13.){ c=vec3(.035,.055,.15); vec2 g=vec2(u.x/.40*8.,u.y*13./7.*6.); vec2 f=fract(g)-.5; float s=length(f*vec2(1.,.9)); if(s<.24)c=wh; } } else if(vUV.x<5.5){ c=pow(texture(uSign,vec2(vUV.x-4.,vUV.y)).rgb,vec3(2.2))*.85; triS(4.,vW,.5,.2); c*=tC; } }
 else if(vM==9){ // glass over a dim room: floor, walls and ceiling are traced, not painted
   vec3 I=-V; float ci=max(-dot(I,G),.05); vec3 q=vec3(fl.x,vW.y,0.),rd=vec3(dot(I,Tw),I.y,ci); vec3 rm=vec3(4.6,4.4,7.); vec2 id=floor(q.xy/rm.xy); vec2 lp=q.xy-id*rm.xy; vec2 tt=((step(0.,rd.xy)*rm.xy)-lp)/(rd.xy+sign(rd.xy)*1e-4+1e-6); float tz=rm.z/rd.z; float t=min(min(tt.x,tt.y),tz); vec3 hp=vec3(lp,0.)+rd*t; float rnd=h21(id+17.); vec3 rc=t==tz?vec3(.30,.27,.22):t==tt.x?vec3(.26,.235,.19):rd.y<0.?vec3(.15,.105,.065):vec3(.36,.34,.30); rc*=mix(.55,1.1,rnd); float dl=exp(-hp.z*.30); rc*=.16+.75*dl; rc*=.72+.28*smoothstep(.0,.5,min(min(hp.x,rm.x-hp.x),min(hp.y,rm.y-hp.y))); 
   gN=normalize(G+vec3(fbm(wall*.9)-.5,(fbm(wall*.9+7.)-.5),fbm(wall*.9+13.)-.5)*.035); vec3 R=reflect(-V,gN); float F=.045+.955*pow(1.-max(dot(gN,V),0.),5.); vec3 rf=envR(R,1.2); float dirt=fbm(wall*2.3)*.6+.4*fbm(wall*9.); vec3 cl=mix(rc,vec3(.33,.31,.27),.05+.09*dirt); float sh=shadow(vW,G); cl+=vec3(.12,.11,.09)*dirt*sh*max(dot(G,uSun.xyz),0.); vec3 col=mix(cl*mix(.65,1.,ao),rf,clamp(F*1.25,0.,1.)); col+=SUNC*min(ggx(gN,V,uSun.xyz,.09),30.)*F*sh*.8; o=vec4(tone(haze(col,vW)),1.-.0); return; }
 else if(vM==10){ c=vec3(.72,.72,.68); emis=vec3(.16,.155,.14); rough=.12; }
 else if(vM==11){ triS(0.,vW,.5,.35); c=pow(texture(uFascia,vUV).rgb,vec3(2.2))*tC*mix(.74,1.04,fbm(wall*1.3)); rough=.7; }
 else if(vM==13){ triS(6.,vW,.30,1.2); vec3 a=tC; float k=tN.w; triS(6.,vW*1.03+3.7,.93,.5); c*=a*mix(vec3(1.),tC*1.25,.5)*mix(.70,1.12,fbm(wall*.7)); cav=k*tN.w; rough=.92; c=mix(c,vec3(.075,.095,.040),smoothstep(.45,.75,fbm(vW.xz*.9+4.))*smoothstep(.35,.9,G.y)*.7); }
 else if(vM==14){ flatS(5.,fl,.55,Tw,Bw,.8); float k=smoothstep(.16,.03,px); c*=mix(vec3(dot(tC,vec3(.33)))*.5+.35,tC*1.05,k)*mix(.70,1.14,fbm(wall*.35)); cav=mix(1.,tN.w,k); rough=.90; }
 else if(vM==16){ if(dot(gN,V)<0.)gN=-gN; triS(12.,vW,3.7,.4); c*=tC*mix(.80,1.08,fbm(wall*vec2(1.6,.7))); trans=.40; rough=.9; }
 else if(vM==17){ float r=floor(vW.y/.075),f=fract(vW.y/.075); float x=fl.x/.215+.5*mod(r,2.); float k=smoothstep(.05,.008,px); float m=smoothstep(.02,.15,f)*smoothstep(1.,.93,f)*smoothstep(.01,.05,fract(x))*smoothstep(1.,.96,fract(x)); float id=h21(vec2(floor(x),r)); triS(6.,vW,1.7,.35); c*=mix(.95,mix(.55,1.30,id),k)*mix(.75,1.12,fbm(wall*.6))*(.45+.62*tC); c=mix(c,vec3(.34,.31,.26)*(.6+.5*tC),(1.-m)*k*.85); hgt=m*.006*k; rough=.9; c*=mix(.93,1.,k); }
 else if(vM==18){ if(dot(gN,V)<0.)gN=-gN; trans=.5; soft=true; rough=.6; }
 else if(vM==19){ // foliage: painted sprays of leaves, shaded by how deep in the crown they hang (vC.a) and lit through as well as from the front
   float k=floor(vUV.x*.5); vec3 uv=vec3(vUV.x-k*2.,vUV.y,10.+min(k,1.)); vec4 a=texture(uAlb,uv); vec2 ts=uv.xy*1024.; float lod=max(0.,.5*log2(max(dot(dFdx(ts),dFdx(ts)),dot(dFdy(ts),dFdy(ts))))); vec3 fn=normalize(cross(dX,dY)); float edge=abs(dot(fn,V)); alpha=clamp((a.a*(1.+min(lod,6.)*.085)-.46)/max(fwidth(a.a),.08)+.5,0.,1.)*smoothstep(.08,.40,edge); if(alpha<.06)discard; vec4 n=texture(uNrm,uv); vec2 q=n.xy*2.-1.; vec2 ux=dFdx(uv.xy),uy=dFdy(uv.xy); vec3 T=normalize(dX*uy.y-dY*ux.y+1e-6),B=normalize(dY*ux.x-dX*uy.x+1e-6);
   float near=smoothstep(3.6,.6,lod); if(dot(G,V)<-.2)G=normalize(G+V*.5); vec3 lf=fn*sign(dot(fn,G)+1e-4); gN=normalize(G+lf*.32*near+(T*q.x+B*q.y)*(.30+.65*near)); vec3 lc=a.rgb*a.rgb*3.6; float lu=dot(lc,vec3(.3,.6,.1)); lc=max(mix(vec3(lu),lc,.70)*(1.+(lu-.62)*.55),0.); c*=lc; trans=.95*smoothstep(.10,.65,ao); soft=true; rough=mix(.62,.46,near); f0=.035; wrap=.42; cav=mix(.82,1.,ao); { float bs=max(dot(-V,uSun.xyz),0.); emis=c*(vec3(.58,.62,.40)*(.25+.75*ao)+vec3(1.9,1.95,.55)*bs*bs*smoothstep(.40,.92,ao)); } }
 else if(vM==20){ triS(9.,vW,1.6,.9); c*=tC*3.; cav=tN.w; soft=true; trans=.3; rough=.55; }
 else if(vM==21){ // cloth: 0 wool, 1 straw, 2 felt and silk, 3 cotton
   { vec3 fc=cross(dX,dY); if(dot(fc,V)<0.)fc=-fc; if(dot(gN,fc)<0.)gN=-gN; } int kd=int(floor((vUV.y+.01)/16.)); vec2 f=vec2(mod(vUV.x+.01,8.),mod(vUV.y+.01,16.)); rough=.92; soft=true; trans=.10; wrap=.12; float nr=smoothstep(.0035,.0006,px);
   if(kd==1){ float w=sin(f.y*760.),k=smoothstep(.0016,.0004,px); float br=.5+.5*sin(f.x*150.+floor(f.y*121.)*3.14159); float h=(.00055*w+.00025*br)*k; gN=bump(gN,dFdx(h),dFdy(h)); c*=mix(1.,.80+.20*w*.5+.22*br,k)*mix(.86,1.08,fbm(f*vec2(3.,9.))); rough=.62; }
   else if(kd==2){ float h=fbm(f*vec2(5.,4.))*.0022*nr; gN=bump(gN,dFdx(h),dFdy(h)); c*=mix(.90,1.08,fbm(f*7.)); rough=.60; trans=.06; }
   else { vec3 T=normalize(vec3(-gN.z,.001,gN.x)); flatS(kd==3?12.:8.,f*3.7,1.,T,normalize(cross(gN,T)),.40); float k=smoothstep(.006,.0015,px); c*=mix(vec3(.86),tC,k)*mix(.88,1.08,fbm(f*2.3)); float h=(fbm(f*vec2(1.5,1.1)+vC.r*31.)*.0060+fbm(vec2(f.x*2.2+f.y*.9,f.y*1.4-f.x*.5)*1.7+vC.g*17.)*.0055)*smoothstep(.05,.01,px)*(kd==3?.4:1.); if(vUV.x>47.)h=.0009*sin(vUV.y*760.)*smoothstep(.004,.001,px); gN=bump(gN,dFdx(h),dFdy(h)); }
   float fr=pow(1.-max(dot(gN,V),0.),3.); c+=c*fr*.45; }
 else if(vM==22){ // people: 0 skin, 1 combed hair, 2 tight curls, 3 eyes, 4 leather, 5 metal, 6-14 faces (woman, man, freckled; each young, middle-aged, old)
   int kd=int(floor((vUV.y+.01)/16.)); vec2 q=vec2(mod(vUV.x+.01,8.),mod(vUV.y+.01,16.)); soft=true; float nr=smoothstep(.0022,.0005,px);
   if(kd==0){ rough=.50; f0=.030; skin=1.; float h=(vn(q*46.)*.6+vn(q*105.+5.)*.4)*.00009*nr; gN=bump(gN,dFdx(h),dFdy(h)); float m=fbm(q*2.3+c.rg*9.); c*=mix(vec3(.95,.93,.92),vec3(1.05,1.05,1.05),m); c*=mix(1.,mix(.975,1.025,vn(q*30.)),nr); }
   else if(kd>=6){ // a face. x: metres from the middle, measured round the head; y: metres above the eyes, stretched so that everybody's mouth is at -.069 and chin at -.113
     int ty=(kd-6)/3; float old=float((kd-6)-ty*3)*.5; vec2 f=vec2((q.x-4.)*.0785,(q.y-8.)*.0315),p=vec2(abs(f.x),f.y),id=c.rg*37.; skin=1.; rough=.47; f0=.028;
     float n1=fbm(f*62.+id),n2=vn(f*vec2(210.,230.)+id),fine=smoothstep(.0011,.0003,px),mid=smoothstep(.0030,.0008,px);
     // folds, deeper with age: nose to mouth, below the eyes, crow's feet, brow, between the brows, corners of the mouth, neck
     vec2 w=p+vec2(n1-.5,n2-.5)*.0014; float fo=0.,cr=0.;
     float s1=seg2(w,vec2(.0165,-.043),vec2(.0275,-.0625)),s2=seg2(w,vec2(.0275,-.0625),vec2(.0315,-.078)); float nl_=exp(-min(s1,s2)*min(s1,s2)/(.0000055+.000005*old)); fo+=nl_*(.10+.75*old); 
     vec2 u=(w-vec2(.0314,.0015))/vec2(.0205,.0150); float ur=length(u); float bag=exp(-pow((ur-1.)*6.5,2.))*smoothstep(.15,-.45,u.y); fo+=bag*(.10+.50*old);
     if(old>.2){ vec2 e=w-vec2(.0480,-.0015); float r=length(e),a=atan(e.y,e.x); cr+=pow(.5+.5*cos((a+.1)*9.+n1*1.2),6.)*smoothstep(.002,.006,r)*smoothstep(.019,.009,r)*step(0.,e.x)*smoothstep(.95,.70,abs(a))*.8;
       float fy=w.y+.10*w.x*w.x*30.*.1+(n1-.5)*.004; cr+=pow(.5+.5*cos(fy*6.2832/.0092),7.)*smoothstep(.030,.037,fy)*smoothstep(.066,.056,fy)*smoothstep(.050,.028,p.x);
       cr+=exp(-pow((w.x-.0062)/.0014,2.))*smoothstep(.008,.014,p.y)*smoothstep(.030,.022,p.y)*.8; cr+=exp(-pow(seg2(w,vec2(.029,-.076),vec2(.033,-.091))/.0016,2.))*.7;
       cr+=pow(.5+.5*cos((w.y+n1*.006)*6.2832/.0125),8.)*smoothstep(-.122,-.130,p.y)*.8; cr*=old; }
     float lx=p.x/.0262,ly=(p.y+.069); float lip=smoothstep(1.,.86,lx)*smoothstep(-.0125,-.0095,ly+.004*lx*lx)*smoothstep(.0095,.0070,ly+.005*lx*lx);
     float pore=vn(f*1500.)*.6+vn(f*820.+9.)*.4,line=vn(vec2(f.x*1300.,f.y*170.));
     float h=(-fo*.00085-cr*.00036)*mid+(-pore*.000085*(1.-lip)-line*.00020*lip)*fine+(n2-.5)*.00012*mid; gN=bump(gN,dFdx(h),dFdy(h));
     // colour: blood under the skin comes and goes, folds hold a little shade, the lips' edge is soft
     c=mix(vec3(dot(c,vec3(.33,.52,.15))),c,.82)*mix(vec3(.965,.988,1.005),vec3(1.030,1.0,.99),n1); c*=mix(1.,mix(.965,1.035,n2),mid); c*=mix(vec3(1.),vec3(.80,.70,.68),min(fo*.42+cr*.50,1.)*mid);
     float face=smoothstep(.062,.040,p.x)*smoothstep(-.064,-.040,p.y)*smoothstep(.055,.030,p.y);
     if(ty==2){ float fr=smoothstep(.60,.74,vn(f*470.+id))*.8+smoothstep(.66,.80,vn(f*760.+id*2.))*.6; c*=mix(vec3(1.),vec3(.84,.69,.57),min(fr,1.)*face*mid*.42); }
     if(old>.7){ float sp=smoothstep(.70,.80,vn(f*125.+id*3.)); c*=mix(vec3(1.),vec3(.86,.78,.71),sp*.35); }
     if(ty==1){ float bd=smoothstep(-.044,-.060,p.y+.25*max(p.x-.030,0.))*smoothstep(-.135,-.118,p.y)*(1.-lip)*smoothstep(.0,.35,max(p.x/.03,smoothstep(-.056,-.060,p.y))); c*=mix(vec3(1.),vec3(.86,.88,.91)*mix(1.,mix(.86,1.08,vn(f*1150.)),fine),bd*.75); }
     // the ground of the eyebrows, under the drawn hairs
     { float t=clamp((p.x-.0135)/.040,0.,1.),by=(ty==1?.0168:.0180)+(ty==1?.0040:.0066)*sin(1.5708*min(t/.68,1.))-(ty==1?.0024:.0044)*smoothstep(.62,1.,t),bw=(ty==1?.0036:.0026)*(1.-.70*t*t)*smoothstep(-.02,.12,t)*smoothstep(1.,.85,t); float b=smoothstep(bw*1.5+.0004,bw*.3,abs(p.y-by))*step(.0125,p.x); c*=mix(vec3(1.),vec3(.70,.64,.60),b*.62*(1.-.35*old)); }
     rough=mix(rough+.10*(n2-.5),.36,lip)-.05*exp(-pow(p.x/.012,2.))*step(-.06,p.y); cav=1.-.35*min(fo*.5+cr*.6,1.)*mid; }
   else if(kd==1){ rough=.62; f0=.022; wrap=.10; float bend=fbm(q*vec2(2.,.7))*.22; float a=vn(vec2((q.x+bend)*70.,q.y*1.6)),b=vn(vec2((q.x+bend)*190.,q.y*2.6+4.)); float ka=smoothstep(.0030,.0007,px),kb=smoothstep(.0009,.0002,px); float h=a*.0007*ka+b*.0003*kb; gN=bump(gN,dFdx(h),dFdy(h)); { vec2 ux=dFdx(q),uy=dFdy(q); vec3 t=dY*ux.x-dX*uy.x; float l=length(t); if(l>1e-12)hT=normalize(t/l+gN*((a-.5)*.35+(b-.5)*.25*kb)); } float lt=smoothstep(.05,.35,c.g); c*=mix(1.,mix(.84+.08*lt,1.12-.05*lt,a),ka)*mix(1.,mix(.88,1.10,b),kb)*mix(.88,1.12,vn(vec2((q.x+bend)*16.,q.y*.8))); }
   else if(kd==2){ rough=.60; f0=.030; wrap=.12; float a=vn(q*vec2(46.,40.)),b=vn(q*vec2(110.,96.)+7.); float ka=smoothstep(.0030,.0006,px),kb=smoothstep(.0012,.0003,px); float lt=smoothstep(.05,.35,c.g); float h=(a*.0020*ka+b*.0008*kb)*(1.-.55*lt); gN=bump(gN,dFdx(h),dFdy(h)); c*=mix(1.,mix(.60+.22*lt,1.35-.20*lt,a),ka)*mix(1.,mix(.70,1.30,b),kb); }
   else if(kd==3){ rough=.10; f0=.045; wrap=.15; }
   else if(kd==5){ rough=.28; f0=.12; }
   else { rough=.42; f0=.045; float h=vn(q*vec2(34.,34.))*.00014*nr; gN=bump(gN,dFdx(h),dFdy(h)); c*=mix(.9,1.06,fbm(q*3.)); } }
 else { // coursed stone
   float k=smoothstep(.12,.02,px),r=vW.y/.30; float ro=floor(r),x=fl.x/.62+.5*mod(ro,2.); float id=h21(vec2(floor(x),ro)); triS(6.,vW,.6,.6); c*=(.35+.75*tC)*mix(1.,mix(.72,1.12,id),k)*mix(.80,1.08,fbm(vW.xz*.4)); cav=tN.w; if(abs(G.y)<.7){ float m=smoothstep(.0,.07,fract(r))*smoothstep(.0,.035,fract(x)); c*=mix(1.,mix(.45,1.,m),k); hgt=m*.012*k; } }
 if(hgt!=0.)gN=bump(gN,dFdx(hgt),dFdy(hgt));
 vec3 N=gN,S=uSun.xyz; float nl=dot(N,S),gl=dot(G,S); if(!soft)nl=min(nl,max(gl*3.+.15,0.)); float sh=shadow(vW,G*sign(gl+1e-4)); float sun=(wrap>0.?max((nl+wrap)/(1.+wrap),0.):max(nl,0.));
 vec3 sk3=mix(vec3(.25,.215,.195),vec3(.30,.235,.195),smoothstep(.04,.30,c.g)); vec3 L=SUNC*(skin>.5?pow(max((nl+sk3)/(1.+sk3),0.),vec3(1.15)):vec3(sun))*sh; if(trans>0.){ float b=max(-dot(vM==19?normalize(G*.4-V*.0+N*.6):N,S),0.),g=pow(max(dot(-V,S),0.),4.); L+=SUNC*vec3(.95,1.05,.30)*trans*(.42*b+.55*g*(vM==19||vM==5?1.:.2))*sh; }
 vec3 al=clamp(c*1.15,0.,.9); vec3 occ=max(vec3(ao),((ao*(2.0404*al-.3324)+(.6417-4.7951*al))*ao+(2.7552*al+.6903))*ao)*mix(.62,1.,cav); vec3 skyfill=vE.a>.5?vE.rgb*vE.rgb*4.*ambient(N)/ambient(G)*mix(.62,1.,cav):ambient(N)*occ; /* baked: sky and light thrown back by lit surfaces */ vec3 col=c*(L*mix(.86,1.,cav)*mix(1.,ao,.22)+skyfill*(1.+skin*mix(.45,.14,smoothstep(.04,.30,c.g))))+emis;
 // the sun's glint and the sky's sheen
 float nv=max(dot(N,V),0.); if(sh>0.&&nl>0.)col+=SUNC*f0*25.*min(ggx(N,V,S,rough),6.)*nl*sh*.040*(soft?.8:1.); if(dot(hT,hT)>.5&&sh>0.){ vec3 H=normalize(S+V); float th=dot(hT,H),st=sqrt(max(1.-th*th,0.)); col+=SUNC*sh*smoothstep(-.15,.45,nl)*cav*ao*(c*pow(st,28.)*.42+pow(st,140.)*.020); } vec3 Rv=reflect(-V,N); float fr=soft?f0*.5:f0+(max(1.-rough,f0)-f0)*pow(1.-nv,5.); bool hall=gIn=abs(vW.x-9.4)<14.4&&abs(vW.z)<9.9&&vW.y>6.85&&vW.y<21.3; col+=(hall?mix(vec3(.030,.024,.018),vec3(.30,.31,.32),smoothstep(.15,.75,Rv.y)):envR(Rv,2.+rough*6.))*fr*ao*cav*(vM==7?.35:.85);
 glow=vM==10?.10:0.; col=haze(col,vW); o=vec4(tone(col)+(h21(gl_FragCoord.xy)-.5)/255.,vM==19?alpha:1.-glow); }
)";
static const char FS_WATER[]=COMMON R"(
in vec3 vW; in vec3 vN; in vec4 vC; in vec2 vUV; flat in int vM; out vec4 o; uniform sampler2D uRefl; uniform sampler2D uMask; uniform sampler2D uMaskI; uniform vec4 uRes;
vec2 wave(vec2 p,float t,float px){ vec2 g=vec2(0.); float a=1.; mat2 R=mat2(.80,.60,-.60,.80); p=R*p; float f=1.35; for(int i=0;i<6;i++){ float k=smoothstep(1.1,.18,px*f); float ph=t*(1.1+.45*float(i)); vec2 q=p*f*vec2(1.,1.9)+vec2(ph*.55,ph*.23); float e=.12; float n=vn(q),nx=vn(q+vec2(e,0.)),ny=vn(q+vec2(0.,e)); g+=vec2(nx-n,(ny-n)*1.9)/e*a*k; p=R*p+3.7; f*=1.83; a*=.62; } return g; }
void main(){ vec3 v=uCam.xyz-vW; float d=length(v); vec3 V=v/d; float px=max(length(dFdx(vW.xz)),length(dFdy(vW.xz)))*.55; float t=uTime.x;
 float breeze=smoothstep(.40,.72,fbm(vW.xz*vec2(.022,.035)+vec2(t*.006,-t*.004))); float amp=mix(.0026,.0125,breeze); vec2 g=wave(vW.xz,t,px)*amp; 
 // fine ripples below a pixel still tilt the average reflection: widen instead of dropping them
 vec3 N=normalize(vec3(-g.x,1.,-g.y)); float ndv=max(dot(N,V),.02); float F=.02+.98*pow(1.-ndv,5.); F=min(F,mix(.90,.72,breeze));
 vec2 uv=gl_FragCoord.xy*uRes.zw; vec2 off=vec2(g.x*V.z-g.y*V.x,g.x*V.x+g.y*V.z); float persp=clamp(9./d,.10,1.); vec2 u2=uv+vec2(off.x*.55,-abs(off.y)*1.9-off.y*.6)*mix(.55,1.4,persp); u2.y=abs(u2.y); 
 float blur=(breeze*.034+.0030); vec3 r=vec3(0.); float wsum=0.; for(int i=-3;i<=3;i++){ float k=float(i); float w=exp(-k*k*.18); r+=texture(uRefl,clamp(u2+vec2(0.,k*blur*.33),vec2(.002),vec2(.998))).rgb*w; wsum+=w; } r/=wsum; r=pow(r,vec3(2.2))*.94;
 if(vW.y<-1.||uTime.w<.5){ vec3 R=reflect(-V,N); float bank=vW.y<-1.?smoothstep(.02,.34,R.y):1.; r=pow(tone(mix(vec3(.09,.11,.05),skyL(normalize(vec3(R.x,max(R.y,.03),R.z)),1.),bank)),vec3(2.2)); }
 vec4 m=texture(uMask,(vW.xz-vec2(-580.,-490.))/vec2(1260.,945.)); float lk=-(m.b*255.-128.)/8.; vec2 iu=(vW.xz-vec2(112.,-180.))/50.; if(all(greaterThan(iu,vec2(.01)))&&all(lessThan(iu,vec2(.8,.99))))lk=min(lk,-(texture(uMaskI,iu).b*255.-128.)/32.);
 if(vW.y<-1.)lk=-(m.a*255.-128.)/8.;
 vec3 deep=vec3(.030,.040,.022),shl=vec3(.120,.098,.052); float s=shadow(vW,vec3(0,1,0)); vec3 body=mix(deep,shl,smoothstep(2.6,.0,lk))*(.50+.85*s); 
 // the reflection was rendered already tone-mapped; blend in display space so skies match
 vec3 H=normalize(V+uSun.xyz); float sp=pow(max(dot(N,H),0.),520.)*s; vec3 bodyT=pow(tone(body*1.6),vec3(2.2)); vec3 c=mix(bodyT,r,F); c+=vec3(1.,.86,.62)*sp*1.1; vec3 hz=pow(tone(skyL(normalize(vec3(-V.x,.06,-V.z)),6.)*vec3(.84,.92,1.)),vec3(2.2)); c=mix(c,hz,1.-exp(-d/3400.));
)" OPEN_WATER R"(
 o=vec4(pow(clamp(c,0.,1.),vec3(1./2.2))+(h21(gl_FragCoord.xy)-.5)/255.,1.-clamp(sp*.8,0.,.9)); }
)";
static const char VS_SKY[]=R"(
layout(location=0) in vec3 aP; out vec2 vQ; void main(){ vQ=aP.xy; gl_Position=vec4(aP.xy,.99999,1.); }
)";
static const char FS_SKY[]=COMMON R"(
in vec2 vQ; out vec4 o; uniform vec4 uR,uU,uF; void main(){ vec3 d=normalize(uF.xyz+uR.xyz*vQ.x*uR.w+uU.xyz*(vQ.y*uU.w+uF.w)); if(uCam.w>.5)d.y=-d.y; vec3 c=skyL(d,0.); float s=max(dot(d,uSun.xyz),0.); float disc=smoothstep(.99992,.99997,s); c+=vec3(9.,7.6,5.4)*disc;
)" OPEN_SKY R"(
 o=vec4(tone(c)+(h21(gl_FragCoord.xy)-.5)/255.,1.-.95*disc); }
)";
// ---- finishing: contact shading from depth, glow, and the print ----
#define POST R"(
in vec2 vQ; out vec4 o; uniform vec4 uP,uRes; 
)"
static const char FS_AO[]=POST R"(
uniform highp sampler2D uDep; // uP: tanX,tanY,shift/tanY,near-far product
float Z(vec2 u){ float d=texture(uDep,u).r*2.-1.; return 2.*4200.*.08/(4200.08-d*4199.92); }
vec3 P(vec2 u){ float z=Z(u); vec2 q=u*2.-1.; return vec3(q.x*uP.x,q.y*uP.y+uP.z,1.)*z; }
void main(){ vec2 u=vQ*.5+.5; vec3 p=P(u); if(p.z>220.){ o=vec4(1.,1.,1.,1.); return; } vec2 e=uRes.zw; vec3 a=P(u+vec2(e.x,0.)),b=P(u-vec2(e.x,0.)),c=P(u+vec2(0.,e.y)),d=P(u-vec2(0.,e.y)); vec3 dx=abs(a.z-p.z)<abs(b.z-p.z)?a-p:p-b,dy=abs(c.z-p.z)<abs(d.z-p.z)?c-p:p-d; vec3 n=normalize(cross(dy,dx)); if(dot(n,p)>0.)n=-n;
 ivec2 g=ivec2(gl_FragCoord.xy)&3; float rot=float((g.x*4+g.y*9+((g.x^g.y)&1)*6)&15)/16.; float occ=0.; float R=clamp(p.z*.075,.35,2.6); vec2 rs=vec2(R/(uP.x*p.z),R/(uP.y*p.z))*.5; 
 for(int i=0;i<14;i++){ float f=(float(i)+rot)/14.; float an=(float(i)+rot)*2.39996; vec2 q=u+vec2(cos(an),sin(an))*rs*(f*f*.94+.03); vec3 v=P(q)-p; float l=dot(v,v); float nd=dot(n,v)/sqrt(l+1e-5); occ+=max(nd-.10,0.)*clamp(1.-l/(R*R)*.8,0.,1.); }
 float k=clamp(1.-occ/14.*2.7,0.,1.); o=vec4(k,k,k,1.); }
)";
static const char FS_BLUR[]=POST R"(
uniform sampler2D uCol; // uP.xy step, uP.z: 1 = pick out what glows first
vec3 S(vec2 u){ vec4 c=texture(uCol,u); vec3 l=pow(c.rgb,vec3(2.2)); if(uP.z<.5)return l; float m=max(l.r,max(l.g,l.b)); return l*(smoothstep(.80,1.,m)*.34+(1.-c.a)*3.); }
void main(){ vec2 u=vQ*.5+.5; vec3 r=S(u)*.196; r+=(S(u+uP.xy*1.41)+S(u-uP.xy*1.41))*.297; r+=(S(u+uP.xy*3.29)+S(u-uP.xy*3.29))*.0945; r+=(S(u+uP.xy*5.18)+S(u-uP.xy*5.18))*.0105; o=vec4(pow(clamp(r,0.,1.),vec3(1./2.2)),1.); }
)";
static const char FS_FINAL[]=POST R"(
uniform sampler2D uCol; uniform sampler2D uAO; uniform sampler2D uBloom; uniform sampler2D uLamp; uniform highp sampler2D uDep;
float hs(vec2 p){ return fract(sin(dot(p,vec2(12.9898,78.233)))*43758.5453); }
float Z(vec2 u){ float d=texture(uDep,u).r*2.-1.; return 2.*4200.*.08/(4200.08-d*4199.92); }
void main(){ vec2 u=vQ*.5+.5,e=uRes.zw; vec3 c=texture(uCol,u).rgb,a=texture(uCol,u+vec2(e.x,0.)).rgb,b=texture(uCol,u-vec2(e.x,0.)).rgb,d=texture(uCol,u+vec2(0.,e.y)).rgb,f=texture(uCol,u-vec2(0.,e.y)).rgb;
 vec3 mn=min(c,min(min(a,b),min(d,f))),mx=max(c,max(max(a,b),max(d,f))); vec3 w=-sqrt(clamp(min(mn,1.-mx)/max(mx,1e-3),0.,1.))*uP.x; c=clamp((c+(a+b+d+f)*w)/(1.+4.*w),0.,1.);
 float z=Z(u),k=0.,ws=0.; vec2 h=uP.yz; for(int y=0;y<4;y++)for(int x=0;x<4;x++){ vec2 q=u+(vec2(x,y)-1.5)*h; float g=exp(-abs(Z(q)-z)/(z*.03+.05)); k+=texture(uAO,q).r*g; ws+=g; } k=ws>1e-3?k/ws:1.;
 vec3 l=pow(c,vec3(2.2)); float lm=dot(l,vec3(.2126,.7152,.0722)); l*=mix(vec3(1.),mix(vec3(k,k*.985,k*.96),vec3(1.),.30*smoothstep(.35,.85,lm)),.92);
 l+=pow(texture(uBloom,u).rgb,vec3(2.2))*.30+pow(texture(uLamp,u).rgb,vec3(2.2))*.32;
 // print: a little weight in the shadows, a little warmth in the lights
 lm=dot(l,vec3(.2126,.7152,.0722)); l=mix(vec3(lm),l,1.10); l=max(l,0.); vec3 g=pow(min(l,1.),vec3(1./2.2)); g=mix(g,g*g*(3.-2.*g),.30); g*=mix(vec3(.965,.985,1.03),vec3(1.018,1.004,.975),smoothstep(.15,.75,lm)); 
 vec2 v=vQ*vec2(.82,.70); g*=1.-.20*smoothstep(.25,1.25,dot(v,v)); o=vec4(g+(hs(gl_FragCoord.xy+uP.w)-.5)/200.,1.); }
)";
