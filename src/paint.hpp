// Surfaces the engine paints for itself at start-up: colour+height, then normal+roughness+cavity, one layer per material.
// Photographed surfaces (web/scans, CC0 from Poly Haven) are then laid over some of these; without them the painted ones stand. Each layer tiles; the scale it is laid at is in FS_WORLD.
#pragma once
enum Surf{S_PLASTER,S_GRAVEL,S_LAWN,S_BARK,S_BOARD,S_SHINGLE,S_ROCK,S_SOIL,S_WOOL,S_HEDGE,S_TWIG,S_SPRAY,S_LINEN,S_BEAD,S_DECK,NSURF};
#define PAINT_LIB R"(
in vec2 vQ; out vec4 o; uniform vec4 uP;
float hh(ivec2 p){ uvec2 q=uvec2(p+ivec2(70000))*uvec2(1597334673u,3812015801u); uint n=(q.x^q.y)*1597334673u; n^=n>>15; n*=2246822519u; n^=n>>13; return float(n)*(1./4294967295.); }
ivec2 wr(ivec2 p,int k){ return ivec2(((p.x%k)+k)%k,((p.y%k)+k)%k); }
float r1(ivec2 p,int k,int s){ return hh(wr(p,k)+ivec2(s*131,s*57)); }
float n2(vec2 u,int k,int s){ vec2 p=u*float(k); ivec2 i=ivec2(floor(p)); vec2 f=fract(p); f=f*f*f*(f*(f*6.-15.)+10.); return mix(mix(r1(i,k,s),r1(i+ivec2(1,0),k,s),f.x),mix(r1(i+ivec2(0,1),k,s),r1(i+ivec2(1,1),k,s),f.x),f.y); }
float nx(vec2 u,int a,int b,int s){ vec2 p=u*vec2(float(a),float(b)); ivec2 i=ivec2(floor(p)); vec2 f=fract(p); f=f*f*(3.-2.*f); 
 #define RR(d) hh(ivec2((((i.x+d.x)%a)+a)%a,(((i.y+d.y)%b)+b)%b)+ivec2(s*131,s*57))
 return mix(mix(RR(ivec2(0,0)),RR(ivec2(1,0)),f.x),mix(RR(ivec2(0,1)),RR(ivec2(1,1)),f.x),f.y); }
float fb(vec2 u,int k,int s){ float a=.5,r=0.; for(int i=0;i<5;i++){ r+=a*n2(u,k,s+i); a*=.5; k*=2; } return r/.96875; }
// nearest and second-nearest cell points, and the nearest cell's own number
vec3 cell(vec2 u,int k,int s,float jit){ vec2 p=u*float(k); ivec2 i=ivec2(floor(p)); float a=9.,b=9.,id=0.; for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){ ivec2 c=i+ivec2(x,y); vec2 q=vec2(c)+.5+jit*(vec2(r1(c,k,s),r1(c,k,s+7))-.5); vec2 d=q-p; float an=r1(c,k,s+3)*6.28; float e=mix(.72,1.,r1(c,k,s+5)); d=vec2(d.x*cos(an)-d.y*sin(an),(d.x*sin(an)+d.y*cos(an))/e); float l=length(d); if(l<a){ b=a; a=l; id=r1(c,k,s+11); } else if(l<b)b=l; } return vec3(a,b,id); }
// one leaf in its own frame: x along the midrib 0..1, y across. returns signed inside amount
float leafS(vec2 q,float w){ if(q.x<0.||q.x>1.)return -1.; float t=q.x; float e=w*pow(sin(3.14159*pow(t,.72)),.85)*(1.+.10*sin(t*46.)); return e-abs(q.y); }
struct Card{vec4 c;vec3 n;float r;};
Card twig(vec2 u,bool fine){ Card k; k.c=vec4(.22,.27,.10,0.); k.n=vec3(0.,0.,1.); k.r=.55; float z=-1.;
 // stem and side stems
 vec2 p=vec2(u.x-.5,u.y); float bend=.05*sin(p.y*4.2); float sx=p.x-bend; if(abs(sx)<mix(.011,.003,p.y)&&p.y<.93){ k.c=vec4(.20,.145,.09,1.); k.r=.85; z=0.; }
 int N=fine?92:112; for(int i=0;i<N;i++){ float f=(float(i)+.5)/float(N),h1=hh(ivec2(i,fine?91:17)),h2=hh(ivec2(i,fine?33:5)),h3=hh(ivec2(i,71)); float side=(i&1)==0?1.:-1.; float along=mix(.07,.97,f); float reach=(fine?.40:.36)*pow(sin(3.14159*min(along*.80+.14,1.)),.7)*sqrt(h2); 
  vec2 base=vec2(.5+.05*sin(along*4.2)+side*reach,along*.86+.05*h1-.02); float ang=mix(1.25,.25,h1)*side; ang+=(h3-.5)*1.3; float L=(fine?.105:.118)*mix(.75,1.2,h3); vec2 d=u-base; vec2 ax=vec2(sin(ang),cos(ang)); vec2 q=vec2(dot(d,ax),dot(d,vec2(ax.y,-ax.x)))/L; float s=leafS(q,fine?.24:.31); float zz=hh(ivec2(i,203)); if(s>0.&&zz>z){ z=zz; float rib=smoothstep(.030,.0,abs(q.y)); float vein=smoothstep(.06,.0,abs(fract((q.x-abs(q.y)*.9)*6.5)-.5))*.5; float cup=q.y/(fine?.24:.31); float tone=mix(.62,1.22,zz)*mix(.86,1.12,h1); vec3 g=mix(vec3(.155,.225,.062),vec3(.275,.335,.098),h2)*tone; g=mix(g,vec3(.34,.30,.10),step(.94,h3)*.6); g*=1.+.24*rib+.13*vein-.10*smoothstep(.05,.0,s); k.c=vec4(g,1.); k.n=normalize(vec3(ax.y*cup*.55+(h1-.5)*.7,-ax.x*cup*.55+(h2-.5)*.7,1.)); k.r=.46; } }
 return k; }
// colour in rgb, height in a
vec4 surf(int L,vec2 u){ vec3 c=vec3(1.); float h=.5;
 if(L==0){ // trowelled staff: plaster and jute fibre, hairline cracks, pits, faint runs
  vec2 w=u+.02*vec2(fb(u,6,1),fb(u,6,2)); float a=fb(w,5,3),b=nx(w,14,46,4)*.5+nx(w,36,120,5)*.5,g=n2(u,190,6); float pit=smoothstep(.17,.06,cell(u,46,7,1.).x)*step(.80,cell(u,46,7,1.).z); vec2 cw=u+.035*(vec2(fb(u,9,8),fb(u,9,9))-.5); vec3 k=cell(cw,4,10,1.); float cr=smoothstep(.016,.0,k.y-k.x)*smoothstep(.45,.62,fb(u,4,12)); 
  h=.50+.26*(a-.5)+.16*(b-.5)+.07*(g-.5)-.30*pit-.42*cr; c=vec3(.905,.895,.875)*(1.+.20*(a-.5)+.11*(b-.5)+.05*(g-.5)); c*=1.-vec3(.22,.26,.32)*pit; c*=1.-vec3(.42,.46,.52)*cr; c=mix(c,c*vec3(.93,.86,.74),smoothstep(.52,.80,fb(u,3,14))*.6); }
 else if(L==1){ // rolled gravel walk
  vec3 a=cell(u,34,1,1.),b=cell(u+.31,62,2,1.),d=cell(u+.67,120,3,1.); float ha=(1.-smoothstep(.16,.50,a.x))*step(.62,a.z),hb=(1.-smoothstep(.14,.52,b.x))*step(.34,b.z)*.72,hd=(1.-smoothstep(.10,.55,d.x))*.46; float dust=.24+.20*fb(u,6,4); float t=max(ha,max(hb,hd)); float id=ha>=t?a.z:hb>=t?b.z:d.z; id=fract(id*17.31); h=max(t,dust*.9)*.86+.05*n2(u,240,5); vec3 st=mix(vec3(.36,.315,.25),vec3(.56,.52,.455),id); st=mix(st,vec3(.44,.31,.21),step(.84,id)*.75); st=mix(st,vec3(.30,.30,.30),step(id,.13)*.8); vec3 du=vec3(.43,.36,.265)*(.84+.32*fb(u,20,6)); c=mix(du,st*(.72+.42*t),smoothstep(-.02,.09,t-dust*.9)); }
 else if(L==2){ // mown lawn: three layers of blades over thatch
  h=.05; c=vec3(.105,.090,.045)*(.6+.8*fb(u,40,1)); for(int l=0;l<3;l++){ int G=44+l*8; vec2 p=u*float(G); ivec2 i=ivec2(floor(p)); for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++)for(int b=0;b<3;b++){ ivec2 g=i+ivec2(x,y); int s=20+l*9+b*3; float a1=r1(g,G,s),a2=r1(g,G,s+1),a3=r1(g,G,s+2); vec2 o1=vec2(g)+vec2(a1,a2); float an=a3*6.283+a1*2.; vec2 ax=vec2(cos(an),sin(an)); vec2 d=p-o1; float t=dot(d,ax)/(1.5+a2*.8); if(t<0.||t>1.)continue; float v=dot(d,vec2(-ax.y,ax.x))-(.32*(a1-.5))*t*t; float w=.085*(1.-t*t*.9); if(abs(v)>w)continue; float hh1=.18+.24*float(l)+.36*t*(.6+.6*a2)-.6*abs(v); if(hh1>h){ h=hh1; float q=fract(a1*7.7+a3*3.1); vec3 gr=mix(vec3(.105,.165,.036),vec3(.235,.285,.085),q); gr=mix(gr,vec3(.40,.35,.17),step(.88,q)*.75); c=gr*mix(.42,1.18,t)*mix(.72,1.08,float(l)*.5)*(1.+.25*smoothstep(.02,.0,abs(v))); } } }
  // clover and small weeds
  vec3 cl=cell(u,17,60,1.); if(cl.z>.72&&fb(u,4,64)>.48){ vec2 p=u*17.; ivec2 i=ivec2(floor(p)); for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){ ivec2 g=i+ivec2(x,y); vec2 q=vec2(g)+.5+(vec2(r1(g,17,60),r1(g,17,67))-.5); if(r1(g,17,71)<.72)continue; vec2 d=p-q; float th=r1(g,17,77)*6.28; for(int k=0;k<3;k++){ float a=th+float(k)*2.094; vec2 e=d-.15*vec2(cos(a),sin(a)); float r=length(e); if(r<.135&&.9-r>h){ h=.9-r; c=vec3(.125,.215,.060)*(.75+.5*r1(g,17,80))*(1.+.35*smoothstep(.03,.0,abs(r-.075))); } } } } h=clamp(h,0.,1.); }
 else if(L==3){ // furrowed bark: x round the trunk, y up it
  vec2 w=u+vec2(.035*(fb(u,4,1)-.5)+.02*(n2(u,9,2)-.5),0.); vec2 p=w*vec2(1.,.28); float a=9.,b=9.,id=0.; ivec2 K=ivec2(9,3); vec2 q=w*vec2(K); ivec2 i=ivec2(floor(q)); for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){ ivec2 g=i+ivec2(x,y); ivec2 m=ivec2(((g.x%K.x)+K.x)%K.x,((g.y%K.y)+K.y)%K.y); vec2 d=vec2(g)+vec2(hh(m),hh(m+37))-q; d.y*=.55; float l=length(d); if(l<a){ b=a; a=l; id=hh(m+91); } else if(l<b)b=l; } float rd=smoothstep(.0,.34,b-a); float fi=nx(w,60,10,5)*.6+nx(w,130,22,6)*.4; h=.12+.62*rd+.24*fi*rd; c=mix(vec3(.125,.098,.074),vec3(.43,.375,.31),rd*(.55+.45*fi))*mix(.82,1.12,id); c=mix(c,vec3(.33,.36,.26),smoothstep(.62,.80,fb(u,5,8))*.42*rd); }
 else if(L==4){ // planed board: x across the grain
  float r=nx(u+vec2(.03*fb(u,3,1),0.),3,70,2),s=nx(u,8,210,3); vec2 kn=u*vec2(3.,2.); float gr=.5+.5*sin((u.y*30.+3.*fb(u,3,4))*6.283); h=.5+.22*(r-.5)+.16*(s-.5)+.03*(gr-.5); c=vec3(.93,.915,.89)*(1.+.24*(r-.5)+.20*(s-.5)); float f=smoothstep(.66,.82,fb(u*vec2(1.,1.),7,9))*smoothstep(.45,.7,s); c=mix(c,c*vec3(.72,.64,.55),f*.55); h-=.12*f; }
 else if(L==5){ // split shingles, eight courses to the tile
  float row=floor(u.y*8.),fy=fract(u.y*8.); int ro=int(row); float x=u.x*14.+hh(ivec2(ro,3))*7.; float ix=floor(x),fx=fract(x); float id=hh(ivec2(int(mod(ix,14.)),ro)); float gap=smoothstep(.0,.05,fx)*smoothstep(1.,.95,fx); float bt=smoothstep(.0,.06+.05*id,fy); float gr=nx(u,180,10,5); h=(.25+.55*(1.-fy)+.10*id)*gap*bt+.08*gr; c=mix(vec3(.62,.60,.57),vec3(1.,.97,.92),id)*(.80+.32*gr)*mix(.34,1.,gap)*mix(.40,1.,bt); }
 else if(L==6){ // broken rock face
  vec3 a=cell(u+.05*fb(u,5,1),5,2,1.),b=cell(u+.03*fb(u,9,3),13,4,1.); float f=fb(u,8,5); h=.30*smoothstep(.0,.5,a.y-a.x)+.24*smoothstep(.0,.4,b.y-b.x)+.36*f+.10*n2(u,150,6); c=mix(vec3(.62,.59,.53),vec3(.98,.94,.86),f)*(.72+.38*smoothstep(.0,.2,a.y-a.x)); c=mix(c,vec3(.52,.56,.42),smoothstep(.55,.72,fb(u,6,8))*.45); }
 else if(L==7){ // raked bed soil
  vec3 a=cell(u,26,1,1.),b=cell(u,70,2,1.); h=.45*(1.-smoothstep(.1,.6,a.x))*step(.35,a.z)+.3*(1.-smoothstep(.1,.6,b.x))+.25*fb(u,20,3); c=mix(vec3(.105,.075,.050),vec3(.235,.175,.120),h*.7+.3*fb(u,9,5)); }
 else if(L==8){ // wool twill
  vec2 p=u*vec2(150.,150.); float d=fract((p.x+p.y)*.25),e=fract(p.x*.5),y=fract(p.y*.5); float tw=smoothstep(.0,.25,d)*smoothstep(1.,.6,d); float sl=n2(u,300,1)*.5+nx(u,30,300,2)*.25+nx(u,300,30,3)*.25; h=.30+.42*tw+.22*sl; c=vec3(.86+.22*(tw-.5)+.20*(sl-.5)); }
 else if(L==9){ // clipped hedge seen from outside
  h=.05; c=vec3(.03,.04,.018); for(int l=0;l<3;l++){ int G=15+l*5; vec2 p=u*float(G); ivec2 i=ivec2(floor(p)); for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++)for(int b=0;b<2;b++){ ivec2 g=i+ivec2(x,y); int s=5+l*7+b*3; float a1=r1(g,G,s),a2=r1(g,G,s+1),a3=r1(g,G,s+2); vec2 d=p-vec2(g)-vec2(a1,a2); float an=a3*6.283; vec2 q=vec2(d.x*cos(an)+d.y*sin(an),-d.x*sin(an)+d.y*cos(an))/1.05+vec2(.5,0.); float sD=leafS(q,.30); float hh1=.15+.28*float(l)+.15*a1+.2*sD; if(sD>0.&&hh1>h){ h=hh1; c=mix(vec3(.105,.165,.045),vec3(.235,.30,.085),a2)*(.45+.32*float(l))*(1.+.3*smoothstep(.03,.0,abs(q.y))); } } } }
 return vec4(c,h); }
)"
static const char FS_PAINT[]=PAINT_LIB R"(
uniform sampler2DArray uAlb;
void main(){ vec2 u=vQ*.5+.5; int L=int(uP.x+.5); if(L==12)L=8; else if(L>12)L=4; int A=int(uP.x+.5); float e=1./uP.y;
 if(uP.z<.5){ if(L>=10)o=twig(u,L==11).c; else { vec4 s=surf(L,u); o=vec4(sqrt(clamp(s.rgb,0.,1.)),s.a); } if(L>=10)o.rgb=sqrt(o.rgb); return; }
 if(L>=10){ Card k=twig(u,L==11); o=vec4(k.n.xy*.5+.5,k.r,1.); return; }
 #define H(x,y) texture(uAlb,vec3(u+vec2(x,y)*e,float(A))).a
 float amp=L==0?3.4:L==1?6.5:L==2?6.:L==3?7.:L==4?2.6:L==5?5.:L==6?9.:L==7?6.:L==8?2.4:6.; float hx=(H(1.,0.)-H(-1.,0.))*.7+(H(2.,0.)-H(-2.,0.))*.3,hy=(H(0.,1.)-H(0.,-1.))*.7+(H(0.,2.)-H(0.,-2.))*.3; vec3 n=normalize(vec3(-hx*amp,-hy*amp,1.));
 float c=H(0.,0.),av=0.; for(int i=0;i<16;i++){ float a=float(i)*2.4,r=1.5+float(i)*1.3; av+=max(H(cos(a)*r,sin(a)*r)-c,0.); } float cav=clamp(1.-av*.16*amp*.35,0.,1.);
 float ro=L==0?.86-.16*c:L==1?.93-.10*c:L==2?.66-.10*c:L==3?.95:L==4?.72-.12*c:L==5?.86:L==6?.90:L==7?.97:L==8?.90:.62; o=vec4(n.xy*.5+.5,ro,cav); }
)";
