#!/usr/bin/env python3
"""One way to check the world. See .claude/skills/verify/SKILL.md.
  verify.sh pictures [--before checkpoints/NAME]   same cameras, before and after, beside the 1897 photographs; Standard and Film
  verify.sh page                                   real browser: walking, map, stops, comparison, sizes, levels, sound, return
  verify.sh speed                                  opening time, frame times, memory, download
  verify.sh film [--before checkpoints/NAME]       30 seconds, 1920x1080, same recorded walk
  verify.sh report                                 gathers it all, with your judgements, into evidence/verify/RUN/report.md
  verify.sh selftest                               proves the report cannot pass on checks that crashed, were left out, or belong to another build
A check counts only if it ran to its end on the files that are here now. Anything else is NOT FINISHED, whatever older evidence says."""
import sys,os,json,math,subprocess as sp,shutil,datetime,re,hashlib,signal
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..'))
HERE='tools/verify';SDL='/opt/homebrew/opt/sdl3';R=next((p+'Research' for p in ('../','../../../') if os.path.isdir(p+'Research')),'../Research')
def git(*a):return sp.run(['git',*a],capture_output=True,text=True).stdout.strip()
def opt(k,d):return sys.argv[sys.argv.index(k)+1] if k in sys.argv else d
def latest():
    c=sorted(d for d in (os.listdir('checkpoints') if os.path.isdir('checkpoints') else []) if any(os.path.exists(f'checkpoints/{d}/web/{a}') for a in ('ao.z','ao.bin')) and os.path.exists(f'checkpoints/{d}/src/native.cpp'));return 'checkpoints/'+c[-1] if c else None
RUN=opt('--run',git('rev-parse','--short','HEAD')+('' if not git('status','--porcelain','--','src','web') else '-edited'))
CAP=f'captures/verify/{RUN}';EV=f'evidence/verify/{RUN}';BEFORE=opt('--before',latest())
BROWSER='tests/browser.mjs';PERF=f'{HERE}/perf.mjs'
def folders():
    for d in (CAP,EV,'out/verify'):os.makedirs(d,exist_ok=True)
# which build a result belongs to: every file the world is made from and served from, plus the script that did the checking
def stamp(*checker):
    h=hashlib.sha256();fs=[os.path.join(d,f) for r in ('src','web') for d,ds,fs in os.walk(r) if 'local-reference' not in d for f in fs if not f.startswith('.')]
    for f in sorted(fs)+list(checker):h.update(f.encode()+b'\0'+hashlib.sha256(open(f,'rb').read()).digest())
    return h.hexdigest()[:16]
def save(n,d):open(f'{EV}/{n}.tmp','w').write(json.dumps(d,indent=1));os.replace(f'{EV}/{n}.tmp',f'{EV}/{n}.json')
def read(n):
    try:return json.load(open(f'{EV}/{n}.json'))
    except FileNotFoundError:return None
    except ValueError:return {'unreadable':True}
def run(a,limit,**env):  # never raises: how it ended is part of the result
    p=sp.Popen(a,env={**os.environ,**env},stdout=sp.PIPE,stderr=sp.PIPE,text=True,start_new_session=True);late=False
    try:o,e=p.communicate(timeout=limit)
    except sp.TimeoutExpired:
        late=True;os.killpg(p.pid,signal.SIGTERM)
        try:o,e=p.communicate(timeout=10)
        except sp.TimeoutExpired:os.killpg(p.pid,signal.SIGKILL);o,e=p.communicate()
    return {'out':o,'exit':p.returncode,'stderr':e[-2000:],'timed_out':late}
def parts_of():return re.search(r'\[([a-z|]+)\]',open(BROWSER).read()).group(1).split('|')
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
    turn();ST=stamp(f'{HERE}/still.cpp',f'{HERE}/views.json');was=read('pictures') or {};done=was.get('views',[]) if was.get('build')==ST else [];save('pictures',{'build':ST,'views':done})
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
    # a judgement belongs to the pictures it was made from: pictures of another build start a new one, and the old is kept beside it
    j=read('judgement') or {}
    if j and j.get('_build')!=ST:os.replace(f'{EV}/judgement.json',f'{EV}/judgement-earlier.json');j={}
    j['_build']=ST
    for v in V:j.setdefault(v['id'],{'silhouette':None,'placement':None,'proportion':None,'material':None,'light':None,'note':''})
    save('judgement',j);save('pictures',{'build':ST,'views':sorted({*done,*(v['id'] for v in V)})})
def chromium():
    c=os.environ.get('CHROMIUM') or next((os.path.join(d,'Google Chrome for Testing') for d,_,f in os.walk(os.path.expanduser('~/Library/Caches/ms-playwright')) if 'Google Chrome for Testing' in f and d.endswith('MacOS')),None)
    return c or sys.exit('no test browser found; set CHROMIUM')
def page():
    import socket,time;q=socket.socket();q.bind(('127.0.0.1',0));port=opt('--port',str(q.getsockname()[1]));q.close() # a free port: on a fixed one, another copy's server would answer and be tested instead
    srv=sp.Popen(['node','tools/serve.mjs'],env={**os.environ,'PORT':port},stdout=sp.DEVNULL,stderr=sp.DEVNULL);res={};time.sleep(1)
    if srv.poll() is not None:sys.exit(f'port {port} is already in use, so the page tested would not be this one')
    ST=stamp(BROWSER);rec=read('page') or {};rec=rec if rec.get('build')==ST else {'build':ST,'parts':{}};want=opt('--parts',','.join(parts_of())).split(',')
    for x in want:rec['parts'].pop(x,None)
    rec['asked']=want;save('page',rec);bad=0 # what is about to be measured again stops counting now, not when it succeeds
    try:
        for part in want:
            q=run(['node',BROWSER,chromium(),CAP,part],1800,PORT=port);l=[x for x in q.pop('out').split('\n') if x.strip()];end=re.fullmatch(r'(\d+) passed, (\d+) failed',l[-1]) if l else None
            n=(sum(x.startswith('pass') for x in l),sum(x.startswith('FAIL') for x in l));q['finished']=bool(end and not q['timed_out'] and tuple(map(int,end.groups()))==n and sum(n) and q['exit']==(1 if n[1] else 0));q['lines']=l;rec['parts'][part]=q;rec['load']=round(os.getloadavg()[0],1);save('page',rec)
            bad+=not q['finished'] or n[1]>0;print('==',part,*l,*([] if q['finished'] else [f'NOT FINISHED  exit {q["exit"]}  {q["stderr"][-300:]}']),sep='\n',flush=True)
    finally:srv.kill()
    return bad
def speed():
    ST=stamp(PERF,f'{HERE}/goals.json');tmp=os.path.abspath(f'{EV}/speed.part');save('speed',{'build':ST,'complete':False})
    if os.path.exists(tmp):os.remove(tmp)
    q=run(['node',PERF,chromium(),tmp],1800);print(q['out']+q['stderr'])
    try:d=json.load(open(tmp))
    except (OSError,ValueError):d={}
    if os.path.exists(tmp):os.remove(tmp)
    if not(q['exit']==0 and d.get('complete') and d.get('results')):d={'complete':False,'said':q['out'][-1500:]}
    save('speed',{**d,'build':ST,'exit':q['exit'],'stderr':q['stderr'],'timed_out':q['timed_out']});return not d['complete']
def film():
    turn();ST=stamp(f'{HERE}/still.cpp');save('film',{'build':ST,'films':{}})
    if not os.path.exists('out/verify/route.csv') or '--record' in sys.argv:print(world('after',[f'record out/verify/route.csv 30 {HERE}/route.txt'],64,64))
    shutil.copy('out/verify/route.csv',f'{EV}/route.csv');c='out/verify/route.csv';lv=int(opt('--level','2'))
    for w in ('before','after'):print(world(w,[f'film {CAP}/walk-{w}.mp4 {c} 30'],1920,1080,lv))
    # left half before, right half after: every pixel is as drawn, nothing is scaled
    B=os.path.basename(BEFORE).replace(':','');lab=lambda t,x:f"drawtext=fontfile={FONT}:text='{t}':x={x}:y=h-44:fontsize=22:fontcolor=white:box=1:boxcolor=black@0.55:boxborderw=8"
    wav=opt('--sound',None);snd=['-i',wav] if wav else [];ff('-i',f'{CAP}/walk-before.mp4','-i',f'{CAP}/walk-after.mp4',*snd,'-filter_complex',f"[0]crop=960:1080:480:0[a];[1]crop=960:1080:480:0[b];[a][b]hstack,drawbox=x=959:y=0:w=2:h=ih:color=white@0.8:t=fill,{lab('Before  '+B,24)},{lab('After  '+RUN,984)}[v]",'-map','[v]',*(['-map','2:a','-c:a','aac','-shortest'] if wav else []),'-c:v','h264_videotoolbox','-b:v','30M','-pix_fmt','yuv420p','-movflags','+faststart',f'{CAP}/walk-side-by-side.mp4')
    info={}
    for n in ('walk-before','walk-after','walk-side-by-side'):
        q=json.loads(sp.run(['ffprobe','-v','error','-show_streams','-show_format','-of','json',f'{CAP}/{n}.mp4'],capture_output=True,text=True).stdout);s=next(x for x in q['streams'] if x['codec_type']=='video');info[n]={'file':f'{CAP}/{n}.mp4','width':s['width'],'height':s['height'],'fps':s['r_frame_rate'],'seconds':round(float(q['format']['duration']),2),'sound':any(x['codec_type']=='audio' for x in q['streams']),'mb':round(int(q['format']['size'])/1e6,1),'upscaled':False,'level':['Low','Standard','High','Film'][lv]};i=info[n];i['pass']=i['width']>=1920 and i['height']>=1080 and i['width']*9==i['height']*16 and abs(i['seconds']-30)<.2
    save('film',{'build':ST,'films':info});print(json.dumps(info,indent=1))
def verdict(bad,todo):return 'NOT PASSED' if bad else 'NOT FINISHED' if todo else 'PASSED'
def report():
    views=json.load(open(f'{HERE}/views.json'))['views'];V={v['id']:v for v in views};o=[f'# Check of {RUN}','',f'{datetime.date.today()}, compared with `{BEFORE}`. Pictures and films are on this computer in `{CAP}/`; they include museum pictures and stay out of git.',''];bad=[];todo=[]
    def fresh(n,*checker):  # the record, if it was made from the files that are here now
        d=read(n)
        if d is None:todo.append(f'{n}: never run');return None
        if d.get('build')!=stamp(*checker):todo.append(f'{n}: the evidence is from another build, or from before builds were recorded');return None
        return d
    j=read('judgement');pic=fresh('pictures',f'{HERE}/still.cpp',f'{HERE}/views.json');K=['silhouette','placement','proportion','material','light']
    if j and pic and j.get('_build')!=pic['build']:todo.append('pictures: the judgement was made from another build');pic=None
    if pic:
        j=j or {};o+=['## Pictures','','| View | '+' | '.join(k.capitalize() for k in K)+' | What we see |','|---|'+'---|'*6]
        for i,v in V.items():
            if i not in pic['views'] or i not in j:todo.append(f'picture {v["name"]}: '+('not judged' if i in pic['views'] else 'not drawn'));continue
            q=j[i];g=[q.get(k) for k in K];word=lambda x:'pass' if x is True else '**fail**' if x is False else '–' if x=='n/a' else 'not judged'
            o.append(f'| {v["name"]} ({v["camera"]}) | '+' | '.join(map(word,g))+f' | {q.get("note","")} |');bad+=[f'{v["name"]}: {k}' for k,x in zip(K,g) if x is False];todo+=[f'{v["name"]}: {k}' for k,x in zip(K,g) if word(x)=='not judged']
            if v.get('conflict'):o.append(f'| | | | | | | *{v["conflict"]}* |')
    p=fresh('page',BROWSER)
    if p:
        o+=['','## In a real browser','',f'Load on the computer at the end: {p.get("load","not recorded")}.','']
        for k in parts_of():
            q=p['parts'].get(k)
            if not q:o.append(f'- **{k}**: not run');todo.append(f'browser {k}: not run');continue
            f=[x[4:].strip() for x in q['lines'] if x.startswith('FAIL')];n=sum(x.startswith('pass') for x in q['lines']);o.append(f'- **{k}**: {n} passed, {len(f)} failed'+(': '+'; '.join(f) if f else '')+('' if q.get('finished') else f'. **Did not finish** (exit {q.get("exit")})'));bad+=[f'browser {k}: {x}' for x in f]
            if not q.get('finished'):todo.append(f'browser {k}: stopped before its end')
    s=fresh('speed',PERF,f'{HERE}/goals.json')
    if s and not s.get('complete'):todo.append(f'speed: stopped before its end (exit {s.get("exit")})');s=None
    if s:
        o+=['','## Speed, memory and size','',('**Provisional:** the computer was busy, so these times are not a verdict.\n' if s['busy'] else ''),f'{s["machine"]["cpu"]}, {s["surface"]} pixels, {s["level"]}, load {s["machine"]["load_before"]} to {s["machine"]["load_after"]}.','','| What | Measured | Goal | |','|---|---|---|---|']+[f'| {r["name"]} | {"never" if r["value"] is None else r["value"]} {r["unit"]} | {"at least " if r.get("atLeast") else ""}{r["goal"]} {r["unit"]} | {"pass" if r["pass"] else "**fail**"} |' for r in s['results']];bad+=[f'speed: {r["name"]}'+(' (provisional)' if s['busy'] else '') for r in s['results'] if not r['pass']]
        if s['busy']:todo.append('speed: the computer was busy, so the times need measuring again')
    f=fresh('film',f'{HERE}/still.cpp')
    if f:
        f=f['films'];miss=[n for n in ('walk-before','walk-after','walk-side-by-side') if n not in f];todo+=['film '+n+': not made' for n in miss]
        o+=['','## The 30-second walk','','| File | Size | Seconds | Sound | |','|---|---|---|---|---|']+[f'| `{x["file"]}` | {x["width"]} x {x["height"]}, not enlarged, {x["level"]} | {x["seconds"]} | {"yes" if x["sound"] else "none"} | {"pass" if x["pass"] else "**fail**"} |' for x in f.values()];bad+=['film '+k for k,x in f.items() if not x['pass']]
    n=j.get('_summary',{}) if j else {};o+=['','## Biggest remaining issue','',n.get('issue','Not written yet.'),'','## Decision for Daniel','',n.get('decision','None.')]
    o[2:2]=['**Result: '+(verdict(bad,todo))+f'.** {len(bad)} failing, {len(todo)} not checked.','']
    if bad:o+=['','## Everything that failed','']+['- '+b for b in bad]
    if todo:o+=['','## Not checked','']+['- '+b for b in todo]
    open(f'{EV}/report.md','w').write('\n'.join(o)+'\n');print('\n'.join(o));return verdict(bad,todo)!='PASSED'
def selftest():return sp.run([sys.executable,'-I',f'{HERE}/selftest.py']).returncode
C={'pictures':pictures,'page':page,'speed':speed,'film':film,'report':report,'selftest':selftest}
if __name__=='__main__':
    if len(sys.argv)<2 or sys.argv[1] not in C:sys.exit(__doc__)
    if sys.argv[1]!='selftest':folders()
    sys.exit(1 if C[sys.argv[1]]() else 0)
