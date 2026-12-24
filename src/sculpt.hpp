// Sculpture in the round. Tubes and blobs are pressed together like clay into one continuous surface, folds are cut
// into the drapery, and the result is meshed once and stamped wherever it repeats. Jointed bodies keep human
// proportions whatever the pose: hands and feet are placed, elbows and knees are solved.
#pragma once
#include "geo.hpp"
struct Clay{V3 a,b;float r0,r1,k,fold,n,flat;V3 w,e1,e2;u8 cap,cut;float inv;};
inline Clay gClay[160]; inline int nClay=0;
constexpr int CLAYN=1100000,CLAYV=150000; inline float gField[CLAYN]; inline int gNet[CLAYN];
inline float smin(float a,float b,float k){float h=max_(k-abs_(a-b),0.f)/k;return min_(a,b)-h*h*k*.25f;}
// a tapering tube. fold/n: depth and number of folds round it; flat+w: squashed along w; cap: cut square at b, for hems
inline Clay& clay(V3 a,V3 b,float r0,float r1,float k,float fold=0,float n=0,float flat=1,V3 w={0,0,1},bool cap=false){
  Clay&c=gClay[nClay<159?nClay++:159];V3 d=b-a;if(dot(d,d)<1e-8f){b.y+=1e-3f;d=b-a;}V3 ax=norm(d),e1=norm(cross(ax,abs_(ax.z)<.9f?V3{0,0,1}:V3{1,0,0}));
  c={a,b,r0,r1,k,fold,n,flat,w,e1,cross(ax,e1),(u8)cap,0,1/dot(d,d)};return c;}
inline void dent(V3 a,V3 b,float r0,float r1,float k){clay(a,b,r0,r1,k).cut=1;} // pressed in rather than built up; order matters
// which pieces of clay can matter to one small block of the grid; the rest leave the surface exactly as it was
constexpr int POOL=900000,BLOCKS=16000; inline u8 gPool[POOL]; inline int gFrom[BLOCKS],nPool=0; inline u8 gMany[BLOCKS]; inline const u8*gNear=nullptr; inline int nNear=0;
inline float clayAt(V3 p){float d=1e9f;const int N=gNear?nNear:nClay;for(int n=0;n<N;n++){const int i=gNear?gNear[n]:n;const Clay&c=gClay[i];V3 ba=c.b-c.a,pa=p-c.a;float s=dot(pa,ba)*c.inv,t=clamp(s,0,1);V3 q=pa-ba*t;
    if(c.flat!=1)q=q+c.w*(dot(q,c.w)*(1/c.flat-1));float r=mix(c.r0,c.r1,t),l=len(q)-r;
    if(c.fold>0&&(l-c.fold*1.06f)*(c.flat<1?.5f+.5f*c.flat:1)<d+c.k){float a=pfAtan2(dot(q,c.e2),dot(q,c.e1)),f=pfSin(a*c.n*.5f+1.1f*pfSin(a*2.3f+t*2.1f+c.a.x*9)+.5f*pfSin(t*5+a*5));l-=c.fold*(.35f+.65f*t)*(1.05f-1.7f*abs_(f)*abs_(f));}
    if(c.cap)l=max_(l,(s-1)/sqrt_(c.inv));if(c.flat<1)l*=.5f+.5f*c.flat;
    d=!n?l:c.cut?-smin(-d,l,c.k):smin(d,l,c.k);}
  return d;}
// Thin the mesh where it is smooth: a vertex slides onto its neighbour when the surface barely moves and the shading barely turns.
constexpr int THV=60000,THT=120000; inline double gQ[THV][10]; inline int gHead[THV+1],gList[THT*3]; inline u8 gHold[THV];
inline void thin(int v0,int i0,float tol,float turn){int n=nV-v0,m=(nI-i0)/3;if(n>THV||m>THT||!m)return;u32*I=gI+i0;auto P=[&](u32 v){float*p=gV[v].p;return V3{p[0],p[1],p[2]};};V3 o=P((u32)v0);
  auto nd=[&](u32 a,u32 b){int8_t*p=gV[a].n,*q=gV[b].n;return (p[0]*q[0]+p[1]*q[1]+p[2]*q[2])/16129.f;};
  for(int i=0;i<n;i++)for(double&q:gQ[i])q=0;for(int t=0;t<m;t++){V3 a=P(I[t*3])-o,b=P(I[t*3+1])-o,c=P(I[t*3+2])-o,k=cross(b-a,c-a);float l=len(k);if(l<1e-12f)continue;k=k*(1/l);double x=k.x,y=k.y,z=k.z,d=-(x*a.x+y*a.y+z*a.z),e[10]={x*x,x*y,x*z,x*d,y*y,y*z,y*d,z*z,z*d,d*d};for(int j=0;j<3;j++)for(int q=0;q<10;q++)gQ[I[t*3+j]-v0][q]+=e[q];}
  for(int pass=0;pass<10;pass++){double lim=(double)tol*tol*(pass+1)*.12;for(int i=0;i<=n;i++)gHead[i]=0;for(int i=0;i<m*3;i++)gHead[I[i]-v0+1]++;for(int i=0;i<n;i++)gHead[i+1]+=gHead[i];static int at_[THV];for(int i=0;i<n;i++){at_[i]=gHead[i];gHold[i]=0;}for(int i=0;i<m*3;i++)gList[at_[I[i]-v0]++]=i/3;
    int cuts=0;for(int t=0;t<m;t++)for(int j=0;j<3;j++){u32 u=I[t*3+j],v=I[t*3+(j+1)%3];if(u==v||gHold[u-v0]||gHold[v-v0])continue;for(int w=0;w<2;w++){if(w){u32 k=u;u=v;v=k;}
          if(nd(u,v)<turn)continue;V3 p=P(v)-o;double x=p.x,y=p.y,z=p.z,er=0;{const double*a=gQ[u-v0],*b=gQ[v-v0];double q[10];for(int k=0;k<10;k++)q[k]=a[k]+b[k];er=q[0]*x*x+2*q[1]*x*y+2*q[2]*x*z+2*q[3]*x+q[4]*y*y+2*q[5]*y*z+2*q[6]*y+q[7]*z*z+2*q[8]*z+q[9];}if(er>lim)continue;
          bool ok=true;int shared=0,ring=0;for(int k=gHead[u-v0];k<gHead[u-v0+1]&&ok;k++){u32*q=I+gList[k]*3;ring++;if(q[0]==v||q[1]==v||q[2]==v){shared++;continue;}V3 a=P(q[0]),b=P(q[1]),c=P(q[2]),n0=cross(b-a,c-a);(q[0]==u?a:q[1]==u?b:c)=P(v);V3 e1=b-a,e2=c-a,e3=c-b,n1=cross(e1,e2);float l=len(n1),L=max_(dot(e1,e1),max_(dot(e2,e2),dot(e3,e3)));if(l<L*.12f||dot(n0,n1)<.6f*l*len(n0))ok=false;}
          if(!ok||shared!=2)continue;
          // a closed fan has as many triangles as neighbours; count the neighbours u and v have in common
          int common=0;for(int k=gHead[u-v0];k<gHead[u-v0+1];k++)for(int c=0;c<3;c++){u32 a=I[gList[k]*3+c];if(a==u||a==v)continue;bool nb=false;for(int g=gHead[v-v0];g<gHead[v-v0+1]&&!nb;g++){u32*q=I+gList[g]*3;nb=q[0]==a||q[1]==a||q[2]==a;}common+=nb;}
          // each neighbour of a closed fan is met twice, so two shared neighbours count four
          if(common!=4)continue;bool open=false;for(int k=gHead[u-v0];k<gHead[u-v0+1]&&!open;k++)for(int c=0;c<3;c++){u32 a=I[gList[k]*3+c];if(a==u)continue;int met=0;for(int g=gHead[u-v0];g<gHead[u-v0+1];g++){u32*q=I+gList[g]*3;met+=q[0]==a||q[1]==a||q[2]==a;}if(met!=2)open=true;}if(open)continue;
          for(int k=gHead[u-v0];k<gHead[u-v0+1];k++){u32*q=I+gList[k]*3;for(int c=0;c<3;c++)gHold[q[c]-v0]=1;}for(int k=gHead[v-v0];k<gHead[v-v0+1];k++){u32*q=I+gList[k]*3;for(int c=0;c<3;c++)gHold[q[c]-v0]=1;}
          for(int k=gHead[u-v0];k<gHead[u-v0+1];k++){u32*q=I+gList[k]*3;for(int c=0;c<3;c++)if(q[c]==u)q[c]=v;}for(int k=0;k<10;k++)gQ[v-v0][k]+=gQ[u-v0][k];cuts++;break;}}
    int k=0;for(int t=0;t<m;t++){u32 a=I[t*3],b=I[t*3+1],c=I[t*3+2];if(a==b||b==c||a==c)continue;I[k*3]=a;I[k*3+1]=b;I[k*3+2]=c;k++;}m=k;nI=i0+m*3;if(!cuts&&pass>3)break;}}
struct Cast{int v0,v1,i0,i1;Frame f;};
// naive surface nets over the clay's own bounds. back: faces turned further than this toward the wall are never seen
inline Cast cast(float h,float back=-.8f,float zmin=-1e9f,float ymin=-1e9f,float tol=.30f,float turn=.70f){Cast out{nV,nV,nI,nI,fr};V3 lo{1e9f,1e9f,1e9f},hi{-1e9f,-1e9f,-1e9f};
  for(int i=0;i<nClay;i++)for(int e=0;e<2;e++){const Clay&c=gClay[i];if(c.cut)continue;V3 p=e?c.b:c.a;float r=(e?c.r1:c.r0)+c.fold+c.k*.3f+h*1.5f;lo={min_(lo.x,p.x-r),min_(lo.y,p.y-r),min_(lo.z,p.z-r)};hi={max_(hi.x,p.x+r),max_(hi.y,p.y+r),max_(hi.z,p.z+r)};}
  lo.z=max_(lo.z,zmin);lo.y=max_(lo.y,ymin-h*2);int nx=(int)((hi.x-lo.x)/h)+2,ny=(int)((hi.y-lo.y)/h)+2,nz=(int)((hi.z-lo.z)/h)+2;if((long)nx*ny*nz>CLAYN){gOverflow=true;return out;}
  auto id=[&](int i,int j,int k){return (k*ny+j)*nx+i;};auto at_=[&](int i,int j,int k){return V3{lo.x+i*h,lo.y+j*h,lo.z+k*h};};constexpr int B=4;
  const int bx=(nx+B-1)/B,by=(ny+B-1)/B,bz=(nz+B-1)/B;const bool sort=bx*by*bz<=BLOCKS;nPool=0;float km=0;for(int i=0;i<nClay;i++)km=max_(km,gClay[i].k);
  auto use=[&](int i,int j,int k){if(!sort)return;int b=((k/B)*by+j/B)*bx+i/B;gNear=gPool+gFrom[b];nNear=gMany[b];};
  for(int K=0;K<nz;K+=B)for(int J=0;J<ny;J+=B)for(int I=0;I<nx;I+=B){V3 m=at_(I,J,K)+V3{1.5f*h,1.5f*h,1.5f*h};gNear=nullptr;float c=clayAt(m);bool far=abs_(c)>h*7.5f;
    if(sort){const float R=5.2f*h,top=c+1.2f*R+km;int b=((K/B)*by+J/B)*bx+I/B;gFrom[b]=nPool;int cnt=0;if(nPool+nClay>POOL){gOverflow=true;return out;}
      for(int i=0;i<nClay;i++){const Clay&q=gClay[i];V3 ba=q.b-q.a,pa=m-q.a;float t=clamp(dot(pa,ba)*q.inv,0,1),l=len(pa-ba*t)-R-max_(q.r0,q.r1)-q.fold*1.1f;if(l>0&&q.flat<1)l*=.5f+.5f*q.flat;if(i==0||l<=top){gPool[nPool++]=(u8)i;cnt++;}}gMany[b]=(u8)cnt;use(I,J,K);}
    for(int u=0;u<8;u++){int i0=I+(u&1)*2,j0=J+(u>>1&1)*2,k0=K+(u>>2)*2;if(i0>=nx||j0>=ny||k0>=nz)continue;float e=c;bool out_=far;if(!far){e=clayAt(at_(i0,j0,k0)+V3{.5f*h,.5f*h,.5f*h});out_=abs_(e)>h*4.2f;} // well clear of the surface only the sign matters
      for(int k=k0;k<min_(k0+2,nz);k++)for(int j=j0;j<min_(j0+2,ny);j++)for(int i=i0;i<min_(i0+2,nx);i++)gField[id(i,j,k)]=out_?e:clayAt(at_(i,j,k));}}
  for(int k=0;k+1<nz;k++)for(int j=0;j+1<ny;j++)for(int i=0;i+1<nx;i++){int g=id(i,j,k);gNet[g]=-1;float v[8];int neg=0;for(int c=0;c<8;c++){v[c]=gField[id(i+(c&1),j+(c>>1&1),k+(c>>2))];neg+=v[c]<0;}if(neg==0||neg==8)continue;
    use(i,j,k);V3 s{0,0,0};int n=0;for(int a=0;a<8;a++)for(int b=0;b<3;b++){int c=a|(1<<b);if(c==a||(v[a]<0)==(v[c]<0))continue;float t=v[a]/(v[a]-v[c]);V3 p{(float)(a&1),(float)(a>>1&1),(float)(a>>2)};if(b==0)p.x=t;else if(b==1)p.y=t;else p.z=t;s=s+p;n++;}
    V3 p=at_(i,j,k)+s*(h/n);float e=h*.45f;auto grad=[&](V3 q){float a=clayAt({q.x+e,q.y-e,q.z-e}),b=clayAt({q.x-e,q.y-e,q.z+e}),c=clayAt({q.x-e,q.y+e,q.z-e}),d=clayAt({q.x+e,q.y+e,q.z+e});return norm(V3{a-b-c+d,-a-b+c+d,-a+b-c+d});};
    V3 q=grad(p);p=p-q*clamp(clayAt(p),-h*.5f,h*.5f);if(p.z<lo.z)p.z=lo.z;gNet[g]=(int)vert(p,q,p.x+p.z*.7f,p.y);}
  gNear=nullptr;
  auto face=[&](int a,int b,int c,int d){if(a<0||b<0||c<0||d<0)return;auto z=[&](int v){return (-gV[v].n[0]*fr.s+gV[v].n[2]*fr.c)/127.f;};if(z(a)<back&&z(b)<back&&z(c)<back&&z(d)<back)return;tri((u32)a,(u32)b,(u32)c);tri((u32)a,(u32)c,(u32)d);};
  for(int k=1;k+1<nz;k++)for(int j=1;j+1<ny;j++)for(int i=1;i+1<nx;i++){bool o=gField[id(i,j,k)]<0;
    if(o!=(gField[id(i+1,j,k)]<0))face(gNet[id(i,j-1,k-1)],gNet[id(i,j,k-1)],gNet[id(i,j,k)],gNet[id(i,j-1,k)]);
    if(o!=(gField[id(i,j+1,k)]<0))face(gNet[id(i-1,j,k-1)],gNet[id(i,j,k-1)],gNet[id(i,j,k)],gNet[id(i-1,j,k)]);
    if(o!=(gField[id(i,j,k+1)]<0))face(gNet[id(i-1,j-1,k)],gNet[id(i,j-1,k)],gNet[id(i,j,k)],gNet[id(i-1,j,k)]);}
  thin(out.v0,out.i0,h*tol,turn);
  // drop the vertices no face uses
  int n=nV-out.v0;if(n<CLAYN){for(int i=0;i<n;i++)gNet[i]=-1;for(int i=out.i0;i<nI;i++)gNet[gI[i]-out.v0]=0;int w=out.v0;for(int i=0;i<n;i++)if(gNet[i]==0){gNet[i]=w;gV[w++]=gV[out.v0+i];}for(int i=out.i0;i<nI;i++)gI[i]=(u32)gNet[gI[i]-out.v0];nV=w;}
  // thinning leaves some corners leaning away from the faces they carry, which then catch the sky edge-on; lean them back
  n=nV-out.v0;if(n<CLAYV){static V3 lean[CLAYV];for(int i=0;i<n;i++)lean[i]={0,0,0};auto N=[&](u32 v){int8_t*q=gV[v].n;return V3{q[0]/127.f,q[1]/127.f,q[2]/127.f};};auto P=[&](u32 v){float*q=gV[v].p;return V3{q[0],q[1],q[2]};};
    for(int i=out.i0;i<nI;i+=3){u32 a=gI[i],b=gI[i+1],c=gI[i+2];V3 k=cross(P(b)-P(a),P(c)-P(a));if(dot(k,N(a)+N(b)+N(c))<0)k=k*-1;for(int j=0;j<3;j++)lean[gI[i+j]-out.v0]=lean[gI[i+j]-out.v0]+k;}
    for(int i=0;i<n;i++){V3 k=lean[i];float l=len(k);if(l<1e-9f)continue;V3 q=norm(N((u32)(out.v0+i))*.35f+k*(.65f/l));int8_t*w=gV[out.v0+i].n;w[0]=(int8_t)(q.x*127);w[1]=(int8_t)(q.y*127);w[2]=(int8_t)(q.z*127);}}
  out.v1=nV;out.i1=nI;nClay=0;return out;}
// the same cast again in the current frame, mirrored if asked
inline void stamp(const Cast&c,bool flip=false){Frame g=c.f;int b=nV;if(nV+c.v1-c.v0>MAXV||nI+c.i1-c.i0>MAXI){gOverflow=true;return;}
  for(int i=c.v0;i<c.v1;i++){Vtx q=gV[i];float x=q.p[0]-g.x,z=q.p[2]-g.z,nx=q.n[0],nz=q.n[2];V3 p{x*g.c+z*g.s,q.p[1]-g.y,-x*g.s+z*g.c},n{nx*g.c+nz*g.s,(float)q.n[1],-nx*g.s+nz*g.c};if(flip){p.x=-p.x;n.x=-n.x;}p=W(p);n=Wd(n);q.p[0]=p.x;q.p[1]=p.y;q.p[2]=p.z;n=norm(n);q.n[0]=(int8_t)(n.x*127);q.n[1]=(int8_t)(n.y*127);q.n[2]=(int8_t)(n.z*127);gV[nV++]=q;}
  for(int i=c.i0;i<c.i1;i++)gI[nI++]=gI[i]-c.v0+b;}

// ---- bodies. Lengths are fractions of standing height; x to the viewer's right, z out of the wall. [0] is the limb on the viewer's left ----
struct Stance{V3 hip,neck,head,look,hand[2],foot[2],eb[2],kb[2];float turn;};
enum Dress{NUDE=0,SKIRT=1,LAP=2,TOP=4,BEARD=8,FEM=16,ROCKSEAT=32,NOLEGS=64,HELM=128,FINE=256}; // FINE: the head is cast on its own, in a finer mesh
inline V3 bend(V3 a,V3&b,float l1,float l2,V3 hint){V3 d=b-a;float L=len(d),m=(l1+l2)*.995f;if(L>m){b=a+d*(m/L);d=b-a;L=m;}if(L<1e-4f)L=1e-4f;V3 u=d*(1/L);float x=(l1*l1-l2*l2+L*L)/(2*L),y=sqrt_(max_(l1*l1-x*x,0.f));V3 h=hint-u*dot(hint,u);return a+u*x+norm(h)*y;}
inline Stance mirror(Stance p){auto m=[](V3&v){v.x=-v.x;};m(p.hip);m(p.neck);m(p.head);m(p.look);auto sw=[&](V3*v){V3 t=v[0];v[0]=v[1];v[1]=t;m(v[0]);m(v[1]);};sw(p.hand);sw(p.foot);sw(p.eb);sw(p.kb);p.turn=-p.turn;return p;}
inline void headClay(const Stance&P,V3 o,float H,int dress){bool fem=dress&FEM,fine=dress&FINE;float m=fem?.92f:1.06f;auto T=[&](V3 a,V3 b,float r0,float r1,float k,float fold=0,float n=0,float flat=1,V3 w={0,0,1}){clay(o+a*H,o+b*H,r0*H,r1*H,k*H,fold*H,n,flat,w);};auto D=[&](V3 a,V3 b,float r,float k){dent(o+a*H,o+b*H,r*H,r*H,k*H);};
  V3 up=norm(P.neck-P.hip),f=norm(P.look),r=norm(cross(V3{0,1,0},f)),u=cross(f,r),c=P.head;T(P.neck-up*.01f,c-u*.02f,.036f*m,.032f*m,.02f);T(c-f*.012f+u*.014f,c+f*.010f+u*.014f,.050f,.046f,.02f);T(c+f*.020f-u*.016f,c+f*.028f-u*.042f,.037f,.022f,.022f);
  if(fine){T(c+f*.030f-u*.052f,c+f*.040f-u*.050f,.014f,.013f,.014f);T(c+f*.040f+u*.021f-r*.028f,c+f*.040f+u*.021f+r*.028f,.011f,.011f,.012f);for(int s=-1;s<=1;s+=2)D(c+f*.062f+u*.004f+r*(s*.020f),c+f*.058f+u*.003f+r*(s*.030f),.0135f,.009f);T(c+f*.050f+u*.016f,c+f*.066f-u*.016f,.0055f,.0095f,.007f);
    for(int s=-1;s<=1;s+=2)T(c+f*.0415f+u*.004f+r*(s*.020f),c+f*.0415f+u*.004f+r*(s*.022f),.0085f,.0085f,.003f);D(c+f*.066f-u*.030f-r*.012f,c+f*.066f-u*.030f+r*.012f,.0085f,.005f);T(c+f*.046f-u*.0285f-r*.009f,c+f*.046f-u*.0285f+r*.009f,.0075f,.0075f,.004f);T(c+f*.046f-u*.037f-r*.006f,c+f*.046f-u*.037f+r*.006f,.0075f,.0075f,.005f);}
  else{T(c+f*.054f+u*.008f,c+f*.062f-u*.013f,.006f,.010f,.012f);T(c+f*.044f+u*.018f-r*.022f,c+f*.044f+u*.018f+r*.022f,.012f,.012f,.012f);}
  if(dress&HELM){T(c-f*.02f+u*.022f,c+f*.012f+u*.026f,.058f,.056f,.006f);T(c+f*.03f+u*.085f,c-f*.075f+u*.05f,.012f,.014f,.012f,0,0,.6f,r);}
  else if(!fine){T(c-f*.026f+u*.020f,c+f*.008f+u*.030f,.053f,.050f,.010f,.006f,15);if(fem)T(c-f*.062f+u*.008f,c-f*.074f-u*.004f,.027f,.024f,.012f,.004f,8);}
  else{ // hair in locks: a rolled fringe round the brow, then rows over the crown and down the nape
    T(c-f*.022f+u*.020f,c-f*.004f+u*.028f,.052f,.052f,.006f,.005f,17);for(int i=0;i<9;i++){float a=(i-4)*.40f;V3 q=c+r*(pfSin(a)*.053f)+u*(.022f+pfCos(a)*.040f)+f*.020f;V3 e=q-f*.030f+u*(.006f*pfCos(a))+r*(pfSin(a)*.004f);T(q,e,.0135f,.0155f,.004f);}
    for(int s=-1;s<=1;s+=2)for(int i=0;i<(fem?3:2);i++)T(c+r*(s*.050f)-f*(.004f+.014f*i)+u*.004f,c+r*(s*(.044f-.006f*i))-f*(.020f+.014f*i)-u*(.026f+.004f*i),.013f,.012f,.004f);
    if(fem){T(c-f*.060f+u*.010f,c-f*.074f+u*.000f,.029f,.025f,.008f,.005f,9);T(c+f*.018f+u*.058f-r*.030f,c+f*.018f+u*.058f+r*.030f,.0075f,.0075f,.004f);}}
  if(dress&BEARD){T(c+f*.028f-u*.042f,c+f*.034f-u*.072f,.028f,.013f,.010f,.005f,fine?11:9);if(fine)for(int s=-1;s<=1;s+=2)T(c+f*.018f-u*.022f+r*(s*.034f),c+f*.034f-u*.052f+r*(s*.014f),.015f,.014f,.004f);}}
inline void body(const Stance&P,V3 o,float H,int dress,u32 seed=1){bool fem=dress&FEM,top=dress&TOP;float m=fem?.92f:1.06f;auto S=[&](V3 v){return o+v*H;};
  auto T=[&](V3 a,V3 b,float r0,float r1,float k,float fold=0,float n=0,float flat=1,V3 w={0,0,1},bool cap=false)->Clay&{return clay(S(a),S(b),r0*H,r1*H,k*H,fold*H,n,flat,w,cap);};
  V3 up=norm(P.neck-P.hip),ac=norm(V3{pfCos(P.turn),0,-pfSin(P.turn)});ac=norm(ac-up*dot(ac,up));V3 fw=cross(ac,up);float cf=top?.015f:0;
  V3 waist=P.hip+(P.neck-P.hip)*.36f,chest=P.hip+(P.neck-P.hip)*.70f;float sw=.098f*m,hw=fem?.050f:.045f;
  T(chest-ac*.042f+up*.0f,chest+ac*.042f,.078f*m,.078f*m,.03f,cf,11,.80f,fw);T(waist,chest,.064f*m,.072f*m,.05f,cf,10,.82f,fw);T(P.hip,waist,.074f*(fem?1:1.f),.066f*m,.05f,cf,10,.84f,fw);
  T(P.hip-ac*hw,P.hip+ac*hw,.070f,.070f,.04f,0,0,.9f,fw);T(P.neck-ac*sw*.7f-up*.02f,P.neck+ac*sw*.7f-up*.02f,.036f,.036f,.05f);
  for(int s=-1;s<=1;s+=2)T(chest+ac*(s*.042f)+fw*(fem?.052f:.040f)+up*(fem?-.005f:.02f),chest+ac*(s*.05f)+fw*(fem?.054f:.040f)+up*(fem?-.01f:.018f),fem?.034f:.040f,fem?.034f:.040f,.025f,top?.004f:0,7,.8f,fw);
  if(!top&&!fem){T(waist+fw*.040f-up*.06f,chest+fw*.046f-up*.05f,.022f,.024f,.03f);for(int s=-1;s<=1;s+=2)T(chest+ac*(s*.018f)+fw*.046f+up*.018f,chest+ac*(s*.062f)+fw*.034f+up*.030f,.030f,.026f,.012f,0,0,.8f,fw);
    if(dress&FINE){auto D=[&](V3 a,V3 b,float r,float k){dent(S(a),S(b),r*H,r*H,k*H);};D(P.hip+fw*.076f+up*.02f,chest+fw*.088f+up*.03f,.012f,.012f);for(int s=-1;s<=1;s+=2){D(chest+fw*.080f-up*.022f+ac*(s*.012f),chest+fw*.056f-up*.036f+ac*(s*.062f),.010f,.012f);D(waist+fw*.078f+up*.010f+ac*(s*.008f),waist+fw*.070f+up*.010f+ac*(s*.034f),.007f,.008f);D(P.hip+fw*.070f+up*.004f+ac*(s*.022f),P.hip+fw*.048f+up*.052f+ac*(s*.074f),.010f,.012f);}}}
  if(dress&FINE)T(P.neck-up*.01f,P.head-norm(P.look)*.01f-up*.012f,.036f*m,.033f*m,.02f);else headClay(P,o,H,dress);
  // arms
  for(int s=0;s<2;s++){V3 sh=P.neck+ac*((s?1:-1)*sw)-up*.028f,h=P.hand[s],e=bend(sh,h,.172f,.150f,P.eb[s]);V3 d=norm(h-e);T(sh,sh,.041f*m,.041f*m,.03f,top?.004f:0,7);T(sh,e,.036f*m,.027f*m,.025f);T(e,e+(h-e)*.35f,.028f*m,.030f*m,.015f);T(e,h,.027f*m,.019f*m,.015f);T(h,h+d*.032f,.021f*m,.019f*m,.014f,0,0,.7f,norm(cross(d,V3{.3f,.2f,1})));T(h+d*.03f,h+d*.055f,.016f*m,.011f*m,.012f);
    if(top)T(sh+V3{0,.012f,0},sh+(e-sh)*.62f,.044f*m,.050f*m,.022f,.009f,8,1,{0,0,1},true);}
  // legs
  if(!(dress&NOLEGS)){V3 K[2],A[2];for(int s=0;s<2;s++){V3 h=P.hip+ac*((s?1:-1)*hw)-up*.02f,a=P.foot[s];K[s]=bend(h,a,.245f,.245f,P.kb[s]);A[s]=a;V3 kn=K[s],sd=norm(a-kn);V3 toe=norm(P.kb[s]-sd*dot(P.kb[s],sd));if(a.y<.09f)toe=norm(V3{toe.x,-.12f,toe.z});
      if(dress&LAP){T(h,kn,.080f,.066f,.03f,.010f,5);T(kn,a+V3{0,.015f,0},.064f,.080f,.03f,.022f,6,1,{0,0,1},true);}
      else if(dress&SKIRT){T(h,kn+toe*.012f,.064f,.050f,.05f,.004f,6);}
      else{T(h,kn,.063f*m,.040f*m,.034f);T(kn+toe*.008f,kn+toe*.008f+sd*.01f,.039f*m,.036f*m,.02f);T(kn+sd*.05f-toe*.012f,kn+sd*.12f-toe*.012f,.036f*m,.033f*m,.034f);T(kn,a,.034f*m,.020f*m,.030f);T(kn+sd*.045f-toe*.016f,kn+sd*.115f-toe*.012f,.039f*m,.032f*m,.03f);}
      T(a-toe*.018f-V3{0,.018f,0},a+toe*.075f-V3{0,.022f,0},.024f,.017f,.012f,0,0,.85f,{0,1,0});}
    if(dress&SKIRT){V3 b=(A[0]+A[1])*.5f;b.y=min_(A[0].y,A[1].y)-.034f;V3 g{A[1].x-A[0].x,0,A[1].z-A[0].z};float w=len(g);V3 side=w>.02f?norm(V3{-g.z,0,g.x}):fw;T(P.hip+up*.075f,b,.072f,min_(.082f+w*.62f,.21f),.018f,dress&FINE?.024f:.016f,dress&FINE?11:8,clamp(.92f-w*1.5f,.60f,.92f),side,true);if(fem&&top)T(chest-up*.03f,P.hip-up*.075f,.084f,.114f,.008f,dress&FINE?.018f:.010f,dress&FINE?13:8,.86f,fw,true);}
    if((dress&SKIRT)&&(dress&TOP)&&(dress&FINE)){V3 a=P.hip-ac*.078f+up*.035f+fw*.045f,b=P.hip+ac*.082f+up*.115f+fw*.040f;T(a,b,.024f,.020f,.010f,.006f,6);T(a-up*.02f,a-up*.20f+fw*.015f,.028f,.036f,.012f,.009f,7,1,{0,0,1},true);T(b,P.neck+ac*.070f-up*.01f+fw*.028f,.020f,.026f,.010f,.006f,6);} // the cloak, rolled across the hips and up over one shoulder
    if(dress&LAP){V3 k=(K[0]+K[1])*.5f,b=(A[0]+A[1])*.5f;T(K[0],K[1],.050f,.050f,.04f,.006f,6);T(k,b,.052f,.070f,.02f,.021f,8,1,{0,0,1},true);T((P.hip+k)*.5f,(P.hip+k)*.5f+(b-k)*.6f,.072f,.082f,.03f,.024f,6);T(P.hip-ac*.05f+up*.02f,P.hip+ac*.05f+up*.02f,.074f,.074f,.03f,.010f,6);
      if(dress&FINE){V3 a=P.hip-ac*.070f+up*.05f+fw*.04f,b=chest+ac*.020f+fw*.082f,c=P.neck+ac*.080f-up*.005f+fw*.02f;T(a,b,.034f,.026f,.014f,.008f,6);T(b,c,.026f,.030f,.014f,.008f,6);T(c,c-up*.17f-fw*.075f,.032f,.044f,.02f,.010f,6);}} // the cloak, brought up across the chest and over one shoulder
    if(dress&ROCKSEAT){V3 q=P.hip;Rng r{seed};T({q.x,q.y-.10f,q.z-.03f},{q.x-.02f,.03f,q.z-.02f},.085f,.125f,.015f,.010f,5);T({q.x+r.r(-.08f,.08f),q.y*.45f,q.z},{q.x+r.r(-.05f,.05f),.0f,q.z+.03f},.07f,.10f,.02f);}}}
// ---- stock poses, facing right where there is a side to face ----
inline Stance standing(){return{{0,.53f,0},{0,.815f,0},{.005f,.92f,.012f},{.15f,0,1},{{-.16f,.50f,.05f},{.16f,.50f,.05f}},{{-.055f,.042f,.0f},{.065f,.042f,.05f}},{{-1,0,-.5f},{1,0,-.5f}},{{-.15f,0,1},{.3f,0,1}},0};}
inline Stance seated(){return{{0,.31f,.0f},{.0f,.59f,.0f},{.03f,.695f,.012f},{1,-.05f,.8f},{{.14f,.38f,.16f},{.22f,.40f,.10f}},{{.17f,.042f,.17f},{.27f,.042f,.06f}},{{-.6f,-.5f,.3f},{.2f,-1,.0f}},{{.7f,.6f,.6f},{.8f,.6f,.1f}},.62f};}
inline Stance reclining(){return{{0,.105f,.02f},{.19f,.30f,.0f},{.235f,.405f,.01f},{1,.0f,.7f},{{.03f,.20f,.15f},{.33f,.045f,.06f}},{{-.44f,.04f,.10f},{-.40f,.045f,.0f}},{{-.3f,-.4f,.6f},{.5f,.2f,-.5f}},{{-.1f,.4f,.8f},{.1f,1,.0f}},.35f};}
inline Stance crouching(){return{{0,.20f,.0f},{.12f,.44f,.03f},{.185f,.53f,.05f},{1,-.25f,.6f},{{.10f,.20f,.17f},{.30f,.33f,.08f}},{{-.20f,.042f,.10f},{.14f,.042f,.0f}},{{-.6f,-.3f,.4f},{.0f,-1,.1f}},{{.75f,-.2f,.7f},{.8f,.7f,.1f}},.7f};}
inline Stance lunging(){return{{0,.46f,0},{.085f,.725f,.01f},{.135f,.82f,.02f},{1,-.05f,.55f},{{-.16f,.80f,.02f},{.33f,.68f,.07f}},{{-.29f,.042f,-.01f},{.20f,.042f,.07f}},{{-.6f,.6f,-.2f},{.1f,-1,.1f}},{{-.05f,.2f,1},{1,.4f,.5f}},.35f};}

// ---- animals: metres for a horse about 1.7 at the withers, facing right, hooves near y=0 ----
inline void horseFront(V3 o,float s,V3 base,V3 poll,V3 muz,float zz=1){auto T=[&](V3 a,V3 b,float r0,float r1,float k,float fold=0,float n=0,float flat=1,V3 w={0,0,1}){clay(o+a*s,o+b*s,r0*s,r1*s,k*s,fold*s,n,flat,w);};
  V3 d=norm(poll-base),f=norm(muz-poll),n=norm(cross(f,V3{0,0,1}));if(n.y<0)n=n*-1;V3 mid=(base+poll)*.5f+norm(V3{d.y,-d.x,0})*(f.x>0?.05f:-.05f);
  T(base,mid,.35f,.240f,.14f,0,0,.70f);T(mid,poll,.240f,.140f,.10f,0,0,.72f);T(poll,poll+(muz-poll)*.55f,.125f,.100f,.05f,0,0,.8f);T(poll+(muz-poll)*.16f-n*.085f,poll+(muz-poll)*.34f-n*.075f,.120f,.090f,.04f,0,0,.70f);T(poll+(muz-poll)*.5f,muz,.094f,.080f,.04f,0,0,.85f);T(muz-n*.035f,muz+f*.03f-n*.045f,.062f,.055f,.03f);dent(o+(muz+f*.075f-n*.028f-V3{0,0,.09f})*s,o+(muz+f*.0f-n*.045f+V3{0,0,.10f})*s,.014f*s,.014f*s,.02f*s);
  for(int e=-1;e<=1;e+=2){T(poll+n*.06f+V3{0,0,e*.060f*zz},poll+n*.09f+V3{0,.13f,e*.085f*zz},.056f,.032f,.02f);T(poll+(muz-poll)*.30f+n*.05f+V3{0,0,e*.075f},poll+(muz-poll)*.36f+n*.045f+V3{0,0,e*.075f},.022f,.018f,.02f);}
  V3 bk=norm(V3{-d.y,d.x,0})*(f.x>0?1.f:-1.f);for(int i=0;i<13;i++){float t=(i+.2f)/13;V3 p=t<.5f?base+(mid-base)*(t*2):mid+(poll-mid)*(t*2-1);float r=mix(.25f,.125f,t);for(int e=0;e<2;e++){V3 z{0,0,(e?.055f:-.03f)*zz};T(p+bk*(r*.70f)+z*.4f,p+bk*(r*1.05f)-d*.06f+z,.042f,.022f,.012f);}}
  T(poll+n*.10f,poll+f*.16f+n*.075f,.035f,.018f,.012f);}
inline void leg(V3 o,float s,V3 a,V3 b,V3 c,V3 d,float r,float k=.05f){auto T=[&](V3 p,V3 q,float r0,float r1,float kk){clay(o+p*s,o+q*s,r0*s,r1*s,kk*s);};T(a,b,r,r*.52f,k*1.6f);T(b,b,r*.50f,r*.50f,k*.6f);T(b,c,r*.44f,r*.30f,k*.6f);T(c,c,r*.38f,r*.38f,k*.4f);V3 e=norm(d-c);T(c,d,r*.30f,r*.34f,k*.4f);T(d,d+e*.05f,r*.44f,r*.50f,k*.3f);}
inline void horse(V3 o,float s){auto T=[&](V3 a,V3 b,float r0,float r1,float k,float fold=0,float n=0,float flat=1){clay(o+a*s,o+b*s,r0*s,r1*s,k*s,fold*s,n,flat);};
  T({-.66f,1.38f,0},{-.05f,1.33f,0},.36f,.32f,.12f,0,0,.86f);T({-.05f,1.33f,0},{.60f,1.50f,0},.32f,.36f,.12f,0,0,.86f);T({.70f,1.46f,0},{.80f,1.52f,.0f},.29f,.24f,.10f,0,0,.9f);
  horseFront(o,s,{.66f,1.72f,0},{.78f,2.50f,.02f},{1.22f,2.12f,.07f});
  leg(o,s,{.72f,1.38f,.15f},{1.26f,1.24f,.20f},{1.38f,.80f,.20f},{1.36f,.68f,.20f},.17f);leg(o,s,{.72f,1.42f,-.13f},{1.24f,1.52f,-.12f},{1.56f,1.22f,-.12f},{1.60f,1.10f,-.12f},.17f);
  leg(o,s,{-.72f,1.30f,.14f},{-.86f,.66f,.18f},{-.66f,.18f,.18f},{-.60f,.08f,.18f},.25f,.13f);leg(o,s,{-.70f,1.30f,-.12f},{-.60f,.68f,-.14f},{-.38f,.18f,-.14f},{-.32f,.08f,-.14f},.25f,.13f);T({-.60f,1.12f,.13f},{-.80f,.80f,.17f},.20f,.12f,.16f);
  T({-.98f,1.55f,0},{-1.20f,1.38f,.04f},.07f,.09f,.05f,.012f,7);T({-1.20f,1.38f,.04f},{-1.22f,.80f,.08f},.09f,.05f,.05f,.016f,7);}
