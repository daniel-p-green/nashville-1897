#!/usr/bin/env python3
"""One way to check the world. See .claude/skills/verify/SKILL.md.
  verify.sh pictures [--before checkpoints/NAME]   same cameras, before and after, beside the 1897 photographs; Standard and Film
  verify.sh page                                   real browser: walking, map, stops, comparison, sizes, levels, sound, return
  verify.sh speed                                  opening time, frame times, memory, download
  verify.sh film [--before checkpoints/NAME]       30 seconds, 1920x1080, same recorded walk
  verify.sh report                                 gathers it all, with your judgements, into evidence/verify/RUN/report.md"""
import sys,os,json,math,subprocess as sp,shutil,datetime,re
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..'))
HERE='tools/verify';SDL='/opt/homebrew/opt/sdl3';R=next((p+'Research' for p in ('../','../../../') if os.path.isdir(p+'Research')),'../Research')
def git(*a):return sp.run(['git',*a],capture_output=True,text=True).stdout.strip()
def opt(k,d):return sys.argv[sys.argv.index(k)+1] if k in sys.argv else d
def latest():
    c=sorted(d for d in (os.listdir('checkpoints') if os.path.isdir('checkpoints') else []) if any(os.path.exists(f'checkpoints/{d}/web/{a}') for a in ('ao.z','ao.bin')) and os.path.exists(f'checkpoints/{d}/src/native.cpp'));return 'checkpoints/'+c[-1] if c else None
RUN=opt('--run',git('rev-parse','--short','HEAD')+('' if not git('status','--porcelain','--','src','web') else '-edited'))
CAP=f'captures/verify/{RUN}';EV=f'evidence/verify/{RUN}';BEFORE=opt('--before',latest())
os.makedirs(CAP,exist_ok=True);os.makedirs(EV,exist_ok=True);os.makedirs('out/verify',exist_ok=True)
def turn():  # heavy drawing takes turns with the browser checks, through the same lock, so nobody's timings are spoiled
    import tempfile,time,atexit,signal
    L=os.path.join(tempfile.gettempdir(),'nashville-1897-browser.lock');t=time.time()
    while True:
        try:os.mkdir(L);break
        except FileExistsError:
            if time.time()-t>1500:sys.exit('the graphics card was busy for 25 minutes')
            time.sleep(1.5)
    atexit.register(lambda:os.path.isdir(L) and os.rmdir(L));signal.signal(signal.SIGTERM,lambda *a:sys.exit(1))
# labels need an ffmpeg that can draw text; not every one on this Mac can, and which comes first depends on the shell
def labeller():
    c=[os.path.join(d,'ffmpeg') for d in os.environ.get('PATH','').split(':')+['/opt/homebrew/opt/ffmpeg@6/bin','/opt/homebrew/opt/ffmpeg-full/bin']]
    for x in dict.fromkeys(c):
        if os.access(x,os.X_OK) and ' drawtext ' in sp.run([x,'-hide_banner','-filters'],capture_output=True,text=True).stdout:return x
    sys.exit('no ffmpeg on this computer can draw text (needed for the labels)')
FF=None
def ff(*a):
    global FF;FF=FF or labeller();sp.run([FF,'-v','error','-y',*a],check=True)
def build(root,out):
    src=[os.path.join(root,'src',f) for f in os.listdir(os.path.join(root,'src'))]+[f'{HERE}/still.cpp']
    if os.path.exists(out) and os.path.getmtime(out)>max(map(os.path.getmtime,src)):return
    b=['-DHAS_BOUNCE'] if 'applyBounce' in open(f'{root}/src/native.cpp').read() else []
    sp.run(['clang++','-std=c++20','-O2','-ffp-contract=off','-w',*b,f'-I{root}/src',f'-I{SDL}/include',f'{HERE}/still.cpp','-o',out,f'-L{SDL}/lib','-lSDL3',f'-Wl,-rpath,{SDL}/lib','-framework','OpenGL','-lz'],check=True)
def world(which,jobs,w,h,level=2):
    root='.' if which=='after' else BEFORE;exe=f'out/verify/{which}' if which=='after' else f'out/verify/before-{os.path.basename(BEFORE)}';build(root,exe)
    jf=os.path.abspath(f'{CAP}/jobs-{which}-{w}x{h}-{level}.txt');open(jf,'w').write('\n'.join(jobs)+'\n')
    p=sp.run([os.path.abspath(exe),jf,str(w),str(h)],cwd=root,env={**os.environ,'LEVEL':str(level),'OUTBASE':os.getcwd()},capture_output=True,text=True,timeout=400)
    out='\n'.join(l for l in (p.stdout+p.stderr).split('\n') if 'UNSUPPORTED' not in l)
    if p.returncode:sys.exit(f'{which} world failed ({p.returncode}): {out}')
    return out
def ref(v,h):
    r=v.get('ref')
    if not r:return None
    out=f'{CAP}/{v["id"]}.ref.png';k,_,a=r.partition(':')
    if k=='eye':src,vf=f'out/ref/{a}.png',''
    elif k=='local':src,vf=f'web/local-reference/{a}.jpg',''
    elif k=='plate':
        n,c=a.split(':');src=f'{R}/Plates/'+next(f for f in os.listdir(f'{R}/Plates') if f.startswith(n));w_,h_,x,y=c.split(',');vf=f'crop=iw*{w_}:ih*{h_}:iw*{x}:ih*{y},'
    else:
        pg,c=a.split(':');base=f'{CAP}/museum-{pg}';sp.run(['pdftoppm','-r','330','-f',pg,'-l',pg,'-png','-singlefile',f'{R}/Books/T - Museum history tour.pdf',base],check=True);src=base+'.png';x,y,w_,h_=(int(q)*3 for q in c.split(','));vf=f'crop={w_}:{h_}:{x}:{y},'
    if not os.path.exists(src):return None
    ff('-i',src,'-vf',vf+f'scale=-2:{h}',out);return out
FONT='/System/Library/Fonts/Helvetica.ttc'
def sheet(parts,out,h=720):
    inp,fl=[],[]
    for i,(p,t) in enumerate(parts):
        inp+=['-i',p];fl.append(f"[{i}]scale=-2:{h},pad=iw+8:ih+44:4:40:color=0x1b1a17,drawtext=fontfile={FONT}:text='{t}':x=10:y=11:fontsize=20:fontcolor=0xf3ead2[s{i}]")
    ff(*inp,'-filter_complex',';'.join(fl)+';'+''.join(f'[s{i}]' for i in range(len(parts)))+(f'hstack=inputs={len(parts)}' if len(parts)>1 else 'null'),'-q:v','3',out)
def pictures():
    turn()
    V=json.load(open(f'{HERE}/views.json'))['views'];only=opt('--only',None)
    if only:V=[v for v in V if v['id'] in only.split(',')]
    fit=json.load(open('evidence/fit_other.json'));fit['S29']=[-44.6,8.9,-246.4,math.radians(134.3),-0.16579,2989.8,0.01774,849.0];fit['S36']=[147.653,2.982,-163.18,.73133,0,3661,0,1220]
    H=1296;log=[];crop={};wide={'after':[],'before':[]};shaped=[]
    for v in V:
        for w in ('after','before'):
            o=f'{CAP}/{v["id"]}.{w}.png'
            if 'solved' in v:
                x,y,z,yaw,pit,f,ro,cx=fit[v['solved']];hw=max(cx,2440-cx);k=H/2590;W=round(2*hw*k);W+=W%2;shaped.append((w,W,f'still {o} {x} {y} {z} {yaw} {pit} {hw/f} {1295/f} 0 {ro}'));crop[v['id']]=f'crop={round(2440*k)//2*2}:{H}:{round((hw-cx)*k)}:0'
            elif 'still' in v:wide[w].append('still '+o+' '+' '.join(map(str,v['still'])))
            elif 'people' in v:wide[w].append('people '+o+' '+' '.join(map(str,v['people'])))
            else:wide[w].append('stop '+o+' '+' '.join(map(str,v['stop'])))
    def side(w):  # before and after draw at the same time; each builds its own world
        o=[f'[{w}] '+world(w,wide[w],1920,1080)] if wide[w] else []
        return o+[f'[{w}] '+world(w,[s[2] for s in shaped if s[0]==w and s[1]==W],W,H) for W in sorted({s[1] for s in shaped if s[0]==w})]
    with ThreadPoolExecutor(2) as T:
        for o in T.map(side,('after','before')):log+=o
    for v in V:
        i=v['id']
        for w in ('after','before'):
            if i in crop:ff('-i',f'{CAP}/{i}.{w}.png','-vf',crop[i],f'{CAP}/{i}.tmp.png');os.replace(f'{CAP}/{i}.tmp.png',f'{CAP}/{i}.{w}.png')
        r=ref(v,1080);p=[(r,f'1897  ({v["camera"]})')] if r else [];sheet(p+[(f'{CAP}/{i}.before.png','before\\: '+os.path.basename(BEFORE)),(f'{CAP}/{i}.after.png','after\\: '+RUN)],f'{CAP}/{i}.jpg')
        if v.get('ref') and not r:log.append(f'NOTE {i}: reference picture missing on this computer')
    L=[v for v in V if v.get('levels')]
    if L:
        for n,l in(('standard',1),('film',3)):
            js=[(k+f' {CAP}/{v["id"]}.{n}.png '+' '.join(map(str,v[k]))) for v in L for k in ('still','people','stop') if k in v];log.append(f'[{n}] '+world('after',js,1920,1080,l))
        for v in L:sheet([(f'{CAP}/{v["id"]}.standard.png','Standard'),(f'{CAP}/{v["id"]}.film.png','Film')],f'{CAP}/{v["id"]}.levels.jpg')
    open(f'{EV}/pictures.txt','w').write('before: '+BEFORE+'\n'+'\n'.join(log));print('\n'.join(log));print('Look at every sheet in',CAP,'and write down what you see in',f'{EV}/judgement.json')
    j=f'{EV}/judgement.json'
    if not os.path.exists(j):json.dump({v['id']:{'silhouette':None,'placement':None,'proportion':None,'material':None,'light':None,'note':''} for v in V},open(j,'w'),indent=1)
def chromium():
    c=os.environ.get('CHROMIUM') or next((os.path.join(d,'Google Chrome for Testing') for d,_,f in os.walk(os.path.expanduser('~/Library/Caches/ms-playwright')) if 'Google Chrome for Testing' in f and d.endswith('MacOS')),None)
    return c or sys.exit('no test browser found; set CHROMIUM')
def page():
    import socket,time;q=socket.socket();q.bind(('127.0.0.1',0));port=opt('--port',str(q.getsockname()[1]));q.close() # a free port: on a fixed one, another copy's server would answer and be tested instead
    srv=sp.Popen(['node','tools/serve.mjs'],env={**os.environ,'PORT':port},stdout=sp.DEVNULL,stderr=sp.DEVNULL);res={};time.sleep(1)
    if srv.poll() is not None:sys.exit(f'port {port} is already in use, so the page tested would not be this one')
    try:
        for part in opt('--parts',','.join(re.search(r'\[([a-z|]+)\]',open('tests/browser.mjs').read()).group(1).split('|'))).split(','):
            p=sp.run(['node','tests/browser.mjs',chromium(),CAP,part],env={**os.environ,'PORT':port},capture_output=True,text=True,timeout=1800);res[part]=[l for l in p.stdout.split('\n') if l.strip()];print('==',part,*res[part],sep='\n',flush=True)
    finally:srv.kill()
    old=json.load(open(f'{EV}/page.json')) if os.path.exists(f'{EV}/page.json') else {};old.update(res);old['_load']=round(os.getloadavg()[0],1);json.dump(old,open(f'{EV}/page.json','w'),indent=1)
def speed():
    p=sp.run(['node',f'{HERE}/perf.mjs',chromium(),f'{EV}/speed.json'],text=True,capture_output=True,timeout=1800);print(p.stdout+p.stderr)
def film():
    turn()
    if not os.path.exists('out/verify/route.csv') or '--record' in sys.argv:print(world('after',[f'record out/verify/route.csv 30 {HERE}/route.txt'],64,64))
    shutil.copy('out/verify/route.csv',f'{EV}/route.csv');c='out/verify/route.csv';lv=int(opt('--level','2'))
    for w in ('before','after'):print(world(w,[f'film {CAP}/walk-{w}.mp4 {c} 30'],1920,1080,lv))
    # left half before, right half after: every pixel is as drawn, nothing is scaled
    B=os.path.basename(BEFORE).replace(':','');lab=lambda t,x:f"drawtext=fontfile={FONT}:text='{t}':x={x}:y=h-44:fontsize=22:fontcolor=white:box=1:boxcolor=black@0.55:boxborderw=8"
    wav=opt('--sound',None);snd=['-i',wav] if wav else [];ff('-i',f'{CAP}/walk-before.mp4','-i',f'{CAP}/walk-after.mp4',*snd,'-filter_complex',f"[0]crop=960:1080:480:0[a];[1]crop=960:1080:480:0[b];[a][b]hstack,drawbox=x=959:y=0:w=2:h=ih:color=white@0.8:t=fill,{lab('Before  '+B,24)},{lab('After  '+RUN,984)}[v]",'-map','[v]',*(['-map','2:a','-c:a','aac','-shortest'] if wav else []),'-c:v','h264_videotoolbox','-b:v','30M','-pix_fmt','yuv420p','-movflags','+faststart',f'{CAP}/walk-side-by-side.mp4')
    info={}
    for n in ('walk-before','walk-after','walk-side-by-side'):
        q=json.loads(sp.run(['ffprobe','-v','error','-show_streams','-show_format','-of','json',f'{CAP}/{n}.mp4'],capture_output=True,text=True).stdout);s=next(x for x in q['streams'] if x['codec_type']=='video');info[n]={'file':f'{CAP}/{n}.mp4','width':s['width'],'height':s['height'],'fps':s['r_frame_rate'],'seconds':round(float(q['format']['duration']),2),'sound':any(x['codec_type']=='audio' for x in q['streams']),'mb':round(int(q['format']['size'])/1e6,1),'upscaled':False,'level':['Low','Standard','High','Film'][lv]};i=info[n];i['pass']=i['width']>=1920 and i['height']>=1080 and i['width']*9==i['height']*16 and abs(i['seconds']-30)<.2
    json.dump(info,open(f'{EV}/film.json','w'),indent=1);print(json.dumps(info,indent=1))
def report():
    J=lambda n:json.load(open(f'{EV}/{n}.json')) if os.path.exists(f'{EV}/{n}.json') else None
    V={v['id']:v for v in json.load(open(f'{HERE}/views.json'))['views']};o=[f'# Check of {RUN}','',f'{datetime.date.today()}, compared with `{BEFORE}`. Pictures and films are on this computer in `{CAP}/`; they include museum pictures and stay out of git.',''];bad=[];todo=[]
    j=J('judgement');K=['silhouette','placement','proportion','material','light']
    if j:
        o+=['## Pictures','','| View | '+' | '.join(k.capitalize() for k in K)+' | What we see |','|---|'+'---|'*6]
        for i,q in j.items():
            if i.startswith('_'):continue
            c=[{True:'pass',False:'**fail**',None:'not judged','n/a':'–'}[q[k]] for k in K];o.append(f'| {V[i]["name"]} ({V[i]["camera"]}) | '+' | '.join(c)+f' | {q["note"]} |');bad+=[f'{V[i]["name"]}: {k}' for k in K if q[k] is False];todo+=[f'{V[i]["name"]}: {k}' for k in K if q[k] is None]
            if V[i].get('conflict'):o.append(f'| | | | | | | *{V[i]["conflict"]}* |')
    else:todo.append('pictures')
    p=J('page')
    if p:
        o+=['','## In a real browser','',f'Load on the computer at the end: {p["_load"]}.','']
        for k,l in p.items():
            if k=='_load':continue
            f=[x[4:].strip() for x in l if x.startswith('FAIL')];n=sum(x.startswith('pass') for x in l);o.append(f'- **{k}**: {n} passed, {len(f)} failed'+(': '+'; '.join(f) if f else ''));bad+=[f'browser {k}: {x}' for x in f]
    else:todo.append('browser')
    s=J('speed')
    if s:
        o+=['','## Speed, memory and size','',('**Provisional:** the computer was busy, so these times are not a verdict.\n' if s['busy'] else ''),f'{s["machine"]["cpu"]}, {s["surface"]} pixels, load {s["machine"]["load_before"]} to {s["machine"]["load_after"]}.','','| What | Measured | Goal | |','|---|---|---|---|']+[f'| {r["name"]} | {"never" if r["value"] is None else r["value"]} {r["unit"]} | {r["goal"]} {r["unit"]} | {"pass" if r["pass"] else "**fail**"} |' for r in s['results']];bad+=[f'speed: {r["name"]}'+(' (provisional)' if s['busy'] else '') for r in s['results'] if not r['pass']]
    else:todo.append('speed')
    f=J('film')
    if f:
        o+=['','## The 30-second walk','','| File | Size | Seconds | Sound | |','|---|---|---|---|---|']+[f'| `{x["file"]}` | {x["width"]} x {x["height"]}, not enlarged, {x["level"]} | {x["seconds"]} | {"yes" if x["sound"] else "none"} | {"pass" if x["pass"] else "**fail**"} |' for x in f.values()];bad+=['film '+k for k,x in f.items() if not x['pass']]
    else:todo.append('film')
    n=j.get('_summary',{}) if j else {};o+=['','## Biggest remaining issue','',n.get('issue','Not written yet.'),'','## Decision for Daniel','',n.get('decision','None.')]
    o[2:2]=['**Result: '+('NOT PASSED' if bad else 'NOT FINISHED' if todo else 'PASSED')+f'.** {len(bad)} failing, {len(todo)} not checked.','']
    if bad:o+=['','## Everything that failed','']+['- '+b for b in bad]
    if todo:o+=['','## Not checked','']+['- '+b for b in todo]
    open(f'{EV}/report.md','w').write('\n'.join(o)+'\n');print('\n'.join(o))
C={'pictures':pictures,'page':page,'speed':speed,'film':film,'report':report}
if len(sys.argv)<2 or sys.argv[1] not in C:sys.exit(__doc__)
C[sys.argv[1]]()
