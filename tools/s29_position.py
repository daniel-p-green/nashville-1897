"""S29 again: does a camera on the bank of Lily Lake (M01) explain both the pyramid and the K. of P. dome?"""
import re,os,sys,numpy as np,json
d=os.path.dirname(os.path.abspath(__file__)); src=open(d+'/crosscheck.py').read().split("K=m01(650,434)")[0]
exec(src.replace("__file__","'"+d+"/crosscheck.py'")); K=m01(650,434); kx=Q3(1515,0)[0]
out=[]
def show(n,o,starts):
    v,r=min((fit(o,s) for s in starts),key=lambda t:t[1]); u,w=proj(v,(K[0],3,K[2])); a,_=proj(v,ap); pix=(PC[0]+v[0]/q['s'],PC[1]+v[2]/q['s'])
    pr=[proj(v,P)[0]-np.array([x if x is not None else np.nan,y if y is not None else np.nan]) for P,x,y in o]
    out.append(f"{n}: rms {r:.1f}px, camera X {v[0]:.1f} Y {v[1]:.1f} Z {v[2]:.1f} = M01 px ({pix[0]:.0f},{pix[1]:.0f}), yaw {np.degrees(v[3]):.1f} pitch {np.degrees(v[4]):.1f} f {v[5]:.0f} cx {v[7]:.0f}; dome x {u[0]:.0f} vs {kx:.0f} ({u[0]-kx:+.0f}px = {(u[0]-kx)*w/v[5]:+.1f} m); worst pyramid residual {np.nanmax(np.abs(np.array(pr[:len(o0)]))):.0f}px")
    return v
st=[[x,3,z,y,0,3500] for x,z,y in((-30,-245,2.0),(-60,-240,2.2),(-10,-200,1.9),(-35,-250,2.1))]
o0=o; v0=show('pyramid only',o0,st); v1=show('pyramid + dome',o0+[((K[0],3,K[2]),kx,None)],st)
json.dump({'pyramid_only':list(v0),'joint':list(v1)},open(d+'/../evidence/fit_s29.json','w'),indent=1)
open(d+'/../evidence/s29_position.txt','w').write('\n'.join(out)+'\n'); print('\n'.join(out))
# hold the camera on the north-west bank of Lily Lake (outside the Transportation building) and see what that costs
def held(o,X,Z,s,sf):
    st0=SD.copy(); v=None
    import types
    def fitp(v0):
        v=np.array(v0,float); lam=1e-2; step=np.array([.01,.01,.01,1e-5,1e-5,.5,1e-5,.1]); m=np.array([X,3,Z,0,0,3600,0,1220.]); sd=np.array([s,3,s,1e9,.15,sf,.02,120])
        def res(v):
            r=[]
            for P,x,y in o:
                u,_=proj(v,P)
                if x is not None:r.append((u[0]-x)/3)
                if y is not None:r.append((u[1]-y)/3)
            return np.concatenate([r,(v-m)/sd])
        r=res(v)
        for _ in range(400):
            J=np.array([(res(v+np.eye(8)[i]*step[i])-r)/step[i] for i in range(8)]).T; A=J.T@J; dv=-np.linalg.solve(A+lam*np.diag(np.diag(A)),J.T@r); r2=res(v+dv)
            if r2@r2<r@r: v=v+dv;r=r2;lam=max(lam/5,1e-9)
            else:
                lam*=5
                if lam>1e13:break
        return v,3*np.sqrt((r[:-8]**2).mean())
    return min((fitp([X,3,Z,y,0,3600,0,1220]) for y in(2.,2.15,2.3)),key=lambda t:t[1])
for lab,oo in(('bank, pyramid only',o0),('bank, pyramid + dome',o0+[((K[0],3,K[2]),kx,None)])):
    for (X,Z) in((-42,-248),(-34,-247)):
        v,r=held(oo,X,Z,.7,400); u,w=proj(v,(K[0],3,K[2])); g=[float(np.round(proj(v,P)[0][0]-x)) for P,x,y in o0 if x is not None]
        s=f"{lab} ({X},{Z}): rms {r:.1f}px X {v[0]:.1f} Y {v[1]:.1f} Z {v[2]:.1f} yaw {np.degrees(v[3]):.2f} pitch {v[4]:.5f} rad roll {v[6]:.5f} rad f {v[5]:.1f} cx {v[7]:.1f} dome {u[0]-kx:+.0f}px; pyramid x residuals {g}"
        print(s); out.append(s)
open(d+'/../evidence/s29_position.txt','w').write('\n'.join(out)+'\n')
