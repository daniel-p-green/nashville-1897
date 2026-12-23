// GLSL shared by OpenGL 4.1 and WebGL2; the platform prepends the version/precision header.
#pragma once
static const char VS_WORLD[]=R"(
layout(location=0) in vec3 aP; layout(location=1) in vec3 aN; layout(location=2) in float aMat; layout(location=3) in vec4 aC; layout(location=4) in vec2 aUV;
layout(location=5) in vec4 iP; layout(location=6) in vec3 iS; layout(location=7) in vec4 iC;
uniform mat4 uVP; uniform vec4 uObj; uniform vec4 uTime;
out vec3 vW; out vec3 vN; out vec4 vC; out vec2 vUV; flat out int vM;
void main(){ vec3 p=aP*iS; float c=cos(iP.w),s=sin(iP.w); p=vec3(p.x*c-p.z*s,p.y,p.x*s+p.z*c)+iP.xyz; vec3 n=aN/iS; n=vec3(n.x*c-n.z*s,n.y,n.x*s+n.z*c);
 float oc=cos(uObj.w),os=sin(uObj.w); p=vec3(p.x*oc-p.z*os,p.y,p.x*os+p.z*oc)+uObj.xyz; n=vec3(n.x*oc-n.z*os,n.y,n.x*os+n.z*oc);
 vM=int(aMat+.5);
 if(vM==8&&aUV.x<4.){ float u=clamp(aUV.x-2.,0.,1.); float a=u*(aUV.x<4.?.55:.12); float ph=uTime.x*3.4-u*7.+p.x*.3; p+=vec3(.4*sin(ph*.7),.25*sin(ph*1.1+1.),sin(ph))*a; n=normalize(n+vec3(0,.0,0)+vec3(.55*cos(ph),.2*cos(ph*1.1),0.)*u); }
 if(vM==8&&aUV.x>5.5){ float u=aUV.x-6.; float ph=uTime.x*5.-u*4.+iP.x+p.x+p.z; p+=vec3(.0,.10*sin(ph*1.2),.16*sin(ph))*u; }
 if(vM==5&&iS.y>0.&&uTime.w>.5){ float h=clamp(aP.y,0.,1.4); float w=sin(uTime.x*1.7+p.x*.6+p.z*.4)+.5*sin(uTime.x*3.1+p.z*1.3); p.xz+=vec2(.014,.009)*w*h; }
 vW=p; vN=n; vC=aC*vec4(iC.rgb,1.); vC.a=aC.a*iC.a; vUV=aUV; gl_Position=uVP*vec4(p,1.); }
)";
static const char FS_DEPTH[]=R"(
in vec3 vW; in vec3 vN; in vec4 vC; in vec2 vUV; flat in int vM; out vec4 o; void main(){ o=vec4(1.); }
)";
#define COMMON R"(
uniform vec4 uCam; uniform vec4 uSun; uniform vec4 uTime; uniform highp sampler2DShadow uSh0; uniform highp sampler2DShadow uSh1; uniform mat4 uSM0; uniform mat4 uSM1;
float h21(vec2 p){ uvec2 q=uvec2(ivec2(floor(p))+ivec2(400000))*uvec2(1597334673u,3812015801u); uint n=(q.x^q.y)*1597334673u; n^=n>>15; n*=2246822519u; n^=n>>13; return float(n)*(1./4294967295.); }
float vn(vec2 p){ vec2 i=floor(p),f=fract(p); f=f*f*(3.-2.*f); return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y); }
float fbm(vec2 p){ return vn(p)*.53+vn(p*2.13+7.1)*.28+vn(p*4.31+3.7)*.19; }
vec3 skyc(vec3 d){ float y=max(d.y,0.); vec3 z=vec3(.22,.49,1.04),h=vec3(1.46,1.50,1.44); vec3 c=mix(h,z,1.-exp(-y*3.3)); float s=max(dot(d,uSun.xyz),0.); c+=vec3(1.,.80,.55)*(.16*pow(s,6.)+.30*pow(s,40.)); 
 vec2 q=d.xz/(y+.14); vec2 qd=q*vec2(.52,.92)+vec2(uTime.x*.0022,3.1); float wr=fbm(q*2.1)*.42; float f0=fbm(qd+wr); float cl=smoothstep(.47,.74,f0); float lit=clamp(.62+2.2*(f0-fbm(qd+wr+uSun.xz*.16)),0.,1.); c=mix(c,mix(vec3(1.02,1.07,1.16),vec3(1.92,1.86,1.74),lit)+vec3(.20,.14,.06)*pow(s,3.),cl*.74*smoothstep(.04,.26,y)); float hi=smoothstep(.45,.9,vn(q*vec2(.8,4.2)+fbm(q*1.3)*1.6)); c=mix(c,vec3(1.36,1.38,1.40),hi*.20*(1.-cl)*smoothstep(.10,.4,y)); return c*uSun.w; }
float shadow(vec3 w,vec3 n){ vec3 q=w+n*.035; vec4 a=uSM0*vec4(q,1.); vec3 p=a.xyz*.5+.5; float e=1./2048.; 
 if(all(greaterThan(p.xy,vec2(.02)))&&all(lessThan(p.xy,vec2(.98)))&&p.z<1.){ float r=0.; for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)r+=texture(uSh0,vec3(p.xy+vec2(i,j)*e*1.15,p.z-.0006)); return r/9.; }
 q=w+n*.22; a=uSM1*vec4(q,1.); p=a.xyz*.5+.5; if(any(lessThan(p,vec3(.005)))||any(greaterThan(p,vec3(.995))))return 1.; float r=0.; for(int i=0;i<2;i++)for(int j=0;j<2;j++)r+=texture(uSh1,vec3(p.xy+(vec2(i,j)-.5)*uTime.z,p.z-.0009)); return r*.25; }
vec3 tone(vec3 c){ c=max(c,0.)*.50; float w=dot(c,vec3(.2126,.7152,.0722)); c=mix(vec3(w),c,.93); c=clamp((c*(2.51*c+.03))/(c*(2.43*c+.59)+.14),0.,1.); return pow(c,vec3(1./2.2)); }
vec3 haze(vec3 c,vec3 w){ vec3 v=w-uCam.xyz; float d=length(v); float f=1.-exp(-d/2600.-d*d/1.4e7); vec3 dir=v/max(d,.01); return mix(c,skyc(normalize(vec3(dir.x,max(dir.y,.02),dir.z)))*vec3(.93,.95,.98),f); }
)"
static const char FS_WORLD[]=COMMON R"(
in vec3 vW; in vec3 vN; in vec4 vC; in vec2 vUV; flat in int vM; out vec4 o;
uniform vec4 uClip; uniform sampler2D uMask; uniform sampler2D uMaskI; uniform sampler2D uFascia; uniform sampler2D uSign;
vec3 bump(vec3 n,float a,float b){ vec3 dx=dFdx(vW),dy=dFdy(vW); vec3 r1=cross(dy,n),r2=cross(n,dx); float det=dot(dx,r1); vec3 g=sign(det)*(a*r1+b*r2); return normalize(abs(det)*n-g); }
void main(){
 if(uClip.x>.5&&vW.y<-.03)discard;
 vec3 V=normalize(uCam.xyz-vW); vec3 N=normalize(vN); float dist=length(uCam.xyz-vW); vec3 c=pow(vC.rgb,vec3(2.2)); float ao=vC.a; float spec=0.,gl=40.; float trans=0.; float hgt=0.; vec3 emis=vec3(0.);
 float px=max(length(dFdx(vW)),length(dFdy(vW)));
 vec2 wall=abs(N.x)>abs(N.z)?vec2(vW.z,vW.y):vec2(vW.x,vW.y); if(abs(N.y)>.8)wall=vW.xz;
 if(vM==0){ float a=fbm(wall*.55),b=fbm(wall*vec2(3.1,.42)+9.); float g=vn(wall*24.); c*=mix(.86,1.06,a)*mix(.90,1.04,b); c*=1.+(g-.5)*.09*smoothstep(.06,.0,px); hgt=(g*.0012+fbm(wall*7.)*.0035)*smoothstep(.05,.0,px); c=mix(c,c*vec3(.86,.80,.70),smoothstep(.62,.95,b)*.35); if(abs(N.y)<.5){ float run=vn(vec2(wall.x*5.3,wall.y*.31+3.))*vn(vec2(wall.x*17.,wall.y*.55)); c*=1.-vec3(.07,.09,.12)*smoothstep(.30,.62,run)*smoothstep(.12,.01,px); } }
 else if(vM==1){ float hh=vUV.y/.92*3.2; hh=vW.y/.293; float bi=floor(hh),bf=fract(hh); float along=abs(N.x)>abs(N.z)?vW.z:vW.x; along=dot(vW.xz,vec2(-N.z,N.x)/max(length(N.xz),.01)); float seg=floor(along/4.3+h21(vec2(bi,3.))*7.); float t=h21(vec2(bi,seg)); 
   float aa=clamp(px/.293,0.,1.); c*=mix(mix(.92,1.065,t),1.,aa*.55); c*=mix(.86,1.10,fbm(vec2(along*.16,vW.y*.22)))*mix(.94,1.05,fbm(vec2(along*.5,vW.y*7.))); float gap=smoothstep(.0,.07,bf)*smoothstep(1.,.965,bf); c*=mix(mix(.55,1.,gap),.96,clamp(px/.05,0.,1.)); hgt=(bf*.012)*smoothstep(.05,.0,px); c=mix(c,c*vec3(1.08,1.02,.92),fbm(vec2(along*.07,vW.y*.05+4.))*.5); spec=.03; }
 else if(vM==2){ float u=fract((abs(N.x)>abs(N.z)?vW.z:vW.x)/.62); float r=smoothstep(.0,.10,u)*smoothstep(1.,.90,u); float k=smoothstep(.35,.05,px); c*=mix(.93,mix(.66,1.04,r),k); c*=mix(.85,1.1,fbm(vW.xz*.6)); float row=fract(length(vW.yz)/.9); c*=mix(1.,mix(.86,1.,smoothstep(.0,.12,row)),k*.6); }
 else if(vM==3){ float g=fbm(wall*vec2(2.,9.)); c*=mix(.90,1.06,g); spec=.05; gl=30.; hgt=vn(wall*vec2(6.,60.))*.0008*smoothstep(.03,.0,px); }
 else if(vM==4){ c*=mix(.8,1.1,fbm(wall*5.)); spec=.22; gl=24.; }
 else if(vM==5){ if(dot(N,V)<0.)N=-N; trans=.55; spec=.05; gl=18.; if(vUV.x>=2.){ float t=vUV.x-2.,q=abs(vUV.y*2.-1.); float vein=smoothstep(.035,.0,q)+.55*smoothstep(.09,.0,abs(fract((t-q*.55)*7.)-.5))*(1.-q*.5); c*=mix(1.,1.30,clamp(vein,0.,1.)); c*=mix(.80,1.10,fbm(vUV*9.+vW.xz)); float rot=fbm(vUV*vec2(5.,7.)+vW.xz*2.); c=mix(c,vec3(.15,.105,.05),smoothstep(.70,.92,rot*.72+q*.24+t*.14)); hgt=0.; spec=.035; } }
 else if(vM==6){ c*=mix(.65,1.15,fbm(vec2(vUV.x*18.,vW.y*1.6))); }
 else if(vM==7){ 
   vec4 m=texture(uMask,(vW.xz-vec2(-580.,-490.))/vec2(1260.,945.)); float ps=(m.r*255.-128.)/32.,bs=(m.g*255.-128.)/14.,lk=(m.b*255.-128.)/8.; vec2 iu=(vW.xz-vec2(112.,-180.))/50.; bool isl=all(greaterThan(iu,vec2(.01)))&&all(lessThan(iu,vec2(.8,.99)))&&lk<-3.; if(isl){ m=texture(uMaskI,iu); ps=(m.r*255.-128.)/64.; bs=(m.g*255.-128.)/64.; lk=(m.b*255.-128.)/32.; }
   vec2 w=vW.xz; float n1=fbm(w*1.7),n2=fbm(w*7.3+3.),n3=vn(w*31.); float nearK=smoothstep(.045,.004,px);
   float far=clamp(1.-vC.r,0.,1.);
   vec3 grass=mix(vec3(.036,.046,.018),vec3(.088,.092,.038),fbm(w*.33)*.7+n2*.45); grass=mix(grass,vec3(.135,.118,.060),smoothstep(.45,.95,n1)*.55); grass*=mix(.80,1.2,mix(.5,vn(w*vec2(48.,19.)),nearK)); 
   vec3 grav=mix(vec3(.128,.106,.076),vec3(.205,.172,.126),n1); float peb=vn(w*41.)*.45+vn(w*97.)*.35+vn(w*173.)*.20; grav*=mix(1.,mix(.56,1.34,peb),nearK); grav*=mix(.88,1.08,n2); float midK=smoothstep(.16,.02,px); grav*=mix(1.,mix(.80,1.14,vn(w*9.)*.6+vn(w*21.)*.4),midK); float rut=smoothstep(.34,.05,abs(abs(ps+2.0+(n1-.5)*.5)-.78)); grav*=1.-.17*rut*smoothstep(.25,.7,fbm(w*.21+2.))*smoothstep(.5,.05,px); grav=mix(grav,vec3(.085,.068,.043),smoothstep(.60,.84,fbm(w*2.6+11.))*.32); float st=vn(w*13.+40.); grav=mix(grav,vec3(.30,.275,.235),smoothstep(.86,.93,st)*.55*midK);
   vec3 soil=mix(vec3(.055,.042,.028),vec3(.10,.078,.052),n2);
   float e=ps+(n2-.5)*.50+(n1-.5)*.35; float pk=1.-smoothstep(-.14,.12,e); c=mix(grass,grav,pk); c*=1.-.30*exp(-e*e*42.)*smoothstep(.3,.03,px); c=mix(c,soil,(1.-smoothstep(-.38,-.10,bs+(n2-.5)*.3))); 
   float wy=vW.y+((m.a*255.-128.)/8.<9.&&vW.y<-1.2?2.4:0.); float wet=1.-smoothstep(.03,.42,wy+(n1-.5)*.18); c=mix(c,vec3(.085,.066,.042)*mix(.7,1.2,n2),wet*.92); spec=wet*.18; gl=30.;
   hgt=(peb*.006*pk+n2*.030*(1.-pk)+n3*.012*(1.-pk))*nearK; ao*=mix(1.,.93,1.-pk);
   vec3 hill=mix(vec3(.040,.060,.026),vec3(.085,.100,.045),fbm(w*.013)); c=mix(c,hill,far); }
 else if(vM==8){ if(dot(N,V)<0.)N=-N; trans=.5; if(vUV.x<4.){ vec2 u=vec2(vUV.x-2.,vUV.y); float st=floor(u.y*13.); vec3 rd=vec3(.42,.045,.05),wh=vec3(.72,.70,.64); c=mod(st,2.)<.5?rd:wh; if(u.x<.40&&u.y<7./13.){ c=vec3(.035,.055,.15); vec2 g=vec2(u.x/.40*8.,u.y*13./7.*6.); vec2 f=fract(g)-.5; float s=length(f*vec2(1.,.9)); if(s<.24)c=wh; } } else if(vUV.x<5.5){ c=pow(texture(uSign,vec2(vUV.x-4.,vUV.y)).rgb,vec3(2.2)); } }
 else if(vM==9){ float r=pow(1.-max(dot(N,V),0.),5.); vec3 R=reflect(-V,N); c=mix(c*.35,skyc(vec3(R.x,abs(R.y),R.z)),.10+.75*r); spec=.6; gl=200.; }
 else if(vM==10){ emis=vec3(.10,.10,.09); spec=.6; gl=90.; }
 else if(vM==11){ c=pow(texture(uFascia,vUV).rgb,vec3(2.2)); c*=mix(.80,1.06,fbm(wall*1.3))*mix(.93,1.03,fbm(wall*vec2(9.,2.))); spec=.04; }
 else if(vM==12){ float b=sin(atan(vN.z,vN.x)*8.); c*=mix(.62,1.18,smoothstep(-.3,.4,b)); }
 else if(vM==13){ c*=mix(.55,1.2,fbm(wall*1.9)); hgt=fbm(wall*2.)*.08; }
 else if(vM==15){ float b=vW.y/.135,f=fract(b); float along=dot(vW.xz,vec2(-N.z,N.x)/max(length(N.xz),.01)); float k=smoothstep(.07,.01,px); c*=mix(.86,1.06,fbm(vec2(along*.4,vW.y*3.)))*mix(1.,mix(.96,1.03,h21(vec2(floor(b),floor(along/3.1)))),k); c*=mix(.97,mix(.62,1.03,smoothstep(.0,.16,f)),k); hgt=f*.012*k; }
 else if(vM==16){ if(dot(N,V)<0.)N=-N; c*=mix(.80,1.08,fbm(wall*vec2(1.6,.7)))*mix(.95,1.03,vn(wall*vec2(9.,2.))); trans=.35; }
 else if(vM==17){ float r=floor(vW.y/.075),f=fract(vW.y/.075); float along=dot(vW.xz,vec2(-N.z,N.x)/max(length(N.xz),.01))/.215+.5*mod(r,2.); float k=smoothstep(.03,.006,px); float m=smoothstep(.0,.14,f)*smoothstep(.0,.05,fract(along)); c*=mix(.80,1.12,mix(.5,h21(vec2(floor(along),r)),k))*mix(.8,1.08,fbm(wall*.6)); c=mix(c,vec3(.36,.33,.28),(1.-m)*k*.7); }
 else if(vM==18){ if(dot(N,V)<0.)N=-N; trans=.45; }
 else { c*=mix(.86,1.08,fbm(vW.xz*.4)); float k=smoothstep(.10,.02,px); float r=vW.y/.16; c*=mix(1.,mix(.70,1.05,smoothstep(.0,.22,fract(r)))*mix(.9,1.07,h21(vec2(floor(r),floor(dot(vW.xz,vec2(1.,1.))/.3)))),k*step(.05,1.-N.y)); }
 if(hgt!=0.)N=bump(N,dFdx(hgt),dFdy(hgt));
 float nl=dot(N,uSun.xyz); float sh=shadow(vW,normalize(vN)*sign(dot(normalize(vN),uSun.xyz)+1e-4)); vec3 sunC=vec3(4.7,3.92,2.85);
 vec3 L=sunC*max(nl,0.)*sh; if(trans>0.)L+=sunC*vec3(.75,.95,.35)*trans*.55*max(-nl,0.)*sh; 
 float up=N.y*.5+.5; vec3 amb=mix(vec3(.56,.46,.33),vec3(.66,.78,1.00),up)*.92; amb+=vec3(.20,.16,.11)*max(dot(N,normalize(vec3(-uSun.x,.15,-uSun.z))),0.); amb+=vec3(.14,.13,.12)*max(dot(N,normalize(vec3(uSun.x,.2,uSun.z))),0.);
 float a2=ao*ao; vec3 col=c*(L*mix(1.,ao,.25)+amb*mix(vec3(a2),vec3(ao),.62+.36*c)*mix(vec3(1.),vec3(1.10,1.05,.98),1.-ao))+emis;
 if(spec>0.){ vec3 H=normalize(V+uSun.xyz); col+=sunC*spec*pow(max(dot(N,H),0.),gl)*sh*max(nl,0.)*1.6; col+=skyc(normalize(vec3(N.x,abs(N.y)+.2,N.z)))*spec*.35*pow(1.-max(dot(N,V),0.),4.)*ao; }
 col=haze(col,vW); o=vec4(tone(col)+(h21(gl_FragCoord.xy)-.5)/255.,1.); }
)";
static const char FS_WATER[]=COMMON R"(
in vec3 vW; in vec3 vN; in vec4 vC; in vec2 vUV; flat in int vM; out vec4 o; uniform sampler2D uRefl; uniform sampler2D uMask; uniform sampler2D uMaskI; uniform vec4 uRes;
vec2 wave(vec2 p,float t,float px){ vec2 g=vec2(0.); float a=1.; mat2 R=mat2(.80,.60,-.60,.80); p=R*p; float f=1.35; for(int i=0;i<6;i++){ float k=smoothstep(1.1,.18,px*f); float ph=t*(1.1+.45*float(i)); vec2 q=p*f*vec2(1.,1.9)+vec2(ph*.55,ph*.23); float e=.12; float n=vn(q),nx=vn(q+vec2(e,0.)),ny=vn(q+vec2(0.,e)); g+=vec2(nx-n,(ny-n)*1.9)/e*a*k; p=R*p+3.7; f*=1.83; a*=.62; } return g; }
void main(){ vec3 v=uCam.xyz-vW; float d=length(v); vec3 V=v/d; float px=max(length(dFdx(vW.xz)),length(dFdy(vW.xz)))*.55; float t=uTime.x;
 float breeze=smoothstep(.40,.72,fbm(vW.xz*vec2(.022,.035)+vec2(t*.006,-t*.004))); float amp=mix(.0022,.0115,breeze); vec2 g=wave(vW.xz,t,px)*amp; 
 // fine ripples below a pixel still tilt the average reflection: widen instead of dropping them
 vec3 N=normalize(vec3(-g.x,1.,-g.y)); float ndv=max(dot(N,V),.02); float F=.02+.98*pow(1.-ndv,5.); F=min(F,mix(.92,.70,breeze));
 vec2 uv=gl_FragCoord.xy*uRes.zw; vec2 off=vec2(g.x*V.z-g.y*V.x,g.x*V.x+g.y*V.z); float persp=clamp(9./d,.10,1.); vec2 u2=uv+vec2(off.x*.55,-abs(off.y)*1.9-off.y*.6)*mix(.55,1.4,persp); u2.y=abs(u2.y); 
 float lod=0.; float blur=(breeze*.034+.0030); vec3 r=vec3(0.); float wsum=0.; for(int i=-3;i<=3;i++){ float k=float(i); float w=exp(-k*k*.18); r+=texture(uRefl,clamp(u2+vec2(0.,k*blur*.33),vec2(.002),vec2(.998))).rgb*w; wsum+=w; } r/=wsum; r=pow(r,vec3(2.2))*1.02;
 if(vW.y<-1.||uTime.w<.5){ vec3 R=reflect(-V,N); float bank=vW.y<-1.?smoothstep(.02,.34,R.y):1.; r=pow(tone(mix(vec3(.12,.14,.07),skyc(normalize(vec3(R.x,max(R.y,.03),R.z))),bank)),vec3(2.2)); }
 vec4 m=texture(uMask,(vW.xz-vec2(-580.,-490.))/vec2(1260.,945.)); float lk=-(m.b*255.-128.)/8.; vec2 iu=(vW.xz-vec2(112.,-180.))/50.; if(all(greaterThan(iu,vec2(.01)))&&all(lessThan(iu,vec2(.8,.99))))lk=min(lk,-(texture(uMaskI,iu).b*255.-128.)/32.);
 if(vW.y<-1.)lk=-(m.a*255.-128.)/8.;
 vec3 deep=vec3(.030,.036,.024),sh=vec3(.105,.088,.052); float s=shadow(vW,vec3(0,1,0)); vec3 body=mix(deep,sh,smoothstep(2.6,.0,lk))*(.55+.75*s); 
 // the reflection was rendered already tone-mapped; blend in display space so skies match
 vec3 H=normalize(V+uSun.xyz); float sp=pow(max(dot(N,H),0.),420.)*s; vec3 bodyT=pow(tone(body*1.6),vec3(2.2)); vec3 c=mix(bodyT,r,F); c+=vec3(1.,.86,.62)*sp*.9; c=mix(c,vec3(.62,.67,.70),(1.-exp(-d/2400.))); o=vec4(pow(clamp(c,0.,1.),vec3(1./2.2))+(h21(gl_FragCoord.xy)-.5)/255.,1.); }
)";
static const char VS_SKY[]=R"(
layout(location=0) in vec3 aP; out vec2 vQ; void main(){ vQ=aP.xy; gl_Position=vec4(aP.xy,.99999,1.); }
)";
static const char FS_SKY[]=COMMON R"(
in vec2 vQ; out vec4 o; uniform vec4 uR,uU,uF; void main(){ vec3 d=normalize(uF.xyz+uR.xyz*vQ.x*uR.w+uU.xyz*(vQ.y*uU.w+uF.w)); if(uCam.w>.5)d.y=-d.y; vec3 c=skyc(vec3(d.x,max(d.y,0.),d.z)); float s=max(dot(d,uSun.xyz),0.); c+=vec3(9.,7.6,5.4)*smoothstep(.99994,.99997,s); o=vec4(tone(c)+(h21(gl_FragCoord.xy)-.5)/255.,1.); }
)";
