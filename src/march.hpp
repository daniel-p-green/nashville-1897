// "Two marches for an empty bandstand": written for this model in 2026 by Claude, in the general manner of an 1890s parade-ground march. Not a period piece and not taken from one.
// Included inside namespace snd. The sources name the bands engaged but give no way to know what a given afternoon sounded like, so all of this is INFER.
// A tune is sections of 16 bars, written in C. notes: letter, sharp # or flat &, a comma for the octave below or ' above, then the length in sixteenths; r rests. chords: one or two a bar.
struct Strain{const char*tune,*chords;int flat;}; // flat = 1 for the singing middle section, a fourth higher
inline const Strain STRAIN[]={
 {"c3e1g2e2|a2g2e4|f3d1b,2d2|g4g,2r2|d3f1a2f2|g2f2d4|e3d1c#2d2|e4r4|c3e1g2e2|c'2b&2g4|a3f1c2f2|a4a2r2|a2g#1a1c'2a2|g2f#1g1a2e2|d2e1f1g2b,2|c4c2r2","C|C|G7|G7|G7|G7|C|C|C|C7|F|F|F D7|C A7|G7|C",0},
 {"g,2b,2d2f2|a4g4|e2g1e1c2e2|g4r4|f#2a1f#1d2f#2|c'4a4|b2a1b1g2d2|g4f4|e3f1e2c2|g4b&4|a3b&1a2f2|a&4f4|g2e1g1c'2g2|a2g1e1c#4|d2f#2g2b,2|c4r4","G7|G7|C|C|D7|D7|G|G7|C|C7|F|Fm|C|A7|D7 G7|C",0},
 {"e6f2|e4c4|d6e2|d4b,4|f6g2|f4d4|e8|g,4c2d2|e6f2|g4b&4|a6g2|f4a4|g4f#2g2|e4c#4|d4b,4|c6r2","C|C|G7|G7|G7|G7|C|C|C|C7|F|F|C|A7|G7|C",1},
 {"g,4g,2c4e2|g4e2c4e2|a4a2g4f2|e6g,6|b,4d2f4d2|e4g2c'4g2|f#4a2d'4c'2|b6g6|g,4g,2c4e2|g4e2b&4g2|a4c'2a4f2|a&6f6|g4e2c4e2|a4g2e4c#2|d4e2f4b,2|c6r6","C|C|F|C|G7|C|D7|G7|C|C7|F|Fm|C|A7|G7|C",0},
 {"d2d2d2g4f2|e4g2e6|d2d2d2b4a2|g10r2|b&4a2g4e2|a4g2f4c2|f#4g2a4d2|g6r6|e4a2c'4a2|b4g#2e6|f4a2c'4a2|g4e2c6|a2a2a2a4f2|g4e2c'4g2|f4e2d4b,2|c6r6","G7|C|G7|C|C7|F|D7|G7|Am|E7|F|C|F|C|G7|C",0}};
// the order things are played in: strain, and how it is scored (0 cornets, 1 with high clarinets, 2 quiet and low, 3 everyone)
struct Turn{int strain,score;}; inline const Turn FORM[2][8]={{{0,0},{0,1},{1,0},{1,3},{2,2},{2,1},{0,1},{0,3}},{{3,0},{3,1},{4,2},{4,3},{2,2},{3,1},{4,1},{3,3}}};
enum{CORNET,REED,HORN,LOWBRASS,TUBA,SNARE,DRUM,CYMBAL};
struct Player{int kind;float ph,ph2,d,dur,t,amp,l1,l2,c,vib;}; struct Cue{float at;int kind;float hz,dur,amp;};
struct March{float sr;Ns r;int tune,turn,bar;float key,beat,left,rest;Player p[30];Cue q[96];int nq;float pos;int low,horn[3];}; inline March M_;
inline void cue(float at,int kind,float midi,float dur,float amp){March&m=M_;if(m.nq<96)m.q[m.nq++]={max_(0.f,at+m.r.r(-.008f,.012f)),kind,440*ex2((midi-69)/12),dur,amp*m.r.r(.86f,1.1f)};}
inline int chordAt(const char*s,int bar,int half,int*tone){ // up to four tones, as semitones above C; tone[0] is the root
  while(bar&&*s)if(*s++=='|')bar--;const char*b=s;while(*b&&*b!='|'&&*b!=' ')b++;if(half&&*b==' ')s=b+1;constexpr int L[7]={9,11,0,2,4,5,7};int root=L[*s-'A'];s++;bool mi=*s=='m';if(mi)s++;bool sev=*s=='7';tone[0]=root;tone[1]=root+(mi?3:4);tone[2]=root+7;tone[3]=root+10;return sev?4:3;}
inline int nearTone(const int*t,int n,int from,int lo,int hi){int best=from,bd=99;for(int k=0;k<n;k++)for(int o=0;o<9;o++){int m=t[k]%12+o*12;if(m<lo||m>hi)continue;int d=m>from?m-from:from-m;if(d<bd){bd=d;best=m;}}return best;}
inline void marchOpen(float sr,u32 seed){M_={};M_.sr=sr;M_.r.s=hash(seed)|1;M_.tune=(int)(seed&1);M_.turn=(int)(M_.r.f()*3);M_.bar=0;M_.key=(float)(int)M_.r.r(-3,1.99f);M_.beat=M_.r.r(.49f,.525f);M_.low=48;M_.horn[0]=55;M_.horn[1]=60;M_.horn[2]=64;}
inline void marchBar(){March&m=M_;Ns&r=m.r;m.nq=0;if(m.turn>=8){m.rest=r.r(48,85);m.left=m.rest;m.turn=0;m.bar=0;m.tune^=1;m.key=(float)(int)r.r(-4,1.99f);m.beat=r.r(.485f,.53f);return;} // a rest, then the other tune in another key at another pace
  const Turn&w=FORM[m.tune][m.turn];const Strain&s=STRAIN[w.strain];int len16=m.tune&&!s.flat?12:8;float u=m.beat*2/len16,key=m.key+(s.flat?5:0);
  const char*q=s.tune;for(int k=m.bar;k&&*q;)if(*q++=='|')k--;float at=0;bool soft=w.score==2;
  while(*q&&*q!='|'){char c=*q++;constexpr int L[7]={9,11,0,2,4,5,7};int n=c=='r'?-1:72+L[c-'a'];for(;;){if(*q=='#'){n++;q++;}else if(*q=='&'){n--;q++;}else if(*q==','){n-=12;q++;}else if(*q=='\''){n+=12;q++;}else break;}int d=0;while(*q>='0'&&*q<='9')d=d*10+*q++-'0';if(c!='r'){float dur=d*u*(s.flat?.96f:d>2?.86f:.74f),a=(at==0?1.f:.86f)*(soft?.62f:1);
      if(!soft)for(int k=0;k<2;k++)cue(at*u+k*r.r(.002f,.016f),CORNET,n+key+r.r(-.06f,.06f)-(s.flat?12:0),dur,.30f*a);else for(int k=0;k<2;k++)cue(at*u+k*.01f,LOWBRASS,n+key-12+r.r(-.05f,.05f),dur,.27f*a);
      if(w.score&1)for(int k=0;k<2;k++)cue(at*u+r.r(0,.014f),REED,n+key+(s.flat?0:12)+r.r(-.07f,.07f),dur*.95f,.115f*a);if(w.score==3&&!s.flat)cue(at*u+.006f,LOWBRASS,n+key-12,dur,.17f*a);}at+=d;}
  int tone[4];for(int h=0;h<2;h++){int nt=chordAt(s.chords,m.bar,h,tone);float b=h*m.beat;int root=tone[0]%12+36;if(root>43)root-=12;int bass=h&&nt?(root+7>45?root-5:root+7):root;{int t2[4];chordAt(s.chords,m.bar,0,t2);if(h&&t2[0]!=tone[0])bass=root;}
    cue(b,TUBA,bass+key,m.beat*.62f,.40f);float off=len16==12?m.beat*2/3:m.beat*.5f;for(int k=0;k<3;k++){m.horn[k]=nearTone(tone+(k%nt),1,m.horn[k],52+k*2,68);cue(b+off,HORN,m.horn[k]+key,m.beat*.26f,.105f*(soft?.8f:1));}
    if(!h||tone[0]!=m.pos){int g=nt==4&&(m.bar&1)?3:1;m.low=nearTone(tone+g,1,m.low,46,60);cue(b,LOWBRASS,m.low+key,m.beat*(h?.9f:1.8f),.15f*(soft?.5f:1));m.pos=(float)tone[0];}
    cue(b,DRUM,40,.3f,h?.30f:.40f);if(!soft)cue(b,CYMBAL,60,.3f,h?.05f:.075f);
    float x=len16==12?m.beat/3:m.beat*.25f;int N=len16==12?3:4;for(int k=0;k<N;k++)if(k==0||k==N-1||(k==2&&N==4)||r.f()<.25f)cue(b+k*x,SNARE,60,.1f,(k==0?.10f:.065f)*(soft?.6f:1));if(m.bar%8==7&&h)for(int k=0;k<6;k++)cue(b+m.beat*(.3f+k*.11f),SNARE,60,.06f,.05f+.012f*k);}
  if(m.turn==0&&m.bar==0)cue(0,CYMBAL,60,.7f,.11f);m.left=m.beat*2;if(++m.bar>=16){m.bar=0;m.turn++;}}
inline void march(float*o,int n){March&m=M_;Ns&r=m.r;float sr=m.sr;for(int i0=0;i0<n;i0+=32){int e=min_(n,i0+32);float dt=(e-i0)/sr;if(m.left<=0)marchBar();
    for(int k=0;k<m.nq;k++){Cue&c=m.q[k];if((c.at-=dt)>0)continue;Player*b=&m.p[0];for(auto&p:m.p){if(p.amp==0){b=&p;break;}if(p.t/p.dur>b->t/b->dur)b=&p;}*b={c.kind,r.f(),0,c.hz/sr,max_(c.dur,.03f),0,c.amp,0,0,.1f,r.r(4.7f,5.9f)};c=m.q[--m.nq];k--;}
    m.left-=dt;for(int i=i0;i<e;i++)o[i]=0;
    for(auto&p:m.p){if(p.amp==0)continue;int k=p.kind;float t0=p.t,rel=k<=TUBA?.055f:.0f;if(t0>p.dur+(k<=TUBA?.22f:1.1f)){p.amp=0;continue;}
      if(k<=TUBA){auto env=[&](float t){float a=k==REED?.03f:k==TUBA?.028f:.022f;float x=t<a?t/a:1-.22f*(1-pfExpN((t-a)/.12f));return t>p.dur?x*pfExpN((t-p.dur)/rel):x;};float a=env(t0),b=env(t0+dt),da=(b-a)/(e-i0);constexpr float BR[5]={5.2f,5.5f,3.4f,4.2f,2.6f};float hz=p.d*sr,cut=min_(hz*(1+BR[k]*a*a),sr*.3f),c=1-ex2(-9.0647f*cut/sr);float d=p.d*(1+(k<=REED&&t0>.18f?.0032f*sn(t0*p.vib):0)-.012f*pfExpN(t0/.012f));
        for(int i=i0;i<e;i++){p.ph+=d;if(p.ph>=1)p.ph-=1;auto blep=[&](float h){return h<d?-(1-h/d)*(1-h/d):h>1-d?((h-1)/d+1)*((h-1)/d+1):0.f;};float x;if(k==REED){float h=p.ph+.5f;if(h>=1)h-=1;x=(p.ph<.5f?.62f:-.62f)-blep(h)*.62f+blep(p.ph)*.62f;}else x=(2*p.ph-1-blep(p.ph))*.8f;p.l1+=(x-p.l1)*c;p.l2+=(p.l1-p.l2)*c;o[i]+=p.l2*a*p.amp;a+=da;}}
      else if(k==DRUM){float a=p.amp*pfExpN(t0/.13f),k2=decay(.13f,sr),d=(46+34*pfExpN(t0/.03f))/sr;for(int i=i0;i<e;i++){p.ph2+=d;o[i]+=sn(p.ph2)*a*min_(1.f,(t0+(i-i0)/sr)*400);a*=k2;}}
      else{float tau=k==SNARE?.045f:p.dur*.55f,a=p.amp*pfExpN(t0/tau),k2=decay(tau,sr),c=k==SNARE?.30f:.62f;for(int i=i0;i<e;i++){float x=r.w();p.l1+=(x-p.l1)*c;float s=(x-p.l1)*1.3f;if(k==SNARE){p.ph2+=188/sr;s+=sn(p.ph2)*.5f;}o[i]+=s*a*min_(1.f,(t0+(i-i0)/sr)*900);a*=k2;}}
      p.t+=dt;}
    for(int i=i0;i<e;i++)o[i]*=.42f;}}
