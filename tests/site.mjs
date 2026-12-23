// Whole-site tests: every landmark stop stands on open ground, all of them can be walked between, collision holds on a long random walk.
import fs from 'node:fs';import path from 'node:path';import {fileURLToPath} from 'node:url';import vm from 'node:vm';
const root=path.join(path.dirname(fileURLToPath(import.meta.url)),'..');process.chdir(root);let pass=0,fail=0;const ok=(n,c,x='')=>{c?pass++:fail++;console.log(`${c?'pass':'FAIL'}  ${n}${x!==''?'  ['+x+']':''}`);};
let ids=0;const env=new Proxy({},{get:(_,k)=>k==='gpuTarget'?(w,h,kind)=>kind<0?-kind:++ids:k==='gpuTexture'?()=>++ids:()=>0});
const X=new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync('web/shoreline.wasm')),{env}).exports;for(let i=0;i<X.appParts();i++)if(X.appInit(i)<0)ok('build part '+i,false);X.resize(1280,720);X.frame();
const win={};vm.runInNewContext(fs.readFileSync('web/places.js','utf8'),{window:win});const P=win.PLACES,MX=p=>[(p[0]-643.6)*.9237,(p[1]-571.4)*.9237];
ok('page and engine list the same buildings',X.siteCount()===win.SITES.length,X.siteCount());
const src=fs.readFileSync('src/plants.hpp','utf8').match(/SIGHT\[\]\[4\]=\{(.*?)\};/)[1].match(/\{[^}]*\}/g).map(s=>s.slice(1,-1).split(',').map(Number));
const miss=P.filter(p=>p.eye&&!src.some(s=>s[0]===p.eye[0]&&s[1]===p.eye[1]&&s[2]===p.look[0]&&s[3]===p.look[1])).map(p=>p.id);ok('sight lines are kept clear for every stop',miss.length===0,miss.join(' '));
const blocked=P.filter(p=>{const[x,z]=p.eye?MX(p.eye):p.world;return X.walkable(x,z)!==1;}).map(p=>p.id);ok('all stops stand on open ground',blocked.length===0,blocked.join(' ')||P.length+' stops');
// flood the grounds from the gate at one-metre steps
const W=1260,H=945,ox=-580,oz=-490,seen=new Uint8Array(W*H),q=new Int32Array(W*H);const g0=MX(P[0].eye),at=(x,z)=>Math.round(z-oz)*W+Math.round(x-ox);let a=0,b=0;q[b++]=at(...g0);seen[q[0]]=1;const walk=(x,z)=>X.walkable(x,z)===1;
const flood=()=>{while(a<b){const k=q[a++],i=k%W,j=(k-i)/W;for(const[u,v]of[[1,0],[-1,0],[0,1],[0,-1]]){const I=i+u,J=j+v,n=J*W+I;if(I<0||J<0||I>=W||J>=H||seen[n])continue;const x=I+ox,z=J+oz;if(!walk(x,z)||!walk(x-u*.5,z-v*.5))continue;seen[n]=1;q[b++]=n;}}};flood();
const near=(x,z)=>{for(let u=-2;u<=2;u++)for(let v=-2;v<=2;v++)if(seen[at(x+u,z+v)])return true;return false;};
const E=[170.7,-122],I=[147.653,-163.18];ok('the ferry landing can be reached on foot from the gate',near(...E));const land=b;X.setMode(0);X.setPose(169.4,-99,-122,0,0);X.tick(1/60);const offered=X.nearBoat()>0;X.action(3);for(let i=0;i<60*30;i++)X.tick(1/60);const ix=X.get(0),iz=X.get(2);ok('the ferry carries a visitor to the garden island',offered&&Math.hypot(ix-I[0],iz-I[1])<8&&walk(ix,iz),`${ix.toFixed(1)}, ${iz.toFixed(1)}`);if(offered&&near(...E)){const n=at(ix,iz);if(!seen[n]){seen[n]=1;q[b++]=n;flood();}}
const cut=P.filter(p=>!near(...(p.eye?MX(p.eye):p.world))).map(p=>p.id);ok('every stop can be reached from the gate, on foot or by the ferry',cut.length===0,cut.join(' ')||b+' m2 of open ground');
const bad=[];for(let i=0;i<X.siteCount();i++){const x=X.siteGet(i,0),z=X.siteGet(i,2),y=X.siteGet(i,3),hx=X.siteGet(i,4),hz=X.siteGet(i,5),c=Math.cos(y),s=Math.sin(y);let r=false;for(let u=-hx-6;u<=hx+6&&!r;u+=1)for(const v of[-hz-5,-hz-3,hz+3,hz+5])if(near(x+u*c-v*s,z+u*s+v*c)){r=true;break;}if(!r)bad.push(win.SITES[i][0]);}ok('every building can be walked up to',bad.length===0,bad.join(' ')||X.siteCount()+' buildings');
fs.writeFileSync('logs/reachable.bin',seen);
// hurried random walks from every stop
let R=11,off=0,jump=0,far=0;const rnd=()=>(R=(R*16807)%2147483647)/2147483647;for(const p of P){const[x,z]=p.eye?MX(p.eye):p.world;X.setMode(0);X.setPose(x,-99,z,rnd()*6,0);X.key(4,1);X.key(0,1);let q0=[X.get(0),X.get(1),X.get(2)],n0=q0;for(let n=0;n<40;n++){X.look((rnd()-.5)*1.8,0);for(let i=0;i<60;i++){X.tick(1/60);const c=[X.get(0),X.get(1),X.get(2)];if(X.walkable(c[0],c[2])!==1)off++;if(Math.hypot(c[0]-q0[0],c[2]-q0[2])>.09)jump++;q0=c;}}X.key(0,0);X.key(4,0);far+=Math.hypot(q0[0]-n0[0],q0[2]-n0[2]);}
ok('random walks from all stops stay on open ground',off===0,off);ok('no jumps',jump===0,jump);ok('walks get somewhere',far/P.length>12,(far/P.length).toFixed(0)+' m from the start on average');
console.log(`\n${pass} passed, ${fail} failed`);process.exit(fail?1:0);
