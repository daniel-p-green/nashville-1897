// The page around the C++ world: loads it, hands it WebGL2 and input, and draws the arrival, map and place cards. No scene code lives here.
(()=>{'use strict';
const $=i=>document.getElementById(i),cv=$('view');let gl,X,mem,running=false,last=0,loading=false,dpr=1;
const T={progs:[],meshes:[0],insts:[0],texs:[0],tgts:[0],locs:new Map(),arr:new Set()};
const str=(p,n)=>new TextDecoder().decode(new Uint8Array(mem.buffer,p,n));
const env={pfLog:(p,n,v)=>console.log(str(p,n),v),
 gpuProgram(vp,vl,fp,fl){const mk=(t,s)=>{const o=gl.createShader(t);gl.shaderSource(o,'#version 300 es\nprecision highp float;precision highp int;precision highp sampler2D;precision highp sampler2DArray;precision highp sampler2DShadow;\n'+s);gl.compileShader(o);if(!gl.getShaderParameter(o,gl.COMPILE_STATUS)&&!gl.isContextLost())throw Error('shader: '+gl.getShaderInfoLog(o));return o;};
  const p=gl.createProgram();gl.attachShader(p,mk(gl.VERTEX_SHADER,str(vp,vl)));gl.attachShader(p,mk(gl.FRAGMENT_SHADER,str(fp,fl)));gl.linkProgram(p);if(!gl.getProgramParameter(p,gl.LINK_STATUS)&&!gl.isContextLost())throw Error('link: '+gl.getProgramInfoLog(p));gl.useProgram(p);['uSh0','uSh1','uMask','uMaskI','uFascia','uSign','uRefl','uAlb','uNrm','uLamp','uCol','uDep','uAO','uBloom','uSky','uSh2'].forEach((n,i)=>gl.uniform1i(gl.getUniformLocation(p,n),i));gl.uniform1i(gl.getUniformLocation(p,'uSh3'),10);T.progs.push(p);return T.progs.length-1;},
 gpuMesh(v,vb,i,n){const vao=gl.createVertexArray();gl.bindVertexArray(vao);gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ARRAY_BUFFER,new Uint8Array(mem.buffer,v,vb),gl.STATIC_DRAW);gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,new Uint8Array(mem.buffer,i,n*4),gl.STATIC_DRAW);
  gl.vertexAttribPointer(0,3,gl.FLOAT,false,28,0);gl.vertexAttribPointer(1,3,gl.BYTE,true,28,12);gl.vertexAttribPointer(2,1,gl.UNSIGNED_BYTE,false,28,15);gl.vertexAttribPointer(3,4,gl.UNSIGNED_BYTE,true,28,16);gl.vertexAttribPointer(4,2,gl.FLOAT,false,28,20);for(let k=0;k<8;k++)gl.enableVertexAttribArray(k);for(let k=5;k<8;k++)gl.vertexAttribDivisor(k,1);T.meshes.push(vao);return T.meshes.length-1;},
 gpuInstances(d,b){const o=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,o);gl.bufferData(gl.ARRAY_BUFFER,new Uint8Array(mem.buffer,d,b),gl.STATIC_DRAW);T.insts.push(o);return T.insts.length-1;},
 gpuInstanceWrite(i,first,d,b){gl.bindBuffer(gl.ARRAY_BUFFER,T.insts[i]);gl.bufferSubData(gl.ARRAY_BUFFER,first*32,new Uint8Array(mem.buffer,d,b));},
 gpuTexture(w,h,d,rep){const t=gl.createTexture();gl.bindTexture(gl.TEXTURE_2D,t);gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA8,w,h,0,gl.RGBA,gl.UNSIGNED_BYTE,new Uint8Array(mem.buffer,d,w*h*4));gl.generateMipmap(gl.TEXTURE_2D);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR);const W=rep?gl.REPEAT:gl.CLAMP_TO_EDGE;gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,W);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,W);T.texs.push(t);T.tgts.push(0);return T.texs.length-1;},
 gpuTarget(w,h,kind){const id=kind<0?-kind:0;if(id)kind=T.tgts[id].kind;const dep=kind===1;if(id){gl.deleteTexture(T.texs[id]);gl.deleteRenderbuffer(T.tgts[id].rb);gl.deleteFramebuffer(T.tgts[id].fbo);}const t={fbo:gl.createFramebuffer(),kind},x=gl.createTexture();gl.bindFramebuffer(gl.FRAMEBUFFER,t.fbo);gl.bindTexture(gl.TEXTURE_2D,x);
  if(dep){gl.texImage2D(gl.TEXTURE_2D,0,gl.DEPTH_COMPONENT24,w,h,0,gl.DEPTH_COMPONENT,gl.UNSIGNED_INT,null);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_COMPARE_MODE,gl.COMPARE_REF_TO_TEXTURE);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_COMPARE_FUNC,gl.LEQUAL);}else gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA8,w,h,0,gl.RGBA,gl.UNSIGNED_BYTE,null);
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.LINEAR);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,gl.LINEAR);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);if(kind===2){gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,gl.REPEAT);gl.generateMipmap(gl.TEXTURE_2D);}
  if(dep){gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,gl.TEXTURE_2D,x,0);gl.drawBuffers([gl.NONE]);}else{gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,gl.TEXTURE_2D,x,0);if(kind===0){t.rb=gl.createRenderbuffer();gl.bindRenderbuffer(gl.RENDERBUFFER,t.rb);gl.renderbufferStorage(gl.RENDERBUFFER,gl.DEPTH_COMPONENT24,w,h);gl.framebufferRenderbuffer(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,gl.RENDERBUFFER,t.rb);}}
  if(id){T.texs[id]=x;T.tgts[id]=t;return id;}T.texs.push(x);T.tgts.push(t);return T.texs.length-1;},
 gpuArray(s,n){const t=gl.createTexture(),A=gl.TEXTURE_2D_ARRAY;gl.bindTexture(A,t);gl.texStorage3D(A,Math.log2(s)+1|0,gl.RGBA8,s,s,n);gl.texParameteri(A,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR);gl.texParameteri(A,gl.TEXTURE_MAG_FILTER,gl.LINEAR);const x=gl.getExtension('EXT_texture_filter_anisotropic');if(x)gl.texParameterf(A,x.TEXTURE_MAX_ANISOTROPY_EXT,Math.min(small?4:8,gl.getParameter(x.MAX_TEXTURE_MAX_ANISOTROPY_EXT)));T.texs.push(t);T.tgts.push(0);T.arr.add(T.texs.length-1);return T.texs.length-1;},
 gpuLayer(t,l,s){for(let u=0;u<16;u++){gl.activeTexture(gl.TEXTURE0+u);gl.bindTexture(gl.TEXTURE_2D_ARRAY,null);}T.lf=T.lf||gl.createFramebuffer();gl.bindFramebuffer(gl.FRAMEBUFFER,T.lf);gl.framebufferTextureLayer(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,T.texs[t],0,l);gl.viewport(0,0,s,s);gl.disable(gl.SAMPLE_ALPHA_TO_COVERAGE);},
 gpuMips(t){const k=T.arr.has(t)?gl.TEXTURE_2D_ARRAY:gl.TEXTURE_2D;gl.activeTexture(gl.TEXTURE0);gl.bindTexture(k,T.texs[t]);gl.generateMipmap(k);},
 gpuScene(w,h){const c=T.sc;if(c){for(const f of[c.ms,c.rs])gl.deleteFramebuffer(f);for(const r of[c.c,c.d])gl.deleteRenderbuffer(r);gl.deleteTexture(T.texs[c.id]);gl.deleteTexture(T.texs[c.id+1]);}else{T.texs.push(0,0);T.tgts.push(0,0);}const id=c?c.id:T.texs.length-2,s=T.sc={id,w,h};
  const tx=d=>{const t=gl.createTexture(),f=d?gl.NEAREST:gl.LINEAR;gl.bindTexture(gl.TEXTURE_2D,t);gl.texStorage2D(gl.TEXTURE_2D,1,d?gl.DEPTH_COMPONENT24:gl.RGBA8,w,h);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,f);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,f);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);return t;};T.texs[id]=tx(0);T.texs[id+1]=tx(1);
  const rb=(f,a)=>{const r=gl.createRenderbuffer();gl.bindRenderbuffer(gl.RENDERBUFFER,r);gl.renderbufferStorageMultisample(gl.RENDERBUFFER,4,f,w,h);gl.framebufferRenderbuffer(gl.FRAMEBUFFER,a,gl.RENDERBUFFER,r);return r;};s.ms=gl.createFramebuffer();gl.bindFramebuffer(gl.FRAMEBUFFER,s.ms);s.c=rb(gl.RGBA8,gl.COLOR_ATTACHMENT0);s.d=rb(gl.DEPTH_COMPONENT24,gl.DEPTH_ATTACHMENT);
  s.rs=gl.createFramebuffer();gl.bindFramebuffer(gl.FRAMEBUFFER,s.rs);gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,gl.TEXTURE_2D,T.texs[id],0);gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,gl.TEXTURE_2D,T.texs[id+1],0);return id;},
 gpuResolve(){const c=T.sc;gl.bindFramebuffer(gl.READ_FRAMEBUFFER,c.ms);gl.bindFramebuffer(gl.DRAW_FRAMEBUFFER,c.rs);gl.blitFramebuffer(0,0,c.w,c.h,0,0,c.w,c.h,gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT,gl.NEAREST);},
 gpuPass(t,w,h,r,g,b){for(let u=0;u<16;u++){gl.activeTexture(gl.TEXTURE0+u);gl.bindTexture(gl.TEXTURE_2D,null);}gl.bindFramebuffer(gl.FRAMEBUFFER,t===-2?T.sc.ms:t<0?null:T.tgts[t].fbo);gl.viewport(0,0,w,h);gl.depthMask(true);gl.disable(gl.POLYGON_OFFSET_FILL);gl.disable(gl.SAMPLE_ALPHA_TO_COVERAGE);gl.colorMask(true,true,true,true);gl.clearColor(r,g,b,1);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);},
 gpuUse:p=>gl.useProgram(T.progs[p]),gpuBind:(u,t)=>{gl.activeTexture(gl.TEXTURE0+u);gl.bindTexture(T.arr.has(t)?gl.TEXTURE_2D_ARRAY:gl.TEXTURE_2D,T.texs[t]);},
 gpuVec:(p,n,l,v,c)=>gl.uniform4fv(loc(p,n,l),new Float32Array(mem.buffer,v,4*c)),gpuMat:(p,n,l,m,c)=>gl.uniformMatrix4fv(loc(p,n,l),false,new Float32Array(mem.buffer,m,16*c)),
 gpuState(dw,off){gl.enable(gl.DEPTH_TEST);gl.depthFunc(gl.LEQUAL);gl.depthMask(!!dw);if(off&2)gl.enable(gl.SAMPLE_ALPHA_TO_COVERAGE);else gl.disable(gl.SAMPLE_ALPHA_TO_COVERAGE);gl.colorMask(true,true,true,!(off&2));if(off&1){gl.enable(gl.POLYGON_OFFSET_FILL);gl.polygonOffset(1.6,2.5);}else gl.disable(gl.POLYGON_OFFSET_FILL);},
 gpuDraw(m,first,count,inst,i0,n){gl.bindVertexArray(T.meshes[m]);gl.bindBuffer(gl.ARRAY_BUFFER,T.insts[inst]);const o=i0*32;gl.vertexAttribPointer(5,4,gl.FLOAT,false,32,o);gl.vertexAttribPointer(6,3,gl.FLOAT,false,32,o+16);gl.vertexAttribPointer(7,4,gl.UNSIGNED_BYTE,true,32,o+28);gl.drawElementsInstanced(gl.TRIANGLES,count,gl.UNSIGNED_INT,first*4,n);}};
function loc(p,n,l){const k=p+':'+n;let v=T.locs.get(k);if(v===undefined){v=gl.getUniformLocation(T.progs[p],str(n,l));T.locs.set(k,v);}return v;}
const q=new URLSearchParams(location.search),suffix=q.get('test')?'?'+q.get('test'):'',P=window.PLACES,touch=matchMedia('(pointer:coarse)').matches,small=touch||innerWidth<760;let attempt=0,arrived=false;
const say=(m,p)=>{$('msg').textContent=m;if(p!=null)$('prog').firstChild.style.width=Math.round(p*100)+'%';};
async function fetchAll(u,a,b){const r=await fetch(u);if(!r.ok)throw Error(u+' '+r.status);const need=+r.headers.get('content-length')||0,rd=r.body.getReader(),parts=[];let n=0;for(;;){const{done,value}=await rd.read();if(done)break;parts.push(value);n+=value.length;if(need)say('Building the fairground…',a+(b-a)*n/need);}if(need&&n<need)throw Error('incomplete');const o=new Uint8Array(n);let k=0;for(const p of parts){o.set(p,k);k+=p.length;}return o;}
async function start(){if(loading)return;loading=true;running=false;document.body.classList.add('loading');$('retry').hidden=true;$('enter').hidden=true;$('msg').hidden=$('prog').hidden=false;$('arrive').classList.remove('gone');const t0=performance.now();
 try{gl=gl||cv.getContext('webgl2',{antialias:false,alpha:false,powerPreference:'high-performance'});if(!gl){say('This browser can’t draw the fairground (it needs WebGL 2). A current version of Safari, Chrome, Edge or Firefox will.');loading=false;return;}
  const sx=attempt++?'':suffix;const[w,ao]=await Promise.all([fetchAll('shoreline.wasm'+sx,0,.3),fetchAll('ao.bin',0,.3).catch(()=>null)]);
  const keep=X&&arrived?[0,1,2,3,4].map(i=>X.get(i)):null;Object.assign(T,{progs:[],meshes:[0],insts:[0],texs:[0],tgts:[0],arr:new Set(),sc:null,lf:null});T.locs.clear();const m=await WebAssembly.instantiate(w,{env});X=m.instance.exports;mem=X.memory;if(small){X.setShadow(2048);X.setQuality(.7);}
  const parts=X.appParts();for(let i=0;i<parts;i++){if(i===6&&ao&&ao.length>8){const h=new DataView(ao.buffer);const n=h.getUint32(0,true);if(n===X.aoCount()&&ao.length===n+8){new Uint8Array(mem.buffer,X.aoPtr(),n).set(ao.subarray(8));window.__ao=X.aoApply(n,h.getUint32(4,true));}}if(X.appInit(i)<0)throw Error('build step '+i);say('Building the fairground…',.3+.7*(i+1)/parts);await new Promise(r=>setTimeout(r));}
  window.__shore=X;layoutSites();const want=P.find(p=>p.id===q.get('stop'));size();
  // draw a few unlike views behind the loading bar: drivers compile on first use, and that must not land on the visitor's first steps
  say('Opening the gates…',1);const px=new Uint8Array(4);for(const id of ['negro-building','vanity-fair','blue-grotto','gate']){pose(P.find(p=>p.id===id));for(let i=0;i<2;i++){X.tick(1/60);X.frame();}gl.bindFramebuffer(gl.FRAMEBUFFER,null);gl.readPixels(0,0,1,1,gl.RGBA,gl.UNSIGNED_BYTE,px);await new Promise(r=>setTimeout(r));}
  pose(want||P[0]);if(keep)X.setPose(...keep);
  window.__ready=performance.now()-t0;running=true;loading=false;last=0;requestAnimationFrame(loop);document.body.classList.remove('loading');$('msg').hidden=$('prog').hidden=true;
  if(arrived||want)enter();else{$('enter').hidden=false;$('go').focus({preventScroll:true});}
 }catch(e){console.warn(e);loading=false;say('The fairground didn’t finish loading. Check that the local server is still running, then try again.');$('retry').hidden=false;$('retry').focus();}}
$('retry').onclick=start;
cv.addEventListener('webglcontextlost',e=>{e.preventDefault();running=false;say('The graphics driver paused the scene. Restoring it…',0);document.body.classList.add('loading');$('arrive').classList.remove('gone');});
cv.addEventListener('webglcontextrestored',()=>start());
function enter(){arrived=true;document.body.classList.remove('arriving');$('arrive').classList.add('gone');$('tools').hidden=false;cv.focus({preventScroll:true});hint(touch?'Left thumb walks, right thumb looks around.':'W A S D or arrows to walk, Shift to hurry. Drag to look around.',7000);}
$('go').onclick=enter;$('gomap').onclick=()=>{enter();openMap();};
let ht;function hint(t,ms=3500){const h=$('hint');h.textContent=t;h.classList.add('on');clearTimeout(ht);ht=setTimeout(()=>h.classList.remove('on'),ms);}

// ---- positions: plan pixels -> metres ----
const MX=p=>[(p[0]-643.6)*.9237,(p[1]-571.4)*.9237];let sites=[],cur=0;const seen=new Set();
function layoutSites(){sites=window.SITES.map((s,i)=>({key:s[0],name:s[1],basis:s[2],x:X.siteGet(i,0),z:X.siteGet(i,2),yaw:X.siteGet(i,3),hx:X.siteGet(i,4),hz:X.siteGet(i,5)}));if(X.siteCount()!==sites.length)console.warn('site list differs from the engine');
 const add=(key,name,x,z,yaw,hx,hz,basis)=>sites.push({key,name,basis,x,z,yaw,hx,hz});add('PARTH','The Parthenon',0,0,0,35,15.5,'photo');add('MEMPHIS','Memphis and Shelby County',40.453,-78.314,.38762,19.4,19.4,'photo');const r=MX([815.5,567]);add('RIALTO','The Rialto',r[0],r[1],0,17.6,8,'words');const g=MX([688,397]);add('GROTTO','Blue Grotto',g[0],g[1],0,15,13,'words');}
function stopPose(p){if(p.world)return p.world;const e=MX(p.eye),l=MX(p.look);return[e[0],e[1],Math.atan2(l[1]-e[1],-(l[0]-e[0]))];}
function pose(p){const[x,z,y]=stopPose(p);cur=P.indexOf(p);X.setMode(0);X.setPose(x,-99,z,y,p.up);if(arrived&&running)where();}
const fade=async f=>{$('veil').classList.add('on');await new Promise(r=>setTimeout(r,250));f();await new Promise(r=>setTimeout(r,90));$('veil').classList.remove('on');};
const travel=p=>fade(()=>{if(cmp)endCompare();closeMap();closeCard();pose(p);seen.add(p.id);near=null;cv.focus({preventScroll:true});});

// ---- frame loop ----
let slow=0,scale=1,avg=16,near=null,nt=0;
function size(){const w=innerWidth,h=innerHeight;dpr=Math.min(devicePixelRatio||1,small?1.5:2)*scale;const W=Math.max(1,Math.round(w*dpr)),H=Math.max(1,Math.round(h*dpr));if(cv.width!==W||cv.height!==H){cv.width=W;cv.height=H;}X.resize(W,H);if(cmp)lensCompare();else{const ty=h>w?.62:.43;X.setLens(ty*w/h,ty,0,0);}if(!$('map').hidden)fitMap();}
addEventListener('resize',()=>X&&running&&size());
function loop(t){if(!running)return;requestAnimationFrame(loop);const dt=last?(t-last)/1000:0;last=t;const paused=!$('map').hidden;if(!paused)X.tick(Math.min(dt,.1));if(!paused||t-nt>400)X.frame();window.__frames=(window.__frames||0)+1;
 if(!paused&&dt>0&&dt<.2){avg+=(dt*1000-avg)*.05;window.__avg=avg;if(avg>27)slow++;else slow=0;if(slow>90&&scale>.5){scale*=.8;X.setQuality(.6);slow=0;size();}}
 if(!arrived)return;const b=cmp?0:X.nearBoat(),el=$('boat');if(+el.dataset.s!==b){el.dataset.s=b;el.hidden=!b;el.textContent=['','Take the gondola to the east bank','Take the gondola to the garden island','Arrive now'][b];}
 if(t-nt>200){nt=t;where();mini();}}
// what the visitor is standing beside
function where(){const x=X.get(0),z=X.get(2);let best=null,bd=1e9;for(const s of sites){const dx=x-s.x,dz=z-s.z,c=Math.cos(s.yaw),n=Math.sin(s.yaw),u=Math.abs(dx*c+dz*n)-s.hx,v=Math.abs(-dx*n+dz*c)-s.hz,d=Math.hypot(Math.max(u,0),Math.max(v,0));if(d<bd){bd=d;best=s;}}
 const at=cur>=0&&(()=>{const[a,b]=stopPose(P[cur]);return Math.hypot(x-a,z-b)<14?P[cur]:null;})();const place=at||(bd<26&&P.find(p=>p.site===best.key))||null,key=place?place.id:bd<18?best.key:'';
 if(place&&bd<30)seen.add(place.id);if(near===key)return;near=key;const h=$('here');h.hidden=!key||!!cmp;if(!key)return;h.disabled=!place;h.firstChild.textContent=place?place.name:best.name;h.lastChild.textContent=place?(touch?'Read about it':'Read about it (E)'):BASIS[best.basis];h.onclick=place?()=>openCard(place):null;}

// ---- place card ----
function openCard(p){const c=$('card'),im=c.querySelector('img'),fig=c.querySelector('figcaption');c.classList.toggle('nofig',!p.photo);if(p.photo){im.onerror=()=>c.classList.add('nofig');im.src='local-reference/'+p.photo+'.jpg';im.alt=p.name+', photographed in 1897';fig.textContent=p.credit;}
 $('ctitle').textContent=p.name;$('ctext').replaceChildren(...p.text.map(t=>Object.assign(document.createElement('p'),{textContent:t})));$('cbasis').textContent=BASIS[p.basis];
 const st=$('stand');st.hidden=!p.compare;if(p.compare){st.textContent=p.compare.label||'Compare with the photograph';st.onclick=()=>beginCompare(p);}
 const n=P[(P.indexOf(p)+1)%P.length];$('next').textContent='Next: '+n.name;$('next').onclick=()=>travel(n);c.hidden=false;c.scrollTop=0;document.body.classList.add('reading');}
function closeCard(){$('card').hidden=true;document.body.classList.remove('reading');cv.focus({preventScroll:true});}
$('card').querySelector('.x').onclick=closeCard;

// ---- the paper map, painted from the engine's own plan data ----
let sheet=null;const MW=1260,MH=945,OX=-580,OZ=-490,SC=2;
function paintSheet(){if(sheet)return sheet;const ptr=X.mapPixels(),src=new Uint8Array(mem.buffer,ptr,MW*MH*4),W=MW*SC,H=MH*SC,c=document.createElement('canvas');c.width=W;c.height=H;const g=c.getContext('2d'),im=g.createImageData(W,H),o=im.data;
 const st=(v,a,b)=>{v=(v-a)/(b-a);return v<0?0:v>1?1:v;};
 for(let j=0;j<H;j++){const fy=Math.min(Math.max((j+.5)/SC-.5,0),MH-1.001),y=fy|0,ty=fy-y;for(let i=0;i<W;i++){const fx=Math.min(Math.max((i+.5)/SC-.5,0),MW-1.001),x=fx|0,tx=fx-x,k=(y*MW+x)*4,l=k+MW*4,s=n=>(src[k+n]*(1-tx)+src[k+4+n]*tx)*(1-ty)+(src[l+n]*(1-tx)+src[l+4+n]*tx)*ty;
  const w=s(0),a=s(1),hgt=s(2),inn=s(3),n=(Math.imul(i*73856093^j*19349663,83492791)>>>24)/255*5-2.5;let r=243,gg=234,b=210;const ins=st(inn,118,138);
  r+=(222-r)*ins*.9;gg+=(222-gg)*ins*.9;b+=(182-b)*ins*.9;const sh=(s(2)-hgt);void sh;
  const p=st(w,116,140)*(.45+.55*ins);r+=(250-r)*p;gg+=(243-gg)*p;b+=(224-b)*p;const e=(1-Math.min(1,Math.abs(w-128)/22))*.30*ins;r-=r*e*.8;gg-=gg*e*.8;b-=b*e*.8;
  const wt=st(a,122,134);r+=(159-r)*wt;gg+=(186-gg)*wt;b+=(190-b)*wt;const we=1-Math.min(1,Math.abs(a-126)/16);r+=(52-r)*we*.75;gg+=(76-gg)*we*.75;b+=(84-b)*we*.75;
  if(a>140){const d=(a-128)/8,q=Math.abs(d-Math.round(d/3.2)*3.2);if(d<11&&q<.28){r-=26;gg-=20;b-=17;}}
  const f=(1-Math.min(1,Math.abs(inn-128)/14))*.8;r+=(70-r)*f;gg+=(60-gg)*f;b+=(44-b)*f;
  const m=(j*W+i)*4;o[m]=r+n;o[m+1]=gg+n;o[m+2]=b+n;o[m+3]=255;}}
 g.putImageData(im,0,0);
 const hatch=document.createElement('canvas');hatch.width=hatch.height=8;const hg=hatch.getContext('2d');hg.fillStyle='#efe3c4';hg.fillRect(0,0,8,8);hg.strokeStyle='#b06a50';hg.lineWidth=1.7;hg.beginPath();for(const d of[-8,0,8]){hg.moveTo(d-1,9);hg.lineTo(d+9,-1);}hg.stroke();const pat=g.createPattern(hatch,'repeat');
 for(const s of sites){if(s.key==='GROTTO')continue;g.save();g.translate((s.x-OX)*SC,(s.z-OZ)*SC);g.rotate(s.yaw);const a=s.hx*SC,b=s.hz*SC;g.fillStyle=s.basis==='photo'?'#c98f76':s.basis==='words'?pat:'#f3ead2';g.strokeStyle='#2b2820';g.lineWidth=2.2;
  if(s.key==='CYCLO'||s.key==='CAROUS'||s.key==='BAND'||s.key==='CAFE'){g.beginPath();g.ellipse(0,0,a,b,0,0,7);g.fill();g.stroke();}else if(s.key==='COMM'){g.beginPath();for(const[x,z]of[[-4.4,-82],[39.6,-82],[39.6,-11],[52,-11],[52,11],[39.6,11],[39.6,86],[-4.4,86],[-4.4,38],[-48.4,38],[-48.4,-22],[-4.4,-22]])g.lineTo(x*SC,z*SC);g.closePath();g.fill();g.stroke();}else{g.fillRect(-a,-b,2*a,2*b);g.strokeRect(-a,-b,2*a,2*b);}
  if(s.key==='MEMPHIS'){g.lineWidth=1.3;g.beginPath();g.moveTo(-a,-b);g.lineTo(a,b);g.moveTo(a,-b);g.lineTo(-a,b);g.stroke();}g.restore();}
 g.fillStyle='#2b2820';g.textAlign='center';g.textBaseline='middle';const lab=(t,x,z,px,rot=0,it=true,col='#33545c')=>{g.save();g.translate((x-OX)*SC,(z-OZ)*SC);g.rotate(rot);g.fillStyle=col;g.font=(it?'italic ':'')+px+'px "Iowan Old Style",Palatino,Georgia,serif';g.fillText(t,0,0);g.restore();};
 const at=(a,b)=>MX([a,b]);let k=at(772,385);lab('Lake Watauga',k[0],k[1],34,.12);k=at(812,952);lab('Lake Katherine',k[0],k[1],24,-.12);k=at(1085,610);lab('Lake Sevier',k[0],k[1],21,-.35);k=at(1000,563);lab('Capitol Avenue',k[0],k[1],24,-.02,true,'#4a4030');k=at(1010,350);lab('Military Avenue',k[0],k[1],24,.62,true,'#4a4030');k=at(1065,300);lab('Drill field',k[0],k[1],26,0,true,'#5a6140');k=at(950,730);lab('Athletic field',k[0],k[1],24,0,true,'#5a6140');
 // compass, turned as on the plan
 k=at(1190,215);g.save();g.translate((k[0]-OX)*SC,(k[1]-OZ)*SC);g.rotate(.86);g.strokeStyle=g.fillStyle='#2b2820';g.lineWidth=2.4;g.beginPath();g.moveTo(0,70);g.lineTo(0,-60);g.stroke();g.beginPath();g.moveTo(0,-84);g.lineTo(-13,-44);g.lineTo(0,-54);g.lineTo(13,-44);g.fill();g.font='30px "Iowan Old Style",Palatino,Georgia,serif';g.textAlign='center';g.fillText('N',0,-104);g.restore();
 // scale bar: 100 metres
 k=at(120,985);const bx=(k[0]-OX)*SC,by=(k[1]-OZ)*SC;g.fillStyle='#2b2820';g.fillRect(bx,by,100*SC,3);g.fillRect(bx,by-10,3,13);g.fillRect(bx+100*SC-3,by-10,3,13);g.font='26px "Iowan Old Style",Palatino,Georgia,serif';g.textAlign='left';g.fillText('100 metres',bx,by-28);
 return sheet=c;}
const VX=16,VZ=52,VW=1228,VH=889; // part of the sheet that is shown, in metres from its corner
function fitMap(){const w=$('plan').clientWidth-16,h=$('plan').clientHeight-16,k=innerWidth<=760?Math.max(w/VW,760/VW):Math.min(w/VW,h/VH);$('paper').style.width=VW*k+'px';$('paper').style.height=VH*k+'px';}
const pct=(el,x,z)=>{el.style.left=(x-OX-VX)/VW*100+'%';el.style.top=(z-OZ-VZ)/VH*100+'%';};
function openMap(){if(!X||!running||cmp)return;closeCard();const m=$('map');m.hidden=false;release();const c=$('paper').querySelector('canvas'),s=paintSheet();if(c.width!==VW*SC){c.width=VW*SC;c.height=VH*SC;c.getContext('2d').drawImage(s,-VX*SC,-VZ*SC);}
 if(!$('stops').children.length)P.forEach((p,i)=>{const s=sites.find(s=>s.key===p.site),go=()=>travel(p),pin=document.createElement('button'),li=document.createElement('li'),b=document.createElement('button');pin.textContent=i+1;pin.title=p.name;pin.setAttribute('aria-label','Go to '+p.name);pin.onclick=go;const w=stopPose(p);p.id==='vanity-fair'?pct(pin,w[0],w[1]):pct(pin,s.x,s.z);$('pins').append(pin);b.innerHTML='<i></i><span></span>';b.firstChild.textContent=i+1;b.lastChild.textContent=p.name;b.onclick=go;li.append(b);$('stops').append(li);const hot=v=>()=>{pin.classList.toggle('hot',v);b.classList.toggle('hot',v);};for(const e of[pin,b]){e.onmouseenter=e.onfocus=hot(true);e.onmouseleave=e.onblur=hot(false);}});
 P.forEach((p,i)=>{$('pins').children[i].classList.toggle('seen',seen.has(p.id));$('stops').children[i].firstChild.classList.toggle('now',near===p.id);});
 fitMap();const x=X.get(0),z=X.get(2);pct($('you'),x,z);$('you').firstChild.style.transform=`rotate(${heading()}rad)`;if(innerWidth<=760){const pl=$('plan'),pp=$('paper');pl.scrollLeft=(x-OX-VX)/VW*pp.clientWidth-pl.clientWidth/2;pl.scrollTop=(z-OZ-VZ)/VH*pp.clientHeight-pl.clientHeight/2;}m.querySelector('.x').focus({preventScroll:true});}
const heading=()=>{const y=X.get(3);return Math.atan2(-Math.cos(y),-Math.sin(y));};
function closeMap(){if($('map').hidden)return;$('map').hidden=true;last=0;cv.focus({preventScroll:true});}
$('mini').onclick=openMap;$('map').querySelector('.x').onclick=closeMap;$('map').addEventListener('pointerdown',e=>{if(e.target===$('map'))closeMap();});
$('map').addEventListener('keydown',e=>{if(e.key!=='Tab')return;const f=[...$('map').querySelectorAll('button')],a=f.indexOf(document.activeElement);if(e.shiftKey&&a<=0){f[f.length-1].focus();e.preventDefault();}else if(!e.shiftKey&&a===f.length-1){f[0].focus();e.preventDefault();}});
function mini(){if(small&&!$('card').hidden)return;const c=$('mini').firstChild,g=c.getContext('2d'),s=paintSheet(),r=75,x=(X.get(0)-OX)*SC,z=(X.get(2)-OZ)*SC;g.fillStyle='#f3ead2';g.fillRect(0,0,336,336);g.drawImage(s,x-r*SC,z-r*SC,2*r*SC,2*r*SC,0,0,336,336);g.save();g.translate(168,168);g.rotate(heading());g.fillStyle='rgba(23,78,120,.34)';g.beginPath();g.moveTo(0,0);g.arc(0,0,62,-Math.PI/2-.55,-Math.PI/2+.55);g.fill();g.restore();g.beginPath();g.arc(168,168,11,0,7);g.fillStyle='#174e78';g.fill();g.lineWidth=4;g.strokeStyle='#fff8e6';g.stroke();}

// ---- photograph beside model, from the photographer's solved position ----
let cmp=null,saved=null,split=.5;const img=$('photo').firstElementChild,PW=2440,PH=2590;
function lensCompare(){const c=cmp.compare,w=innerWidth,h=innerHeight,hw=Math.max(c.cx,PW-c.cx);let ty=PH/2/c.f,tx=ty*w/h;if(tx<hw/c.f){tx=hw/c.f;ty=tx*h/w;}
 if(c.lens){X.setLens(0,0,0,0);X.action(1);X.frame();tx=X.get(6);}else{X.setLens(tx,ty,0,c.roll);X.setMode(2);X.setPose(c.x,c.y,c.z,c.yaw,c.pitch);}
 const k=w/2/tx/c.f,l=w/2-c.cx*k,t=h/2-c.cy*k,x=Math.max(8,Math.min(w-8,w*split));img.style.width=PW*k+'px';img.style.left=l+'px';img.style.top=t+'px';img.style.clipPath=`inset(0 ${Math.max(0,(l+PW*k-x)/(PW*k)*100)}% 0 0)`;$('edge').style.left=x+'px';$('edge').setAttribute('aria-valuenow',Math.round(split*100));}
function beginCompare(p){fade(()=>{saved=[0,1,2,3,4].map(i=>X.get(i));cmp=p;closeCard();img.src='local-reference/'+p.compare.img+'.jpg';img.alt='The 1897 photograph';split=.5;$('photo').hidden=$('cmp').hidden=false;$('here').hidden=$('tools').hidden=true;lensCompare();$('edge').focus({preventScroll:true});hint('Drag the line. The 1897 photograph is on the left, the model on the right.',5000);});}
function endCompare(){cmp=null;$('photo').hidden=$('cmp').hidden=true;$('tools').hidden=false;X.action(2);X.setMode(0);X.setPose(...saved);near=null;size();$('boat').dataset.s='-1';}
$('cmpx').onclick=()=>fade(()=>{endCompare();cv.focus({preventScroll:true});});
const edge=e=>{split=Math.max(0,Math.min(1,e.clientX/innerWidth));lensCompare();};$('photo').addEventListener('pointerdown',e=>{$('photo').setPointerCapture(e.pointerId);edge(e);});$('photo').addEventListener('pointermove',e=>{if(e.buttons||e.pointerType==='touch')edge(e);});
$('edge').addEventListener('keydown',e=>{const d={ArrowLeft:-.04,ArrowRight:.04}[e.key];if(d){split=Math.max(0,Math.min(1,split+d));lensCompare();e.preventDefault();e.stopPropagation();}});

// ---- controls ----
$('boat').onclick=()=>{X.action(3);cv.focus({preventScroll:true});};$('reset').onclick=()=>travel(P[Math.max(0,cur)]);
const K={KeyW:0,ArrowUp:0,KeyS:1,ArrowDown:1,KeyA:2,KeyD:3,ShiftLeft:4,ShiftRight:4,ArrowLeft:5,ArrowRight:6};
addEventListener('keydown',e=>{if(!X||!running||e.metaKey||e.ctrlKey||e.altKey)return;if(e.key==='Escape'){if(!$('map').hidden)closeMap();else if(cmp)$('cmpx').click();else if(!$('card').hidden)closeCard();return;}
 if(!arrived)return;if(e.code==='KeyM'&&!e.repeat){$('map').hidden?openMap():closeMap();return;}if(!$('map').hidden||cmp)return;
 if(e.code in K){X.key(K[e.code],1);if(e.code.startsWith('Arrow'))e.preventDefault();}else if(e.repeat)return;else if(e.code==='KeyR')$('reset').click();else if(e.code==='KeyE'){if(!$('card').hidden)closeCard();else if(!$('boat').hidden&&$('here').hidden)$('boat').click();else if(!$('here').hidden&&!$('here').disabled)$('here').click();}});
addEventListener('keyup',e=>{if(X&&e.code in K)X.key(K[e.code],0);});
const release=()=>{if(X){for(let i=0;i<7;i++)X.key(i,0);X.stick(0,0);}walkId=lookId=null;$('stick').hidden=true;};addEventListener('blur',release);document.addEventListener('visibilitychange',()=>{release();last=0;});
let walkId=null,lookId=null,ox=0,oy=0,lx=0,ly=0;
cv.addEventListener('pointerdown',e=>{if(!X||!arrived)return;cv.setPointerCapture(e.pointerId);if(e.pointerType==='touch'&&e.clientX<innerWidth*.45&&walkId===null){walkId=e.pointerId;ox=e.clientX;oy=e.clientY;const s=$('stick');s.hidden=false;s.style.left=ox+'px';s.style.top=oy+'px';s.firstChild.style.transform='';}else if(lookId===null){lookId=e.pointerId;lx=e.clientX;ly=e.clientY;}});
cv.addEventListener('pointermove',e=>{if(e.pointerId===walkId){let x=(e.clientX-ox)/46,y=(e.clientY-oy)/46;const l=Math.hypot(x,y);if(l>1){x/=l;y/=l;}X.stick(l<.15?0:x,l<.15?0:-y);$('stick').firstChild.style.transform=`translate(${x*46}px,${y*46}px)`;}else if(e.pointerId===lookId){const s=2*X.get(6)/innerWidth*(e.pointerType==='touch'?1.25:1);X.look(-(e.clientX-lx)*s,(e.clientY-ly)*s);lx=e.clientX;ly=e.clientY;}});
const up=e=>{if(e.pointerId===walkId){walkId=null;X.stick(0,0);$('stick').hidden=true;}if(e.pointerId===lookId)lookId=null;};cv.addEventListener('pointerup',up);cv.addEventListener('pointercancel',up);
start();
})();
