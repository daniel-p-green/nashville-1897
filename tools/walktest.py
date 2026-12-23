import json,numpy as np,os
q=json.load(open(os.path.dirname(os.path.abspath(__file__))+'/../evidence/fit_s36.json')); hb=q['base']/2;c,s=np.cos(q['th']),np.sin(q['th'])
mem=lambda a,b:np.array([q['mx']+a*c-b*s,q['mz']+a*s+b*c])
cam=np.array([q['cx'],q['cz']]); F=np.array([-np.cos(q['yaw']),np.sin(q['yaw'])]); R=np.array([-np.sin(q['yaw']),-np.cos(q['yaw'])])
def ang(P,o): v=P-o; return np.arctan2(v@R,v@F)
def view(o):
    left=min(ang(mem(a,b),o) for a in(-hb,hb) for b in(-hb,hb))
    cols=[33.72,30.03]+[25.74-4.29*i for i in range(13)]+[-30.03,-33.72]
    vis=sum(ang(np.array([x,-14.42]),o)<left for x in cols); far=max(ang(np.array([x,z]),o) for x in(-34.7,34.7) for z in(-15.4,15.4))
    return vis,np.degrees(left-far)
print('position                                   flank columns clear of pyramid (of 17)   gap deg (+ = separated)')
for n,p in {'S36 camera':cam,'3 m left':cam-3*R,'3 m right':cam+3*R,'10 m right (N end path)':cam+10*R,'island S corner (d27,r-7)':cam+27*F-7*R,'island W corner (d29,r6)':cam+29*F+6*R,'10 m fwd 3.5 left':cam+10*F-3.5*R,
 'E bank landing, Negro Bldg':np.array([164,-125]),'E bank z-105':np.array([164,-105]),'E bank z-85':np.array([165,-85]),'E bank z-65':np.array([168,-65]),'E bank z-45':np.array([170,-45]),'Rialto crown':np.array([156,-5])}.items():
    v,g=view(np.array(p)); print(f'{n:42s} {v:3d} {g:28.1f}')
for d,r in((-1,-1),(5,-1.5),(5,1),(27,-7)): print(d,r,cam+d*F+r*R)
