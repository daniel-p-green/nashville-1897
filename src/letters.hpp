// Sign lettering of the 1890s, drawn in code as strokes: thick stems, thin hairlines, bowls of swelling width, and serifs.
// Three hands: EGYPT, the bold slab letter of shop fascias and show fronts; GOTHIC, the plain block capital painted round the Cyclorama (E p.40);
// LATIN, with pointed wedge serifs, for painted banners. No typeface was copied: every form below is plain geometry. The hands are period types, their use on a given sign INFER.
#pragma once
#include "geo.hpp"
enum Hand{EGYPT,GOTHIC,LATIN};
// A pen writes capitals one unit high; M turns (x, y, front) on the sign into a local point, so letters can lie on a wall, a drum or a lawn.
template<class M> struct Pen{ M map; Hand hand; bool sides,draw; int seg; V3 out,rt,up; float X=0,T,t,so,sh;
  Pen(M m,Hand h,bool sd,int sg):map(m),hand(h),sides(sd),draw(true),seg(sg){V3 o=map(0,0,1);rt=map(1,0,1)-o;up=map(0,1,1)-o;out=cross(rt,up);T=h==GOTHIC?.175f:.205f;t=h==GOTHIC?.145f:.085f;so=h==GOTHIC?0:h==LATIN?.085f:.075f;sh=h==LATIN?.13f:.085f;}
  void side(float ax,float ay,float bx,float by){if(!sides)return;V3 n=rt*(by-ay)+up*(ax-bx);quad(map(ax,ay,1),map(bx,by,1),map(bx,by,0),map(ax,ay,0),n);} // edge walked anticlockwise
  void q(float ax,float ay,float bx,float by,float cx,float cy,float dx,float dy){if(!draw)return;ax+=X;bx+=X;cx+=X;dx+=X;quad(map(ax,ay,1),map(bx,by,1),map(cx,cy,1),map(dx,dy,1),out);side(ax,ay,bx,by);side(bx,by,cx,cy);side(cx,cy,dx,dy);side(dx,dy,ax,ay);}
  void r(float x0,float x1,float y0,float y1){q(x0,y0,x1,y0,x1,y1,x0,y1);}
  // a foot (s=1) or a head (s=-1) at height y, under a stem of width w centred on x
  void serif(float x,float y,float w,float s,int which=3){if(hand==GOTHIC)return;float a=x-w/2-(which&1?so:0),b=x+w/2+(which&2?so:0);if(hand==EGYPT){r(a,b,min_(y,y+s*sh),max_(y,y+s*sh));return;}
    float k=y+s*sh;if(s>0)q(a,y,b,y,x+w/2,k,x-w/2,k);else q(x-w/2,k,x+w/2,k,b,y,a,y);}
  void stem(float x,float w,float y0=0,float y1=1,int foot=3,int head=3){r(x-w/2,x+w/2,y0,y1);if(foot)serif(x,y0,w,1,foot);if(head)serif(x,y1,w,-1,head);}
  void diag(float x0,float y0,float x1,float y1,float w){q(x0-w/2,y0,x0+w/2,y0,x1+w/2,y1,x1-w/2,y1);}
  // the upright tip at the end of an arm: hangs down (s=-1) or stands up (s=1) from height y
  void tip(float x,float y,float s,float l=.24f){if(hand==GOTHIC)return;float w=.07f;if(hand==EGYPT)r(x-w,x,min_(y,y+s*l),max_(y,y+s*l));else if(s>0)q(x-w*1.7f,y,x,y,x,y+l,x-.02f,y+l);else q(x-.02f,y-l,x,y-l,x,y,x-w*1.7f,y);}
  template<class F> void ribbon(int n,F at_){if(!draw)return;u32 b=(u32)nV;for(int i=0;i<=n;i++){float ox,oy,ix,iy;at_((float)i/n,ox,oy,ix,iy);vert(map(ox+X,oy,1),out);vert(map(ix+X,iy,1),out);}
    for(int i=0;i<n;i++){u32 a=b+i*2;tri(a,a+2,a+3);tri(a,a+3,a+1);}
    if(sides){float ax,ay,bx,by,cx,cy,dx,dy;at_(0,ax,ay,bx,by);for(int i=1;i<=n;i++){at_((float)i/n,cx,cy,dx,dy);V3 w=rt*(cx-dx)+up*(cy-dy);quad(map(ax+X,ay,1),map(cx+X,cy,1),map(cx+X,cy,0),map(ax+X,ay,0),w);quad(map(bx+X,by,1),map(dx+X,dy,1),map(dx+X,dy,0),map(bx+X,by,0),w*-1);ax=cx;ay=cy;bx=dx;by=dy;}}}
  // part of an oval ring: heavy at the sides, thin at top and bottom. Angles in degrees, anticlockwise from the right
  void bowl(float cx,float cy,float rx,float ry,float a0,float a1,float w=0){if(w==0)w=T;float h=t*(hand==GOTHIC?1:1.05f);int n=max_(2,(int)(seg*abs_(a1-a0)/90+.5f));ribbon(n,[&](float k,float&ox,float&oy,float&ix,float&iy){float a=mix(a0,a1,k)*PI/180,c=pfCos(a),s=pfSin(a);ox=cx+rx*c;oy=cy+ry*s;ix=cx+max_(rx-w,.01f)*c;iy=cy+max_(ry-h,.01f)*s;});}
  void ess(float x0,float w){ // S and the lower part of other curled figures: one swelling stroke through seven points
    float px[]={.93f,.80f,.50f,.17f,.10f,.30f,.70f,.92f,.84f,.50f,.18f,.07f},py[]={.72f,.89f,.955f,.88f,.73f,.60f,.42f,.27f,.12f,.045f,.10f,.29f},wd[]={.4f,.45f,.35f,.8f,1.f,1.05f,1.05f,1.f,.8f,.35f,.45f,.4f};constexpr int N=11;
    auto P=[&](float k,float&x,float&y,float&g){float f=clamp(k,0,1)*N;int i=min_((int)f,N-1);f-=i;auto c=[&](const float*v){float a=v[max_(i-1,0)],b=v[i],d=v[i+1],e=v[min_(i+2,N)];return b+.5f*f*(d-a+f*(2*a-5*b+4*d-e+f*(3*(b-d)+e-a)));};x=x0+c(px)*w;y=c(py);g=c(wd);};
    ribbon(seg*4,[&](float k,float&ox,float&oy,float&ix,float&iy){float x,y,g,xa,ya,xb,yb,d;P(k,x,y,g);P(k-.01f,xa,ya,d);P(k+.01f,xb,yb,d);float dx=xb-xa,dy=yb-ya,l=sqrt_(dx*dx+dy*dy)+1e-6f;float e=(hand==GOTHIC?.155f:g*T*.95f)*.5f;ox=x-dy/l*e;oy=y+dx/l*e;ix=x+dy/l*e;iy=y-dx/l*e;});}
  float glyph(char c){ // draws at X and returns the width used
    float a=so+T/2,l=T/2;bool g=hand==GOTHIC;auto arm=[&](float x1,float y,float s){r(a,x1,s<0?y-t:y,s<0?y:y+t);tip(x1,s<0?y-t*.5f:y+t*.5f,s);};
    switch(c){
    case 'A':{float w=.74f,m=w/2+so*.5f;diag(so+.05f,0,m,1,g?T:t*1.3f);diag(so+w-.08f,0,m+(g?0:.02f),1,T*1.1f);r(so+.16f,so+w-.18f,.25f,.25f+t);serif(so+.05f,0,t*1.3f,1);serif(so+w-.08f,0,T*1.1f,1);return w+so*2;}
    case 'B':{stem(a,T,0,1,1,1);r(a,a+.24f,1-t,1);r(a,a+.26f,.51f-t*.5f,.51f+t*.5f);r(a,a+.26f,0,t);bowl(a+.22f,.755f,.27f,.245f+t*.1f,-90,90,T*.92f);bowl(a+.25f,.26f,.30f,.26f+t*.2f,-90,90);return a+.55f;}
    case 'C':{bowl(.37f,.5f,.37f,.51f,48,312);if(!g){r(.62f,.69f,.66f,.98f);r(.62f,.69f,.04f,.30f);}return .69f;}
    case 'D':{stem(a,T,0,1,1,1);r(a,a+.22f,1-t,1);r(a,a+.22f,0,t);bowl(a+.21f,.5f,.40f,.5f,-90,90);return a+.61f;}
    case 'E':stem(a,T,0,1,1,1);arm(a+.48f,1,-1);arm(a+.51f,0,1);r(a,a+.33f,.52f-t/2,.52f+t/2);if(!g)r(a+.28f,a+.34f,.38f,.66f);return a+.51f;
    case 'F':stem(a,T,0,1,3,1);arm(a+.48f,1,-1);r(a,a+.33f,.50f-t/2,.50f+t/2);if(!g)r(a+.28f,a+.34f,.36f,.64f);return a+.48f;
    case 'G':{bowl(.37f,.5f,.37f,.51f,48,325);if(!g)r(.62f,.69f,.66f,.98f);r(.70f-T,.70f,.03f,.44f);if(g)r(.42f,.70f,.44f-t,.44f);else r(.70f-T-so,.70f+so*.7f,.44f-sh,.44f);return .72f;}
    case 'H':stem(a,T);stem(a+.50f,T);r(a,a+.5f,.5f-t*.6f,.5f+t*.6f);return a+.5f+l+so;
    case 'I':stem(a,T);return T+so*2;
    case 'J':stem(.40f,T,.28f,1,0,3);bowl(.40f+l-.25f,.28f,.25f,.29f,180,360);if(!g)blob2(.12f,.27f);return .40f+l+so;
    case 'K':{stem(a,T);float e=a+.50f;q(a+l*.6f,.36f,a+l*.6f,.36f+t*1.9f,e+t*.9f,1,e-t*.8f,1);q(a+.20f,.56f,a+.02f+.13f,.44f,e+.02f-l*1.1f,0,e+.02f+l*1.1f,0);serif(e+.02f,1,t*1.6f,-1);serif(e+.02f,0,T*1.1f,1);return e+l+so+.03f;}
    case 'L':stem(a,T,0,1,1,3);arm(a+.48f,0,1);return a+.48f;
    case 'M':{float w=.68f,h=g?T:t*1.25f;stem(a-l+h/2,h,0,1,3,1);stem(a+w,T,0,1,3,2);float x0=a-l+T*.5f,x1=a+w-T*.25f,m=(x0+x1)*.5f;diag(m,.04f,x0,1,T);diag(m,.04f,x1,1,g?T:t*1.2f);return a+w+l+so;}
    case 'N':{float h=g?T:t*1.25f,w=.52f;stem(a-l+h/2,h,0,1,3,1);stem(a+w,h,0,1,0,3);q(a+w-h*.4f-T*.7f,0,a+w+h*.5f,0,a-l+T*1.15f,1,a-l,1);return a+w+h/2+so;}
    case 'O':case '0':{float w=c=='O'?.385f:.30f;bowl(w,.5f,w,.51f,0,360);return w*2;}
    case 'P':stem(a,T,0,1,3,1);r(a,a+.24f,1-t,1);r(a,a+.24f,.43f,.43f+t);bowl(a+.22f,.715f,.31f,.285f,-90,90);return a+.53f;
    case 'Q':bowl(.385f,.5f,.385f,.51f,0,360);q(.42f,.24f,.70f,-.10f,.82f,-.02f,.56f,.28f);return .80f;
    case 'R':stem(a,T,0,1,3,1);r(a,a+.24f,1-t,1);r(a,a+.26f,.46f,.46f+t);bowl(a+.22f,.73f,.30f,.27f,-90,90);diag(a+.47f,0,a+.24f,.50f,T*1.08f);serif(a+.47f,0,T*1.08f,1,2);return a+.47f+l+so;
    case 'S':ess(0,.62f);if(!g){r(.545f,.605f,.68f,.98f);r(.015f,.075f,.02f,.32f);}return .62f;
    case 'T':{float w=.68f;stem(w/2,T,0,1,3,0);r(0,w,1-t,1);tip(w,1-t*.5f,-1);if(!g){if(hand==EGYPT)r(0,.07f,1-.27f,1);else q(0,.73f,.02f,.73f,.12f,.96f,0,.96f);}return w;}
    case 'U':{float h=g?T:t*1.3f;float x1=a+.48f;stem(a,T,.32f,1,0,3);stem(x1,h,.32f,1,0,3);float cx=(a-l+x1+h/2)*.5f,rx=(x1+h/2-a+l)*.5f;bowl(cx,.325f,rx,.335f,180,270);bowl(cx,.325f,rx,.335f,270,360,h);return x1+h/2+so;}
    case 'V':{float w=.72f,m=so+w*.5f;diag(m-.02f,0,so+.07f,1,T*1.1f);diag(m,0,so+w-.05f,1,g?T:t*1.3f);serif(so+.07f,1,T*1.1f,-1);serif(so+w-.05f,1,t*1.3f,-1);return w+so*2;}
    case 'W':{float u=.40f,x=so+.07f,h=g?T:t*1.3f;for(int k=0;k<2;k++){diag(x+u*.52f,0,x+k*.0f,1,T*1.02f);diag(x+u*.55f,0,x+u,1,h);if(!k||1)serif(x,1,T,-1,k?2:3);x+=u;}serif(x,1,h,-1);return x+.05f+so;}
    case 'X':{float w=.66f;diag(so+w-.09f,0,so+.09f,1,T*1.15f);diag(so+.05f,0,so+w-.05f,1,g?T:t*1.3f);serif(so+.09f,1,T*1.15f,-1);serif(so+w-.09f,0,T*1.15f,1);serif(so+.05f,0,t*1.3f,1);serif(so+w-.05f,1,t*1.3f,-1);return w+so*2;}
    case 'Y':{float w=.70f,m=so+w/2;stem(m,T,0,.45f,3,0);diag(m,.42f,so+.08f,1,T*1.05f);diag(m+T*.18f,.42f,so+w-.05f,1,g?T:t*1.4f);serif(so+.08f,1,T*1.05f,-1);serif(so+w-.05f,1,t*1.4f,-1);return w+so*2;}
    case 'Z':{float w=.60f;r(0,w,1-t,1);r(0,w,0,t);diag(T*.62f,t*.6f,w-T*.62f,1-t*.6f,T*1.2f);tip(w,t*.5f,1);if(!g)r(0,.07f,1-.26f,1);return w;}
    case '1':stem(.22f,T,0,1,3,0);q(.02f,.78f,.02f,.70f,.22f,.86f,.22f,1);return .22f+l+so;
    case '2':bowl(.28f,.70f,.27f,.31f,-8,165);q(.02f,t*.8f,.02f+T*1.2f,t*.8f,.55f,.66f,.55f-T,.66f);r(0,.56f,0,g?t:t*1.5f);tip(.56f,t,1,.2f);return .57f;
    case '3':bowl(.25f,.745f,.25f,.265f,-90,150);bowl(.26f,.26f,.29f,.27f,-150,90);return .56f;
    case '4':r(.36f-l,.36f+l,0,1);q(0,.26f,t*1.4f,.26f,.36f,.86f,.36f,1);r(0,.56f,.24f,.24f+t);serif(.36f,0,T,1);return .57f;
    case '5':r(.05f,.50f,1-t*1.5f,1);r(.05f,.05f+t,.50f,1);bowl(.24f,.31f,.30f,.32f,-150,110);return .55f;
    case '6':bowl(.29f,.5f,.29f,.51f,62,270);bowl(.29f,.31f,.29f,.32f,-90,270);return .58f;
    case '7':r(0,.54f,1-t*1.5f,1);diag(.22f,0,.54f-T*.5f,1-t,T);if(!g)r(0,.06f,.74f,1);return .54f;
    case '8':bowl(.28f,.745f,.245f,.265f,0,360);bowl(.28f,.265f,.28f,.275f,0,360);return .56f;
    case '9':bowl(.29f,.5f,.29f,.51f,-118,90);bowl(.29f,.69f,.29f,.32f,-90,270);return .58f;
    case '.':r(0,T,0,T*.9f);return T;
    case ',':q(0,T*.9f,0,0,T*.35f,-.14f,T,T*.9f);return T;
    case '\'':q(T*.2f,.70f,T*.5f,.70f,T,1,0,1);return T;
    case '-':r(0,.28f,.42f,.42f+t);return .28f;
    case '&':bowl(.30f,.77f,.19f,.24f,0,360,T*.75f);bowl(.29f,.27f,.29f,.28f,75,340);q(.13f,.66f,.60f,0,.76f,0,.33f,.60f);return .76f;
    case ' ':return .30f;}
    return .4f;}
  void blob2(float x,float y){r(x-T*.55f,x+T*.55f,y-T*.4f,y+T*.5f);}
  float line(const char*s,float gap=.11f){float x0=X;for(int i=0;s[i];i++){X+=glyph(s[i]);if(s[i+1])X+=gap;}return X-x0;}
  float measure(const char*s,float gap=.11f){bool d=draw;float x=X;draw=false;X=0;float w=line(s,gap);draw=d;X=x;return w;}};
// a line of lettering centred on cx, its foot at y, standing d proud of the wall at z. Wider than fit: the letters are condensed, as a sign painter would
inline float sign(const char*s,float cx,float y,float z,float h,float fit,Col c,Hand hand=EGYPT,float d=0,Mat m=PAINTWOOD){Paint p(c,m);float k=1,x0=0;auto f=[&](float x,float v,int e){return V3{x0+x*h*k,y+v*h,z+(e?max_(d,.012f):0.f)};};
  {Pen<decltype(f)> t(f,hand,false,2);float w=t.measure(s)*h;if(w>fit)k=fit/w;x0=cx-w*k*.5f;}Pen<decltype(f)> t(f,hand,d>=.04f,h>1.2f?6:h>.55f?4:h>.3f?3:2);t.line(s);return t.X*h*k;}
// the old call: same place, height and greatest width as before
inline void letters(const char*t,float cx,float y,float z,float h,Col c,float d=.06f){sign(t,cx,y,z,h,h*.857f*slen(t),c,EGYPT,h>.42f?d:min_(d,.03f));}
// lettering round a drum of radius r about the local origin; the middle of the line faces local angle a (0 is +x)
inline void signRound(const char*s,float r,float a,float y,float h,float k,float gap,Col c,Hand hand,Mat m=PAINTWOOD){Paint p(c,m);auto f=[&](float x,float v,int e){return V3{x*h*k,y+v*h,e?.02f:0.f};};float w;{Pen<decltype(f)> t(f,hand,false,2);w=t.measure(s,gap)*h*k;}float x=-w*.5f;
  for(int i=0;s[i];i++){char o[2]={s[i],0};Pen<decltype(f)> t(f,hand,false,5);float g=t.measure(o)*h*k,b=a-(x+g*.5f)/r;Place q(sub(fr,r*pfCos(b),0,r*pfSin(b),b-PI/2));Place u(sub(fr,-g*.5f,0,.02f));t.line(o);x+=g+gap*h*k;}}
