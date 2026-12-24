// Draws the planet: a small WebGL2 renderer, no libraries. Shapes come from world.js.
"use strict";
function makePlanet(canvas,opt){
const gl=canvas.getContext('webgl2',{alpha:true,antialias:true,premultipliedAlpha:true,powerPreference:'high-performance'});if(!gl)return null;
const TAU=Math.PI*2,sin=Math.sin,cos=Math.cos,PI=Math.PI;
// ---------- small maths
const V=(x,y,z)=>[x,y,z],add=(a,b)=>[a[0]+b[0],a[1]+b[1],a[2]+b[2]],sub=(a,b)=>[a[0]-b[0],a[1]-b[1],a[2]-b[2]],mul=(a,s)=>[a[0]*s,a[1]*s,a[2]*s],dot=(a,b)=>a[0]*b[0]+a[1]*b[1]+a[2]*b[2],len=a=>Math.hypot(a[0],a[1],a[2]),nrm=a=>mul(a,1/(len(a)||1)),cross=(a,b)=>[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]],mix=(a,b,t)=>a+(b-a)*t,mix3=(a,b,t)=>[mix(a[0],b[0],t),mix(a[1],b[1],t),mix(a[2],b[2],t)],clamp=(x,a,b)=>Math.max(a,Math.min(b,x)),ss=(a,b,x)=>{x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x)};
const qmul=(a,b)=>[a[3]*b[0]+a[0]*b[3]+a[1]*b[2]-a[2]*b[1],a[3]*b[1]-a[0]*b[2]+a[1]*b[3]+a[2]*b[0],a[3]*b[2]+a[0]*b[1]-a[1]*b[0]+a[2]*b[3],a[3]*b[3]-a[0]*b[0]-a[1]*b[1]-a[2]*b[2]];
const qaxis=(ax,t)=>{const s=sin(t/2),a=nrm(ax);return[a[0]*s,a[1]*s,a[2]*s,cos(t/2)]},qnorm=q=>{const l=Math.hypot(...q);return q.map(x=>x/l)};
const qrot=(q,v)=>{const u=[q[0],q[1],q[2]],t=mul(cross(u,v),2);return add(add(v,mul(t,q[3])),cross(u,t))},qinv=q=>[-q[0],-q[1],-q[2],q[3]];
const slerp=(a,b,t)=>{let d=a[0]*b[0]+a[1]*b[1]+a[2]*b[2]+a[3]*b[3];if(d<0){b=b.map(x=>-x);d=-d}if(d>.9995)return qnorm(a.map((x,i)=>x+(b[i]-x)*t));const o=Math.acos(d),s=sin(o),p=sin((1-t)*o)/s,r=sin(t*o)/s;return a.map((x,i)=>x*p+b[i]*r)};
const qbasis=(r,u,f)=>{const m=[r[0],r[1],r[2],u[0],u[1],u[2],f[0],f[1],f[2]];// columns r,u,f
 const t=m[0]+m[4]+m[8];let q;if(t>0){const s=Math.sqrt(t+1)*2;q=[(m[5]-m[7])/s,(m[6]-m[2])/s,(m[1]-m[3])/s,s/4]}else if(m[0]>m[4]&&m[0]>m[8]){const s=Math.sqrt(1+m[0]-m[4]-m[8])*2;q=[s/4,(m[3]+m[1])/s,(m[6]+m[2])/s,(m[5]-m[7])/s]}else if(m[4]>m[8]){const s=Math.sqrt(1+m[4]-m[0]-m[8])*2;q=[(m[3]+m[1])/s,s/4,(m[7]+m[5])/s,(m[6]-m[2])/s]}else{const s=Math.sqrt(1+m[8]-m[0]-m[4])*2;q=[(m[6]+m[2])/s,(m[7]+m[5])/s,s/4,(m[1]-m[3])/s]}return qnorm(q)};
const mm=(a,b)=>{const o=new Float32Array(16);for(let c=0;c<4;c++)for(let r=0;r<4;r++)o[c*4+r]=a[r]*b[c*4]+a[4+r]*b[c*4+1]+a[8+r]*b[c*4+2]+a[12+r]*b[c*4+3];return o};
const mI=()=>new Float32Array([1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1]);
const mrt=(q,t)=>{const a=qrot(q,V(1,0,0)),b=qrot(q,V(0,1,0)),c=qrot(q,V(0,0,1));return new Float32Array([...a,0,...b,0,...c,0,...t,1])};
const about=(q,p,t)=>mrt(q,add(sub(p,qrot(q,p)),t||[0,0,0])); // turn about a point, then move
const scaleAt=(ax,p,k)=>{const o=mI();for(let c=0;c<3;c++)for(let r=0;r<3;r++)o[c*4+r]+=(k-1)*ax[r]*ax[c];const d=(1-k)*dot(ax,p);o[12]=ax[0]*d;o[13]=ax[1]*d;o[14]=ax[2]*d;return o};
// ---------- shaders
const COMMON=`#version 300 es
precision highp float;precision highp int;precision highp sampler2DShadow;
float h3(vec3 p){p=fract(p*.3183+.1);p*=17.;return fract(p.x*p.y*p.z*(p.x+p.y+p.z));}
float ns(vec3 x){vec3 i=floor(x),f=fract(x);f=f*f*(3.-2.*f);return mix(mix(mix(h3(i),h3(i+vec3(1,0,0)),f.x),mix(h3(i+vec3(0,1,0)),h3(i+vec3(1,1,0)),f.x),f.y),mix(mix(h3(i+vec3(0,0,1)),h3(i+vec3(1,0,1)),f.x),mix(h3(i+vec3(0,1,1)),h3(i+vec3(1,1,1)),f.x),f.y),f.z);}
vec3 lin(vec3 c){return pow(c,vec3(2.2));}
vec3 tone(vec3 x){x=max(x*.52,0.);x=(x*(2.51*x+.03))/(x*(2.43*x+.59)+.14);x=pow(clamp(x,0.,1.),vec3(1./2.2));float g=dot(x,vec3(.333));return clamp(g+(x-g)*1.10,0.,1.);}
`;
const VS=COMMON+`layout(location=0)in vec4 aP;layout(location=1)in vec4 aN;layout(location=2)in vec4 aC;layout(location=3)in vec4 aA;layout(location=4)in vec4 aG;
uniform mat4 uM,uQ,uVP,uS;uniform float uT,uSea;uniform int uMat;out vec3 vO,vW,vN,vC,vA,vG;out vec4 vS;out float vB,vE,vL;
void main(){vec3 p=aP.xyz*2.6,n=aN.xyz;vB=aP.w;vE=aN.w*2.;vL=aC.a;
 if(uMat==2){vec3 d=normalize(p);float a=smoothstep(.02,-.16,vB)*uSea;p+=d*a*(.0055*sin(d.x*23.+uT*1.3+d.y*7.)+.0045*sin(d.z*27.-uT*1.1+d.y*19.));}
 vO=p;vec4 w=uQ*(uM*vec4(p,1.));vN=mat3(uQ)*(mat3(uM)*n);vW=w.xyz;vC=aC.rgb;vA=aA.rgb*aA.rgb;vG=aG.rgb*aG.rgb*2.25;vS=uS*vec4(w.xyz+normalize(vN)*.006,1.);gl_Position=uVP*w;}`;
const FS=COMMON+`in vec3 vO,vW,vN,vC,vA,vG;in vec4 vS;in float vB,vE,vL;uniform sampler2DShadow uSh;uniform vec3 uEye,uL,uSun,uSky,uGnd,uUp;uniform float uT,uNight,uTex,uFlick;uniform int uMat;out vec4 O;
float shade(vec3 s){if(s.z>1.)return 1.;float a=0.;for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++)a+=texture(uSh,vec3(s.xy+vec2(x,y)*uTex*1.7,s.z-.0011));a+=texture(uSh,vec3(s.xy+vec2(3.3,0)*uTex,s.z-.0014))+texture(uSh,vec3(s.xy-vec2(3.3,0)*uTex,s.z-.0014))+texture(uSh,vec3(s.xy+vec2(0,3.3)*uTex,s.z-.0014))+texture(uSh,vec3(s.xy-vec2(0,3.3)*uTex,s.z-.0014));return a/13.;}
void main(){vec3 n=normalize(vN),v=normalize(uEye-vW),alb=lin(vC);float g=vL,e=vE;vec3 d=normalize(vO);vec3 amb=vA,spc=vec3(1.);float foam=0.;
 if(uMat==1){float q=ns(d*34.)*.55+ns(d*80.)*.45;float ed=vB+(q-.5)*.020;vec3 sand=mix(lin(vec3(.90,.79,.58)),lin(vec3(.965,.875,.68)),smoothstep(-.012,.03,ed))*(.95+.1*ns(d*190.));float gr=smoothstep(.050,.062,ed);vec3 grass=alb*(.86+.26*q)*mix(1.12,1.,smoothstep(.06,.12,ed));alb=mix(sand,grass,gr);}
 if(uMat==2){float q=ns(d*22.+vec3(0.,uT*.05,0.)),q2=ns(d*60.-vec3(uT*.09));float b=vB;vec3 deep=lin(vec3(.12,.43,.64)),mid=lin(vec3(.20,.59,.73)),shal=lin(vec3(.52,.80,.79));alb=mix(deep,mid,smoothstep(-.42,-.12,b+(q-.5)*.05));alb=mix(alb,shal,smoothstep(-.115,-.022,b+(q-.5)*.018));
  float wob=(q-.5)*.022+.0035*sin(uT*.9+d.x*20.+d.z*14.);foam=smoothstep(-.0185,-.0125,b+wob);float ph=fract((b+wob)/.050-uT*.10);foam=max(foam,smoothstep(.80,.88,ph)*smoothstep(1.,.95,ph)*smoothstep(-.105,-.03,b)*(.45+.5*q2));
  float t=uT*.8;vec3 rp=vec3(cos(d.x*61.+t+q*5.)+cos(d.z*47.-t*1.2),cos(d.y*57.+t*.9+q2*4.),cos(d.z*63.-t+q*4.)+cos(d.x*41.+t*.7));n=normalize(n+(rp-d*dot(rp,d))*.045*(1.-foam));alb=mix(alb,vec3(.93,.97,.98),foam);g=mix(.62,.05,foam)*smoothstep(.50,.78,q2*.6+q*.4);}
 float nl=dot(n,uL),sh=1.;if(nl>-.15)sh=shade(vS.xyz*.5+.5);
 float w=max(nl,0.);vec3 dir=uSun*w*sh;dir+=uSun*vec3(.16,.055,.035)*smoothstep(-.28,.06,nl)*smoothstep(.42,.02,nl)*mix(.35,1.,sh);
 vec3 hemi=mix(uGnd,uSky,.5+.5*dot(n,uUp));if(uMat==3){hemi=mix(hemi,uSky,.35)*1.12;dir+=uSun*.13*smoothstep(-.9,.4,nl);}
 vec3 col=dir+hemi*.95*amb+uSun*.045*clamp(nl+.6,0.,1.)*amb;col+=vG*uNight*uFlick*6.5;vec3 c=alb*col;
 vec3 hv=normalize(v+uL);float sp=pow(max(dot(n,hv),0.),20.+g*(uMat==2?240.:160.))*g*1.15*step(0.,nl)*sh;float fr=pow(1.-max(dot(n,v),0.),3.);float lum=dot(uSun,vec3(.333))/2.7;c+=vec3(1.,.97,.93)*sp*lum*(uMat==2?1.2:1.)+hemi*fr*.15*amb;
 if(e>0.){float k=e*mix(.50,2.3,uNight);c=mix(c,alb*(1.+k),clamp(e,0.,1.)*mix(e>1.05?.75:.12,.96,uNight));}
 O=vec4(tone(c),1.);}`;
const DVS=COMMON+`layout(location=0)in vec4 aP;uniform mat4 uM,uQ,uS;void main(){gl_Position=uS*(uQ*(uM*vec4(aP.xyz*2.6,1.)));}`,DFS=`#version 300 es
precision mediump float;void main(){}`;
const PVS=COMMON+`layout(location=0)in vec4 aP;layout(location=1)in vec4 aC;uniform mat4 uQ,uVP;uniform float uPx;out vec4 vC;out vec3 vW;void main(){vec4 w=uQ*vec4(aP.xyz,1.);vW=w.xyz;gl_Position=uVP*w;gl_PointSize=max(1.,aP.w*uPx/gl_Position.w);vC=aC;}`;
const PFS=COMMON+`in vec4 vC;in vec3 vW;uniform vec3 uL,uSun,uSky,uGnd;uniform float uNight;out vec4 O;void main(){vec2 q=gl_PointCoord*2.-1.;q.y=-q.y;float r=dot(q,q);if(r>1.)discard;vec3 n=vec3(q,sqrt(1.-r));float a=vC.a;vec3 c=lin(vC.rgb)*(uSun*max(dot(n,uL)*.8+.2,0.)*.8+mix(uGnd,uSky,.5+.5*n.y));float ed=1.-smoothstep(.80,1.,r);if(a>1.){c=lin(vC.rgb)*2.2;a-=1.;}O=vec4(tone(c),1.)*a*ed;}`;
const BVS=COMMON+`layout(location=0)in vec2 aP;uniform mat4 uQ,uVP;uniform vec3 uO,uD;out vec2 vU;void main(){vec3 o=(uQ*vec4(uO,1.)).xyz,d=mat3(uQ)*uD;vec3 s=normalize(cross(d,normalize(vec3(0.,0.,1.)*8.-o)));float t=aP.x;vU=vec2(t,aP.y);gl_Position=uVP*vec4(o+d*t*1.5+s*aP.y*(.020+.20*t),1.);}`;
const BFS=COMMON+`in vec2 vU;uniform float uA;out vec4 O;void main(){float e=1.-smoothstep(0.,1.,abs(vU.y));float a=e*e*pow(1.-vU.x,1.7)*uA;O=vec4(vec3(1.,.90,.62)*a,a*.35);}`;
function prog(vs,fs){const p=gl.createProgram();for(const[t,s]of[[gl.VERTEX_SHADER,vs],[gl.FRAGMENT_SHADER,fs]]){const o=gl.createShader(t);gl.shaderSource(o,s);gl.compileShader(o);if(!gl.getShaderParameter(o,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(o));gl.attachShader(p,o)}gl.linkProgram(p);if(!gl.getProgramParameter(p,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(p));const u={};for(let i=0;i<gl.getProgramParameter(p,gl.ACTIVE_UNIFORMS);i++){const n=gl.getActiveUniform(p,i).name;u[n]=gl.getUniformLocation(p,n)}return{p,u}}
const pMain=prog(VS,FS),pDepth=prog(DVS,DFS),pPt=prog(PVS,PFS),pBeam=prog(BVS,BFS);
// ---------- the world
let vao,parts=WORLD.parts,ready=false;const OB=WORLD.ob;
async function load(){const s=atob(WORLD.data),z=new Uint8Array(s.length);for(let i=0;i<s.length;i++)z[i]=s.charCodeAt(i);WORLD.data=null;
 const raw=new Uint8Array(await new Response(new Blob([z]).stream().pipeThrough(new DecompressionStream('deflate-raw'))).arrayBuffer());
 const nV=WORLD.v,nI=WORLD.i,B=new ArrayBuffer(nV*24),i16=new Int16Array(B),u8=new Uint8Array(B);let o=0;
 for(let k=0;k<4;k++){let p=0;for(let i=0;i<nV;i++){const d=raw[o+i]|raw[o+nV+i]<<8;p=(p+((d>>>1)^-(d&1)))&65535;i16[i*12+k]=p}o+=nV*2}
 for(const k of[8,9,10,11,12,13,14,15,16,17,18,20,21,22]){let p=0;for(let i=0;i<nV;i++){p=(p+raw[o+i])&255;u8[i*24+k]=p}o+=nV}
 const I=new Uint32Array(nI);let hi=0;for(let i=0;i<nI;i++){const d=(raw[o+i]|raw[o+nI+i]<<8|raw[o+2*nI+i]<<16)-1;I[i]=hi-d;if(!d)hi++}
 vao=gl.createVertexArray();gl.bindVertexArray(vao);gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ARRAY_BUFFER,u8,gl.STATIC_DRAW);
 [[0,4,gl.SHORT,0],[1,4,gl.BYTE,8],[2,4,gl.UNSIGNED_BYTE,12],[3,4,gl.UNSIGNED_BYTE,16],[4,4,gl.UNSIGNED_BYTE,20]].forEach(([l,n,t,f])=>{gl.enableVertexAttribArray(l);gl.vertexAttribPointer(l,n,t,true,24,f)});
 gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,I,gl.STATIC_DRAW);gl.bindVertexArray(null);ready=true}
let SH=2048;const shT=gl.createTexture(),shF=gl.createFramebuffer();
function shadowSize(n){SH=n;gl.bindTexture(gl.TEXTURE_2D,shT);gl.texImage2D(gl.TEXTURE_2D,0,gl.DEPTH_COMPONENT24,n,n,0,gl.DEPTH_COMPONENT,gl.UNSIGNED_INT,null);for(const[k,v]of[[gl.TEXTURE_MIN_FILTER,gl.LINEAR],[gl.TEXTURE_MAG_FILTER,gl.LINEAR],[gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE],[gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE],[gl.TEXTURE_COMPARE_MODE,gl.COMPARE_REF_TO_TEXTURE],[gl.TEXTURE_COMPARE_FUNC,gl.LEQUAL]])gl.texParameteri(gl.TEXTURE_2D,k,v);gl.bindFramebuffer(gl.FRAMEBUFFER,shF);gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,gl.TEXTURE_2D,shT,0);gl.drawBuffers([gl.NONE]);gl.bindFramebuffer(gl.FRAMEBUFFER,null)}
shadowSize(2048);
const ptB=gl.createBuffer(),ptA=gl.createVertexArray(),PT=new Float32Array(160*8);gl.bindVertexArray(ptA);gl.bindBuffer(gl.ARRAY_BUFFER,ptB);gl.bufferData(gl.ARRAY_BUFFER,PT.byteLength,gl.DYNAMIC_DRAW);gl.enableVertexAttribArray(0);gl.vertexAttribPointer(0,4,gl.FLOAT,false,32,0);gl.enableVertexAttribArray(1);gl.vertexAttribPointer(1,4,gl.FLOAT,false,32,16);
const bmA=gl.createVertexArray();gl.bindVertexArray(bmA);gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());{const q=[];for(let i=0;i<8;i++){const a=i/8,b=(i+1)/8;q.push(a,-1,b,-1,b,1,a,-1,b,1,a,1)}gl.bufferData(gl.ARRAY_BUFFER,new Float32Array(q),gl.STATIC_DRAW)}gl.enableVertexAttribArray(0);gl.vertexAttribPointer(0,2,gl.FLOAT,false,0,0);gl.bindVertexArray(null);
// ---------- moods
const MOOD={day:{sun:[3.1,2.75,2.25],sky:[.78,.92,1.25],gnd:[1,.80,.78],n:0},golden:{sun:[3.7,2.15,1.15],sky:[.86,.74,1.02],gnd:[1.10,.66,.56],n:.22},night:{sun:[.34,.46,.92],sky:[.17,.24,.52],gnd:[.15,.14,.30],n:1}};
let mood={...MOOD.day},moodTo=MOOD.day;const L=nrm([.56,.52,.70]),UP=[0,.955,.296];
// ---------- movement of the parts. Points are in each object's own space
const P=(ob,x,y,z)=>{const o=OB[ob];return add(o.o,add(add(mul(o.r,x*o.s),mul(o.u,y*o.s)),mul(o.f,z*o.s)))};
const rot=(ob,ax,ang,x,y,z)=>about(qaxis(OB[ob][ax],ang),P(ob,x,y,z));
const J={};let fx={};const trig=(k,d)=>{fx[k]=now;fx[k+'d']=d||1};const since=k=>fx[k]===undefined?1e9:now-fx[k];
let now=0,still=false;const blink=(t,s)=>{const c=(t+s*1.7)%(4.3+s*.6);return c<.16?1-.92*sin(c/.16*PI):1};
function pose(t){const w=(a,f,p=0)=>a*sin(t*f+p);
 const look=k=>{const s=since(k);return s<2.4?sin(Math.min(1,s/.35)*PI/2)*ss(2.4,1.8,s):0};
 {const a=look('nick');J.NICK=mm(rot('desk','u',w(.10,.43)*(1-a)+.0,0,1.42,-.35),rot('desk','r',.05+w(.035,1.9)-a*.20,0,1.42,-.35));J.NICKE=mm(J.NICK,scaleAt(OB.desk.u,P('desk',0,1.715,-.35),blink(t,.3)))}
 const cat=(K,ob,hx,hy,hz,ey,tx,ty,tz,s,ev)=>{const a=look(ev);J[K]=mm(rot(ob,'u',w(.20,.31,s*2)*(1-a),hx,hy,hz),rot(ob,'f',w(.05,.53,s)+a*.24*sin(since(ev)*5),hx,hy,hz));J[K+'E']=mm(J[K],scaleAt(OB[ob].u,P(ob,hx,ey,hz),a>.3?.16:blink(t,s)));if(tx!==undefined)J[K+'T']=rot(ob,'u',w(.16,1.1,s)+a*w(.22,7),tx,ty,tz)};
 cat('NO','nori',0,.56,.03,.706,.13,.11,-.20,1,'nori');cat('LY','desk',-.83,1.376,.22,1.470,-.74,1.07,.08,2.2,'lychee');cat('PU','pack',0,.684,.02,.786,undefined,0,0,3.1,'pudding');
 {const s=still?0:1,b=since('boat'),k=b<3?ss(3,0,b):0;J.BOAT=mm(mm(rot('boat','r',s*w(.05+k*.10,1.2),0,.05,0),rot('boat','f',s*w(.045+k*.10,.9,1),0,.05,0)),mrt([0,0,0,1],mul(OB.boat.u,s*w(.008,1.05,2))));J.BNICK=mm(J.BOAT,rot('boat','u',w(.16,.5,1),-.17,.349,0))}
 {const c=(t+1.2)%6.5,f=since('fish'),x=f<1.25?f:c<1.25?c:-1;if(x<0)J.FISH=null;else{const a=x/1.25*PI,y=-.44+.80*sin(a),X=-.52*cos(a);J.FISH=mm(mrt([0,0,0,1],add(mul(OB.fish.r,X*OB.fish.s),mul(OB.fish.u,y*OB.fish.s))),about(qaxis(OB.fish.f,(PI/2-a)*.92),OB.fish.o))}J.fishx=x}
 J.WHALE=mm(rot('whale','f',w(.055,.8),0,0,0),mrt([0,0,0,1],mul(OB.whale.u,w(.012,.8,1.3))));
 {const a=still?-1.1:t*.17-1.1,lp=since('plane'),ax=nrm([.34,1,.10]),q=qaxis(ax,a);const roll=lp<1.6?TAU*ss(0,1.6,lp):0;const o=OB.plane;/* nose is +x: fly the way it points */const base=about(qaxis(o.r,.16+roll),o.o);J.PLANE=mm(mrt(q,[0,0,0]),base);J.PROP=mm(J.PLANE,about(qaxis(o.r,t*26),P('plane',.3,0,0)))}
 J.WHEEL=rot('wheel','f',-t*.22-(since('wheel')<6?ss(0,3,since('wheel'))*4:since('wheel')<1e8?4:0),0,.47,0);
 J.FLAME=mm(scaleAt(OB.tent.u,P('tent',.40,.03,.38),1+w(.16,11)+w(.10,17)),rot('tent','f',w(.10,9),.40,.03,.38));
 J.BUOY=mm(rot('buoy','r',w(.13,1.4),0,-.1,0),rot('buoy','f',w(.12,1.1,1),0,-.1,0));
 {const a=since('ice'),h=a<1.6?Math.abs(sin(a*PI*2.5))*.10*ss(1.6,1.1,a):0;J.PENG=mm(rot('ice','f',w(.075,2.3),-.04,.085,.02),mrt([0,0,0,1],mul(OB.ice.u,h)))}
 {const a=since('mail');J.FLAG=rot('mail','r',a<2.6?-1.35*ss(0,.25,a)*ss(2.6,2.1,a)+.12*sin(a*9)*ss(1.4,.3,a):0,.15,.62,-.02)}
 J.HNICK=mm(rot('beach','u',w(.22,.4),0,.462,0),rot('beach','f',w(.05,.9),0,.462,0));
 for(let i=1;i<7;i++){const o=OB['c'+i];J['C'+i]=mm(mrt(qaxis([.08*sin(i*2),1,.08*cos(i)],still?0:.05*sin(t*.10+i)+t*.006),[0,0,0]),mrt([0,0,0,1],mul(o.o,.012*sin(t*.5+i*1.7))))}
}
// ---------- puffs, splashes, embers
let nP=0;const pt=(p,r,c,a)=>{if(nP<160){PT.set([p[0],p[1],p[2],r*2,c[0],c[1],c[2],a],nP*8);nP++}};const hsh=n=>{const x=sin(n*127.1)*43758.5453;return x-Math.floor(x)};
function puffs(t){nP=0;
 for(let i=0;i<6;i++){const a=(t*.22+i/6)%1,y=.92+a*.62;pt(P('oven',.2+.10*sin(a*5+i)*a+.10*a,y,-.1),(.020+.045*a)*ss(0,.12,a)*ss(1,.7,a)+.001,[1,.96,.95],.92)}
 const pk=since('oven');if(pk<1.6)for(let i=0;i<12;i++){const a=pk/1.6;pt(P('oven',.2+(hsh(i)-.5)*.7*a,.92+a*(.5+hsh(i+9)*.5),-.1+(hsh(i+20)-.5)*.7*a),.05*ss(1,.4,a)+.002,[1,.80,.55],.95)}
 for(let i=0;i<7;i++){const a=(t*.55+hsh(i))%1;pt(P('tent',.40+.05*sin(t*3+i*2)+(hsh(i+3)-.5)*.10,.16+a*.5,.38+(hsh(i+5)-.5)*.10),.0075*(1-a)+.001,[1,.60,.22],1+ss(1,.5,a))}
 for(let i=0;i<4;i++){const a=(t*.16+i/4)%1;pt(P('volc',.02+.10*a*sin(i*3+a*3),.50+a*.55,0),(.030+.060*a)*ss(0,.15,a)*ss(1,.65,a)+.001,mix3([.62,.52,.55],[.92,.86,.88],a),.85)}
 {const c=(t+3)%7,s=Math.min(c,since('whale'));if(s<1.7)for(let i=0;i<22;i++){const d=hsh(i)*.45,a=(s-d)/1.1;if(a<0||a>1)continue;const g=hsh(i+7)*TAU,r=a*(.05+.13*hsh(i+30));pt(P('whale',.14+cos(g)*r,.24+1.7*a*(1-a*.92)*(.35+.12*hsh(i+4)),sin(g)*r),.019*(1-a*.5),[.90,.97,1],.95)}}
 {const x=J.fishx;for(const[at,sx]of[[.16,-1],[1.10,1]]){const s=x-at;if(x>=0&&s>0&&s<.75||(x<0&&sx>0&&false))for(let i=0;i<12;i++){const a=s/.75,g=i/12*TAU,r=.05+.20*a*(.6+.6*hsh(i));pt(add(P('fish',sx*.46+cos(g)*r,-.27+1.3*a*(1-a)*(.30+.35*hsh(i+3)),sin(g)*r),[0,0,0]),.016*(1-a*.6),[.93,.99,1],.95)}}}
 {const s=since('boat');if(s<1.4)for(let i=0;i<16;i++){const a=s/1.4,g=i/16*TAU;pt(P('boat',cos(g)*(.42+.25*a),.02+1.0*a*(1-a)*(.2+.3*hsh(i)),sin(g)*(.20+.25*a)),.018*(1-a),[.95,1,1],.95)}}
 for(const k of['nori','lychee','pudding']){const s=since(k),q={nori:['nori',.30,1.0,.1,1],lychee:['desk',-.70,1.75,.2,.8],pudding:['pack',.26,1.05,.1,.95]}[k];if(s<2)for(let i=0;i<5;i++){const a=clamp((s-i*.14)/1.4,0,1);if(a>0&&a<1)pt(P(q[0],q[1]+(.05*sin(a*8+i)+(hsh(i)-.5)*.34)*q[4],q[2]+a*.42*q[4],q[3]),.026*OB[q[0]].s*q[4]*1.3*sin(a*PI),[.95,.42,.52],1)}}
}
// ---------- camera
const F=4.33;let W=1,H=1,dpr=1,mode='home',stop=null,yaw=0,pitch=.3,vel=[0,0],zoom=1,sea=1;
const HQ=qaxis([1,0,0],.27);let cam={q:HQ,c:[0,0,0],d:8.8,sx:0,sy:0,r:2.35},from=null,to=null,t0=0,dur=1;
const view=()=>opt.view(mode); // {x,y,w,h} the free area for the planet, in css pixels
function frameFor(rad,k){const v=view(),mn=Math.min(W,H);const half=Math.min(v.w,v.h)/mn;return{d:F*rad*k/half+rad*.4,sx:(v.x+v.w/2)/W*2-1,sy:1-(v.y+v.h/2)/H*2}}
function homeCam(q){const v=view(),mn=Math.min(W,H);const d=Math.max(F*1.93/(v.w/mn),F*2.22/(v.h/mn))+.3;return{q:q||HQ,c:[0,0,0],d:d/zoom,sx:(v.x+v.w/2)/W*2-1,sy:1-(v.y+v.h/2)/H*2-.20*F*mn/H/(d/zoom),r:2.45}}
function stopCam(s){const o=OB[s.ob],c=P(s.ob,...s.c),a=pitch,cy=cos(yaw),sy=sin(yaw);const f=add(mul(o.f,cy),mul(o.r,sy)),r=add(mul(o.r,cy),mul(o.f,-sy)),u=o.u;
 // rows of the turn: the object's right, up and front become the screen's
 const R=r,U=add(mul(u,cos(a)),mul(f,-sin(a))),Z=add(mul(u,sin(a)),mul(f,cos(a)));const q=qinv(qbasis(R,U,Z));const g=frameFor(s.rad,s.k||1);return{q,c,d:g.d/zoom,sx:g.sx,sy:g.sy,r:Math.min(2.45,s.rad*2.1)}}
const target=()=>mode==='home'?homeCam(cam.q):stopCam(stop);
function fly(t,ms){from={...cam};to=t;t0=now;const a=2*Math.acos(clamp(Math.abs(from.q.reduce((s,x,i)=>s+x*to.q[i],0)),0,1));dur=still?.001:(ms||(.95+a*.42));fly.a=a}
function step(dt){
 if(intro!==null){const k=clamp((now-intro-.5)/2.9,0,1),e=k*k*k*(k*(k*6-15)+10);cam=homeCam(qmul(HQ,qaxis([0,1,0],-e*TAU)));if(k>=1){intro=null;idle=now}return}
 if(to){if(mode!=='home'){to=stopCam(stop)}const k=clamp((now-t0)/dur,0,1),e=k<.5?4*k*k*k:1-Math.pow(-2*k+2,3)/2;cam={q:slerp(from.q,to.q,e),c:mix3(from.c,to.c,e),d:mix(from.d,to.d,e)+sin(k*PI)*fly.a*.9,sx:mix(from.sx,to.sx,e),sy:mix(from.sy,to.sy,e),r:mix(from.r,to.r,e)};if(k>=1){cam=to;to=null;idle=now}return}
 if(mode==='home'){let q=cam.q;if(!drag){if(Math.hypot(...vel)>.002){q=qmul(qaxis([vel[1],vel[0],0],Math.hypot(...vel)*dt),q);const f=Math.exp(-dt*1.7);vel=[vel[0]*f,vel[1]*f];idle=now}
   if(!still){const y=qrot(q,[0,1,0]),h=Math.hypot(y[0],y[1]);if(h>.35){const roll=Math.atan2(y[0],y[1]);if(Math.abs(roll)<1.5)q=qmul(qaxis([0,0,1],roll*(1-Math.exp(-dt*1.6))),q)}
    const id=ss(2,5,now-idle);q=qmul(q,qaxis([0,1,0],id*.045*dt*(opt.spin?opt.spin():1)))}}cam={...homeCam(qnorm(q)),q:qnorm(q)}}
 else{if(!drag&&Math.hypot(...vel)>.002){yaw-=vel[0]*dt;pitch=clamp(pitch+vel[1]*dt,.04,1.35);const f=Math.exp(-dt*3);vel=[vel[0]*f,vel[1]*f]}cam=stopCam(stop)}}
// ---------- draw
let idle=0,drag=null,intro=null;
function persp(){const mn=Math.min(W,H),a=F*mn/W,b=F*mn/H,n=.05,f=40,o=new Float32Array(16);o[0]=a;o[5]=b;o[8]=-cam.sx;o[9]=-cam.sy;o[10]=(f+n)/(n-f);o[11]=-1;o[14]=2*f*n/(n-f);const v=mI();v[14]=-cam.d;return mm(o,v)}
let VP,QM;
function draw(t){pose(t);puffs(t);QM=mrt(cam.q,mul(qrot(cam.q,cam.c),-1));VP=persp();
 const r=cam.r,z=L,x=nrm(cross([0,1,0],z)),y=cross(z,x),dep=6;const SV=new Float32Array([x[0]/r,y[0]/r,-z[0]/dep,0,x[1]/r,y[1]/r,-z[1]/dep,0,x[2]/r,y[2]/r,-z[2]/dep,0,0,0,0,1]);
 gl.enable(gl.DEPTH_TEST);gl.enable(gl.CULL_FACE);gl.disable(gl.BLEND);
 gl.bindFramebuffer(gl.FRAMEBUFFER,shF);gl.viewport(0,0,SH,SH);gl.clear(gl.DEPTH_BUFFER_BIT);gl.enable(gl.POLYGON_OFFSET_FILL);gl.polygonOffset(1.6,2);gl.useProgram(pDepth.p);gl.uniformMatrix4fv(pDepth.u.uQ,false,QM);gl.uniformMatrix4fv(pDepth.u.uS,false,SV);gl.bindVertexArray(vao);
 const I=mI();for(const[n,m,a,c]of parts){if(m===2)continue;const M=n==='N0'?I:J[n]===undefined?I:J[n];if(!M)continue;gl.uniformMatrix4fv(pDepth.u.uM,false,M);gl.drawElements(gl.TRIANGLES,c,gl.UNSIGNED_INT,a*4)}
 gl.disable(gl.POLYGON_OFFSET_FILL);gl.bindFramebuffer(gl.FRAMEBUFFER,null);gl.viewport(0,0,canvas.width,canvas.height);gl.clearColor(0,0,0,0);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
 const u=pMain.u;gl.useProgram(pMain.p);gl.uniformMatrix4fv(u.uQ,false,QM);gl.uniformMatrix4fv(u.uVP,false,VP);gl.uniformMatrix4fv(u.uS,false,SV);gl.uniform1f(u.uT,t);gl.uniform1f(u.uSea,sea);gl.uniform1f(u.uTex,1/SH);gl.uniform1f(u.uFlick,1+.05*sin(t*9)*sin(t*5.3));gl.uniform1f(u.uNight,mood.n);gl.uniform3f(u.uEye,0,0,cam.d);gl.uniform3fv(u.uL,L);gl.uniform3fv(u.uUp,UP);gl.uniform3fv(u.uSun,mood.sun);gl.uniform3fv(u.uSky,mood.sky);gl.uniform3fv(u.uGnd,mood.gnd);gl.activeTexture(gl.TEXTURE0);gl.bindTexture(gl.TEXTURE_2D,shT);gl.uniform1i(u.uSh,0);
 for(const[n,m,a,c]of parts){const M=n==='N0'?I:J[n]===undefined?I:J[n];if(!M)continue;gl.uniform1i(u.uMat,m);gl.uniformMatrix4fv(u.uM,false,M);gl.drawElements(gl.TRIANGLES,c,gl.UNSIGNED_INT,a*4)}
 gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE_MINUS_SRC_ALPHA);gl.depthMask(false);gl.disable(gl.CULL_FACE);
 if(nP){gl.useProgram(pPt.p);const p=pPt.u;gl.uniformMatrix4fv(p.uQ,false,QM);gl.uniformMatrix4fv(p.uVP,false,VP);gl.uniform1f(p.uPx,F*Math.min(W,H)*dpr*.5);gl.uniform3fv(p.uL,L);gl.uniform3fv(p.uSun,mood.sun);gl.uniform3fv(p.uSky,mood.sky);gl.uniform3fv(p.uGnd,mood.gnd);gl.uniform1f(p.uNight,mood.n);gl.bindVertexArray(ptA);gl.bindBuffer(gl.ARRAY_BUFFER,ptB);gl.bufferSubData(gl.ARRAY_BUFFER,0,PT,0,nP*8);gl.drawArrays(gl.POINTS,0,nP)}
 if(mood.n>.3){gl.useProgram(pBeam.p);const p=pBeam.u;gl.uniformMatrix4fv(p.uQ,false,QM);gl.uniformMatrix4fv(p.uVP,false,VP);gl.bindVertexArray(bmA);const o=OB.light,a=t*.55;for(let k=0;k<2;k++){const b=a+k*PI;gl.uniform3fv(p.uO,P('light',0,1.18,0));gl.uniform3fv(p.uD,add(mul(o.r,cos(b)),mul(o.f,sin(b))));gl.uniform1f(p.uA,.85*mood.n);gl.drawArrays(gl.TRIANGLES,0,48)}}
 gl.depthMask(true);gl.bindVertexArray(null)}
// ---------- what is under a finger
const project=p=>{const w=add(qrot(cam.q,sub(p,cam.c)),[0,0,0]);const x=VP[0]*w[0]+VP[8]*w[2]+VP[12],y=VP[5]*w[1]+VP[9]*w[2]+VP[13],q=-w[2]+cam.d;return[(x/q*.5+.5)*W,(.5-y/q*.5)*H,q]};
function ray(px,py){const mn=Math.min(W,H),nx=px/W*2-1,ny=1-py/H*2;const d=nrm([(nx-cam.sx)/(F*mn/W),(ny-cam.sy)/(F*mn/H),-1]),iq=qinv(cam.q);return{o:add(qrot(iq,[0,0,cam.d]),cam.c),d:qrot(iq,d)}}
function pick(px,py){const{o,d}=ray(px,py);const b=dot(o,d),c=dot(o,o)-1.5*1.5,q=b*b-c,tg=q>0?-b-Math.sqrt(q):1e9;let best=null,bt=1e9;for(const h of opt.hits){let p=P(h.ob,...h.p);const M=h.node&&J[h.node];if(h.node&&!M)continue;if(M)p=[M[0]*p[0]+M[4]*p[1]+M[8]*p[2]+M[12],M[1]*p[0]+M[5]*p[1]+M[9]*p[2]+M[13],M[2]*p[0]+M[6]*p[1]+M[10]*p[2]+M[14]];const r=h.r*OB[h.ob].s+cam.d*.0045;const m=sub(p,o),t=dot(m,d),e=Math.sqrt(Math.max(0,dot(m,m)-t*t));if(e>r||t>tg+r*1.2)continue;const s=t+e*1.4;if(s<bt){bt=s;best=h}}return best}
// ---------- the outside world talks to this
const api={load,OB,get ready(){return ready},get mode(){return mode},get stop(){return stop},get flying(){return!!to},get cam(){return cam},get time(){return now},pick,project:p=>project(p),P,trig,
 resize(){W=canvas.clientWidth;H=canvas.clientHeight;dpr=Math.min(api.maxDpr,window.devicePixelRatio||1);canvas.width=Math.round(W*dpr);canvas.height=Math.round(H*dpr);if(to&&mode==='home')to=homeCam(to.q);else if(!to)cam=target()},maxDpr:2,shadowSize,
 still(b){still=b},sea(x){sea=clamp(x,.5,2.2)},mood(k,quick){moodTo=MOOD[k];if(quick)mood={...moodTo}},
 arrive(){if(!still){intro=now}},go(s){intro=null;mode='stop';stop=s;yaw=s.yaw||0;pitch=s.pitch===undefined?.34:s.pitch;zoom=1;vel=[0,0];fly(stopCam(s))},home(q,ms){intro=null;mode='home';stop=null;zoom=1;vel=[0,0];fly(homeCam(q||HQ),ms)},look(q){const a=nrm(q);/* turn the globe so this direction faces the viewer */const t=qbasis(...(()=>{const z=a,x=nrm(cross([0,1,0],z));return[x,cross(z,x),z]})());api.home(qmul(qaxis([1,0,0],.12),qinv(t)))},
 set(q,c){cam={...cam,...homeCam(q)};if(c)cam=c;to=null},
 dragStart(){intro=null;drag=1;to=null;vel=[0,0]},drag(dx,dy,dt){idle=now;const k=mode==='home'?2.9*cam.d/(F*Math.min(W,H))/1.5:3.4/Math.min(W,H);if(mode==='home')cam.q=qnorm(qmul(qaxis([dy||1e-9,dx,0],Math.hypot(dx,dy)*k*.72),cam.q));else{yaw-=dx*k;pitch=clamp(pitch+dy*k,.04,1.35)}const s=mode==='home'?k*.72:k;const f=.55;vel=[mix(vel[0],dx*s/dt,f),mix(vel[1],dy*s/dt,f)]},dragEnd(stopped){drag=null;if(stopped)vel=[0,0];idle=now;const m=Math.hypot(...vel);if(m>7)vel=vel.map(x=>x*7/m)},
 zoom(k){zoom=clamp(zoom*k,.75,mode==='home'?2.2:1.9)},
 frame(dt){now+=dt;const k=1-Math.exp(-dt*3.2);for(const q of['sun','sky','gnd'])mood[q]=mix3(mood[q],moodTo[q],k);mood.n=mix(mood.n,moodTo.n,k);step(dt);if(ready)draw(still?2.35:now)},
 stepOnly(sec){for(let i=0;i<sec*20;i++){now+=.05;step(.05)}},show(t){now=t;if(ready)draw(t)}};
return api}
