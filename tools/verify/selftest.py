#!/usr/bin/env python3
"""Proves the report cannot pass on checks that crashed, were left out, or belong to another build. No browser needed; under a minute.
Each case starts from complete, passing evidence, so a careless report would say PASSED."""
import sys,os,json,shutil,tempfile,io,contextlib,importlib.util
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..'));sys.dont_write_bytecode=True
sys.argv=['verify.py','report','--run','selftest'];sp=importlib.util.spec_from_file_location('verify','tools/verify/verify.py');v=importlib.util.module_from_spec(sp);sp.loader.exec_module(v)
T=tempfile.mkdtemp(prefix='nashville-selftest-');v.EV=f'{T}/ev';v.CAP=f'{T}/cap';v.folders();v.chromium=lambda:'none';fails=0
GOOD="const k=process.argv[4];console.log('pass  '+k+' works');console.log('\\n1 passed, 0 failed');"
HEAD='// OUTDIR [walk|map|sound]\n'
def js(n,t):open(f'{T}/{n}','w').write(t);return f'{T}/{n}'
def page(body,parts=None):
    v.BROWSER=js('browser.mjs',HEAD+body);sys.argv=['verify.py','page']+(['--parts',parts] if parts else []);return quiet(v.page)
def speed(body):v.PERF=js('perf.mjs',body);sys.argv=['verify.py','speed'];return quiet(v.speed)
def quiet(f):
    with contextlib.redirect_stdout(io.StringIO()):return f()
SPEED="import fs from'node:fs';fs.writeFileSync(process.argv[3],JSON.stringify({complete:true,busy:false,level:'High',surface:'1 x 1',machine:{cpu:'x',load_before:0,load_after:0},results:[{name:'t',value:1,goal:2,unit:'s',pass:true}]}));"
kept=f'{T}/good'
def everything():
    if os.path.isdir(kept):shutil.rmtree(v.EV);shutil.copytree(kept,v.EV);v.BROWSER=js('browser.mjs',HEAD+GOOD);v.PERF=js('perf.mjs',SPEED);return
    ST=v.stamp('tools/verify/still.cpp','tools/verify/views.json');V=[x['id'] for x in json.load(open('tools/verify/views.json'))['views']];K=['silhouette','placement','proportion','material','light']
    v.save('pictures',{'build':ST,'views':V});v.save('judgement',{'_build':ST,**{i:{**{k:True for k in K},'note':''} for i in V}})
    v.save('film',{'build':v.stamp('tools/verify/still.cpp'),'films':{n:{'file':n,'width':1920,'height':1080,'level':'High','seconds':30,'sound':True,'pass':True} for n in('walk-before','walk-after','walk-side-by-side')}});page(GOOD);speed(SPEED);shutil.copytree(v.EV,kept)
def says(name,want,part=''):
    global fails
    code=quiet(v.report);t=open(f'{v.EV}/report.md').read();got=t.split('**Result: ')[1].split('.')[0];ok=got in want and part in t and bool(code)==(got!='PASSED');fails+=not ok;print(f'{"pass" if ok else "FAIL"}  {name}  [{got}]')
N=('NOT FINISHED','NOT PASSED')
everything();says('complete, good evidence passes',('PASSED',))
page("console.log('pass  walking');process.kill(process.pid,'SIGKILL');");says('a killed browser',N,'stopped before its end')
everything();page('');says('a check that says nothing at all',N,'stopped before its end')
everything();page("console.log('pass  a');process.exit(0);",'map');says('one section ends early, the others are good',N,'browser map: stopped')
everything();page("console.log('pass  a');console.log('\\n5 passed, 0 failed');");says('a count that does not match what was printed',N)
everything();page("console.log('pass  a');console.log('\\n1 passed, 0 failed');process.exit(1);");says('a good count but an error on the way out',N)
everything();d=v.read('page');del d['parts']['sound'];v.save('page',d);says('a missing section',N,'browser sound: not run')
everything();page(GOOD,'walk');says('one section run again on the same build keeps the others',('PASSED',))
everything();page(GOOD+'// changed','walk');says('one section run after a change does not borrow the rest',N,'browser map: not run')
everything();speed("console.error('boom');process.exit(1);");says('a failed speed run after a good one',N,'speed: stopped before its end')
everything();speed("process.exit(0);");says('a speed run that writes nothing',N,'speed: stopped before its end')
everything();speed(SPEED+"process.kill(process.pid,'SIGKILL');");says('a speed run killed after writing',N,'speed: stopped before its end')
everything();speed(SPEED.replace('busy:false','busy:true'));says('times taken on a busy computer',N,'need measuring again')
everything();open(f'{v.EV}/speed.json','w').write('{"complete":');says('a half-written record',N)
everything();old=v.stamp;v.stamp=lambda *a:old(*a)[::-1];says('good evidence from another build',N,'another build');v.stamp=old
everything();d=v.read('page');del d['build'];v.save('page',d);says('evidence from before builds were recorded',N,'before builds were recorded')
everything();d=v.read('judgement');del d['s36'];v.save('judgement',d);says('a view nobody judged',N,'not judged')
everything();d=v.read('pictures');d['views'].remove('s36');v.save('pictures',d);says('a view that was not drawn',N,'not drawn')
everything();os.remove(f'{v.EV}/film.json');says('no film',N,'film: never run')
everything();page("console.log('FAIL  a');console.log('\\n0 passed, 1 failed');process.exit(1);",'walk');says('an ordinary failure',('NOT PASSED',))
shutil.rmtree(T);print(f'\n{fails} wrong');sys.exit(1 if fails else 0)
