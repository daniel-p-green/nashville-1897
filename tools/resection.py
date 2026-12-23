"""Joint camera/world fit for S36 (left eye). numpy only.
World metres: X = plan right (Parthenon long axis, its east front at +X), Z = plan down, Y up, Y=0 lake surface.
Origin = Parthenon centre on M01. Image px = left eye master crop (x-560,y-160 of 6033x3088 TIFF)."""
import numpy as np, json, sys
FT=.3048
S0=400*FT/132.0            # M01 printed scale bar: 400 ft = 132 px
PC=np.array([643.6,571.4]) # Parthenon centre, M01 px
def m01(x,y,s): return np.array([(x-PC[0])*s,(y-PC[1])*s])
# --- measurements, master crop px
z1=lambda x,y:(150+x/2.5,960+y/2.5); z2=lambda x,y:(800+x/2.5,1060+y/2.5); z3=lambda x,y:(1380+x/2.5,1060+y/2.5); z4=lambda x,y:(1880+x/3,820+y/3)
fx=[-14.42+0,-10.74,-6.444,-2.148,2.148,6.444,10.74,14.42]    # lateral column axes (z), +z = south = image left
fl=[33.72,30.03,25.74,21.45,17.16,12.87]                      # flank axes (x) from NE corner westward
obs=[]
front=[157,243,356,465,590,713,840,954]
for i,px in enumerate(front):
    zc=fx[::-1][i]
    obs.append(('P',(33.72,None,zc),z1(px,0)[0],None,1.5,f'front col {i+1}'))
for i,px in enumerate([954,1103,1266,1428,1580,1729]):
    obs.append(('P',(fl[i],None,-14.42),z1(px,0)[0],None,1.5,f'flank col {i+1}'))
H=10.43
obs+= [('P',(34.6,0,-15.3),None,z1(0,972)[1],2,'stylobate NE'),('P',(34.6,0,15.3),None,z1(0,978)[1],2,'stylobate SE'),
 ('P',(12.87,0,-15.3),None,z1(0,987)[1],2,'stylobate flank6'),
 ('P',(34.4,H,-15.1),None,z1(0,462)[1],1.5,'architrave NE'),('P',(34.4,H,15.1),None,z1(0,521)[1],1.5,'architrave SE'),
 ('P',(12.87,H,-15.1),None,z1(0,527)[1],1.5,'architrave flank6'),
 ('P',(34.4,H+2.7,-15.1),None,z1(0,322)[1],3,'frieze top NE'),
 ('P',(35.0,18.0,0),z1(470,0)[0],z1(0,135)[1],4,'pediment apex')]
# pyramid: local (a along u [SE-ish face normal], b along v)
obs+= [('Mapex',None,1445.7,601,2,'pyramid apex')]
for (x,y) in [z2(1250,130),z2(1210,270),z2(1120,600),z2(1040,870)]: obs.append(('Marris',( 1,-1),x,y,2,'near arris'))
for (x,y) in [z3(1195,0),z3(1370,205),z3(1820,730),z3(2050,1000)]:   obs.append(('Marris',(-1,-1),x,y,2,'right arris'))
for (x,y) in [z2(715,0),z2(570,195),z2(185,690),z2(90,805)]:         obs.append(('Marris',( 1, 1),x,y,2,'left arris'))
obs+= [('Mfoot',(1,-1),1200,1456,6,'near foot'),('Mfoot',(-1,-1),2224,1484-14,8,'right foot')]
cu=[886,924,966,1008,1054,1104]; cv=[1454.8,1564,1670.8,1776,1877,1976]
for i,p in enumerate(cu): obs.append(('Mcu',i,p,None,2,f'SE porch col {i+1}'))
for i,p in enumerate(cv): obs.append(('Mcv',i,p,None,2,f'N porch col {i+1}'))
obs+= [('Mtop',('u',-1),*z2(740,182),3,'SE porch top near'),('Mtop',('u',1),*z2(140,292),3,'SE porch top far'),
       ('Mtop',('v',1),*z2(1605,150),3,'N porch top near'),('Mtop',('v',-1),*z3(1580,225),3,'N porch top far'),
       ('Mbot',('u',-1),*z2(750,430),3,'SE fascia bottom near'),('Mbot',('v',1),*z3(165,415),3,'N fascia bottom near'),('Mbot',('v',-1),*z3(1560,462),3,'N fascia bottom far')]
obs+= [('W',(748.0,464.0),None,1573,14,'landing waterline'),('W',(738.0,449.0),None,1560,14,'bank waterline')]
WITHHELD=[('D','Commerce dome axis',z4(546,0)[0]),('F','flagstaff axis',812.0),('K','kiosk ridge',z1(1090,0)[0])]
names=['cx','cz','cy','yaw','f','y0','Ep','s','mx','mz','th','base','ht','Eg','pd','pw','pt','pb','cs']
#      cam xyz, yaw, focal px, horizon row, stylobate elev, map scale, pyramid centre, rot, base side, height, ground elev, porch depth, porch halfwidth, top/bottom fascia elev, col spacing
p0=np.array([150,-130,2.6,0.,3300,1430,6.,S0,0,0,np.radians(23.5),34,24,1.6,3.,13.,9.,5.5,4.6])
c=m01(687.5,485.5,S0); p0[8:10]=c
prior={'s':(S0,.012),'mx':(c[0]-.5,.8),'mz':(c[1]-.3,.8),'th':(np.radians(23.3),np.radians(1.5)),'cy':(2.8,1.0),'pd':(3.5,1.5)}
CX=float(sys.argv[1]) if len(sys.argv)>1 else 1220.
def proj(q,P):
    d=P-np.array([q['cx'],q['cy'],q['cz']]); cy,sy=np.cos(q['yaw']),np.sin(q['yaw'])
    fwd=np.array([-cy,0,sy]); right=np.array([-sy,0,-cy])   # yaw 0 looks along -X; right is -Z
    w=d@fwd; return np.array([CX+q['f']*(d@right)/w, q['y0']-q['f']*d[1]/w]), w
def mem(q,a,b,y):
    ct,st=np.cos(q['th']),np.sin(q['th']); return np.array([q['mx']+a*ct-b*st,y,q['mz']+a*st+b*ct])
def resid(v,full=False):
    q=dict(zip(names,v)); r=[];lab=[]
    for o in obs:
        k,w,x,y,sg,n=o; hb=q['base']/2
        if k=='P':  P=np.array([w[0],q['Ep']+(w[1] or 0),w[2]])
        elif k=='W': m=m01(w[0],w[1],q['s']); P=np.array([m[0],0,m[1]])
        elif k=='Mapex': P=mem(q,0,0,q['Eg']+q['ht'])
        elif k in('Marris','Mfoot'):
            A,_=proj(q,mem(q,0,0,q['Eg']+q['ht'])); B,_=proj(q,mem(q,w[0]*hb,w[1]*hb,q['Eg']))
            if k=='Marris':
                t=(B-A)/np.linalg.norm(B-A); e=((x-A[0])*t[1]-(y-A[1])*t[0])/sg; r.append(e);lab.append((n,e*sg)); continue
            P=mem(q,w[0]*hb,w[1]*hb,q['Eg'])
        elif k=='Mcu': P=mem(q,hb+q['pd'],(2.5-w)*q['cs'],q['Eg'])
        elif k=='Mcv': P=mem(q,(2.5-w)*q['cs'],-hb-q['pd'],q['Eg'])
        elif k in('Mtop','Mbot'):
            y3=q['pt'] if k=='Mtop' else q['pb']; e=.55 if k=='Mtop' else .25; L=q['pw']+e; D=hb+q['pd']+.6+e
            P=mem(q,D,w[1]*L,y3) if w[0]=='u' else mem(q,w[1]*L,-D,y3)
        U,_=proj(q,P)
        if x is not None: r.append((U[0]-x)/sg);lab.append((n+' x',U[0]-x))
        if y is not None: r.append((U[1]-y)/sg);lab.append((n+' y',U[1]-y))
    for k,(m,s) in prior.items(): r.append((q[k]-m)/s)
    return (np.array(r),lab,q) if full else np.array(r)
def solve(v):
    lam=1e-2; r=resid(v); step=np.maximum(np.abs(v)*1e-6,1e-6)
    for it in range(400):
        J=np.array([(resid(v+np.eye(len(v))[i]*step[i])-r)/step[i] for i in range(len(v))]).T
        A=J.T@J; g=J.T@r; dv=-np.linalg.solve(A+lam*np.diag(np.diag(A)+1e-12),g); r2=resid(v+dv)
        if r2@r2<r@r:
            done=(r@r-r2@r2)<1e-9; v=v+dv; r=r2; lam=max(lam/4,1e-9)
            if done: break
        else: lam*=4
        if lam>1e12: break
    return v,r,np.linalg.inv(J.T@J)
if __name__=='__main__':
    best=None
    for f in (2600,3400,4400):
        for z in (-160,-120,-80):
            v=p0.copy(); v[4]=f; v[1]=z
            try: s=solve(v)
            except np.linalg.LinAlgError: continue
            if best is None or s[1]@s[1]<best[1]@best[1]: best=s
    v,r,C=best; _,lab,q=resid(v,True); sd=np.sqrt(np.diag(C))
    print('chi2',round(float(r@r),1),'n',len(r))
    for n,a,b in zip(names,v,sd): print(f'{n:5s} {np.degrees(a) if n in("yaw","th") else a:10.3f} +- {np.degrees(b) if n in("yaw","th") else b:.3f}')
    print('cam on M01 px',PC+np.array([q['cx'],q['cz']])/q['s'],' HFOV',np.degrees(2*np.arctan(1220/q['f'])))
    print('pyramid centre M01',PC+np.array([q['mx'],q['mz']])/q['s'])
    e=np.array([x for _,x in lab]); print('rms px',np.sqrt((e**2).mean())); 
    for n,x in sorted(lab,key=lambda t:-abs(t[1]))[:14]: print(f'   {n:28s}{x:7.1f}')
    # withheld
    W={'D':m01(481,572,q['s']),'F':m01(575,650,q['s']),'K':m01(737.5,483,q['s'])}
    for k,n,x in WITHHELD:
        U,w=proj(q,np.array([W[k][0],0,W[k][1]])); print(f'WITHHELD {n}: predicted x {U[0]:.0f} observed {x:.0f}  diff {U[0]-x:.0f}px = {np.degrees((U[0]-x)/q["f"]):.2f} deg, {(U[0]-x)*w/q["f"]:.1f} m at {w:.0f} m')
    json.dump({k:float(x) for k,x in q.items()},open(sys.argv[2],'w') if len(sys.argv)>2 else sys.stdout,indent=1)
