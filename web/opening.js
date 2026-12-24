// The opening on the page: the year, the skip button, any-key skipping, the still for people who prefer less motion, and playing it again.
// The picture itself is made in src/opening.hpp. shell.js hands over the engine and is told when the visitor may walk.
window.OPENING=({engine,canvas})=>{
const $=i=>document.getElementById(i),box=$('opening'),year=$('year'),note=$('onote'),still=()=>matchMedia('(prefers-reduced-motion:reduce)').matches;
const TODAY='Centennial Park today, imagined and simplified.',THEN='The Tennessee Centennial Exposition.';
let on=false,then=null,timer=0,shown='',cover=null;
const digits=y=>{const s=String(y);if(s===shown)return;shown=s;year.replaceChildren(...[...s].map(c=>Object.assign(document.createElement('i'),{textContent:c})));};
const say=t=>{if(note.textContent!==t)note.textContent=t;};
function close(){clearTimeout(timer);timer=0;on=false;document.body.classList.remove('opening');box.hidden=true;box.classList.remove('late');cover?.remove();cover=null;const f=then;then=null;f?.();}
// ends at once, standing at the normal start
function skip(){if(!on)return;engine()?.openEnd();close();}
const grab=e=>{if(!on||e.metaKey||e.ctrlKey||e.altKey||['Meta','Control','Alt'].includes(e.key))return;if(e.type==='keydown'&&e.repeat)return;e.preventDefault();e.stopImmediatePropagation();skip();};
addEventListener('keydown',grab,true);addEventListener('pointerdown',grab,true);$('skip').onclick=skip;
function play(done){const X=engine();if(on||!X)return;if(X.openInit()<0||(X.openBegin(1),!X.openGet(0))){done?.();return;}on=true;then=done;shown='';digits(2026);say(TODAY);box.hidden=false;document.body.classList.add('opening');$('skip').focus({preventScroll:true});
 // the year starts exactly where the title stood and settles lower, out of the way of the picture
 const h=document.querySelector('#arrive h1')?.getBoundingClientRect(),w=$('when').getBoundingClientRect();if(!still()&&h?.height)$('when').animate([{transform:`translateY(${h.top-w.top}px)`},{transform:`translateY(${h.top-w.top}px)`,offset:.35},{transform:'none'}],{duration:3000,easing:'ease-in-out'});
 if(!still()){X.openAt(0);X.openBegin(0);return;}
 // less motion: today's park held still with its year, then a plain cross-fade to the gate in 1897
 timer=setTimeout(()=>{X.frame();cover=document.createElement('canvas');cover.id='before';cover.width=canvas.width;cover.height=canvas.height;cover.getContext('2d').drawImage(canvas,0,0);canvas.after(cover);X.openEnd();digits(1897);say(THEN);cover.animate([{opacity:1},{opacity:0}],{duration:1400,easing:'ease-in-out',fill:'forwards'});timer=setTimeout(close,2600);},2800);}
return{play,skip,
 // today's park behind the front page, held on its first moment; the two later moments make the driver compile everything before it is needed
 prepare(read){const X=engine();if(X.openInit()<0)return;X.openBegin(1);for(const t of[8,12,0]){X.openAt(t);X.frame();read?.();}},
 // called once a frame after the engine has moved on
 step(){if(!on||timer&&still())return;const X=engine();if(!X.openGet(0)){close();return;}const t=X.openGet(1),y=Math.round(X.openGet(2));digits(y);say(t<3.3?TODAY:y>1897?'':THEN);box.classList.toggle('late',t>14.6);},
 // the graphics card let go of the scene: forget the old engine; true if the sequence was cut short
 reset(){const was=on;then=null;if(on)close();return was;},
 get playing(){return on;}};};
