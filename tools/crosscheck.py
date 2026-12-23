"""Independent views (S39, S29) against the world solved from S36+M01. The camera is fitted to ONE building;
every other building is a prediction. 8 params: x y z yaw pitch f roll cx (stereo halves are cropped off-centre)."""
import numpy as np, json, os
d=os.path.dirname(os.path.abspath(__file__)); q=json.load(open(d+'/../evidence/fit_s36.json')); PC=(643.6,571.4)
m01=lambda x,y,h=0: np.array([(x-PC[0])*q['s'],h,(y-PC[1])*q['s']])
def mem(a,b,y):
    c,s=np.cos(q['th']),np.sin(q['th']); return np.array([q['mx']+a*c-b*s,y,q['mz']+a*s+b*c])
def proj(v,P):
    x,y,z,yaw,pit,f,ro,cx=v; d=np.asarray(P)-np.array([x,y,z]); c,s=np.cos(yaw),np.sin(yaw); cp,sp=np.cos(pit),np.sin(pit)
    F=np.array([-c*cp,sp,s*cp]); R=np.array([-s,0,-c]); U=np.cross(R,F); w=d@F; a=f*(d@R)/w; b=-f*(d@U)/w
    return np.array([cx+a*np.cos(ro)-b*np.sin(ro),1295+a*np.sin(ro)+b*np.cos(ro)]),w
SD=np.array([1e9,1e9,1e9,1e9,.15,q['f']*.08,.02,120])
def fit(obs,v0,ysig=None):
    v=np.array(list(v0)+[0,1220.]); lam=1e-2; st=np.array([.01,.01,.01,1e-5,1e-5,.5,1e-5,.1]); m=np.array([0,0,0,0,0,q['f'],0,1220.])
    def res(v):
        r=[]
        for P,x,y in obs:
            u,_=proj(v,P)
            if x is not None:r.append((u[0]-x)/3)
            if y is not None:r.append((u[1]-y)/3)
        return np.concatenate([r,((v-m)/SD)[4:]])
    r=res(v)
    for _ in range(300):
        J=np.array([(res(v+np.eye(8)[i]*st[i])-r)/st[i] for i in range(8)]).T; A=J.T@J
        dv=-np.linalg.solve(A+lam*np.diag(np.diag(A)),J.T@r); r2=res(v+dv)
        if r2@r2<r@r:
            ok=(r@r-r2@r2)<1e-7; v=v+dv;r=r2;lam=max(lam/5,1e-9)
            if ok:break
        else:
            lam*=5
            if lam>1e13:break
    return v,3*np.sqrt((r[:-4]**2).mean())
out=[]
def report(name,b,checks):
    v,rms=b; out.append(f'{name}: rms {rms:.1f}px; camera X {v[0]:.1f} Y {v[1]:.1f} Z {v[2]:.1f} m = M01 px ({PC[0]+v[0]/q["s"]:.0f},{PC[1]+v[2]/q["s"]:.0f}); yaw {np.degrees(v[3]):.1f} pitch {np.degrees(v[4]):.1f} roll {np.degrees(v[6]):.2f} f {v[5]:.0f}px cx {v[7]:.0f}')
    for n,P,x,y in checks:
        u,w=proj(v,P); s=f'   {n:32s}'
        for t,g,h,sg in(('x',u[0],x,1),('y',u[1],y,-1)):
            if h is not None: s+=f' {t} pred {g:.0f} obs {h:.0f} ({g-h:+.0f}px = {sg*(g-h)*w/v[5]:+.1f} m)'
        out.append(s+f'  @{w:.0f} m')
E=q['Ep'];G=q['Eg'];hb=q['base']/2;dk=q['pt'];pw=q['pw']+.55;D=hb+q['pd']+1.15;cs=q['cs']
Q1=lambda x,y:(1440+x/2,600+y/2); Q2=lambda x,y:(440+x/2,560+y/2); Q3=lambda x,y:(1400+x/2,340+y/2)
fz=[-14.42,-10.74,-6.444,-2.148,2.148,6.444,10.74,14.42]; fxs=[-33.72,-30.03]+[-25.74+4.29*i for i in range(13)]+[30.03,33.72]
obs=[((-33.72,E,z),*Q1(x,y)) for z,x,y in zip(fz,[1082,1184,1302,1417,1535,1650,1766,1862],[787,776,765,752,740,728,717,708])]
flank=[1015,945,883,823,763,706,652,598,547,498,450,403,360,317,273,235]
obs+=[((X,E,-14.42),Q1(x,0)[0],None) for X,x in zip(fxs[1:],flank)]
obs+=[((33.72,E,-14.42),None,Q1(0,553)[1]),((-34.4,E+10.43,-15.1),*Q1(1055,492)),((-34.4,E+10.43,15.1),*Q1(1900,412)),((34.4,E+10.43,-15.1),*Q1(212,318)),((-35,E+18,0),*Q1(1495,238))]
A=m01(732,568.7); ap=mem(0,0,G+q['ht'])
b39=min((fit(obs,[x,45,z,yaw,-.15,3500]) for x,z,yaw in((-200,-100,np.pi-.3),(-150,-60,np.pi-.35))),key=lambda t:t[1])
report('S39 fitted to Parthenon only',b39,[('pyramid apex',ap,*Q2(652,132)),('pyramid W deck left',mem(-D,-pw,dk),*Q2(330,680)),('pyramid W deck right',mem(-D,pw,dk),*Q2(832,665)),
 ('Athena base',(A[0],E-1.5,A[2]),*Q1(125,510)),('Athena head (40 ft incl. pedestal)',(A[0],E+10.7,A[2]),*Q1(110,272))])
o=[(ap,*Q3(908,50))]+[(mem((2.5-i)*cs,-(hb+q['pd']),6),Q3(x,0)[0],None) for i,x in enumerate([112,187,268,350,437,527])]
o+=[(mem(-pw,-D,dk),*Q3(515,803)),(mem(pw,-D,dk),*Q3(65,830)),(mem(-hb,-hb,G),*Q3(715,1215)),(mem(-D,-pw,dk),*Q3(1005,803))]
b29=min((fit(o,[x,3,z,yaw,0,3500]) for x,z,yaw in((-30,-245,2.0),(-60,-240,2.2),(-10,-200,1.9))),key=lambda t:t[1])
K=m01(650,434); report('S29 fitted to pyramid only',b29,[('K. of P. dome axis (M01)',(K[0],3,K[2]),Q3(1515,0)[0],None)])
print('\n'.join(out)); open(d+'/../evidence/crosscheck.txt','w').write('\n'.join(out)+'\n')
json.dump({'S39':list(b39[0]),'S29':list(b29[0])},open(d+'/../evidence/fit_other.json','w'),indent=1)
