// Turns scene.h into dense triangle meshes with baked soft light. Output: one block per part.
#include "scene.h"
#include <omp.h>
typedef struct{V p,n,c,a,g;float gl,e,b;}Vx; // position, normal, colour, ambient, night glow, gloss, emissive, coast
static int CNT[128];static unsigned char ISMOV[128];
static float HM=1;
static void uni(V p,M*m,const int*cand,int nc,int planet){PT=-1;for(int i=0;i<nc;i++){const Obj*o=OB+cand[i];float bd=len(sub(p,o->c))-o->R;if(bd<m->d){if(bd>.12f){/* far enough: a safe lower bound */ if(bd<m->d){M k=*m;k.d=1e9;eval(o,p,&k);if(k.d<m->d)*m=k;}}else eval(o,p,m);}}
  if(planet){float r=len(p);if(r-R0-.25f<m->d){V n=mul(p,1/r);float b=land(n);float gl=ground(n,b,0),gs=ground(n,b,1);float g=mx(gl,gs);float d=(r-g)*.6f;if(d<m->d){m->d=d;m->c=gl>gs?(b<.055f?HX(0xf4dcaa):HX(0x86c45c)):HX(0x3fb4d0);m->g=0;m->e=0;m->nd=0;}}}}
static inline float rn(unsigned*s){*s^=*s<<13;*s^=*s>>17;*s^=*s<<5;return (*s&0xffffff)/16777216.f;}
static int near(V p,float R,int self,int*out){int n=0;int mv=self>=0&&(OB[self].fl&MOV);for(int i=0;i<NO;i++){if(mv?i!=self:(OB[i].fl&MOV))continue;if(len(sub(p,OB[i].c))-OB[i].R<R)out[n++]=i;}return n;}
#define NR 72
static V SD[NR];
static void bake(Vx*x,int self,unsigned seed){int cd[64];int nc=near(x->p,.75f,self,cd);int pl=self<0||!(OB[self].fl&AIR)||(OB[self].fl&SEA);if(self>=0&&(OB[self].fl&AIR)&&!(OB[self].fl&SEA))pl=0;V n=x->n;unsigned s=seed*747796405u+2891336453u;rn(&s);
  V tx=nrm(cross(fabsf(n.y)<.9f?v(0,1,0):v(1,0,0),n)),ty=cross(n,tx);float ro=rn(&s)*6.2831853f,cr=cosf(ro),sr=sinf(ro);V P=add(x->p,mul(n,.0045f)),acc=v(0,0,0);
  for(int i=0;i<NR;i++){V l=SD[i];float lx=l.x*cr-l.y*sr,ly=l.x*sr+l.y*cr;V d=add(add(mul(tx,lx),mul(ty,ly)),mul(n,l.z));float t=.004f;int hit=0;M m;for(int k=0;k<34;k++){m.d=.4f;m.c=v(1,1,1);m.e=0;uni(add(P,mul(d,t)),&m,cd,nc,pl);if(m.d<.0012f){hit=1;break;}t+=mx(m.d*.95f,.002f);if(t>.75f)break;}
    if(hit){float f=ss(.35f,.75f,t);V h=mul(m.c,.46f);acc=add(acc,add(mul(h,1-f),mul(v(1,1,1),f)));}else acc=add(acc,v(1,1,1));}
  x->a=mul(acc,1.f/NR);
  V g=v(0,0,0);if(self<0||!(OB[self].fl&MOV))for(int i=0;i<NL;i++){int ob=-1;for(int k=0;k<NO;k++)if(!strcmp(OB[k].nm,LT[i].ob)){ob=k;break;}const Obj*o=OB+ob;V lp=add(mul(o->F.o,R0+o->lift),mul(add(add(mul(o->F.r,LT[i].p.x),mul(o->F.u,LT[i].p.y)),mul(o->F.f,LT[i].p.z)),o->sc));V q=sub(lp,P);float d=len(q);if(d>1.3f)continue;q=mul(q,1/d);float nl=cl(dot(n,q)*.85f+.15f);if(nl<=0)continue;float t=.004f,vis=1;for(int k=0;k<30&&t<d-.03f;k++){M m;m.d=.4f;m.e=0;uni(add(P,mul(q,t)),&m,cd,nc,pl);if(m.e>.5f){break;}vis=mn(vis,cl(m.d*14/t*.35f+.0f));if(m.d<.0012f){vis=0;break;}t+=mx(m.d*.95f,.003f);}
     float r0=.16f;g=add(g,mul(LT[i].c,nl*vis*(r0*r0)/(d*d+r0*r0*.35f)*(1-ss(.7f,1.3f,d))));}
  x->g=g;}
static int OI=0;static FILE*F;static long TV=0,TI=0;static int NB=0;
static void emit(int node,int mat,Vx*vx,int nv,int*ix,int ni){ // smooth the baked light a little over the surface, then write
  V*a=malloc(nv*sizeof(V)*2),*g=a+nv;float*w=malloc(nv*4);for(int it=0;it<4;it++){for(int i=0;i<nv;i++){a[i]=vx[i].a;g[i]=vx[i].g;w[i]=1;}for(int i=0;i<ni;i+=3)for(int k=0;k<3;k++){int p=ix[i+k],q=ix[i+(k+1)%3];float s=cl(dot(vx[p].n,vx[q].n)*4-3);a[p]=add(a[p],mul(vx[q].a,s));g[p]=add(g[p],mul(vx[q].g,s));w[p]+=s;a[q]=add(a[q],mul(vx[p].a,s));g[q]=add(g[q],mul(vx[p].g,s));w[q]+=s;}for(int i=0;i<nv;i++){vx[i].a=mul(a[i],1/w[i]);vx[i].g=mul(g[i],1/w[i]);}}
  free(a);free(w);int h[4]={node,mat+16*OI,nv,ni};fwrite(h,4,4,F);fwrite(vx,sizeof(Vx),nv,F);fwrite(ix,4,ni,F);TV+=nv;TI+=ni;NB++;}
static float D1(const Obj*o,int pt,V p){M m={1e9,{0,0,0},0,0,0};PT=pt;eval(o,p,&m);return m.d;}
static void meshprim(int oi,int pt,int node){const Obj*o=OB+oi;V lo=sub(o->c,v(o->R,o->R,o->R)),hi=add(o->c,v(o->R,o->R,o->R));float inr=0;
  // find the part
  for(int pass=0;pass<3;pass++){const int G=40;V s=v((hi.x-lo.x)/G,(hi.y-lo.y)/G,(hi.z-lo.z)/G);float hd=len(s)*.5f*1.25f;float X0=1e9,Y0=1e9,Z0=1e9,X1=-1e9,Y1=-1e9,Z1=-1e9,mind=1e9;
    #pragma omp parallel for schedule(dynamic,2) reduction(min:X0,Y0,Z0,mind) reduction(max:X1,Y1,Z1)
    for(int k=0;k<G;k++)for(int j=0;j<G;j++)for(int i=0;i<G;i++){V p=v(lo.x+(i+.5f)*s.x,lo.y+(j+.5f)*s.y,lo.z+(k+.5f)*s.z);float d=D1(o,pt,p);if(d<mind)mind=d;if(d<hd){X0=mn(X0,p.x-s.x*.5f);X1=mx(X1,p.x+s.x*.5f);Y0=mn(Y0,p.y-s.y*.5f);Y1=mx(Y1,p.y+s.y*.5f);Z0=mn(Z0,p.z-s.z*.5f);Z1=mx(Z1,p.z+s.z*.5f);}}
    if(X1<X0)return;lo=v(X0,Y0,Z0);hi=v(X1,Y1,Z1);inr=mx(inr,-mind);}
  V ex=sub(hi,lo);float me=mx(ex.x,mx(ex.y,ex.z));float fine=!strcmp(o->nm,"desk")||!strcmp(o->nm,"nori")||!strcmp(o->nm,"pack")||!strcmp(o->nm,"mail")?.0042f:.0052f;if(!strcmp(o->nm,"boat"))fine=.0040f;if(o->fl&AIR)fine=.010f;float h=mn(mn(me/60,mx(inr/3.2f,.0009f)),fine)*HM;h=mx(h,.0011f);h=mx(h,me/230);
  lo=sub(lo,v(h*1.5f,h*1.5f,h*1.5f));int nx=(int)(ex.x/h)+4,ny=(int)(ex.y/h)+4,nz=(int)(ex.z/h)+4;size_t N=(size_t)nx*ny*nz;float*D=malloc(N*4);
  int B=4,bx=(nx+B-1)/B,by=(ny+B-1)/B,bz=(nz+B-1)/B;
  #pragma omp parallel for schedule(dynamic,1)
  for(int c=0;c<bz;c++)for(int b=0;b<by;b++)for(int a=0;a<bx;a++){V p=v(lo.x+(a*B+1.5f)*h,lo.y+(b*B+1.5f)*h,lo.z+(c*B+1.5f)*h);float d=D1(o,pt,p);int skip=fabsf(d)>h*B*1.5f;for(int k=c*B;k<nz&&k<c*B+B;k++)for(int j=b*B;j<ny&&j<b*B+B;j++)for(int i=a*B;i<nx&&i<a*B+B;i++)D[((size_t)k*ny+j)*nx+i]=skip?d:D1(o,pt,v(lo.x+i*h,lo.y+j*h,lo.z+k*h));}
  int*id=malloc(N*4);memset(id,-1,N*4);int nv=0,cap_=1<<14;Vx*vx=malloc(cap_*sizeof(Vx));
  #define DD(i,j,k) D[((size_t)(k)*ny+(j))*nx+(i)]
  for(int k=0;k<nz-1;k++)for(int j=0;j<ny-1;j++)for(int i=0;i<nx-1;i++){float d[8];int in=0;for(int q=0;q<8;q++){d[q]=DD(i+(q&1),j+(q>>1&1),k+(q>>2));in+=d[q]<0;}if(in==0||in==8)continue;V s=v(0,0,0);int c=0;for(int q=0;q<8;q++)for(int ax=1;ax<8;ax<<=1)if(!(q&ax)&&(d[q]<0)!=(d[q|ax]<0)){float t=d[q]/(d[q]-d[q|ax]);s=add(s,v((q&1)+(ax==1)*t,(q>>1&1)+(ax==2)*t,(q>>2)+(ax==4)*t));c++;}
    if(nv==cap_){cap_*=2;vx=realloc(vx,cap_*sizeof(Vx));}vx[nv].p=v(lo.x+(i+s.x/c)*h,lo.y+(j+s.y/c)*h,lo.z+(k+s.z/c)*h);id[((size_t)k*ny+j)*nx+i]=nv++;}
  if(!nv){free(D);free(id);free(vx);return;}
  int ci=1<<16,ni=0;int*ix=malloc(ci*4);
  for(int k=1;k<nz-1;k++)for(int j=1;j<ny-1;j++)for(int i=1;i<nx-1;i++){float d0=DD(i,j,k);for(int ax=0;ax<3;ax++){float d1=ax==0?DD(i+1,j,k):ax==1?DD(i,j+1,k):DD(i,j,k+1);if((d0<0)==(d1<0))continue;int q[4];
     #define ID(a,b,c) id[((size_t)(c)*ny+(b))*nx+(a)]
     if(ax==0){q[0]=ID(i,j-1,k-1);q[1]=ID(i,j,k-1);q[2]=ID(i,j,k);q[3]=ID(i,j-1,k);}else if(ax==1){q[0]=ID(i-1,j,k-1);q[1]=ID(i-1,j,k);q[2]=ID(i,j,k);q[3]=ID(i,j,k-1);}else{q[0]=ID(i-1,j-1,k);q[1]=ID(i,j-1,k);q[2]=ID(i,j,k);q[3]=ID(i-1,j,k);}
     if(q[0]<0||q[1]<0||q[2]<0||q[3]<0)continue;if(ni+6>ci){ci*=2;ix=realloc(ix,ci*4);}int fl=d0<0;int A=q[0],Bq=q[1],C=q[2],E=q[3];if(!fl){int t=Bq;Bq=E;E=t;}
     if(len(sub(vx[A].p,vx[C].p))<=len(sub(vx[Bq].p,vx[E].p))){int t[6]={A,Bq,C,A,C,E};memcpy(ix+ni,t,24);}else{int t[6]={A,Bq,E,Bq,C,E};memcpy(ix+ni,t,24);}ni+=6;}}
  free(D);free(id);unsigned char*hid=malloc(nv);
  int allc[64];int na=near(o->c,o->R,oi,allc);
  #pragma omp parallel for schedule(dynamic,64)
  for(int i=0;i<nv;i++){V p=vx[i].p,n;float e=mx(h*.35f,.0007f);for(int it=0;it<4;it++){n=v(D1(o,pt,v(p.x+e,p.y,p.z))-D1(o,pt,v(p.x-e,p.y,p.z)),D1(o,pt,v(p.x,p.y+e,p.z))-D1(o,pt,v(p.x,p.y-e,p.z)),D1(o,pt,v(p.x,p.y,p.z+e))-D1(o,pt,v(p.x,p.y,p.z-e)));float l=len(n);if(l<1e-9f){n=o->F.u;break;}n=mul(n,1/l);if(it<3){float d=D1(o,pt,p)/mx(.35f,l/(2*e));d=mx(-h,mn(h,d));p=sub(p,mul(n,d));}}
    if(len(sub(p,vx[i].p))<h*1.4f)vx[i].p=p;else p=vx[i].p;vx[i].n=n;M m={1e9,{0,0,0},0,0,0};PT=pt;eval(o,p,&m);vx[i].c=m.c;vx[i].gl=m.g;vx[i].e=m.e;vx[i].b=1;
    M u={1e9,{0,0,0},0,0,0};uni(add(p,mul(n,.0012f)),&u,allc,na,!(o->fl&MOV));hid[i]=u.d<(u.nd==node?-.0025f:u.nd==N0&&node==N0?-.003f:-.010f);}
  int mj=0;for(int i=0;i<ni;i+=3)if(!(hid[ix[i]]&&hid[ix[i+1]]&&hid[ix[i+2]])){ix[mj]=ix[i];ix[mj+1]=ix[i+1];ix[mj+2]=ix[i+2];mj+=3;}ni=mj;
  int*rm=malloc(nv*4);memset(rm,-1,nv*4);int n2=0;for(int i=0;i<ni;i++)if(rm[ix[i]]<0)rm[ix[i]]=n2++;Vx*v2=malloc((n2+1)*sizeof(Vx));for(int i=0;i<nv;i++)if(rm[i]>=0)v2[rm[i]]=vx[i];for(int i=0;i<ni;i++)ix[i]=rm[ix[i]];
  if(ni){
  #pragma omp parallel for schedule(dynamic,32)
  for(int i=0;i<n2;i++)bake(v2+i,oi,i+pt*7919);
  int cloud=!strncmp(o->nm,"c",1)&&o->nm[1]>='1'&&o->nm[1]<='9'&&!o->nm[2];emit(node,cloud?3:0,v2,n2,ix,ni);}
  free(rm);free(v2);free(vx);free(ix);free(hid);}
static V cube(int f,float a,float b){V p=f==0?v(1,b,-a):f==1?v(-1,b,a):f==2?v(a,1,-b):f==3?v(a,-1,b):f==4?v(a,b,1):v(-a,b,-1);return nrm(p);}
static void globe(int sea,int N){for(int f=0;f<6;f++){int nv=(N+1)*(N+1);Vx*vx=malloc(nv*sizeof(Vx));
  #pragma omp parallel for schedule(dynamic,2)
  for(int j=0;j<=N;j++)for(int i=0;i<=N;i++){Vx*x=vx+j*(N+1)+i;float a=tanf((i*2.f/N-1)*.7853982f),b=tanf((j*2.f/N-1)*.7853982f);V n=cube(f,a,b);float bb=land(n);float r=ground(n,bb,sea);x->p=mul(n,r);x->b=bb;
     V tx=nrm(cross(fabsf(n.y)<.9f?v(0,1,0):v(1,0,0),n)),ty=cross(n,tx);float e=.004f;V nx=nrm(add(n,mul(tx,e))),ny=nrm(add(n,mul(ty,e))),mx_=nrm(sub(n,mul(tx,e))),my=nrm(sub(n,mul(ty,e)));V du=sub(mul(nx,ground(nx,land(nx),sea)),mul(mx_,ground(mx_,land(mx_),sea))),dv=sub(mul(ny,ground(ny,land(ny),sea)),mul(my,ground(my,land(my),sea)));V q=nrm(cross(du,dv));if(dot(q,n)<0)q=mul(q,-1);x->n=q;
     V g=mixv(HX(0x9ad468),HX(0x72b552),.5f+.5f*sinf(n.x*17+n.z*13)*sinf(n.y*15+n.x*4));x->c=sea?HX(0x3fb4d0):g;x->gl=sea?.55f:.03f;x->e=0;}
  int*ix=malloc(N*N*24),ni=0;for(int j=0;j<N;j++)for(int i=0;i<N;i++){int q=j*(N+1)+i;Vx*A=vx+q,*B=vx+q+1,*C=vx+q+N+2,*D=vx+q+N+1;int keep=0;if(sea){keep=A->b<.07f||B->b<.07f||C->b<.07f||D->b<.07f;}else for(int k=0;k<4;k++){Vx*z=k==0?A:k==1?B:k==2?C:D;if(z->b>-.10f)keep=1;}if(!keep)continue;int t[6]={q,q+1,q+N+2,q,q+N+2,q+N+1};memcpy(ix+ni,t,24);ni+=6;}
  int*rm=malloc(nv*4);memset(rm,-1,nv*4);int n2=0;for(int i=0;i<ni;i++)if(rm[ix[i]]<0)rm[ix[i]]=n2++;Vx*v2=malloc((n2+1)*sizeof(Vx));for(int i=0;i<nv;i++)if(rm[i]>=0)v2[rm[i]]=vx[i];for(int i=0;i<ni;i++)ix[i]=rm[ix[i]];
  #pragma omp parallel for schedule(dynamic,32)
  for(int i=0;i<n2;i++)bake(v2+i,-1,i+f*99991);
  if(ni)emit(0,sea?2:1,v2,n2,ix,ni);free(rm);free(vx);free(v2);free(ix);}}
int main(int c,char**a){scene_init();if(c>2)HM=atof(a[2]);const char*only=c>3?a[3]:0;for(int i=0;i<NR;i++){float u=(i+.5f)/NR,r=sqrtf(u),t=i*2.39996323f;SD[i]=v(r*cosf(t),r*sinf(t),sqrtf(1-u));}
  for(int i=0;i<NO;i++)if(!(OB[i].fl&(SEA|AIR)))fprintf(stderr,"%s b=%.2f\n",OB[i].nm,land(OB[i].F.o));if(c>3&&!strcmp(a[3],"where"))return 0;
  F=fopen(a[1],"wb");double t0=omp_get_wtime();if(!only||!strcmp(only,"globe")){globe(0,(int)(230/HM));globe(1,(int)(110/HM));fprintf(stderr,"globe %ld v %.0fs\n",TV,omp_get_wtime()-t0);}
  for(int i=0;i<NO;i++){if(only&&strcmp(only,OB[i].nm))continue;long v0=TV;PT=-2;PX=0;M m={1e9,{0,0,0},0,0,0};eval(OB+i,OB[i].c,&m);int n=PX,nd[256];memcpy(nd,NODE,sizeof nd);if(n>255){fprintf(stderr,"too many parts\n");exit(1);}OI=i+1;for(int k=0;k<n;k++)meshprim(i,k,nd[k]);fprintf(stderr,"%s parts %d verts %ld %.0fs\n",OB[i].nm,n,TV-v0,omp_get_wtime()-t0);}
  fclose(F);fprintf(stderr,"total %ld v %ld t, %d blocks, %.0fs\n",TV,TI/3,NB,omp_get_wtime()-t0);
  // where things are, for the page
  F=fopen("objects.json","w");fprintf(F,"{");for(int i=0;i<NO;i++){Obj*o=OB+i;V p=mul(o->F.o,R0+o->lift);fprintf(F,"%s\"%s\":{\"o\":[%.4f,%.4f,%.4f],\"r\":[%.4f,%.4f,%.4f],\"u\":[%.4f,%.4f,%.4f],\"f\":[%.4f,%.4f,%.4f],\"s\":%.3f}",i?",\n":"",o->nm,p.x,p.y,p.z,o->F.r.x,o->F.r.y,o->F.r.z,o->F.u.x,o->F.u.y,o->F.u.z,o->F.f.x,o->F.f.y,o->F.f.z,o->sc);}fprintf(F,"}\n");fclose(F);}
