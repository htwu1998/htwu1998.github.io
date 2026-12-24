// dense parts -> light mesh: simplify, quantise, delta + byte-shuffle + deflate, base64 in a script
import fs from 'fs';import zlib from 'zlib';
import {MeshoptSimplifier as S,MeshoptEncoder as E} from 'meshoptimizer';
await S.ready;await E.ready;
const [,,inp,out,errS='1',names]=process.argv;const ERR=+errS;
const buf=fs.readFileSync(inp);const NODES='N0,NICK,NICKE,LY,LYE,LYT,NO,NOE,NOT,PU,PUE,BOAT,BNICK,FISH,WHALE,PLANE,PROP,WHEEL,FLAME,BUOY,PENG,FLAG,HNICK,C1,C2,C3,C4,C5,C6'.split(',');
const OBN=Object.keys(JSON.parse(fs.readFileSync('objects.json')));const CLOSE={desk:.00085,nori:.0009,pack:.0009,mail:.0011,boat:.0011,light:.0012,oven:.0012,brick:.0012,tent:.0013,beach:.0012,city:.0013,truck:.0016,wheel:.0016,whale:.0018,ice:.0018,fish:.0014,plane:.0016,buoy:.002,volc:.002,mount:.0025};const perOb={};const F=18,groups=new Map();let off=0,tin=0,tout=0;const big=[];
const enc=x=>Math.max(0,Math.min(1,x))**(1/2.2);
while(off<buf.length){const [node,mo,nv,ni]=new Int32Array(buf.buffer.slice(buf.byteOffset+off,buf.byteOffset+off+16));off+=16;const mat=mo&15,ob=OBN[(mo>>4)-1]||'globe';
 const vx=new Float32Array(buf.buffer.slice(buf.byteOffset+off,buf.byteOffset+off+nv*F*4));off+=nv*F*4;const ix=new Uint32Array(buf.buffer.slice(buf.byteOffset+off,buf.byteOffset+off+ni*4));off+=ni*4;tin+=ni/3;
 const pos=new Float32Array(nv*3),at=new Float32Array(nv*13);
 for(let i=0;i<nv;i++){const o=i*F;pos.set(vx.subarray(o,o+3),i*3);const a=i*13;at.set(vx.subarray(o+3,o+6),a);for(let k=0;k<3;k++){at[a+3+k]=enc(vx[o+6+k]);at[a+6+k]=Math.sqrt(Math.max(0,vx[o+9+k]));at[a+9+k]=Math.min(1.5,Math.sqrt(Math.max(0,vx[o+12+k])));}at[a+12]=Math.max(-.6,Math.min(.6,vx[o+17]));}
 const globe=mat===1||mat===2,mv=[23,24,25,26,27,28].includes(node);
 // weights are in metres-per-unit terms: how much shape error a colour error is worth
 const eye=/E$/.test(NODES[node]),face=['NO','LY','PU'].includes(NODES[node]);const n=globe?.010:eye?.012:.0075,c=globe?0:face?.075:.030,a=globe?.022:.009,g=globe?.018:.008,b=globe?.05:0;
 const w=[n,n,n,c,c,c,a,a,a,g,g,g,b];const e=globe?.0016:mv?.0022:(CLOSE[ob]||.0022)*ERR*(eye?.6:1);
 let [si]=S.simplifyWithAttributes(ix,pos,3,at,13,w,null,0,e,globe?['LockBorder','ErrorAbsolute']:['ErrorAbsolute']);
 tout+=si.length/3;perOb[ob]=(perOb[ob]||0)+si.length/3;big.push([si.length/3,node,mat]);
 const key=mat*100+node;if(!groups.has(key))groups.set(key,{node,mat,v:[],i:[],n:0});const G=groups.get(key);const rm=new Int32Array(nv).fill(-1);
 for(const q of si){if(rm[q]<0){rm[q]=G.n++;const p=q*3,a=q*13;const col=[enc(vx[q*F+6]),enc(vx[q*F+7]),enc(vx[q*F+8])];G.v.push([pos[p],pos[p+1],pos[p+2],at[a+12],at[a],at[a+1],at[a+2],vx[q*F+16],...col,vx[q*F+15],at[a+6],at[a+7],at[a+8],0,at[a+9],at[a+10],at[a+11],0]);}G.i.push(rm[q]);}}
// one buffer, one range per moving part
const gs=[...groups.values()].sort((a,b)=>a.mat-b.mat||a.node-b.node);let nV=0,nI=0;const parts=[];const V=[],I=[];
for(const g of gs){let ii=new Uint32Array(g.i);const [rm,un]=E.reorderMesh(ii,true,true);const vv=new Array(un);for(let i=0;i<g.v.length;i++)if(rm[i]!==0xffffffff)vv[rm[i]]=g.v[i];
 parts.push([NODES[g.node],g.mat,nI,ii.length]);for(const x of vv)V.push(x);for(const q of ii)I.push(q+nV);nV+=un;nI+=ii.length;}
const st=24,B=new ArrayBuffer(nV*st),i16=new Int16Array(B),i8=new Int8Array(B),u8=new Uint8Array(B);const c8=x=>Math.max(0,Math.min(255,Math.round(x*255))),s8=x=>Math.max(-127,Math.min(127,Math.round(x*127)));
V.forEach((x,i)=>{const o=i*st;for(let k=0;k<3;k++)i16[o/2+k]=Math.round(x[k]/2.6*32767);i16[o/2+3]=Math.round(x[3]*32767);const l=Math.hypot(x[4],x[5],x[6])||1;for(let k=0;k<3;k++)i8[o+8+k]=s8(x[4+k]/l);i8[o+11]=s8(x[7]/2);for(let k=0;k<4;k++)u8[o+12+k]=c8(x[8+k]);for(let k=0;k<3;k++){u8[o+16+k]=c8(x[12+k]);u8[o+20+k]=c8(x[16+k]/1.5);}});
// delta per byte lane; 16-bit lanes are delta'd as numbers, then split
const lanes=[];for(let k=0;k<4;k++){const lo=new Uint8Array(nV),hi=new Uint8Array(nV);let p=0;for(let i=0;i<nV;i++){const x=i16[i*12+k];let d=(x-p)&0xffff;d=((d<<1)^((d&0x8000)?0xffff:0))&0xffff;p=x;lo[i]=d&255;hi[i]=d>>8;}lanes.push(lo,hi);}
for(const k of [8,9,10,11,12,13,14,15,16,17,18,20,21,22]){const l=new Uint8Array(nV);let p=0;for(let i=0;i<nV;i++){const x=u8[i*st+k];l[i]=(x-p)&255;p=x;}lanes.push(l);}
{const a=[0,1,2].map(()=>new Uint8Array(nI));let hi=0;for(let i=0;i<nI;i++){let d=hi-I[i];if(d===0)hi++;d=d+1;/* 0 = brand new vertex after shift */ a[0][i]=d&255;a[1][i]=d>>8&255;a[2][i]=d>>16&255;}lanes.push(...a);}
const raw=Buffer.concat(lanes.map(l=>Buffer.from(l)));const z=zlib.deflateRawSync(raw,{level:9,memLevel:9});
const meta={v:nV,i:nI,parts,ob:JSON.parse(fs.readFileSync('objects.json'))};
fs.writeFileSync(out,`// Nick's planet: ${nI/3} triangles, packed by build/pack.mjs\nconst WORLD=${JSON.stringify(meta)};\nWORLD.data="${z.toString('base64')}";\n`);
big.sort((a,b)=>b[0]-a[0]);console.log(`tri in ${tin} -> ${tout}; verts ${nV}; raw ${(raw.length/1e6).toFixed(2)}MB z ${(z.length/1e6).toFixed(2)}MB`);
console.log(JSON.stringify(perOb));
