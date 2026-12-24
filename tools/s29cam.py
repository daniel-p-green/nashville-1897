"""The camera of S29, read from web/places.js so that the page, the checks and the pairs all use one set of numbers.
Returns [x, y, z, yaw (rad), pitch (rad), focal length px, roll (rad), centre column px] on the 2440 x 2590 px photograph."""
import re,os,math
def s29():
    s=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','web','places.js')).read();c=re.search(r"compare:\{([^}]*img:'s29-left-eye')\}",s).group(1)
    v={k:float(n)*(math.pi/180 if d else 1) for k,n,d in re.findall(r"(\w+):(-?[\d.]+)(\*Math\.PI/180)?",c)}
    return [v[k] for k in('x','y','z','yaw','pitch','f','roll','cx')]
if __name__=='__main__':print(s29())
