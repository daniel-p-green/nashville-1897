// Core tests: run the shipped wasm in Node with the drawing calls stubbed. Movement, limits, return, compare, boat, resize, build identity.
import fs from 'node:fs';import {execFileSync} from 'node:child_process';import path from 'node:path';import {fileURLToPath} from 'node:url';
const root=path.join(path.dirname(fileURLToPath(import.meta.url)),'..');process.chdir(root);let pass=0,fail=0;
const ok=(n,c,x='')=>{c?pass++:fail++;console.log(`${c?'pass':'FAIL'}  ${n}${x!==''?'  ['+x+']':''}`);};
let ids=0,passes=[];const env=new Proxy({},{get:(_,k)=>k==='gpuTarget'?(w,h,kind)=>kind<0?-kind:++ids:k==='gpuTexture'?()=>++ids:k==='gpuPass'?(t,w,h)=>{passes.push([t,w,h]);}:()=>0});
const m=new WebAssembly.Module(fs.readFileSync('web/shoreline.wasm'));ok('browser module imports only the drawing interface',WebAssembly.Module.imports(m).every(i=>i.module==='env'&&/^(gpu|pf)/.test(i.name)));
const X=new WebAssembly.Instance(m,{env}).exports;const ao=fs.readFileSync('web/ao.bin');let aoOK=0;
for(let i=0;i<X.appParts();i++){if(i===6){new Uint8Array(X.memory.buffer,X.aoPtr(),X.aoCount()).set(ao.subarray(8,8+X.aoCount()));aoOK=X.aoApply(ao.readUInt32LE(0),ao.readUInt32LE(4));}if(X.appInit(i)<0){ok('build part '+i,false);}}
const g=k=>X.get(k),P=()=>[g(0),g(1),g(2),g(3),g(4)],d=(a,b)=>Math.hypot(a[0]-b[0],a[2]-b[2]),run=s=>{for(let i=0;i<Math.round(s*60);i++)X.tick(1/60);},hold=(k,s)=>{X.key(k,1);run(s);X.key(k,0);run(.8);};
const hex=(X.worldHash()>>>0).toString(16).padStart(8,'0');const nat=execFileSync('./out/shoreline',['hash']).toString();ok('browser and native worlds are bit-identical',nat.includes(hex),hex);ok('baked light belongs to this world',aoOK===1);
X.resize(1280,720);X.frame();const s36=P();ok('first visit opens on the S36 camera',Math.abs(s36[0]-147.653)<.001&&Math.abs(s36[2]+163.18)<.001&&Math.abs(s36[1]-2.982)<.001&&Math.abs(s36[3]-.73133)<1e-4);
run(5);ok('standing still does not drift',d(P(),s36)<1e-4);
hold(3,2);const side=P();ok('steps sideways to the right',d(side,s36)>1.5,d(side,s36).toFixed(2)+' m');const f=[-Math.cos(.73133),Math.sin(.73133)];ok('sideways step is sideways',Math.abs((side[0]-s36[0])*f[0]+(side[2]-s36[2])*f[1])<.5);
X.action(0);X.look(Math.PI,0);const turned=P();ok('turns right round on the spot',d(turned,s36)<1e-4&&Math.abs(Math.abs(turned[3]-s36[3])-Math.PI)<.01);hold(0,1);ok('walks the way it now faces',(g(0)-s36[0])*f[0]+(g(2)-s36[2])*f[1]<-.4);
X.action(0);ok('return button restores S36 exactly',P().every((v,i)=>Math.abs(v-s36[i])<1e-5));
X.key(0,1);let t=0,l=P(),sp=0;while(t<3){X.tick(1/60);t+=1/60;if(t>2)sp=d(P(),l)*60;l=P();}X.key(0,0);ok('walks at a person’s pace',sp>1.1&&sp<1.65,sp.toFixed(2)+' m/s');
// random walk: never off walkable ground, never a jump, never lost
let bad=0,startOK=true,jump=0,eye=0,R=7;const rnd=()=>(R=(R*16807)%2147483647)/2147483647;
for(const start of [[147.65,-163.18],[168,-90],[172,-20]]){X.setMode(0);X.setPose(start[0],-99,start[1],rnd()*6,0);startOK&&=X.walkable(start[0],start[1])===1;let q=P();for(let n=0;n<240;n++){X.look((rnd()-.5)*2.4,0);X.key(0,1);X.key(4,rnd()<.4?1:0);const s=.4+rnd()*1.6;for(let i=0;i<s*60;i++){X.tick(1/60);const c=P();if(!X.walkable(c[0],c[2]))bad++;if(d(c,q)>.09||Math.abs(c[1]-q[1])>.12)jump++;if(Math.abs(c[1]-g(16)-1.5575)>.45)eye++;q=c;}}X.key(0,0);X.key(4,0);}
ok('random walks (12 min of walking) never leave the ground',startOK&&bad===0,bad);ok('no jumps in position or eye height',jump===0,jump);ok('eye stays at standing height (within one 0.45 m step)',eye===0,eye);
// compare returns you to where you were
X.action(0);hold(0,3);X.look(.6,-.1);const here=P();X.action(1);ok('compare moves to the photograph’s camera',d(P(),s36)<1e-5&&Math.abs(g(3)-s36[3])<1e-6);X.key(0,1);run(1);X.key(0,0);ok('compare holds still',d(P(),s36)<1e-5);X.action(2);ok('compare returns to the same place and heading',P().every((v,i)=>Math.abs(v-here[i])<1e-5));
// the crossing
run(1);X.setPose(149.2,-99,-166.2,0,0);ok('boat offered at the island step',X.nearBoat()===1);X.action(3);run(5);ok('aboard',X.nearBoat()===3&&g(17)>.15);run(22);ok('lands on the east bank on walkable ground',g(5)===0&&X.walkable(g(0),g(2))===1&&Math.abs(g(0)-170.7)<.5);ok('return trip offered',X.nearBoat()===2);X.action(3);run(.5);X.action(3);run(.1);ok('crossing can be skipped back to the island',g(5)===0&&X.walkable(g(0),g(2))===1&&g(0)<152);
X.action(3);run(4);X.action(0);ok('return works mid-crossing',P().every((v,i)=>Math.abs(v-s36[i])<1e-5)&&g(5)===0);
// resizing keeps the whole photograph framed
let fr=true;for(const [w,h] of [[1280,720],[390,844],[844,390],[768,1024],[320,568],[3840,1080]]){X.resize(w,h);X.frame();const tx=g(6),ty=g(7);if(tx<1220/3661-1e-4||ty<1295/3661-1e-4||Math.abs(tx/ty-w/h)>.01)fr=false;const b=passes.filter(p=>p[0]===-1).pop();if(b[1]!==w||b[2]!==h)fr=false;}ok('six window shapes keep the S36 frame uncropped and unstretched',fr);
// film
let mx=0,prev=null,cut=0;for(let i=0;i<=600;i++){X.filmPose(i/30);const c=P();if(prev){const v=d(c,prev)*30;if(v>5)cut++;else mx=Math.max(mx,v);}prev=c;}ok('rehearsal has one cut and never exceeds walking pace',cut===1&&mx<1.45,mx.toFixed(2)+' m/s');X.action(5);
console.log(`\n${pass} passed, ${fail} failed`);console.log(`world: ${g(12)} vertices, ${g(13)} triangles, ${g(14)} placed instances; wasm memory ${(X.memory.buffer.byteLength/1048576).toFixed(0)} MB`);process.exit(fail?1:0);
