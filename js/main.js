{
const $=s=>document.querySelector(s),room=$('#room'),calm=matchMedia('(prefers-reduced-motion:reduce)').matches;
const WIN={land:[110,130,400,370],port:[24,336,270,266]},VIEW={land:[-500,-200,2600,1400],port:[-150,-260,1200,2060]};
// where everything sits: [x, y, scale] in each layout's own units (1600 x 900 and 900 x 1200)
const SP=[
 {id:'rod',w:1000,h:170,svg:rodH(),z:2,land:[528,36,.58],port:[26,112,.86],label:'The rod on the wall'},
 ...[0,1,2,3,4].map(i=>({id:'ph'+i,cls:'photo',w:296,h:336,svg:photo(i)+`<g transform="translate(148 0) scale(1.9)">${clip()}</g>`,z:3,land:[630+i*92,72+[2,1,0,-1,-1][i],.285],port:[176+i*139,166-i*1.5,.4],label:'Photo: '+CAPTIONS[i]})),
 {id:'bricks',w:330,h:160,svg:bricks(),z:2,land:[1158,180,.8],port:[616,359,.78],label:'Brick builds'},
 {id:'catB',w:200,h:270,svg:catB(),z:4,land:[318,326,.82],port:[142,440,.76],label:'The cat at the window'},
 {id:'nick',w:640,h:720,svg:nick(),z:5,land:[588,196,.7],port:[184,266,.88],label:'Nick'},
 {id:'lamp',w:240,h:312,svg:`<g transform="translate(240 0) scale(-1 1)">${lamp()}</g>`,z:8,land:[1006,438,.76],port:[690,618,.82],label:'Desk lamp'},
 {id:'boat',w:200,h:160,svg:'<path d="M14 142H190" stroke="#0000" stroke-width="60"/>'+boat(),z:9,land:[1016,590,.72],port:[704,776,.76],label:'Add a brick'},
 {id:'mug',w:96,h:96,svg:`<g class="steam"><path d="M30 0q-10 -12 0 -24t0 -24"/><path d="M48 0q10 -12 0 -24t0 -24"/></g>`+mug(),z:10,land:[938,630,.68],port:[612,816,.76],label:'Mug'},
 {id:'catA',w:260,h:220,svg:catA(),z:9,land:[438,514,.84],port:[42,692,.92],label:'The cat on the desk'},
 {id:'laptop',w:320,h:194,svg:laptop(),z:10,land:[676,540,.78],port:[304,714,.92],label:'Laptop: projects'},
 {id:'boots',w:210,h:130,svg:boots(),z:11,land:[1452,792,.72],port:[640,1064,.84],label:'Hiking boots'},
 {id:'lid',w:256,h:350,svg:packLid(),z:12,still:1,land:[1228,552,.88],port:[40,896,.78]},
 {id:'catC',w:220,h:190,svg:`<g class="rise">${catC()}</g>`,z:13,land:[1252,508,.8],port:[62,862,.7],label:'The cat in the hiking pack'},
 {id:'pack',w:256,h:350,svg:pack(),z:14,land:[1228,552,.88],port:[40,896,.78],label:'Hiking pack'}];
const B={room:[0,0],desk:[0,7]};
room.innerHTML=`<div class="sky"><div class="s-day"></div><div class="s-golden"></div><div class="s-night"></div></div><button type="button" id="window" aria-label="Window: change the time of day"></button><img id="plate" alt=""><img id="desk" alt="">
<svg class="shafts" aria-hidden="true"><defs>${lg('shaft',[[0,'#fff3c0',.85],[.55,'#ffe2a0',.3],[1,'#ffd890',0]],0,0,1,.85)}<mask id="nowin" maskUnits="userSpaceOnUse" x="-600" y="-300" width="2800" height="2200"><rect x="-600" y="-300" width="2800" height="2200" fill="#fff"/><rect class="hole" fill="#000"/></mask></defs><g mask="url(#nowin)"><path/><path/></g></svg>`+
SP.map(s=>s.still?`<div class="sp" id="${s.id}" aria-hidden="true"><svg viewBox="0 0 ${s.w} ${s.h}">${s.svg}</svg></div>`:`<button type="button" class="sp ${s.cls||''}" id="${s.id}" aria-label="${s.label}"><svg viewBox="0 0 ${s.w} ${s.h}" aria-hidden="true">${s.svg}</svg></button>`).join('')+
`<div class="sp" id="fish" hidden><svg viewBox="-130 -90 260 180">${leapFish()}</svg></div>`+
['t-day','t-golden','t-night','t-dark'].map(c=>`<div class="tint ${c}"></div>`).join('')+'<div class="light l-lamp"></div><div class="light l-screen"></div>'+[...Array(16)].map(()=>'<i class="mote"></i>').join('');
document.querySelectorAll('.sky div').forEach(d=>d.style.backgroundImage=`url(art/sky-${d.className.slice(2)}.webp)`);
$('.sky').style.zIndex=0;$('#window').style.zIndex=1;$('#plate').style.cssText='z-index:1;pointer-events:none';$('#desk').style.cssText='z-index:7;pointer-events:none';$('.shafts').style.zIndex=3;document.querySelectorAll('.tint,.light').forEach((e,i)=>e.style.zIndex=18+(i>3));document.querySelectorAll('.mote').forEach(e=>e.style.zIndex=22);
let L='',k=1,ox=0,oy=0;
const box=(e,x,y,w,h)=>{e.style.left=ox+x*k+'px';e.style.top=oy+y*k+'px';e.style.width=w*k+'px';e.style.height=h*k+'px'};
function place(){const vw=innerWidth,vh=innerHeight,n=vw/vh<.95?'port':'land',W=n=='port'?900:1600,H=n=='port'?1270:900,top=n=='port'?90:0,dlg=n=='port'?208:0;
 k=Math.min(vw/W,(vh-dlg)/H);ox=(vw-W*k)/2;oy=(n=='port'?vh-dlg-H*k:(vh-H*k)/2)+top*k;
 if(n!=L){L=n;$('#plate').src=`art/room-${n}.webp`;$('#desk').src=`art/desk-${n}.webp`}
 const v=VIEW[n],w=WIN[n];box($('#plate'),...v);box($('#desk'),...v);box($('.sky'),w[0]-2,w[1]-2,w[2]+4,w[3]+4);box($('#window'),...w);
 for(const s of SP){const[x,y,z]=s[n],e=document.getElementById(s.id);box(e,x,y,s.w*z,s.h*z);e.style.zIndex=s.z}
 const sv=$('.shafts');box(sv,0,0,W,H);sv.setAttribute('viewBox',`0 0 ${W} ${H}`);const[a,b,c,d]=w,far=n=='port'?560:900,dn=n=='port'?620:520;[0,1].forEach(i=>{const x=a+c*(i?.54:.02),y2=b+d;sv.querySelectorAll('path')[i].setAttribute('d',`M${x} ${b}L${x+c*.44} ${b}L${x+c*.44+far} ${b+dn}L${x+far*.86} ${y2+dn*.98}L${x} ${y2}Z`)});
 const ho=sv.querySelector('.hole');ho.setAttribute('x',a-60);ho.setAttribute('y',b-60);ho.setAttribute('width',c+(n=='port'?76:84));ho.setAttribute('height',d+(n=='port'?84:64));
 const lm=SP.find(s=>s.id=='lamp')[n],lp=SP.find(s=>s.id=='laptop')[n],R=room.style;R.setProperty('--k',k);R.setProperty('--lx',ox+(lm[0]+78*lm[2])*k+'px');R.setProperty('--ly',oy+(lm[1]+150*lm[2])*k+'px');R.setProperty('--wx',ox+(a+c/2)*k+'px');R.setProperty('--wy',oy+(b+d/2)*k+'px');R.setProperty('--sx',ox+(lp[0]+160*lp[2])*k+'px');R.setProperty('--sy',oy+(lp[1]-10)*k+'px');
 document.querySelectorAll('.mote').forEach((m,i)=>{const t=(i*.618)%1,u=(i*.377)%1;m.style.left=ox+(a+c*.5+t*far*.8)*k+'px';m.style.top=oy+(b+80+t*dn*.7+u*d*.8)*k+'px';m.style.animationDelay=-i*.9+'s'})}
addEventListener('resize',place);place();
// ---- talking
const line=$('#line'),links=$('#links'),me=$('#nick');let typing=0;
function say(t,ls=[],who='Nick'){clearInterval(typing);links.innerHTML='';line.classList.toggle('withlinks',!!ls.length);
 for(const[a,b]of ls){const e=document.createElement('a');e.textContent=a;e.href=b;e.target='_blank';e.rel='noopener';links.append(e)}
 const f=document.createElement('span'),r=document.createElement('span');r.style.opacity=0;line.replaceChildren(f,r);if(calm){f.textContent=t;return}
 let i=0;r.textContent=t;me.classList.add('talk');typing=setInterval(()=>{i+=1;f.textContent=t.slice(0,i);r.textContent=t.slice(i);me.classList.toggle('talk',i%8<5&&i<t.length);if(i>=t.length){clearInterval(typing);me.classList.remove('talk')}},22)}
const press=b=>document.querySelectorAll('nav button').forEach(x=>x.setAttribute('aria-pressed',x==b));
document.querySelectorAll('nav button').forEach(b=>b.onclick=()=>{press(b);const w=WORDS[b.dataset.say];Array.isArray(w)?say(...w):say(w);if(b.dataset.say=='cats')['catA','catB','catC'].forEach((c,i)=>setTimeout(()=>pet(c,1),i*260));if(b.dataset.say=='contact')mood('grin',2600)});
const count={},next=(id,a)=>a[(count[id]=(count[id]??-1)+1)%a.length];
const mood=(c,ms)=>{me.classList.add(c);clearTimeout(mood[c]);mood[c]=setTimeout(()=>me.classList.remove(c),ms)};
const hop=e=>{e.classList.remove('hop');void e.offsetWidth;e.classList.add('hop')};
// ---- cats
const met=new Set();
function heart(e){const r=e.getBoundingClientRect(),h=document.createElement('div');h.className='pop';h.style.cssText=`left:${r.left+r.width*(.35+Math.random()*.3)}px;top:${r.top+r.height*.1}px;--dx:${(Math.random()*50-25)|0}px`;h.innerHTML=`<svg width="34" height="32" viewBox="0 0 34 32"><path d="M17 28C4 18 3 5 11 4q5 0 6 6q1 -6 6 -6c8 1 7 14 -6 24Z" fill="#f0716b" stroke="${LINE}" stroke-width="3" stroke-linejoin="round"/></svg>`;room.append(h);setTimeout(()=>h.remove(),1100)}
function pet(id,quiet){const e=document.getElementById(id);e.classList.remove('happy');void e.offsetWidth;e.classList.add('happy');if(id=='catB')e.classList.add('turned');if(id=='catC')e.classList.add('up');for(let i=0;i<3;i++)setTimeout(()=>heart(e),i*170);clearTimeout(e.t);e.t=setTimeout(()=>e.classList.remove('happy','turned','up'),2600);
 if(quiet)return;press();met.add(id);if(met.size==3&&!met.done){met.done=1;mood('grin',3200);say(WORDS.all)}else say(next(id,WORDS[id]))}
['catA','catB','catC'].forEach(c=>$('#'+c).onclick=()=>pet(c));
// ---- photos
const album=$('#album');let at=0;
const show=i=>{at=(i+PICS.length)%PICS.length;$('#print').innerHTML=`<svg viewBox="0 0 300 342" role="img">${photo(at)}</svg><div id="cap"></div>`;$('#cap').textContent=CAPTIONS[at];$('#print svg').setAttribute('aria-label',CAPTIONS[at])};
PICS.forEach((_,i)=>$('#ph'+i).onclick=()=>{show(i);album.showModal()});
album.onclick=e=>{const g=e.target.closest('[data-go]');if(e.target==album||g?.dataset.go=='0')album.close();else if(g)show(at+ +g.dataset.go)};
album.onkeydown=e=>{if(e.key=='ArrowRight')show(at+1);if(e.key=='ArrowLeft')show(at-1)};
// ---- time of day
const TIMES=['day','golden','night'],NAME={day:'Daytime',golden:'Golden hour',night:'Night'},ICON={day:'<circle cx="12" cy="12" r="5.4" fill="#f6c33c" stroke="#2a2238" stroke-width="2.4"/><path d="M12 1.5v3M12 19.5v3M1.5 12h3M19.5 12h3M4.6 4.6l2 2M17.4 17.4l2 2M4.6 19.4l2-2M17.4 6.6l2-2" stroke="#2a2238" stroke-width="2.4" stroke-linecap="round"/>',golden:'<path d="M5 16a7 7 0 0 1 14 0z" fill="#f08c36" stroke="#2a2238" stroke-width="2.4" stroke-linejoin="round"/><path d="M1.5 16h21M5 20.5h14M12 2.5v3M3.6 7.4l2 1.8M20.4 7.4l-2 1.8" stroke="#2a2238" stroke-width="2.4" stroke-linecap="round"/>',night:'<path d="M19.5 14.5A8.4 8.4 0 0 1 9.2 4.2a8.4 8.4 0 1 0 10.3 10.3z" fill="#8fa8e8" stroke="#2a2238" stroke-width="2.4" stroke-linejoin="round"/>'};
let now='day',lampOn=false;
function setTime(t){now=t;lampOn=t=='night';room.className=t+(lampOn?' lampon':'');$('#time').innerHTML=`<svg viewBox="0 0 24 24" aria-hidden="true">${ICON[t]}</svg><span>${NAME[t]}</span>`;$('#time').setAttribute('aria-label',NAME[t]+'. Change the time of day');$('#catA').classList.toggle('asleep',t=='night')}
const later=()=>{setTime(TIMES[(TIMES.indexOf(now)+1)%3]);press();say(WORDS[now])};$('#time').onclick=$('#window').onclick=later;
{let h=new Date().getHours();try{h=+new Intl.DateTimeFormat('en-US',{hour:'numeric',hourCycle:'h23',timeZone:'America/Los_Angeles'}).format(new Date())}catch{}setTime(h<6||h>=18?'night':h<8||h>=16?'golden':'day')}
$('#lamp').onclick=()=>{lampOn=!lampOn;room.classList.toggle('lampon',lampOn);room.classList.toggle('lampoff',!lampOn);press();say(WORDS.lamp[lampOn?0:1])};
// ---- brick boat
const bk=[...document.querySelectorAll('#boat .bk')];let laid=6,busy=0;const setBricks=()=>bk.forEach((b,i)=>{b.classList.toggle('off',i>=laid)});setBricks();
$('#boat').onclick=()=>{if(busy)return;press();const e=$('#boat');if(laid<bk.length){laid++;setBricks();if(laid==bk.length){e.classList.add('afloat');mood('grin',2600);say(WORDS.boat[1])}else if(laid%3==0)say(WORDS.boat[0])}
 else{busy=1;e.classList.remove('afloat');pet('catA',1);bk.forEach(b=>{b.classList.add('fly');b.style.transform=`translate(${Math.random()*260-90}px,${-60-Math.random()*150}px) rotate(${Math.random()*500-250}deg)`});say(WORDS.boat[2]);setTimeout(()=>{bk.forEach(b=>{b.classList.remove('fly');b.style.transform=''});laid=0;setBricks();busy=0},900)}};
// ---- fish on
let gaze=null,tug=0;
$('#rod').onclick=()=>{press();say(next('rod',WORDS.rod));mood('grin',2600);if(calm||tug)return;tug=1;const g=$('#rod svg'),t0=performance.now();document.querySelectorAll('.photo').forEach(p=>{p.classList.add('jolt');setTimeout(()=>p.classList.remove('jolt'),1500)});
 (function f(t){const u=(t-t0)/1500;if(u>=1){g.innerHTML=rodH();tug=0;return}g.innerHTML=rodH(Math.max(0,Math.sin(u*Math.PI)*(.75+.25*Math.sin(u*46))));requestAnimationFrame(f)})(t0);setTimeout(leap,420)};
function splash(x,y){for(let i=0;i<9;i++){const d=document.createElement('i');d.className='drop';d.style.left=x+'px';d.style.top=y+'px';room.append(d);const a=-Math.PI*(.15+.7*Math.random()),v=60+Math.random()*90;d.animate([{transform:'none'},{transform:`translate(${Math.cos(a)*v}px,${Math.sin(a)*v}px)`,offset:.45,easing:'ease-in'},{transform:`translate(${Math.cos(a)*v*1.6}px,40px)`}],{duration:700,easing:'ease-out'}).onfinish=()=>d.remove()}}
function leap(){const f=$('#fish'),P0=L=='port',x0=P0?760:1180,x1=P0?130:420,yb=P0?880:680,top=P0?330:210,w=P0?250:230,D=1350,t0=performance.now();f.hidden=false;f.style.zIndex=6;splash(ox+x0*k,oy+(yb-30)*k);
 (function s(t){const u=(t-t0)/D;if(u>=1){f.hidden=true;gaze=null;splash(ox+x1*k,oy+(yb-30)*k);return}const x=x0+(x1-x0)*u,y=yb-(yb-top)*4*u*(1-u),a=Math.atan2(-(yb-top)*4*(1-2*u),x1-x0);box(f,x-w/2,y-w*.35,w,w*.7);f.style.transform=`rotate(${a-Math.PI}rad)`;gaze=[ox+x*k,oy+y*k];requestAnimationFrame(s)})(t0)}
// ---- the rest
$('#nick').onclick=()=>{press();mood('grin',1800);say(next('nick',WORDS.nick))};
$('#laptop').onclick=()=>document.querySelector('[data-say=build]').click();
for(const id of['bricks','pack','boots','mug'])$('#'+id).onclick=()=>{press();hop($('#'+id));say(WORDS[id]);if(id=='pack')pet('catC',1)};
// ---- eyes follow the pointer, the fish, or nothing much
let ptr=null,ptrT=0;addEventListener('pointermove',e=>{ptr=[e.clientX,e.clientY];ptrT=performance.now()},{passive:true});addEventListener('pointerdown',e=>{ptr=[e.clientX,e.clientY];ptrT=performance.now()},{passive:true});
const lookers=['nick','catA','catB','catC'].map(id=>{const e=document.getElementById(id);return{e,ir:e.querySelectorAll('.iris'),h:e.querySelector(id=='nick'?'.head':'.chead'),x:0,y:0,m:id=='nick'?6:4.2,cx:id=='nick'?.47:.46,cy:id=='nick'?.36:.42}});
let idle=[0,0],idleT=0;
function eyes(t){if(t>idleT){idleT=t+1800+Math.random()*2600;idle=Math.random()<.45?[0,0]:[Math.random()*2-1,Math.random()*1.2-.6]}
 const g=gaze||(ptr&&t-ptrT<3500?ptr:null);for(const l of lookers){let tx=idle[0]*.7,ty=idle[1]*.5;if(g){const r=l.e.getBoundingClientRect(),dx=g[0]-r.left-r.width*l.cx,dy=g[1]-r.top-r.height*l.cy,d=Math.hypot(dx,dy)||1,q=Math.min(1,d/160);tx=dx/d*q;ty=dy/d*q}
  const ox_=l.x,oy_=l.y;l.x+=(tx-l.x)*.14;l.y+=(ty-l.y)*.14;if(Math.abs(l.x-ox_)+Math.abs(l.y-oy_)<.002)continue;l.ir.forEach(i=>i.setAttribute('transform',`translate(${F(l.x*l.m)} ${F(l.y*l.m*.8)})`));if(l.h)l.h.style.rotate=F(l.x*3)+'deg'}
 requestAnimationFrame(eyes)}
if(!calm){requestAnimationFrame(eyes);for(const l of lookers)(function b(){setTimeout(()=>{l.e.classList.add('blink');setTimeout(()=>l.e.classList.remove('blink'),130);b()},2200+Math.random()*4200)})()}
}
