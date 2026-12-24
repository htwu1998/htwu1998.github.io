// Buttons, cards, touch and the clock. The drawing lives in planet.js, the words in words.js.
"use strict";
(()=>{
const $=s=>document.querySelector(s),globe=$('#globe'),card=$('#card'),hint=$('#hint'),say=$('#say'),body=document.body,still=matchMedia('(prefers-reduced-motion:reduce)').matches;
const X='<svg viewBox="0 0 24 24" aria-hidden="true"><path d="M6 6l12 12M18 6L6 18"/></svg>',L='<svg viewBox="0 0 24 24" aria-hidden="true"><path d="M15 5l-7 7 7 7"/></svg>',R='<svg viewBox="0 0 24 24" aria-hidden="true"><path d="M9 5l7 7-7 7"/></svg>';
const LISTS={projects:{name:'Side projects',at:[.02,.20,1],rows:['boat','light','oven'],line:{boat:'A fishing game',light:'Daily fishing conditions',oven:'The A/B test game'}},cats:{name:'The cats',at:null,rows:['nori','lychee','pudding'],line:{nori:'The biggest ragdoll',lychee:'The Siamese, on the desk',pudding:'The smaller ragdoll'}}};
const wide=()=>innerWidth>=820||(innerWidth>innerHeight&&innerWidth>=640);
// ---------- how much of the screen the planet can use
let cardH=0;
function view(mode){const w=innerWidth,h=innerHeight;if(wide()){const x=Math.max(360,w*.40);return{x,y:h*.02,w:w-x-w*.01,h:h*.94}}
 const short=h<=640,top=(cardH?62:short?116:Math.round(136+Math.min(w*.082,54))),bot=cardH?cardH+(short?84:104):short?92:128;return{x:0,y:top,w,h:Math.max(150,h-top-bot)}}
const hits=[];for(const k in STOPS)for(const t of STOPS[k].tap)hits.push({ob:STOPS[k].ob,p:t.slice(0,3),r:t[3],go:k,node:k==='boat'?'BOAT':undefined});for(const e of EXTRAS)hits.push({...e,x:e});
let planet=null;try{planet=makePlanet(globe,{view,hits})}catch(e){console.warn(e)}
// ---------- cards
let here=null,lastFocus=null;
const linkRow=a=>a?`<div class="links">${a.map(k=>{const[t,u]=LINKS[k];return`<a class="go" href="${u}"${u.startsWith('http')?' target="_blank" rel="noopener"':''}>${t}</a>`}).join('')}</div>`:'';
function mark(){document.querySelectorAll('nav button').forEach(b=>{const on=b.dataset.go===here||b.dataset.list===here||(b.dataset.list&&LISTS[b.dataset.list].rows.includes(here));on?b.setAttribute('aria-current','true'):b.removeAttribute('aria-current')})}
function show(html){card.innerHTML=html;card.hidden=false;body.classList.add('away');cardH=card.offsetHeight;hint.classList.remove('on');hush();mark()}
function visit(k){const s=STOPS[k];here=k;const i=TOUR.indexOf(k),n=TOUR.length,prev=TOUR[(i+n-1)%n],next=TOUR[(i+1)%n];
 const txt=`<h2 tabindex="-1">${s.name}</h2><p>${s.text}</p>${s.live&&bite?`<p class="now">${bite}</p>`:''}`;
 show(`${s.photo?`<div class="with shut"><div>${txt}</div><img src="${s.photo}" alt="${k==='beach'?'Nick in Hawaii':s.name}" width="92" height="92"></div>`:txt}${linkRow(s.links)}<div class="step"><button type="button" data-go="${prev}" aria-label="Previous: ${STOPS[prev].name}">${L}</button><span>${i+1} of ${n}</span><button type="button" data-go="${next}">${STOPS[next].name}${R}</button></div><button class="shut-x" type="button" data-shut aria-label="Close">${X}</button>`);
 if(planet){planet.go(s);setTimeout(()=>here===k&&planet.trig(s.ev),still?0:900)}}
function list(k){const l=LISTS[k];here=k;show(`<h2 tabindex="-1">${l.name}</h2><ul class="rows${k==='cats'?' pics':''}">${l.rows.map(r=>`<li><button type="button" data-go="${r}">${STOPS[r].photo?`<img src="${STOPS[r].photo}" alt="" width="52" height="52">`:''}<b>${STOPS[r].name}</b><span>${l.line[r]}</span>${R}</button></li>`).join('')}</ul><button class="shut-x" type="button" data-shut aria-label="Close">${X}</button>`);
 if(planet){if(k==='cats')planet.go({ob:'desk',c:[.02,.62,.30],rad:.80,pitch:.42,yaw:0});else planet.look(l.at)}}
function shut(fly=true){card.hidden=true;cardH=0;here=null;body.classList.remove('away');mark();if(planet&&fly)planet.home()}
let hushT;function hush(){say.classList.remove('on')}
function speak(t){say.textContent=t;say.classList.add('on');hint.classList.remove('on');clearTimeout(hushT);hushT=setTimeout(hush,2600)}
const turn={};
function extra(e){planet.trig(e.ev);const i=turn[e.ev]=(turn[e.ev]===undefined?0:turn[e.ev]+1);if(card.hidden)speak(e.say[i%e.say.length])}
document.addEventListener('click',e=>{const b=e.target.closest('button');if(!b)return;const kb=e.detail===0;if(b.dataset.go){visit(b.dataset.go);if(kb||card.contains(document.activeElement)||document.activeElement===body)card.querySelector('h2').focus({preventScroll:true})}else if(b.dataset.list){here===b.dataset.list?shut():list(b.dataset.list);if(kb&&here)card.querySelector('h2').focus({preventScroll:true})}else if('shut'in b.dataset)shut();else if(b.id==='home')shut()});
addEventListener('keydown',e=>{if(e.key==='Escape'&&here)shut();if(document.activeElement===globe&&planet&&/^Arrow/.test(e.key)){e.preventDefault();const d={ArrowLeft:[-46,0],ArrowRight:[46,0],ArrowUp:[0,-46],ArrowDown:[0,46]}[e.key];planet.dragStart();planet.drag(d[0],d[1],.05);planet.dragEnd(still)}});
// ---------- time of day: the visitor's own clock, until they tap the button
const ORDER=['day','golden','night'],THEME={day:'#9ccdf7',golden:'#a9b6ea',night:'#0b1233'},BARS={day:"It's daytime.",golden:'Golden hour. Best bite of the day.',night:'Lights on.'};let mood,starred=0;
function setMood(m,q){mood=m;body.dataset.mood=m;$('meta[name=theme-color]').content=THEME[m];if(planet)planet.mood(m,q);if(m==='night')stars()}
{const h=new Date().getHours()+new Date().getMinutes()/60;const q=new URLSearchParams(location.search).get('sky');setMood(ORDER.includes(q)?q:h>=6.5&&h<16?'day':h>=16&&h<18.5||h>=5.5&&h<6.5?'golden':'night',true)}
$('#mood').addEventListener('click',()=>{setMood(ORDER[(ORDER.indexOf(mood)+1)%3]);if(card.hidden)speak(BARS[mood])});
function stars(){const c=$('#stars'),w=innerWidth,h=innerHeight;if(starred===w*h)return;starred=w*h;const d=Math.min(2,devicePixelRatio||1);c.width=w*d;c.height=h*d;const g=c.getContext('2d');g.scale(d,d);let s=11;const r=()=>(s=(s*16807)%2147483647)/2147483647;for(let i=0;i<w*h/2600;i++){const x=r()*w,y=r()*h*.9,b=r();g.globalAlpha=.25+.7*b*b;g.fillStyle=b>.8?'#ffe9c4':'#dfe6ff';g.beginPath();g.arc(x,y,.5+b*b*1.1,0,7);g.fill()}}
// ---------- today's conditions, straight from Bite Report
let bite='';
fetch('https://htwu1998.github.io/bite-report/latest.json').then(r=>r.json()).then(j=>{const b=j.best_today,age=(Date.now()-new Date(j.generated_at))/864e5;if(!b||age>2)return;const i=j.islands.find(x=>x.id===b.island_id);if(!i)return;const p=k=>(i.today.parts.find(x=>x.part===k)||{}).reading,sea=p('swell_height'),w=p('water');const day=age<.75?'Best score today':'Best score, '+new Date(j.report_date+'T12:00').toLocaleDateString('en-US',{month:'short',day:'numeric'});
 bite=`${day}: ${i.short_name}, ${b.score} of 100.${sea!=null?` Seas ${Math.round(sea)} ft`:''}${w!=null?`${sea!=null?', water':' Water'} ${Math.round(w)}°F`:''}.`;if(sea!=null&&planet)planet.sea(.5+sea*.22);if(here==='light')visit('light')}).catch(()=>{});
// ---------- the planet
if(!planet){fallback();return}
function fallback(){$('#still').classList.remove('off');globe.remove();$('#mood').hidden=true;place()}
function place(){const v=view('home'),s=$('#still');const mn=Math.min(innerWidth,innerHeight),F=4.33,d=F*mn/2/(Math.max(F*1.93/(v.w/mn),F*2.22/(v.h/mn))+.3)/* pixels per planet unit, as in planet.js */;const cy=v.y+v.h/2+.2*d;s.style.setProperty('--sw',d*5.25+'px');s.style.left=v.x+v.w/2+'px';s.style.setProperty('--sy',cy+'px');const r=document.documentElement.style;r.setProperty('--px',v.x+v.w/2+'px');r.setProperty('--pw',d*2.6+'px');r.setProperty('--py',Math.min(innerHeight-18,cy+d*2.08)+'px')}
globe.addEventListener('webglcontextlost',e=>{e.preventDefault();location.reload()});
const fit=()=>{cardH=card.hidden?0:card.offsetHeight;planet.resize();if(card.hidden)place();if(mood==='night')stars()};addEventListener('resize',fit);
place();planet.still(still);
// fingers and mouse
const pts=new Map();let moved=0,downAt=null,pinch=0;
globe.addEventListener('pointerdown',e=>{globe.setPointerCapture(e.pointerId);pts.set(e.pointerId,{x:e.clientX,y:e.clientY,t:e.timeStamp});if(pts.size===1){moved=0;downAt=[e.clientX,e.clientY,e.timeStamp];planet.dragStart();globe.classList.add('held')}else{moved=99;pinch=0}});
globe.addEventListener('pointermove',e=>{const p=pts.get(e.pointerId);if(!p){if(e.pointerType==='mouse')globe.classList.toggle('hot',!!planet.pick(e.clientX,e.clientY));return}const dx=e.clientX-p.x,dy=e.clientY-p.y,dt=Math.max(.004,(e.timeStamp-p.t)/1e3);if(pts.size===2){p.x=e.clientX;p.y=e.clientY;const[a,b]=[...pts.values()],d=Math.hypot(a.x-b.x,a.y-b.y);if(pinch)planet.zoom(d/pinch);pinch=d;return}
 moved+=Math.hypot(dx,dy);if(Math.hypot(e.clientX-downAt[0],e.clientY-downAt[1])<7&&moved<14)return;p.x=e.clientX;p.y=e.clientY;p.t=e.timeStamp;planet.drag(dx,dy,dt);hint.classList.remove('on')});
const up=e=>{const p=pts.get(e.pointerId);if(!p)return;pts.delete(e.pointerId);if(pts.size)return;globe.classList.remove('held');planet.dragEnd(still||e.timeStamp-p.t>90);if(e.type==='pointerup'&&moved<14&&e.timeStamp-downAt[2]<600){const h=planet.pick(e.clientX,e.clientY);if(h&&h.x)extra(h.x);else if(h)h.go===here?planet.trig(STOPS[here].ev):visit(h.go);else if(here)shut()}};
globe.addEventListener('pointerup',up);globe.addEventListener('pointercancel',up);
globe.addEventListener('wheel',e=>{e.preventDefault();planet.zoom(Math.exp(-e.deltaY*.0014))},{passive:false});
// go
let last=0,slow=0,seen=0,run=true;
function tick(t){if(!run)return;const dt=Math.min(.05,(t-last)/1e3||.016);last=t;planet.frame(dt);
 // on a slow phone, trade a little sharpness for smoothness
 if(++seen>30&&!document.hidden){slow=slow*.95+(dt>.027?1:0)*.05;if(slow>.6&&planet.maxDpr>1){planet.maxDpr=Math.max(1,planet.maxDpr-.35);planet.shadowSize(1024);planet.resize();slow=0;seen=0}}
 requestAnimationFrame(tick)}
planet.load().then(()=>{planet.resize();const q=new URLSearchParams(location.search);if(q.has('test')){window.PL=planet;window.UI={visit,list,shut,setMood};planet.set(null);globe.classList.add('on');$('#still').classList.add('off');document.body.dataset.ready=1;return}
 planet.arrive();globe.classList.add('on');$('#still').classList.add('off');hint.textContent=HINT;setTimeout(()=>card.hidden&&hint.classList.add('on'),still?0:3500);requestAnimationFrame(tick);
 const to=location.hash.slice(1);if(STOPS[to])visit(to)}).catch(e=>{console.warn(e);fallback()});
document.addEventListener('visibilitychange',()=>{const r=!document.hidden;if(r&&!run){run=true;last=0;requestAnimationFrame(tick)}else run=r});
})();
