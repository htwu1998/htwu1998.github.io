// Drawing helpers: smooth outlines, tapered ink lines, flat cel shading.
const F=n=>+n.toFixed(1);
// points are [x,y] or [x,y,1] for a sharp corner
function ctrl(p,i,cl){const n=p.length,g=k=>cl?p[(k+n)%n]:p[Math.max(0,Math.min(n-1,k))];
  const a=g(i-1),b=g(i),c=g(i+1),d=g(i+2);
  const c1=b[2]?[b[0]+(c[0]-b[0])/3,b[1]+(c[1]-b[1])/3]:[b[0]+(c[0]-a[0])/6,b[1]+(c[1]-a[1])/6];
  const c2=c[2]?[c[0]-(c[0]-b[0])/3,c[1]-(c[1]-b[1])/3]:[c[0]-(d[0]-b[0])/6,c[1]-(d[1]-b[1])/6];
  return [b,c1,c2,c]}
function P(p,open){const cl=!open,n=cl?p.length:p.length-1;let s=`M${F(p[0][0])} ${F(p[0][1])}`;
  for(let i=0;i<n;i++){const[,a,b,c]=ctrl(p,i,cl);s+=`C${F(a[0])} ${F(a[1])} ${F(b[0])} ${F(b[1])} ${F(c[0])} ${F(c[1])}`}
  return s+(cl?'Z':'')}
const LINE='#2a2238';
// tapered brush stroke. a,b: how thin each end is (0 = point, 1 = full)
function ink(p,w=4,o={}){const {a=.1,b=.1,c=LINE,m=.5,op=1}=o,S=[];
  for(let i=0;i<p.length-1;i++){const[q0,q1,q2,q3]=ctrl(p,i,false);const N=9;
    for(let k=(i?1:0);k<=N;k++){const t=k/N,u=1-t;S.push([u*u*u*q0[0]+3*u*u*t*q1[0]+3*u*t*t*q2[0]+t*t*t*q3[0],u*u*u*q0[1]+3*u*u*t*q1[1]+3*u*t*t*q2[1]+t*t*t*q3[1]])}}
  const L=[],R=[],n=S.length;
  S.forEach((s,i)=>{const q=S[Math.min(n-1,i+1)],r=S[Math.max(0,i-1)];let dx=q[0]-r[0],dy=q[1]-r[1];const l=Math.hypot(dx,dy)||1;dx/=l;dy/=l;
    const t=i/(n-1),k=t<m?a+(1-a)*Math.sin(t/m*Math.PI/2):b+(1-b)*Math.sin((1-t)/(1-m)*Math.PI/2),h=w*k/2;
    L.push([s[0]-dy*h,s[1]+dx*h]);R.push([s[0]+dy*h,s[1]-dx*h])});
  const z=L.concat(R.reverse());return `<path fill="${c}"${op<1?` opacity="${op}"`:''} d="M${z.map(q=>F(q[0])+' '+F(q[1])).join('L')}Z"/>`}
let uid=0;
// a cel: flat colour, hard-edged shadow and light shapes clipped inside, inked outline heavier at the bottom right
function cel(d,fill,inner='',o={}){const {w=4,line=LINE,heavy=1.6,attr=''}=o,id='c'+(++uid);
  return `<g ${attr}>${w?`<path d="${d}" fill="${line}" stroke="${line}" stroke-width="${w}" stroke-linejoin="round" transform="translate(${heavy*.6} ${heavy})"/>`:''}
  <path d="${d}" fill="${fill}"${w?` stroke="${line}" stroke-width="${w}" stroke-linejoin="round"`:''}/>
  ${inner?`<clipPath id="${id}"><path d="${d}"/></clipPath><g clip-path="url(#${id})">${inner}</g><path d="${d}" fill="none"${w?` stroke="${line}" stroke-width="${w}" stroke-linejoin="round"`:''}/>`:''}</g>`}
const sh=(p,c,op=1)=>`<path d="${typeof p=='string'?p:P(p)}" fill="${c}"${op<1?` opacity="${op}"`:''}/>`;
const lg=(id,stops,x1=0,y1=0,x2=0,y2=1)=>`<linearGradient id="${id}" x1="${x1}" y1="${y1}" x2="${x2}" y2="${y2}">${stops.map(([o,c,a])=>`<stop offset="${o}" stop-color="${c}"${a!=null?` stop-opacity="${a}"`:''}/>`).join('')}</linearGradient>`;
const rg=(id,stops)=>`<radialGradient id="${id}">${stops.map(([o,c,a])=>`<stop offset="${o}" stop-color="${c}"${a!=null?` stop-opacity="${a}"`:''}/>`).join('')}</radialGradient>`;
