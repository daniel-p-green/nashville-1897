// Sound for the fairground. The model (src/sound.hpp) makes every sample and decides every level; this file asks for it in small pieces, plays it, and turns it on and off.
// Nothing is created until the visitor clicks or presses a key. Then it is on, V or the button mutes it, and the browser remembers the choice.
'use strict';(()=>{
const BEDS=[[0,11],[0,12],[1,21],[1,22],[2,31],[2,32],[2,33],[4,41],[3,51],[3,61,1],[5,71],[6,81]],BRIGHT=new Set([1,3]); // [kind, seed, variant] in the order of the mix in sound.hpp
const SLICE=512,AHEAD=3.2,CHUNK=1.5,OVER=.02,HZ=15,LEVEL=.6;
// the same engine plays live and, for checking, into an OfflineAudioContext
function Engine(ctx){
 const rate=ctx.sampleRate>50000?ctx.sampleRate/2:ctx.sampleRate,low=rate/2,now=()=>ctx.currentTime;
 const master=ctx.createGain(),soft=ctx.createWaveShaper(),send=ctx.createGain(),air=ctx.createGain(),hall=ctx.createGain(),open=ctx.createConvolver(),roof=ctx.createConvolver();
 {const c=new Float32Array(4097);for(let i=0;i<4097;i++){const x=(i/2048-1),a=Math.abs(x);c[i]=Math.sign(x)*(a<.6?a:.6+.3*Math.tanh((a-.6)/.3));}soft.curve=c;} // straight up to 0.6, then bends, never past 0.9
 master.gain.value=0;air.gain.value=1;hall.gain.value=0;send.connect(air).connect(open).connect(master);send.connect(hall).connect(roof).connect(master);master.connect(soft);
 const strip=()=>{const g=ctx.createGain(),f=ctx.createBiquadFilter(),p=ctx.createStereoPanner(),s=ctx.createGain();g.gain.value=0;s.gain.value=0;f.type='lowpass';f.Q.value=-3;g.connect(f).connect(p).connect(master);p.connect(s).connect(send);return{g,f,p,s};};
 const beds=BEDS.map(([kind,seed,q=0],slot)=>{const r=BRIGHT.has(kind)?rate:low,over=Math.round(OVER*low)*(r/low);return{slot,kind,seed,q,rate:r,over,len:over*Math.round(CHUNK/OVER)+over,...strip(),on:false,opened:false,buf:null,at:0,end:0,tail:new Float32Array(over),wet:false};});
 let X=null,mem=null,seed=1,job=null,rooms=[],prep=true,since=1,mix=null;const pool=new Map(),want=new Map(),stat={played:0,missed:0,late:0,busy:0};
 const view=(p,n)=>{if(!mem||mem.buffer!==X.memory.buffer)mem=new Float32Array(X.memory.buffer);return mem.subarray(p>>2,(p>>2)+n);};
 const reset=x=>{X=x;mem=null;job=null;prep=true;since=1;for(const b of beds){b.opened=false;b.buf=null;b.end=0;}};
 // one slice of one bed; a finished piece is scheduled to overlap the last by a fiftieth of a second, both fading, so the join cannot click
 function bedSlice(b){if(!b.opened){X.soundOpen(b.slot,b.kind,b.seed+97*seed++,b.rate,b.q);b.opened=true;b.wet=false;}
  if(!b.buf){b.buf=ctx.createBuffer(1,b.len,b.rate);b.data=b.buf.getChannelData(0);b.at=0;if(b.wet){b.data.set(b.tail);b.at=b.over;}}
  const n=Math.min(SLICE,b.len-b.at);b.data.set(view(X.soundRender(b.slot,n),n),b.at);b.at+=n;if(b.at<b.len)return;
  const d=b.data,o=b.over,e=b.len-o;b.tail.set(d.subarray(e));for(let i=0;i<o;i++){const u=(i+.5)/o;d[i]*=u;d[e+i]*=1-u;}
  const t=now();if(b.end<t+.03){if(b.wet&&b.end)stat.late++;b.end=Math.ceil((t+.06)*low)/low;}const s=ctx.createBufferSource();s.buffer=b.buf;s.connect(b.g);s.onended=()=>s.disconnect();s.start(b.end);b.end+=e/b.rate;b.wet=true;b.buf=null;}
 // the single sounds: a few of each kept ready, each one made fresh and played once
 const have=k=>pool.get(k)?.length||0;
 const jobFor=k=>{const kind=k<20?7:k===20?8:9,q=k<10?k:k<20?k-10+.5:0,slot=12,n=X.soundOpen(slot,kind,seed++*7+3,rate,q);const buf=ctx.createBuffer(1,n,rate);return{k,slot,n,at:0,buf,data:buf.getChannelData(0)};};
 function jobSlice(){const j=job,n=Math.min(SLICE,j.n-j.at);j.data.set(view(X.soundRender(j.slot,n),n),j.at);j.at+=n;if(j.at<j.n)return;job=null;if(j.room===undefined){if(!pool.has(j.k))pool.set(j.k,[]);pool.get(j.k).push(j.buf);}
  else{rooms.push(j.data);if(rooms.length===2||rooms.length===4){const b=ctx.createBuffer(2,j.n,rate);b.copyToChannel(rooms[rooms.length-2],0);b.copyToChannel(rooms[rooms.length-1],1);(rooms.length===2?open:roof).buffer=b;}}}
 const roomJob=()=>{const q=rooms.length>>1,n=X.soundOpen(13,10,900+rooms.length,rate,q);return{room:q,slot:13,n,at:0,data:new Float32Array(n)};};
 function work(){if(job){jobSlice();return true;}
  let worst=null;for(const b of beds)if(b.on&&(!worst||b.end<worst.end))worst=b;const t=now(),short=worst?worst.end-t:9;
  for(const[k,n]of want)if(n&&!have(k)&&(k<20||short>1)){job=jobFor(k);return true;}
  if(short<1){bedSlice(worst);return true;}if(rooms.length<4){job=roomJob();return true;}if(prep){prep=!!X.soundPrep(400);return true;}
  for(const[k,n]of want)if(have(k)<n){job=jobFor(k);return true;}if(short<AHEAD){bedSlice(worst);return true;}return false;}
 const glide=(p,v,t,tau=.12)=>p.setTargetAtTime(v,t,tau);
 function levels(){const m=view(X.soundMix(),BEDS.length*4+8),t=now();mix=m;for(const b of beds){const k=b.slot*4,g=m[k];if(g>.002&&!b.on){b.on=true;b.end=0;}else if(b.on&&g<=.0005&&!b.buf)b.on=false;glide(b.g.gain,g*LEVEL,t);glide(b.p.pan,m[k+1],t);glide(b.f.frequency,Math.min(m[k+2],rate*.45),t);glide(b.s.gain,m[k+3],t);}
  const k=BEDS.length*4;glide(air.gain,.9*(1-m[k]),t,.3);glide(hall.gain,1.1*m[k],t,.3);for(let i=0;i<4;i++){want.set(i,m[k+1+i]);want.set(i+10,Math.max(1,m[k+1+i]-1));}want.set(20,m[k+5]);want.set(21,m[k+6]);}
 function moment(type,gain,pan,cut,wet,speed){const near=type<4?type+10:type<20&&type>9?type-10:-1,k=type===4?20:type===5?21:type;let b=pool.get(k)?.shift()||pool.get(near)?.shift();if(!b){stat.missed++;return;}
  const s=ctx.createBufferSource(),c=strip();s.buffer=b;s.playbackRate.value=speed;c.g.gain.value=gain*LEVEL;c.p.pan.value=pan;c.f.frequency.value=Math.min(cut,rate*.45);c.s.gain.value=wet;s.connect(c.g);s.onended=()=>{s.disconnect();c.g.disconnect();c.f.disconnect();c.p.disconnect();c.s.disconnect();};s.start(now());stat.played++;}
 return{ctx,master,out:soft,stat,rate,beds,get ready(){return beds.every(b=>!b.on||b.wet);},ahead:()=>Math.min(...beds.filter(b=>b.on).map(b=>b.end-now())),stock:()=>Object.fromEntries([...pool].map(([k,v])=>[k,v.length])),mix:()=>[...mix],
  frame(x,dt,budget){if(x!==X)reset(x);if((since+=dt)>=1/HZ){since=0;levels();}
   const n=X.soundTick(Math.min(dt,.1));if(n){const e=[...view(X.soundEvents(),n*6)];for(let i=0;i<n;i++)moment(...e.slice(i*6,i*6+6));}
   if(budget===Infinity){while(work());return;}const t0=performance.now();for(let i=0;i<28&&performance.now()-t0<budget;i++)if(!work())break;}};
}
// ---------------- on, off, hidden, remembered ----------------
let choice=null;try{choice=localStorage.getItem('sound');}catch{}
let want=choice!=='off',held=false,E=null,awake=false,first=true,timer=0,last=0,sum=0,frames=0,peak=0,meter=null;const btn=document.getElementById('sound');if(!btn){window.__sound={Engine};return;}
const paint=()=>{btn.querySelector('b').textContent=want?'on':'off';};
const allowed=()=>want&&!held&&!document.hidden&&!!window.__shore&&!!window.__ready&&!document.body.classList.contains('arriving');
function settle(){if(!E)return;const c=E.ctx,on=allowed();if(on===awake)return;awake=on;clearTimeout(timer);const g=E.master.gain,t=c.currentTime;g.cancelScheduledValues(t);g.setValueAtTime(g.value,t);
 if(on){c.resume().catch(()=>{});g.linearRampToValueAtTime(1,t+(first?2.5:.5));first=false;}else{g.linearRampToValueAtTime(0,t+.3);timer=setTimeout(()=>{if(!awake)c.suspend().catch(()=>{});},420);}}
function begin(){if(E||!want)return;const A=window.AudioContext||window.webkitAudioContext;if(!A){btn.hidden=true;return;}try{E=Engine(new A({latencyHint:'interactive'}));}catch{btn.hidden=true;return;}E.out.connect(E.ctx.destination);meter=E.ctx.createAnalyser();meter.fftSize=2048;E.out.connect(meter);settle();if(!awake)E.ctx.suspend().catch(()=>{});requestAnimationFrame(loop);}
function set(on){want=on;try{localStorage.setItem('sound',on?'on':'off');}catch{}paint();begin();settle();}
const toggle=()=>{if(want&&!E)set(true);else set(!want);}; // the first press of all starts it
function loop(ts){requestAnimationFrame(loop);const dt=last?Math.min((ts-last)/1000,.25):0;last=ts;settle();if(!awake||E.ctx.state!=='running')return;const t0=performance.now();E.frame(window.__shore,dt,Math.min(.36,.22*Math.max(1,dt*60)));const ms=performance.now()-t0;sum+=ms;frames++;if(frames>30)peak=Math.max(peak,ms);}
btn.addEventListener('click',e=>{if(e.isTrusted){toggle();e.stopPropagation();}});
addEventListener('keydown',e=>{if(e.code==='KeyV'&&e.isTrusted&&!e.repeat&&!e.ctrlKey&&!e.metaKey&&!e.altKey&&!/^(INPUT|TEXTAREA|SELECT)$/.test(e.target.tagName||'')){toggle();e.stopPropagation();}},true);
const gesture=e=>{if(!e.isTrusted||e.key==='Escape')return;if(btn.contains(e.target)||e.code==='KeyV')return;begin();if(E&&awake&&E.ctx.state==='suspended')E.ctx.resume().catch(()=>{});};
for(const n of['pointerup','click','keydown','touchend'])addEventListener(n,gesture,{capture:true,passive:true});
document.addEventListener('visibilitychange',()=>{last=0;settle();});addEventListener('pagehide',()=>{if(E)E.ctx.suspend().catch(()=>{});awake=false;});addEventListener('pageshow',()=>{last=0;settle();});
paint();
// hold(true) keeps it silent for as long as a page needs (an opening film, say); state() is for the tests
window.__sound={Engine,hold(on){held=!!on;settle();},state(){let p=0,r=0;if(meter&&E.ctx.state==='running'){const a=new Float32Array(2048);meter.getFloatTimeDomainData(a);for(const v of a){p=Math.max(p,Math.abs(v));r+=v*v/2048;}}return{want,made:!!E,places:E&&E.ready?Object.fromEntries(['wind','','leaves','','murmur','','','lake','fountain','fall','flags','band'].map((n,i)=>[n,E.mix()[i*4]]).filter(a=>a[0])):null,awake,ctx:E?E.ctx.state:'none',peak:p,level:Math.sqrt(r),cost:frames?sum/frames:0,worst:peak,frames,...(E?{ahead:E.ready?E.ahead():0,stock:E.stock(),...E.stat}:{})};}};
})();
