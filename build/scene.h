// Nick's planet, sculpted as distance fields. mesh.c turns each part into triangles.
#include "vec.h"
typedef struct{float d;V c;float g,e;int nd;}M;
static __thread int PX,PT=-1,ND,NODE[256]; static __thread float SC=1,EM=0;
static inline void U(M*m,float d,V c,float g){
  if(PT>=0){if(PX++!=PT)return;m->d=d*SC;m->c=c;m->g=g;m->e=EM;m->nd=ND;return;}
  if(PT==-2){NODE[PX++]=ND;return;}
  d*=SC;if(d<m->d){m->d=d;m->c=c;m->g=g;m->e=EM;m->nd=ND;}}
static inline void UE(M*m,float d,V c,float g,float e){EM=e;U(m,d,c,g);EM=0;}
#define SKIP(x) if(PT==-1&&(x)*SC>m->d)return
static inline float rep(float x,float s,int n){float h=(n-1)*.5f,i=roundf(x/s+h);i=i<0?0:i>n-1?n-1:i;return x-(i-h)*s;}
static inline V rz(V p,float a){float c=cosf(a),s=sinf(a);return v(c*p.x-s*p.y,s*p.x+c*p.y,p.z);}
static inline V angrep(V p,int n,int*id){float se=6.2831853f/n,a=atan2f(p.z,p.x),i=roundf(a/se);if(id)*id=((int)i%n+n)%n;float b=a-i*se,r=sqrtf(p.x*p.x+p.z*p.z);return v(r*cosf(b),p.y,r*sinf(b));}
enum{N0,N_NICK,N_NICKE,N_LY,N_LYE,N_LYT,N_NO,N_NOE,N_NOT,N_PU,N_PUE,N_BOAT,N_BNICK,N_FISH,N_WHALE,N_PLANE,N_PROP,N_WHEEL,N_FLAME,N_BUOY,N_PENG,N_FLAG,N_HNICK,N_C1,N_C2,N_C3,N_C4,N_C5,N_C6,N_COUNT};

// ---------- cats. t: 1 Nori (wide white stripe), 2 Lychee (Siamese), 3 Pudding (dark mask, narrow stripe)
static void cat(M*m,V p,V o,float s,float a,int t,int headonly,int nh,int ne,int nt){
  V q=mul(ry(sub(p,o),a),1/s);SKIP((len(sub(q,v(0,.42f,.02f)))-.66f)*s);float S0=SC;SC*=s;int n0=ND;
  V cream=t==1?HX(0xfff6ea):t==2?HX(0xf6e8d2):HX(0xf9eedd),back=t==1?HX(0xc9ab8f):t==2?HX(0xd2b592):HX(0xc49a74),dark=t==1?HX(0x6c5a56):t==2?HX(0x574239):HX(0x43322e),mask=t==1?HX(0x7f6b66):t==2?HX(0x86695a):HX(0x57423c);
  if(!headonly){
    float b=sm(cap(q,v(0,.17f,-.07f),v(0,.36f,0),.20f,.135f),ell(q,v(0,.35f,.09f),v(.17f,.15f,.11f)),.07f);
    V aq=v(fabsf(q.x),q.y,q.z);b=sm(b,ell(aq,v(.135f,.12f,-.01f),v(.095f,.125f,.15f)),.05f);
    b=sm(b,cap(aq,v(.075f,.30f,.12f),v(.08f,.05f,.19f),.055f,.052f),.05f);
    if(t!=2){b=sm(b,cap(q,v(0,.355f,.125f),v(0,.225f,.222f),.062f,.010f),.045f);b=sm(b,cap(aq,v(.055f,.355f,.115f),v(.066f,.265f,.212f),.055f,.010f),.035f);b=sm(b,cap(aq,v(.10f,.345f,.06f),v(.142f,.285f,.152f),.05f,.010f),.035f);}else b=sm(b,cap(q,v(0,.38f,.14f),v(0,.28f,.195f),.055f,.012f),.03f);
    U(m,b,mixv(back,cream,ss(-.05f,.045f,q.z-.35f*fabsf(q.x)+.016f*sinf(q.y*40)+.010f*sinf(q.x*55))),.05f);
    U(m,sm(ell(aq,v(.082f,.036f,.215f),v(.056f,.042f,.062f)),ell(aq,v(.165f,.034f,.135f),v(.05f,.038f,.066f)),.01f),t==2?mask:cream,.05f);
    U(m,mn(cap(aq,v(.066f,.045f,.268f),v(.066f,.026f,.274f),.0045f,.0045f),cap(aq,v(.098f,.045f,.268f),v(.098f,.026f,.274f),.0045f,.0045f)),mul(dark,.9f),.05f);
    ND=nt;float w=t==1?1.15f:t==2?.85f:1;float tl=sm(sm(cap(q,v(.11f,.09f,-.17f),v(.27f,.085f,-.14f),.048f*w,.060f*w),cap(q,v(.27f,.085f,-.14f),v(.35f,.10f,.02f),.060f*w,.066f*w),.03f),cap(q,v(.35f,.10f,.02f),v(.31f,.12f,.16f),.066f*w,.036f),.03f);
    U(m,tl,mixv(dark,back,.10f+.10f*sinf(q.x*60)*sinf(q.z*50)),.05f);ND=n0;
  }else{V aq=v(fabsf(q.x),q.y,q.z);U(m,cap(aq,v(.1f,.40f,.12f),v(.1f,.37f,.19f),.05f,.055f),cream,.05f);U(m,mn(cap(aq,v(.084f,.40f,.236f),v(.084f,.37f,.246f),.0045f,.0045f),cap(aq,v(.114f,.40f,.236f),v(.114f,.37f,.246f),.0045f,.0045f)),mul(dark,.9f),.05f);U(m,cap(q,v(0,.2f,0),v(0,.4f,.02f),.16f,.14f),cream,.05f);}
  ND=nh;V h=sub(q,v(0,.58f,.05f));float ax=fabsf(h.x),e0=t==2?.275f:.215f,er=t==2?.066f:.056f;V e=v(ax,h.y,h.z);
  float hd=ell(h,v(0,0,0),v(.205f,.17f,.17f));if(t!=2){hd=sm(hd,ell(e,v(.13f,-.06f,.03f),v(.097f,.078f,.09f)),.05f);hd=sm(hd,cap(e,v(.17f,-.055f,.02f),v(.247f,-.118f,.005f),.050f,.010f),.03f);hd=sm(hd,cap(e,v(.16f,-.02f,.0f),v(.238f,-.055f,-.03f),.050f,.010f),.03f);}else hd=sm(hd,ell(h,v(0,-.06f,.06f),v(.12f,.08f,.1f)),.05f);
  hd=sm(hd,ell(e,v(.028f,-.052f,.150f),v(.040f,.030f,.030f)),.02f);
  V hc=cream;float bl=t==1?.030f+.05f*cl(-h.y*6+.2f):t==3?.012f+.20f*cl(-h.y*1.0f+.065f):0;
  if(t==1){float k1=ss(bl,bl+.010f,ax)*ss(-.062f,-.044f,h.y+.32f*(ax-.085f));hc=mixv(cream,mask,k1*ss(-.13f,-.05f,h.z));hc=mixv(hc,back,(1-ss(-.13f,-.02f,h.z))*.8f);}
  if(t==3){float w=ss(bl,bl+.01f,ax)*ss(-.085f,-.062f,h.y)*(1-ss(.095f,.125f,h.y))*(1-ss(.155f,.175f,ax))*ss(-.02f,.02f,h.z);hc=mixv(mixv(cream,back,.35f),mask,w);if(h.y<-.05f&&ax<.09f&&h.z>0)hc=cream;}
  if(t==2){float w=(1-ss(.085f,.150f,ax-.30f*cl(-h.y*1.2f+.03f)))*ss(-.115f,-.075f,h.y)*(1-ss(.10f,.15f,h.y))*ss(-.02f,.05f,h.z);hc=mixv(cream,mask,w);if(h.y>.045f&&ax<.11f&&h.z>-.02f){float st=.5f+.5f*cosf(h.x*105);hc=mixv(hc,dark,.8f*ss(.66f,.86f,st)*ss(.045f,.06f,h.y));}if(h.z>.05f)hc=mixv(hc,dark,.45f*(1-ss(.018f,.045f,ax))*(1-ss(.02f,.05f,h.y))*ss(-.07f,-.04f,h.y));}
  U(m,hd,hc,.05f);
  U(m,cap(e,v(.115f,.11f,-.01f),v(t==2?.165f:.145f,e0,-.02f),er,.014f),t==1?mask:dark,.05f);
  U(m,cap(e,v(.118f,.12f,.035f),v(t==2?.158f:.14f,e0-.045f,.012f),er*.62f,.008f),HX(0xd8a59c),.05f);
  float ez=t==2?.158f:.152f;
  if(t==3)U(m,ell(e,v(.078f,.030f,ez-.002f),v(.043f,.022f,.030f)),mask,.05f);
  ND=ne;U(m,ell(e,v(.078f,.008f,ez),v(.036f,.038f,.022f)),t==2?HX(0x5f97cf):HX(0x6aa5df),.9f);U(m,ell(e,v(.077f,.008f,ez+.010f),v(.021f,.029f,.018f)),HX(0x120c14),.95f);
  UE(m,sph(v(h.x+(h.x>0?0:.018f),h.y,h.z),v(h.x>0?.068f:-.068f,.022f,ez+.0255f),.0085f),v(1,1,1),.2f,.6f);
  ND=nh;U(m,ell(h,v(0,-.032f,t==2?.180f:.180f),v(.018f,.013f,.012f)),t==2?HX(0xb85a3e):HX(0xf08c96),.4f);
  U(m,mn(mn(cap(e,v(0,-.045f,.185f),v(.013f,-.059f,.184f),.0042f,.0042f),cap(e,v(.013f,-.059f,.184f),v(.032f,-.062f,.178f),.0042f,.0042f)),cap(e,v(.032f,-.062f,.178f),v(.050f,-.048f,.170f),.0042f,.003f)),HX(0x3a2a2e),.1f);
  U(m,mn(cap(e,v(.062f,-.040f,.165f),v(.235f,-.022f,.105f),.0032f,.0016f),cap(e,v(.062f,-.052f,.163f),v(.225f,-.068f,.105f),.0032f,.0016f)),v(1,1,1),.2f);
  ND=n0;SC=S0;}

// ---------- Nick
static float HR[46][4];static void hairinit(void){unsigned s=7;
  #define RN (s^=s<<13,s^=s>>17,s^=s<<5,(s&0xffffff)/16777216.f)
  for(int i=0;i<46;i++){float y=1-i/45.f*1.02f,r=sqrtf(mx(0,1-y*y)),t=i*2.39996f;float X=cosf(t)*r*.262f,Y=.075f+y*.245f,Z=sinf(t)*r*.255f-.02f;if(Z>.14f&&Y<.17f)Y=.17f+.03f*RN;if(Y<.10f&&fabsf(X)>.2f)Y=.12f;HR[i][0]=X;HR[i][1]=Y;HR[i][2]=Z;HR[i][3]=.060f+.034f*RN;}}
static void nhead(M*m,V h,int shades,int nh,int ne){SKIP(len(h)-.52f);int n0=ND;ND=nh;V e=v(fabsf(h.x),h.y,h.z);V sk=HX(0xf8cfae);
  float f=ell(h,v(0,0,0),v(.275f,.285f,.265f));f=sm(f,ell(h,v(0,-.12f,.06f),v(.19f,.16f,.17f)),.08f);
  U(m,f,mixv(sk,HX(0xf0907c),.55f*(1-ss(.025f,.075f,len(sub(e,v(.155f,-.075f,.215f)))))),.08f);
  U(m,ell(e,v(.278f,-.02f,-.01f),v(.045f,.065f,.04f)),sk,.08f);
  float r=1e9;for(int i=0;i<46;i++)r=sm(r,len(sub(h,v(HR[i][0],HR[i][1],HR[i][2])))-HR[i][3],.016f);r=mn(r,mx(ell(h,v(0,.0f,-.03f),v(.292f,.30f,.275f)),mx(-(h.y+.10f),(h.z-.05f-.6f*mx(h.y-.06f,0)))));
  float t=.5f+.5f*sinf(h.x*62+sinf(h.y*50)*1.5f+h.z*36);U(m,r,mixv(HX(0x2b1c1b),HX(0x54342b),t*.6f),.25f);
  if(!shades){ND=ne;U(m,ell(e,v(.105f,-.010f,.248f),v(.029f,.038f,.018f)),HX(0x2a1712),.95f);UE(m,sph(v(h.x+(h.x>0?0:.018f),h.y,h.z),v(h.x>0?.096f:-.096f,.004f,.2665f),.0085f),v(1,1,1),.1f,.6f);ND=nh;
    V g=sub(e,v(.105f,-.012f,.272f));float gl=len(v(mx(fabsf(g.x)-.042f,0),mx(fabsf(g.y)-.030f,0),0))-.030f;gl=sqrtf(gl*gl+g.z*g.z)-.0085f;U(m,gl,HX(0x1b1a22),.7f);
    U(m,mn(cap(h,v(-.036f,.0f,.278f),v(.036f,.0f,.278f),.0075f,.0075f),cap(e,v(.176f,0,.262f),v(.272f,.0f,.06f),.0075f,.0075f)),HX(0x1b1a22),.7f);
    U(m,cap(e,v(.072f,.078f,.258f),v(.142f,.066f,.236f),.0105f,.007f),HX(0x33211f),.1f);}
  else{V g=sub(e,v(.112f,-.004f,.262f));g=ry(g,.18f);U(m,box(g,v(0,0,0),v(.092f,.064f,.018f),.018f),HX(0x17161d),.95f);U(m,mn(cap(h,v(-.03f,.022f,.278f),v(.03f,.022f,.278f),.013f,.013f),cap(e,v(.19f,.022f,.25f),v(.275f,.012f,.04f),.012f,.010f)),HX(0x17161d),.7f);
    U(m,cap(e,v(.075f,.090f,.256f),v(.155f,.082f,.226f),.0105f,.007f),HX(0x33211f),.1f);}
  U(m,sph(h,v(0,-.062f,.272f),.020f),HX(0xf3bd9a),.1f);
  float s=1e9;for(int i=0;i<6;i++){float t0=-1+i/3.f,t1=t0+1/3.f;s=mn(s,cap(h,v(t0*.064f,-.134f+.026f*t0*t0,.252f-.010f*t0*t0),v(t1*.064f,-.134f+.026f*t1*t1,.252f-.010f*t1*t1),.0085f,.0085f));}U(m,s,HX(0x8c3a34),.2f);ND=n0;}
static void nickdesk(M*m,V p){SKIP(len(sub(p,v(.2f,1.35f,-.35f)))-1.05f);V o=sub(p,v(.2f,0,-.30f));V hood=HX(0x2f6fb8);
  U(m,box(p,v(.2f,1.02f,-.78f),v(.36f,.52f,.05f),.05f),HX(0x4a4f63),.1f);U(m,box(p,v(.2f,.55f,-.45f),v(.34f,.05f,.33f),.05f),HX(0x4a4f63),.1f);U(m,cap(p,v(.2f,.1f,-.5f),v(.2f,.55f,-.5f),.04f,.04f),HX(0x33374a),.3f);{int id;V w=angrep(sub(p,v(.2f,0,-.5f)),5,&id);U(m,mn(cap(w,v(0,.10f,0),v(.30f,.06f,0),.032f,.024f),sph(w,v(.30f,.045f,0),.045f)),HX(0x33374a),.3f);}
  V a=v(fabsf(o.x),o.y,o.z);U(m,cap(a,v(.13f,.66f,-.06f),v(.15f,.66f,.30f),.11f,.10f),HX(0x37425c),.05f);
  float b=cap(o,v(0,.70f,-.08f),v(0,1.20f,-.06f),.29f,.19f);b=sm(b,cap(a,v(.22f,1.18f,-.05f),v(.36f,.98f,.12f),.10f,.095f),.08f);b=sm(b,cap(a,v(.36f,.98f,.12f),v(.20f,1.10f,.40f),.095f,.08f),.05f);U(m,b,hood,.05f);
  V hq=rx(sub(o,v(0,1.33f,-.02f)),1.25f);U(m,tor(hq,v(0,0,0),.155f,.062f),mul(hood,.82f),.05f);U(m,cap(a,v(.06f,1.27f,.13f),v(.07f,1.11f,.19f),.012f,.012f),HX(0xf5efe2),.05f);
  U(m,sm(sph(a,v(.17f,1.10f,.45f),.062f),cap(a,v(.17f,1.1f,.45f),v(.12f,1.07f,.5f),.04f,.03f),.02f),HX(0xf6cdab),.08f);
  U(m,cap(o,v(0,1.35f,0),v(0,1.55f,-.02f),.09f,.09f),HX(0xf0c3a0),.05f);
  nhead(m,rx(ry(sub(o,v(0,1.70f,-.02f)),.30f),.10f),0,N_NICK,N_NICKE);}
static void person(M*m,V p,int pose,V tee,int nh){SKIP(len(sub(p,v(0,.95f,0)))-1.15f);V a=v(fabsf(p.x),p.y,p.z);V sk=HX(0xf6cdab);
  U(m,cap(a,v(.095f,.10f,0),v(.10f,.48f,0),.078f,.095f),HX(0x2f3b5c),.05f);U(m,ell(a,v(.10f,.045f,.045f),v(.085f,.055f,.135f)),HX(0xfaf5ea),.2f);
  float b=cap(p,v(0,.52f,0),v(0,.90f,-.01f),.205f,.165f);b=sm(b,cap(a,v(.16f,.93f,-.01f),v(.275f,.78f,.03f),.085f,.082f),.05f);b=mx(b,-(p.y-.425f));U(m,b,tee,.05f);U(m,ell(p,v(0,.46f,0),v(.180f,.12f,.165f)),HX(0x2f3b5c),.05f);
  if(pose==0)U(m,mn(cap(a,v(.28f,.77f,.03f),v(.30f,.62f,.06f),.052f,.048f),cap(a,v(.30f,.62f,.06f),v(.20f,.50f,.12f),.048f,.045f)),sk,.08f);
  else U(m,mn(cap(a,v(.28f,.77f,.03f),v(.27f,.68f,.14f),.052f,.048f),cap(a,v(.27f,.68f,.14f),v(.05f,.72f,.33f),.048f,.055f)),sk,.08f);
  U(m,cap(p,v(0,.98f,0),v(0,1.16f,0),.085f,.085f),sk,.05f);
  if(pose==0){float hw=box(p,v(0,.80f,.165f),v(.085f,.018f,.02f),.01f);U(m,hw,HX(0x5fb6dc),.05f);}
  nhead(m,rx(ry(sub(p,v(0,1.33f,0)),pose?-.1f:-.35f),pose?.05f:-.04f),pose==0,nh,nh);}

// ---------- the desk
static void o_desk(M*m,V p){p=add(p,v(.2f,0,.05f));V wd=HX(0xc98552);
  U(m,box(p,v(.2f,.96f,.25f),v(1.08f,.045f,.47f),.03f),wd,.3f);U(m,box(p,v(-.68f,.44f,.25f),v(.17f,.48f,.41f),.03f),mul(wd,.86f),.2f);U(m,box(p,v(1.10f,.44f,.25f),v(.15f,.48f,.41f),.03f),mul(wd,.86f),.2f);
  for(int s=0;s<2;s++){float X=s?1.10f:-.68f;V q=v(p.x-X,rep(p.y-.48f,.28f,3),p.z);U(m,box(q,v(0,0,.66f),v(.125f,.115f,.012f),.01f),mul(wd,.97f),.25f);U(m,cap(q,v(-.04f,0,.685f),v(.04f,0,.685f),.017f,.017f),HX(0xf2c661),.7f);}
  U(m,box(p,v(.2f,1.018f,.32f),v(.31f,.013f,.2f),.012f),HX(0xb9c2cc),.5f);
  V q=rx(sub(p,v(.2f,1.03f,.52f)),.16f);U(m,box(q,v(0,.20f,0),v(.31f,.20f,.012f),.012f),HX(0xdfe5ea),.5f);UE(m,box(q,v(0,.20f,-.0125f),v(.285f,.175f,.004f),.004f),HX(0xbfe3ff),.3f,1);
  {float X=q.x,Y=q.y-.20f;V z=v(X,Y,q.z-.012f);float fb=mx(ell(z,v(-.012f,0,0),v(.082f,.040f,.02f)),fabsf(z.z)-.004f);float ta=mx(mx(mx(X>0?-(X-.06f):.06f-X,X-.125f),fabsf(Y)-(X-.055f)*.62f),fabsf(z.z)-.004f);U(m,mn(fb,ta),HX(0x2f6fb8),.5f);}
  U(m,mx(cyl(p,v(.76f,1.085f,.42f),.062f,.08f,.012f),-cyl(p,v(.76f,1.13f,.42f),.048f,.08f,.005f)),HX(0xfaf5ea),.5f);U(m,mx(cyl(p,v(.76f,1.09f,.42f),.0645f,.018f,.004f),-cyl(p,v(.76f,1.13f,.42f),.048f,.08f,.005f)),HX(0x3f7fc0),.5f);U(m,tor(sub(p,v(.835f,1.085f,.42f)),v(0,0,0),.036f,.013f),HX(0xfaf5ea),.5f);U(m,cyl(p,v(.76f,1.10f,.42f),.05f,.03f,.004f),HX(0x5a3322),.6f);
  U(m,cyl(p,v(1.06f,1.02f,.08f),.10f,.018f,.012f),HX(0xf2c04e),.5f);U(m,mn(cap(p,v(1.06f,1.02f,.08f),v(1.14f,1.38f,.02f),.014f,.014f),cap(p,v(1.14f,1.38f,.02f),v(.94f,1.60f,.10f),.014f,.014f)),HX(0xf2c04e),.5f);
  U(m,mx(cap(p,v(.95f,1.60f,.10f),v(.86f,1.49f,.16f),.045f,.115f),-sph(p,v(.80f,1.40f,.20f),.10f)),HX(0xe2503f),.4f);UE(m,sph(p,v(.845f,1.47f,.17f),.052f),HX(0xffe9a8),.3f,1);
  // a stack of books and a small plant
  U(m,box(ry(sub(p,v(-.16f,1.03f,.02f)),.12f),v(0,0,0),v(.13f,.024f,.095f),.008f),HX(0x3f9058),.3f);U(m,box(ry(sub(p,v(-.16f,1.078f,.02f)),-.10f),v(0,0,0),v(.12f,.022f,.09f),.008f),HX(0xe2503f),.3f);U(m,box(ry(sub(p,v(-.16f,1.122f,.02f)),.22f),v(0,0,0),v(.11f,.020f,.085f),.008f),HX(0xf2c04e),.3f);
  U(m,cap(p,v(-.16f,1.17f,.02f),v(-.16f,1.23f,.02f),.045f,.055f),HX(0xfaf5ea),.4f);{V w=sub(p,v(-.16f,1.24f,.02f));int id;w=angrep(w,7,&id);U(m,cap(w,v(.01f,0,0),v(.075f,.11f,0),.022f,.008f),HX(0x4fa35a),.2f);U(m,cap(sub(p,v(-.16f,1.24f,.02f)),v(0,0,0),v(.01f,.16f,0),.022f,.008f),HX(0x5fb468),.2f);}
  nickdesk(m,p);cat(m,p,v(-.63f,1.0f,.27f),.80f,-.1f,2,0,N_LY,N_LYE,N_LYT);}
static void o_nori(M*m,V p){cat(m,p,v(0,0,0),1.2f,0,1,0,N_NO,N_NOE,N_NOT);V q=sub(p,v(-.42f,.10f,.26f));U(m,sph(q,v(0,0,0),.105f),HX(0xe2503f),.1f);
  U(m,mn(mn(tor(rx(q,.5f),v(0,0,0),.103f,.009f),tor(ry(q,.9f),v(0,0,0),.103f,.009f)),tor(rx(ry(q,-.6f),1.2f),v(0,0,0),.103f,.009f)),HX(0xf08070),.1f);U(m,mn(cap(q,v(.07f,-.08f,.05f),v(.18f,-.095f,.13f),.010f,.010f),cap(q,v(.18f,-.095f,.13f),v(.30f,-.095f,.08f),.010f,.010f)),HX(0xe2503f),.1f);}
static void o_pack(M*m,V p){float b=box(p,v(0,.34f,0),v(.27f,.34f,.19f),.11f);b=mx(b,-box(p,v(0,.78f,.0f),v(.20f,.20f,.13f),.05f));U(m,b,HX(0xe08a3c),.08f);U(m,box(p,v(0,.22f,.19f),v(.18f,.14f,.055f),.05f),HX(0xc7702c),.08f);U(m,cap(p,v(-.12f,.30f,.246f),v(.12f,.30f,.246f),.008f,.008f),HX(0x37524a),.05f);U(m,box(p,v(0,.24f,.248f),v(.02f,.03f,.008f),.006f),HX(0xf2c661),.6f);
  V a=v(fabsf(p.x),p.y,p.z);U(m,box(a,v(.20f,.40f,.185f),v(.02f,.24f,.018f),.01f),HX(0x37524a),.05f);U(m,box(a,v(.13f,.40f,-.20f),v(.03f,.24f,.03f),.02f),HX(0x37524a),.05f);
  U(m,cap(p,v(-.33f,.12f,.0f),v(-.33f,.36f,0),.065f,.065f),HX(0x5fb6cc),.6f);U(m,cyl(p,v(-.33f,.45f,0),.045f,.035f,.01f),HX(0xfaf5ea),.4f);
  U(m,cap(p,v(.33f,.14f,-.02f),v(.33f,.44f,-.02f),.075f,.075f),HX(0x3f7fc0),.1f);U(m,mn(tor(rx(sub(p,v(.33f,.20f,-.02f)),1.5708f),v(0,0,0),.074f,.008f),tor(rx(sub(p,v(.33f,.38f,-.02f)),1.5708f),v(0,0,0),.074f,.008f)),HX(0x23384c),.1f);
  // boots
  V q=ry(sub(p,v(.50f,0,.24f)),-.35f);q.x=fabsf(q.x)-.075f;U(m,sm(cap(q,v(0,.07f,-.05f),v(0,.20f,-.05f),.055f,.055f),cap(q,v(0,.055f,-.04f),v(0,.055f,.08f),.055f,.05f),.03f),HX(0x8a5230),.2f);U(m,box(q,v(0,.018f,.015f),v(.058f,.018f,.125f),.016f),HX(0x3a2c28),.2f);U(m,cyl(q,v(0,.245f,-.05f),.060f,.016f,.014f),HX(0xe08a3c),.1f);
  cat(m,p,v(0,.28f,0),.86f,0,3,1,N_PU,N_PUE,0);}
static void o_mail(M*m,V p){U(m,box(p,v(0,.26f,0),v(.035f,.34f,.035f),.012f),HX(0xa8744a),.1f);
  V q=sub(p,v(0,.62f,0));float d=mn(box(q,v(0,-.02f,0),v(.135f,.10f,.22f),.02f),mx(sqrtf(q.x*q.x+(q.y-.055f)*(q.y-.055f))-.135f,fabsf(q.z)-.22f)-.0f);U(m,d,HX(0x2f8fc8),.45f);
  float dd=mn(box(q,v(0,-.02f,.226f),v(.112f,.080f,.008f),.006f),mx(sqrtf(q.x*q.x+(q.y-.055f)*(q.y-.055f))-.112f,fabsf(q.z-.226f)-.008f));U(m,dd,HX(0x256f9f),.4f);
  ND=N_FLAG;U(m,mn(box(q,v(.150f,.10f,-.02f),v(.008f,.12f,.012f),.005f),box(q,v(.150f,.19f,.04f),v(.008f,.040f,.065f),.006f)),HX(0xe2503f),.4f);ND=0;
  V l=rx(rz(sub(q,v(.0f,.045f,.27f)),.14f),-.25f);U(m,box(l,v(0,0,0),v(.088f,.058f,.006f),.004f),HX(0xfffaf0),.2f);U(m,mn(cap(v(fabsf(l.x),l.y,l.z),v(0,-.012f,.0065f),v(.078f,.048f,.0065f),.0035f,.0035f),sph(l,v(0,-.012f,.007f),.013f)),HX(0xe2503f),.2f);
  int id;V g=angrep(sub(p,v(0,0,0)),6,&id);U(m,cap(g,v(.06f,-.03f,0),v(.11f,.075f,0),.020f,.006f),HX(0x5fa048),.1f);}
static void rock(M*m,V p,V c,float r,V col){V q=sub(p,c);U(m,sm(ell(q,v(0,0,0),v(r,r*.7f,r*.9f)),ell(q,v(r*.4f,r*.15f,-r*.2f),v(r*.6f,r*.62f,r*.7f)),r*.12f)+r*.03f*sinf(q.x*9/r)*sinf(q.z*8/r),col,.1f);}
static void o_light(M*m,V p){U(m,cyl(p,v(0,.03f,0),.24f,.08f,.03f),HX(0xc9c2ba),.1f);U(m,cap(p,v(0,.1f,0),v(0,1.0f,0),.165f,.105f),HX(0xfffaf0),.35f);
  for(int k=0;k<2;k++){float y0=.32f+k*.38f;float r=.165f-.06f*(y0-.1f)/.9f;U(m,cyl(p,v(0,y0,0),r+.004f,.095f,.004f)+(p.y-y0)*.06f,HX(0xe2503f),.35f);}
  U(m,cyl(p,v(0,1.08f,0),.160f,.022f,.01f),HX(0x37424f),.4f);{int id;V a=angrep(p,8,&id);U(m,cap(a,v(.146f,1.09f,0),v(.146f,1.175f,0),.0065f,.0065f),HX(0x37424f),.4f);V t=rx(sub(p,v(0,1.175f,0)),1.5708f);U(m,tor(t,v(0,0,0),.146f,.0075f),HX(0x37424f),.4f);}
  UE(m,cyl(p,v(0,1.18f,0),.082f,.085f,.02f),HX(0xffe08a),.3f,1.4f);{int id;V a=angrep(p,6,&id);U(m,cap(a,v(.085f,1.10f,0),v(.085f,1.27f,0),.007f,.007f),HX(0x37424f),.4f);}
  U(m,cap(p,v(0,1.29f,0),v(0,1.40f,0),.115f,.02f),HX(0xe2503f),.35f);U(m,sph(p,v(0,1.43f,0),.024f),HX(0xf2c661),.7f);
  U(m,box(p,v(0,.20f,.155f),v(.050f,.095f,.03f),.02f),HX(0x3f6f9a),.2f);UE(m,box(p,v(0,.52f,.139f),v(.026f,.034f,.014f),.008f),HX(0xffd98a),.4f,.9f);UE(m,box(p,v(0,.90f,.112f),v(.022f,.030f,.014f),.008f),HX(0xffd98a),.4f,.9f);
  rock(m,p,v(-.26f,.02f,.10f),.11f,HX(0x9b948f));rock(m,p,v(.24f,.0f,.16f),.13f,HX(0xa8a19a));rock(m,p,v(.10f,.0f,.28f),.075f,HX(0x8f8884));rock(m,p,v(-.05f,.0f,-.28f),.13f,HX(0x9b948f));}
static void o_oven(M*m,V p){U(m,box(p,v(0,.21f,0),v(.30f,.33f,.24f),.05f),HX(0xf08aa4),.3f);U(m,box(p,v(0,.25f,.225f),v(.20f,.135f,.03f),.03f),HX(0xc22a55),.4f);UE(m,box(p,v(0,.24f,.25f),v(.15f,.085f,.02f),.02f),HX(0xff8a24),.5f,1.3f);
  // something is baking in there
  U(m,mx(ell(p,v(0,.185f,.262f),v(.075f,.062f,.02f)),-(p.y-.185f)),HX(0x9a4a1e),.3f);U(m,box(p,v(0,.180f,.264f),v(.090f,.007f,.012f),.004f),HX(0x7a3018),.3f);
  V a=v(fabsf(p.x),p.y,p.z);U(m,mn(cap(p,v(-.13f,.415f,.285f),v(.13f,.415f,.285f),.016f,.016f),cap(a,v(.115f,.415f,.285f),v(.115f,.405f,.24f),.012f,.012f)),HX(0xf6c33c),.8f);{V q=v(rep(p.x,.17f,3),p.y,p.z);U(m,ell(q,v(0,.49f,.245f),v(.028f,.028f,.020f)),HX(0xfffaf0),.5f);U(m,cap(q,v(0,.49f,.266f),v(.008f,.510f,.264f),.004f,.004f),HX(0xc22a55),.3f);}
  U(m,ell(p,v(0,.60f,0),v(.36f,.15f,.30f)),HX(0xf3b86a),.25f);U(m,ell(p,v(0,.68f,.02f),v(.24f,.11f,.2f)),HX(0xffdf9a),.25f);{V q=v(rep(p.x,.11f,3),p.y,p.z);U(m,cap(q,v(-.02f,.776f-.6f*0,.13f),v(.02f,.784f,-.06f),.010f,.010f),HX(0xe39a4c),.2f);}
  U(m,cap(p,v(.2f,.6f,-.1f),v(.2f,.86f,-.1f),.05f,.05f),HX(0xfffaf0),.2f);U(m,cyl(p,v(.2f,.90f,-.1f),.062f,.022f,.01f),HX(0xc22a55),.3f);
  U(m,box(p,v(0,-.03f,.31f),v(.16f,.045f,.07f),.012f),HX(0xe8dcc8),.1f);}
static void brick(M*m,V p,V c,float a,int w,int dn,V col){V q=ry(sub(p,c),a);U(m,mn(box(q,v(0,.045f,0),v(w*.045f,.043f,dn*.045f),.008f),cyl(v(rep(q.x,.09f,w),q.y,rep(q.z,.09f,dn)),v(0,.10f,0),.025f,.018f,.005f)),col,.5f);}
static void o_brick(M*m,V p){V w=HX(0xf4efe6),y=HX(0xf6c33c),r=HX(0xe2493f);
  U(m,box(p,v(0,-.055f,0),v(.33f,.055f,.24f),.012f),HX(0x8b98a1),.4f);brick(m,p,v(0,0,0),0,6,4,w);brick(m,p,v(0,.09f,0),0,6,4,y);brick(m,p,v(0,.18f,0),0,6,4,w);brick(m,p,v(0,.27f,0),0,7,5,r);brick(m,p,v(0,.36f,0),0,5,3,r);brick(m,p,v(0,.45f,0),0,3,1,r);brick(m,p,v(.18f,.45f,-.0f),0,1,1,w);
  U(m,box(p,v(-.09f,.09f,.180f),v(.045f,.10f,.012f),.008f),HX(0x3a7fc6),.4f);U(m,sph(p,v(-.065f,.09f,.194f),.008f),y,.7f);UE(m,box(p,v(.12f,.15f,.180f),v(.05f,.045f,.012f),.008f),HX(0x9ad4f2),.6f,.35f);U(m,mn(box(p,v(.12f,.15f,.190f),v(.004f,.045f,.006f),.002f),box(p,v(.12f,.15f,.190f),v(.05f,.004f,.006f),.002f)),v(1,1,1),.4f);
  brick(m,p,v(.44f,-.01f,.14f),.5f,2,2,HX(0x3a7fc6));brick(m,p,v(.42f,-.01f,.34f),-.3f,3,2,HX(0x3f9f58));brick(m,p,v(.43f,.08f,.33f),.1f,2,2,y);brick(m,p,v(-.42f,-.01f,.24f),.8f,2,2,r);
  // brick tree
  brick(m,p,v(-.42f,-.02f,-.08f),0,1,1,HX(0x8a5a38));brick(m,p,v(-.42f,.07f,-.08f),0,3,3,HX(0x3f9f58));brick(m,p,v(-.42f,.16f,-.08f),0,2,2,HX(0x4fb468));brick(m,p,v(-.42f,.25f,-.08f),0,1,1,HX(0x4fb468));}
static void o_boat(M*m,V p){ND=N_BOAT;float h=ell(p,v(.02f,.10f,0),v(.50f,.24f,.20f));h=mx(h,p.y-.16f);h=mx(h,-ell(p,v(.02f,.20f,0),v(.43f,.12f,.155f)));U(m,mx(h,p.y-.045f),HX(0x2f6fb8),.4f);U(m,mx(h-.001f,.045f-p.y),HX(0xfffaf0),.4f);
  {float e=ell(v(p.x-.02f,0,p.z),v(0,0,0),v(.472f,1,.184f)),a=fabsf(e)-.013f,b=fabsf(p.y-.160f)-.008f;U(m,mn(mx(a,b),0)+sqrtf(mx(a,0)*mx(a,0)+mx(b,0)*mx(b,0))-.008f,HX(0xc98552),.3f);}
  U(m,mx(ell(p,v(.02f,.10f,0),v(.42f,.20f,.165f)),fabsf(p.y-.085f)-.008f),HX(0xd9a878),.2f);
  U(m,box(p,v(.12f,.25f,0),v(.12f,.12f,.095f),.03f),HX(0xfffaf0),.35f);U(m,box(p,v(.10f,.385f,0),v(.16f,.018f,.125f),.012f),HX(0xe2503f),.35f);UE(m,box(p,v(.215f,.29f,0),v(.03f,.042f,.075f),.01f),HX(0x6cc0e4),.8f,.35f);UE(m,box(p,v(.13f,.29f,0),v(.065f,.040f,.100f),.01f),HX(0x6cc0e4),.8f,.35f);
  U(m,cap(p,v(.06f,.40f,0),v(.05f,.58f,0),.007f,.005f),HX(0x37424f),.4f);U(m,mx(box(p,v(.005f,.545f,0),v(.05f,.028f,.004f),.003f),-1),HX(0xf6c33c),.2f);
  U(m,box(p,v(-.40f,.17f,0),v(.035f,.06f,.035f),.012f),HX(0x37424f),.4f);
  // Nick at the stern, rod out over the water
  {float S=.235f;V q=ry(sub(p,v(-.17f,.09f,0)),-1.15f);float S0=SC;SC*=S;person(m,mul(q,1/S),1,HX(0xf6c33c),N_BNICK);SC=S0;}
  U(m,mn(cap(p,v(-.215f,.262f,.028f),v(-.40f,.46f,.10f),.0075f,.0055f),cap(p,v(-.40f,.46f,.10f),v(-.58f,.56f,.17f),.0055f,.003f)),HX(0xb5522f),.3f);U(m,cap(p,v(-.58f,.56f,.17f),v(-.66f,.02f,.21f),.0022f,.0022f),v(1,1,1),.2f);U(m,sph(p,v(-.262f,.300f,.05f),.015f),HX(0xf2c661),.8f);U(m,sph(p,v(-.66f,.015f,.21f),.018f),HX(0xe2503f),.4f);
  for(int i=0;i<4;i++)U(m,ell(v(p.x,p.y,fabsf(p.z)),v(.30f-.17f*i,.004f,.155f+.018f*i),v(.085f,.026f,.035f)),v(1,1,1),.1f);ND=0;}
static void signpost(M*m,V p){U(m,box(p,v(0,.20f,0),v(.018f,.26f,.018f),.006f),HX(0x8a5a38),.1f);V q=rz(sub(p,v(.02f,.38f,.025f)),-.10f);float d=mx(box(q,v(0,0,0),v(.13f,.045f,.012f),.006f),q.x*.7f+fabsf(q.y)*.9f-.092f);U(m,d,HX(0xd9a05e),.1f);q=rz(sub(p,v(-.02f,.26f,.025f)),.08f);q.x=-q.x;d=mx(box(q,v(0,0,0),v(.11f,.040f,.012f),.006f),q.x*.7f+fabsf(q.y)*.9f-.078f);U(m,d,HX(0xe8b878),.1f);}
static void o_tent(M*m,V p){signpost(m,ry(sub(p,v(-.40f,0,.26f)),-.15f));V a=v(fabsf(p.x),p.y,p.z);float d=mx(a.x*.80f+p.y*.60f-.21f,fabsf(p.z)-.24f);d=mx(d,-p.y-.06f)-.012f;U(m,d,HX(0xf08c36),.12f);
  float o=mx(mx(a.x*.95f+p.y*.31f-.085f,fabsf(p.z-.250f)-.006f),-p.y-.05f);U(m,o,HX(0x5a2f38),.1f);U(m,cap(a,v(.0f,.33f,.255f),v(.262f,-.01f,.255f),.010f,.010f),HX(0xfff2dc),.2f);U(m,cap(p,v(0,.345f,-.25f),v(0,.345f,.25f),.010f,.010f),HX(0xfff2dc),.2f);
  U(m,cap(a,v(.20f,.075f,.18f),v(.36f,-.02f,.30f),.0045f,.0045f),HX(0xfff2dc),.2f);
  // campfire
  V f=sub(p,v(.40f,0,.38f));int id;V g=angrep(f,8,&id);U(m,ell(g,v(.105f,.012f,0),v(.032f,.028f,.034f)),HX(0x9b948f),.1f);g=angrep(f,3,&id);U(m,cap(g,v(-.02f,.055f,0),v(.085f,.018f,0),.016f,.018f),HX(0x7a4a2c),.1f);
  ND=N_FLAME;UE(m,sm(cap(f,v(0,.05f,0),v(.012f,.19f,0),.050f,.006f),cap(f,v(.03f,.05f,.01f),v(.045f,.13f,.01f),.030f,.005f),.02f),HX(0xff6414),.1f,1.5f);UE(m,cap(f,v(0,.05f,.026f),v(.008f,.12f,.022f),.034f,.006f),HX(0xffd860),.1f,1.8f);ND=0;
  U(m,cap(p,v(.18f,.035f,.56f),v(.42f,.035f,.64f),.040f,.040f),HX(0x8a5a38),.1f);}
static float ridge(V p,V c,float r,float h,float k){V q=sub(p,c);float a=atan2f(q.z,q.x);float R=r*(1+.10f*sinf(a*3+k)+.06f*sinf(a*7+k*2));return cap(q,v(0,-.12f,0),v(0,h,0),R,.028f);}
static void o_mount(M*m,V p){for(int i=0;i<3;i++){V c=i==0?v(0,0,0):i==1?v(.34f,0,.10f):v(-.30f,0,.14f);float h=i==0?.62f:i==1?.44f:.38f,r=i==0?.38f:.30f;float d=ridge(p,c,r,h,i*2.f);float a=atan2f(p.z-c.z,p.x-c.x);float sl=h*.60f+.035f*sinf(a*5+i)+.02f*sinf(a*9);U(m,d,p.y>sl?HX(0xf4f8ff):p.y>.10f?mixv(HX(0x8a8db0),HX(0x9ea1c0),.5f+.5f*sinf(a*7)):HX(0x7d9f78),.1f);}}
static void o_pine(M*m,V p){U(m,cap(p,v(0,-.06f,0),v(0,.2f,0),.045f,.04f),HX(0x8a5a38),.1f);for(int i=0;i<3;i++)U(m,cap(p,v(0,.24f+i*.17f,0),v(0,.42f+i*.17f,0),.19f-.045f*i,.03f),i&1?HX(0x3f8f62):HX(0x357f58),.12f);}
static void o_palm(M*m,V p){float tr=1e9;V a=v(0,-.06f,0);for(int i=1;i<=5;i++){float t=i/5.f;V b=v(.16f*t*t,.9f*t,0);tr=mn(tr,cap(p,a,b,.054f-.004f*i,.050f-.004f*i));a=b;}U(m,tr-.004f*sinf(p.y*70),fmodf(p.y*11+10,2)>1?HX(0xb98556):HX(0xa8744a),.1f);
  V c=sub(p,v(.16f,.92f,0));for(int k=0;k<2;k++){V c2=k?ry(c,.39f):c;int id;V l=angrep(c2,k?6:7,&id);float dr=(k?.16f:.09f)*sinf(mn(mx(l.x,0)/.5f,1)*2.2f)-(k?.30f:.62f)*l.x*l.x;float w=.075f*(1-.35f*l.x);U(m,ell(v(l.x-.25f,l.y-dr+fabsf(l.z)*.35f,l.z),v(0,0,0),v(.28f,.022f,w))*.62f,k?HX(0x63b767):HX(0x4a9c55),.2f);}
  {int id;V l=angrep(c,3,&id);U(m,sph(l,v(.062f,-.05f,0),.046f),HX(0x7a4d30),.3f);}}
static void o_fish(M*m,V p){ND=N_FISH;V q=p;q.y+=.5f*q.x*q.x;U(m,ell(q,v(0,0,0),v(.25f,.085f,.052f)),q.y>.022f?HX(0x2f7f96):q.y>-.008f?HX(0xf6c33c):HX(0xf4f6f4),.6f);V aq=v(q.x,fabsf(q.y),q.z);U(m,cap(aq,v(-.20f,0,0),v(-.36f,.115f,0),.026f,.008f),HX(0xf6c33c),.4f);U(m,mn(cap(q,v(.02f,.075f,0),v(-.08f,.135f,0),.018f,.006f),cap(q,v(.0f,-.075f,0),v(-.08f,-.125f,0),.016f,.006f)),HX(0xf6c33c),.4f);V z=v(q.x,q.y,fabsf(q.z));U(m,cap(z,v(.08f,-.015f,.045f),v(-.01f,-.045f,.085f),.014f,.006f),HX(0xf6c33c),.4f);U(m,sph(z,v(.170f,.014f,.030f),.021f),v(1,1,1),.6f);U(m,sph(z,v(.177f,.015f,.040f),.0135f),HX(0x120c14),.9f);ND=0;}
// ---------- the far side
static void o_volc(M*m,V p){float a=atan2f(p.z,p.x);float R=.44f*(1+.07f*sinf(a*4+1)+.04f*sinf(a*9));float d=cap(p,v(0,-.10f,0),v(0,.46f,0),R,.13f);d=mx(d,-cap(p,v(0,.62f,0),v(0,.50f,0),.13f,.085f));float g=ss(.18f,.32f,p.y+.04f*sinf(a*6)+.02f*sinf(a*13));U(m,d,mixv(HX(0x6fae5a),HX(0x84584c),g),.1f);
  UE(m,ell(p,v(0,.445f,0),v(.10f,.03f,.10f)),HX(0xff7a2a),.3f,1.4f);
  UE(m,sm(cap(p,v(.02f,.525f,.125f),v(.05f,.36f,.262f),.022f,.026f),cap(p,v(.05f,.36f,.262f),v(.02f,.22f,.355f),.026f,.018f),.02f),HX(0xff6a22),.3f,1.2f);}
static void o_beach(M*m,V p){ // Nick on holiday
  {float S=.42f;float S0=SC;SC*=S;person(m,mul(sub(p,v(0,0,0)),1/S),0,HX(0x24242c),N_HNICK);SC=S0;}
  V q=rz(rx(sub(p,v(-.30f,.0f,-.06f)),.10f),.10f);float s=ell(q,v(0,.36f,0),v(.095f,.42f,.020f));U(m,mx(s,-(fabsf(q.x)-.013f)),q.y>.36f?HX(0xe2503f):HX(0xffb43a),.6f);U(m,mx(s-.0015f,fabsf(q.x)-.0135f),HX(0xfffaf0),.6f);
  V u=rz(sub(p,v(.55f,0,-.10f)),-.10f);U(m,cap(u,v(0,-.05f,0),v(0,.62f,0),.012f,.012f),HX(0xfffaf0),.3f);float cn=mx(ell(u,v(0,.50f,0),v(.30f,.16f,.30f)),-ell(u,v(0,.485f,0),v(.29f,.145f,.29f)));cn=mx(cn,.50f-u.y);{float se=.62831853f,an=atan2f(u.z,u.x),k=an/(2*se);k=fabsf(k-roundf(k))*2*se;float rr=sqrtf(u.x*u.x+u.z*u.z);float cut=(k-se*.5f)*rr*.8f;U(m,mx(cn,cut),HX(0xf0647a),.15f);U(m,mx(cn,-cut),HX(0xfffaf0),.15f);}U(m,sph(u,v(0,.665f,0),.016f),HX(0xf2c661),.6f);
  V t=ry(sub(p,v(.50f,.012f,.16f)),.2f);U(m,box(t,v(0,0,0),v(.10f,.012f,.20f),.008f),HX(0xfffaf0),.05f);{V z=v(t.x,t.y,rep(t.z,.10f,4));U(m,box(z,v(0,.002f,0),v(.1005f,.0125f,.024f),.006f),HX(0x5fb6dc),.05f);}
  {V k=rz(sub(p,v(.14f,.055f,.36f)),.5f);float a3=atan2f(k.z,k.x),z3=a3/2.0944f;z3=fabsf(z3-roundf(z3))*2.0944f;float r3=sqrtf(k.x*k.x+k.z*k.z),c3=(z3-.5236f)*r3*.8f,b3=len(k)-.06f;U(m,mx(b3,c3),HX(0xe2503f),.5f);U(m,mx(b3,-c3),HX(0xfffaf0),.5f);}}
static void tower(M*m,V p,V c,V h,int nx,int ny,int nz,V col,V win){U(m,box(p,add(c,v(0,h.y-.03f,0)),v(h.x,h.y+.03f,h.z),.010f),col,.3f);V q=sub(p,c);float py=(2*h.y-.05f)/ny;float yy=rep(q.y-h.y-.002f,py,ny);float px=2*h.x/(nx+.25f),pz=2*h.z/(nz+.25f);float a=box(v(rep(q.x,px,nx),yy,fabsf(q.z)-h.z),v(0,0,0),v(px*.31f,py*.30f,.005f),.003f),b=box(v(fabsf(q.x)-h.x,yy,rep(q.z,pz,nz)),v(0,0,0),v(.005f,py*.30f,pz*.31f),.003f);UE(m,mn(a,b),win,.7f,.8f);}
static void o_city(M*m,V p){V w=HX(0x7fb6d2);tower(m,p,v(0,0,-.08f),v(.085f,.36f,.085f),3,9,3,HX(0xe8e4dc),w);U(m,cyl(p,v(0,.75f,-.08f),.062f,.035f,.01f),HX(0xe8e4dc),.3f);U(m,cap(p,v(0,.76f,-.08f),v(0,.90f,-.08f),.008f,.004f),HX(0xe2503f),.4f);
  tower(m,p,v(-.20f,0,-.02f),v(.075f,.25f,.075f),3,7,3,HX(0x4f86ad),HX(0xcfeaf6));tower(m,p,v(.19f,0,-.04f),v(.070f,.29f,.080f),2,8,3,HX(0xd98a6a),w);tower(m,p,v(-.10f,0,.14f),v(.080f,.15f,.065f),3,4,2,HX(0xf2c98a),w);tower(m,p,v(.12f,0,.15f),v(.070f,.19f,.060f),2,5,2,HX(0x8fb8b0),HX(0xe8f6f2));tower(m,p,v(-.33f,0,.10f),v(.060f,.12f,.060f),2,3,2,HX(0xe8a0a0),w);tower(m,p,v(.33f,0,.09f),v(.062f,.13f,.062f),2,3,2,HX(0xb8a8d8),w);
  U(m,box(p,v(-.20f,.52f,-.02f),v(.035f,.03f,.035f),.008f),HX(0x4a7694),.3f);U(m,cap(p,v(.19f,.575f,-.04f),v(.19f,.64f,-.04f),.05f,.02f),HX(0xc0745a),.3f);}
static void o_wheel(M*m,V p){V a=v(p.x,p.y,fabsf(p.z));U(m,box(p,v(0,.0f,0),v(.40f,.035f,.17f),.012f),HX(0xc98552),.1f);{V q=v(rep(p.x,.2f,4),p.y,fabsf(p.z));U(m,cap(q,v(0,0,.13f),v(0,-.20f,.13f),.016f,.016f),HX(0xa8744a),.1f);}
  U(m,mn(cap(a,v(0,.47f,.07f),v(-.17f,.03f,.12f),.014f,.017f),cap(a,v(0,.47f,.07f),v(.17f,.03f,.12f),.014f,.017f)),HX(0xfffaf0),.3f);
  ND=N_WHEEL;V q=sub(p,v(0,.47f,0));UE(m,mn(tor(v(q.x,q.y,fabsf(q.z)-.035f),v(0,0,0),.33f,.0095f),tor(v(q.x,q.y,fabsf(q.z)-.035f),v(0,0,0),.20f,.007f)),HX(0xf0647a),.4f,.35f);int id;V r=angrep(v(q.x,q.z,q.y),10,&id);U(m,cap(v(r.x,fabsf(r.y),r.z),v(0,.05f,0),v(.33f,.035f,0),.0065f,.0065f),HX(0xfffaf0),.3f);U(m,cap(v(q.x,q.y,fabsf(q.z)),v(0,0,0),v(0,0,.075f),.030f,.030f),HX(0xf2c661),.5f);
  static const unsigned CC[5]={0xe2503f,0xf6c33c,0x3f9f58,0x3a7fc6,0xf08aa4};for(int k=0;k<5;k++){float A=k*6.2831853f/5;float d=1e9;for(int s=0;s<2;s++){float B=A+s*3.14159265f;d=mn(d,ell(q,v(.33f*cosf(B),.33f*sinf(B),0),v(.046f,.046f,.044f)));}UE(m,d,HX(CC[k]),.5f,.12f);}ND=0;}
static void o_truck(M*m,V p){U(m,box(p,v(-.05f,.19f,0),v(.20f,.125f,.115f),.025f),HX(0x2fa39a),.4f);U(m,box(p,v(.195f,.155f,0),v(.065f,.09f,.105f),.025f),HX(0x2fa39a),.4f);U(m,box(p,v(.235f,.195f,0),v(.03f,.038f,.085f),.012f),HX(0x9ad4f2),.8f);{V q=v(fabsf(p.x-.02f)-.15f,p.y,fabsf(p.z)-.105f);V w=rx(sub(q,v(0,.055f,0)),1.5708f);U(m,cyl(w,v(0,0,0),.055f,.022f,.01f),HX(0x2b2a33),.3f);U(m,cyl(w,v(0,0,0),.026f,.026f,.006f),HX(0xe8e4dc),.5f);}
  UE(m,box(p,v(-.05f,.215f,.112f),v(.13f,.055f,.008f),.006f),HX(0xffd98a),.3f,1);V q=rx(sub(p,v(-.05f,.285f,.16f)),.45f);U(m,box(q,v(0,0,0),v(.145f,.008f,.055f),.006f),fmodf(p.x*22+40,2)>1?HX(0xfffaf0):HX(0xe2503f),.2f);U(m,box(p,v(-.05f,.150f,.135f),v(.135f,.007f,.030f),.005f),HX(0xe8e4dc),.4f);
  V t=sub(p,v(-.05f,.335f,0));float sh=mx(sqrtf(t.x*t.x+t.y*t.y)-.115f,-t.y-.01f);V z=v(t.x,t.y,fabsf(t.z));U(m,mx(sh,fabsf(z.z-.032f-t.y*.12f)-.008f)-.003f,HX(0xf6c33c),.2f);float w=.010f*sinf(atan2f(t.y,t.x)*14);U(m,mx(mx(sqrtf(t.x*t.x+t.y*t.y)-.128f-w,-t.y),fabsf(t.z)-.024f)*.7f,HX(0x5fb84f),.2f);{V g=v(fabsf(t.x)-.045f,t.y,t.z);U(m,sph(g,v(0,.108f,.012f),.022f),HX(0xe2503f),.3f);}}
static void o_whale(M*m,V p){ND=N_WHALE;float b=ell(p,v(0,.03f,0),v(.44f,.22f,.25f));b=sm(b,cap(p,v(-.28f,.04f,0),v(-.56f,.18f,0),.11f,.040f),.08f);U(m,b,p.y<.0f+.05f*ss(-.1f,.4f,p.x)?HX(0xe6eef4):HX(0x4f86bd),.45f);V a=v(p.x,p.y,fabsf(p.z));V f=sub(a,v(-.62f,.255f,.085f));f=ry(f,.55f);U(m,ell(rx(f,-.35f),v(0,0,0),v(.060f,.018f,.115f)),HX(0x4577ab),.45f);U(m,cap(p,v(-.54f,.17f,0),v(-.61f,.24f,0),.042f,.026f),HX(0x4f86bd),.45f);
  U(m,ell(rz(sub(a,v(.02f,-.01f,.26f)),.5f),v(0,0,0),v(.10f,.022f,.05f)),HX(0x4577ab),.4f);U(m,sph(a,v(.27f,.085f,.185f),.020f),HX(0x120c14),.9f);U(m,sph(a,v(.281f,.092f,.200f),.0065f),v(1,1,1),.4f);U(m,mn(cap(a,v(.425f,.055f,.0f),v(.375f,.025f,.125f),.006f,.006f),cap(a,v(.375f,.025f,.125f),v(.29f,.045f,.195f),.006f,.005f)),HX(0x2f5a86),.3f);
  U(m,ell(p,v(.14f,.242f,0),v(.022f,.008f,.016f)),HX(0x2f5a86),.3f);U(m,ell(p,v(-.02f,-.004f,0),v(.50f,.014f,.305f)),v(1,1,1),.1f);ND=0;}
static void o_plane(M*m,V p){ND=N_PLANE;float b=sm(ell(p,v(.06f,0,0),v(.24f,.085f,.082f)),cap(p,v(0,.0f,0),v(-.30f,.045f,0),.065f,.022f),.05f);U(m,b,p.y<-.012f+.12f*mx(-p.x,0)?HX(0xe2503f):HX(0xfffaf0),.5f);V a=v(p.x,p.y,fabsf(p.z));U(m,ell(p,v(.05f,.01f,0),v(.075f,.014f,.36f)),HX(0xe2503f),.5f);U(m,sph(a,v(.05f,.01f,.34f),.018f),HX(0xf6c33c),.4f);U(m,ell(p,v(-.29f,.055f,0),v(.042f,.010f,.13f)),HX(0xe2503f),.5f);U(m,mx(ell(p,v(-.29f,.085f,0),v(.050f,.095f,.011f)),-p.y+.03f),HX(0xe2503f),.5f);U(m,ell(p,v(.09f,.065f,0),v(.075f,.045f,.050f)),HX(0x9ad4f2),.9f);U(m,mn(cap(a,v(.10f,-.06f,.02f),v(.11f,-.13f,.06f),.007f,.007f),1e9f),HX(0x37424f),.3f);{V w=rx(sub(a,v(.11f,-.135f,.066f)),1.5708f);U(m,cyl(w,v(0,0,0),.028f,.011f,.006f),HX(0x2b2a33),.3f);}
  ND=N_PROP;U(m,sph(p,v(.30f,0,0),.026f),HX(0xf6c33c),.6f);U(m,ell(p,v(.312f,0,0),v(.007f,.115f,.017f)),HX(0x4a4f63),.4f);ND=0;}
static void o_ice(M*m,V p){V c=HX(0xeaf6fc);V q=ry(p,.4f);U(m,box(q,v(0,-.02f,0),v(.34f,.07f,.26f),.04f),c,.4f);q=ry(p,-.3f);U(m,box(q,v(.02f,.045f,-.03f),v(.26f,.045f,.19f),.03f),HX(0xf8fcff),.4f);V r=rz(ry(sub(p,v(.27f,.08f,-.10f)),.5f),.25f);U(m,box(r,v(0,.05f,0),v(.07f,.13f,.07f),.02f),c,.5f);
  ND=N_PENG;V b=sub(p,v(-.04f,.085f,.02f));V a=v(fabsf(b.x),b.y,b.z);U(m,sm(ell(b,v(0,.19f,0),v(.115f,.17f,.105f)),ell(b,v(0,.36f,.0f),v(.092f,.088f,.088f)),.05f),HX(0x2c3650),.25f);U(m,ell(b,v(0,.17f,.035f),v(.088f,.140f,.082f)),v(1,1,1),.15f);U(m,ell(a,v(.032f,.355f,.046f),v(.046f,.052f,.048f)),v(1,1,1),.15f);U(m,sph(a,v(.036f,.368f,.088f),.0125f),HX(0x120c14),.9f);U(m,cap(b,v(0,.338f,.085f),v(0,.328f,.122f),.017f,.004f),HX(0xf6a33c),.4f);U(m,ell(a,v(.050f,.016f,.055f),v(.040f,.018f,.060f)),HX(0xf6a33c),.3f);U(m,ell(rz(sub(a,v(.115f,.20f,0)),.30f),v(0,0,0),v(.018f,.095f,.045f)),HX(0x2c3650),.25f);
  V s=rx(sub(b,v(0,.285f,.0f)),1.5708f);U(m,tor(s,v(0,0,0),.085f,.024f),HX(0xe2503f),.1f);U(m,cap(b,v(.045f,.275f,.095f),v(.062f,.185f,.125f),.020f,.022f),HX(0xe2503f),.1f);ND=0;}
static void o_buoy(M*m,V p){ND=N_BUOY;U(m,cyl(p,v(0,.02f,0),.12f,.045f,.02f),HX(0xe2503f),.4f);U(m,cap(p,v(0,.05f,0),v(0,.27f,0),.085f,.035f),HX(0xf6c33c),.4f);UE(m,sph(p,v(0,.33f,0),.034f),HX(0xff8a5a),.4f,1);int id;V g=angrep(p,3,&id);U(m,cap(g,v(.09f,.06f,0),v(.04f,.30f,0),.007f,.006f),HX(0x37424f),.4f);g=angrep(p,8,&id);U(m,ell(g,v(.130f,.0f,0),v(.036f,.016f,.052f)),v(1,1,1),.1f);ND=0;}
#define CLOUD(NM,ID,K) static void NM(M*m,V p){ND=ID;float s=1;float d=sph(p,v(0,.1f,0),.40f);d=sm(d,sph(p,v(.46f,.02f,0),.30f),.12f);d=sm(d,sph(p,v(-.46f,.0f,.03f),.28f),.12f);d=sm(d,sph(p,v(.18f*K,.33f,-.03f),.27f),.12f);d=sm(d,ell(p,v(-.1f*K,-.02f,.16f),v(.4f,.26f,.2f)),.1f);d=mx(d,-(p.y+.18f));U(m,d*s,v(1,1,1),.03f);ND=0;}
CLOUD(o_c1,N_C1,1) CLOUD(o_c2,N_C2,-1) CLOUD(o_c3,N_C3,1) CLOUD(o_c4,N_C4,-1) CLOUD(o_c5,N_C5,1) CLOUD(o_c6,N_C6,-1)

// ---------- where everything stands
#define R0 1.5f
typedef struct{V r,u,f,o;}B3;
enum{MOV=1,SEA=2,AIR=4,FLAT=8};
typedef struct{const char*nm;void(*f)(M*,V);V n;float yaw,up,sc,rb,rad,cy;int fl;float lift;B3 F;V c;float R;}Obj;
static Obj OB[]={
 {"desk",o_desk,{0,.955f,.30f},0,0,.46f,.50f,1.75f,.95f,FLAT},
 {"nori",o_nori,{-.45f,.80f,.46f},.18f,.0f,.60f,.24f,.98f,.42f,FLAT},
 {"pack",o_pack,{.47f,.79f,.45f},-.15f,.0f,.54f,.24f,.92f,.42f,FLAT},
 {"mail",o_mail,{.03f,.70f,.74f},.35f,.12f,.44f,.10f,.75f,.45f,FLAT},
 {"light",o_light,{.80f,.50f,.36f},0,.28f,.50f,.18f,1.05f,.68f,FLAT},
 {"oven",o_oven,{.45f,.32f,.84f},-.08f,.62f,.70f,.24f,.72f,.42f,FLAT},
 {"brick",o_brick,{.88f,.02f,.48f},-.12f,.48f,.58f,.27f,.80f,.22f,FLAT},
 {"boat",o_boat,{-.25f,.20f,.95f},.30f,.50f,.82f,.24f,.95f,.25f,MOV|SEA|FLAT},
 {"tent",o_tent,{-.80f,.36f,.50f},.25f,.35f,.62f,.30f,.88f,.15f,FLAT},
 {"mount",o_mount,{-.95f,.32f,.02f},1.57f,.22f,.78f,0,.95f,.25f,0},
 {"fish",o_fish,{.02f,-.30f,.95f},0,.6f,.62f,0,.45f,0,MOV|SEA|AIR,.17f},
 {"pine1",o_pine,{-.90f,.16f,.40f},0,.3f,.52f,0,.50f,.4f,0},{"pine2",o_pine,{-.98f,.02f,.42f},0,.3f,.42f,0,.50f,.4f,0},{"pine3",o_pine,{-.76f,.60f,.26f},0,.3f,.50f,0,.50f,.4f,0},{"pine4",o_pine,{-.94f,.10f,.22f},0,.3f,.40f,0,.50f,.4f,0},
 {"pine5",o_pine,{.74f,.40f,.62f},0,.35f,.36f,0,.50f,.4f,0},{"pine6",o_pine,{.20f,.90f,-.36f},0,0,.46f,0,.50f,.4f,0},{"pine7",o_pine,{-.22f,.92f,-.32f},0,0,.40f,0,.50f,.4f,0},{"pine8",o_pine,{-.52f,.84f,-.10f},0,.2f,.44f,0,.50f,.4f,0},
 {"palm1",o_palm,{.60f,-.10f,.80f},2.4f,.45f,.46f,0,1.05f,.6f,0},{"palm2",o_palm,{.94f,.30f,.34f},.2f,.4f,.44f,0,1.05f,.6f,0},{"palm3",o_palm,{.10f,-.80f,.60f},.4f,0,.40f,0,1.05f,.6f,0},
 {"volc",o_volc,{-.42f,.10f,-.92f},0,.22f,.74f,0,.85f,.2f,0},
 {"beach",o_beach,{-.24f,-.26f,-.94f},0,.38f,.60f,.27f,.86f,.35f,FLAT},
 {"palm4",o_palm,{-.60f,-.22f,-.80f},2.6f,.35f,.42f,0,1.05f,.6f,0},{"palm5",o_palm,{-.03f,-.12f,-.99f},.5f,.35f,.42f,0,1.05f,.6f,0},
 {"city",o_city,{.68f,.44f,-.60f},0,.20f,.80f,.42f,.95f,.38f,FLAT},
 {"wheel",o_wheel,{.92f,.06f,-.40f},.0f,.34f,.52f,0,.92f,.42f,0},
 {"truck",o_truck,{.60f,.14f,-.80f},.1f,.42f,.52f,.16f,.50f,.2f,FLAT},
 {"palm6",o_palm,{.42f,.52f,-.74f},1.9f,.3f,.40f,0,1.05f,.6f,0},{"palm7",o_palm,{.30f,.20f,-.92f},.6f,.3f,.38f,0,1.05f,.6f,0},{"palm8",o_palm,{.92f,.34f,-.22f},.1f,.3f,.38f,0,1.05f,.6f,0},
 {"whale",o_whale,{-.92f,-.34f,-.22f},.5f,.34f,.66f,.20f,.86f,.08f,MOV|SEA|FLAT},
 {"ice",o_ice,{.05f,-1,-.05f},0,0,.62f,0,.60f,.2f,0},
 {"buoy",o_buoy,{.62f,-.52f,.58f},0,.35f,.50f,0,.45f,.12f,MOV|SEA},
 {"plane",o_plane,{-.05f,.30f,1},0,0,.48f,0,.50f,0,MOV|AIR,.78f},
 {"c1",o_c1,{-.86f,.72f,.42f},0,0,0.36f,0,.95f,.05f,MOV|AIR,0.52f},{"c2",o_c2,{.90f,.72f,.16f},0,0,0.31f,0,.95f,.05f,MOV|AIR,0.50f},{"c3",o_c3,{.86f,-.52f,.40f},0,0,0.33f,0,.95f,.05f,MOV|AIR,0.46f},{"c4",o_c4,{-.88f,-.42f,.44f},0,0,0.34f,0,.95f,.05f,MOV|AIR,0.46f},{"c5",o_c5,{.10f,.55f,-.95f},0,0,0.36f,0,.95f,.05f,MOV|AIR,0.50f},{"c6",o_c6,{-.5f,-.70f,-.55f},0,0,0.30f,0,.95f,.05f,MOV|AIR,0.42f},
};
#define NO ((int)(sizeof OB/sizeof*OB))
// lights that come on after dark: object, place in its own space, colour x strength
typedef struct{const char*ob;V p;V c;}Lt;
static Lt LT[]={{"desk",{.80f-.2f,1.40f,.15f},{1.0f,.66f,.30f}},{"desk",{0,1.22f,.36f},{.10f,.20f,.32f}},{"light",{0,1.18f,.14f},{.42f,.30f,.12f}},{"light",{0,.5f,.30f},{.10f,.07f,.03f}},{"oven",{0,.26f,.40f},{.62f,.26f,.07f}},{"brick",{.12f,.15f,.32f},{.26f,.18f,.08f}},{"tent",{.40f,.13f,.38f},{.85f,.36f,.08f}},{"volc",{.03f,.66f,.12f},{.55f,.16f,.04f}},{"volc",{.05f,.36f,.40f},{.34f,.10f,.03f}},{"city",{0,.30f,.40f},{.34f,.25f,.12f}},{"city",{0,.30f,-.40f},{.20f,.15f,.08f}},{"truck",{-.05f,.20f,.28f},{.30f,.20f,.08f}},{"wheel",{0,.47f,.24f},{.26f,.10f,.14f}},{"mail",{0,.9f,.4f},{.05f,.04f,.02f}}};
#define NL ((int)(sizeof LT/sizeof*LT))
static const float LAND[][4]={{0,.96f,.22f,.72f},{.74f,.16f,.68f,.50f},{-.86f,.36f,.36f,.42f},{.1f,-.80f,.60f,.20f},{-.55f,-.62f,.55f,.13f},{.80f,.50f,.36f,.17f},{.62f,.32f,-.72f,.50f},{-.36f,-.02f,-.93f,.40f},{-.76f,-.42f,-.62f,.10f},{.10f,-.42f,-.90f,.11f},{.93f,.30f,-.20f,.20f}};
static float land(V n){float b=-1;for(int i=0;i<11;i++){V c=nrm(v(LAND[i][0],LAND[i][1],LAND[i][2]));float a=acosf(mx(-1,mn(1,dot(n,c))));float k=mn(1,LAND[i][3]*2.6f);float w=k*(.05f*sinf(n.x*9+i*2)+.045f*sinf(n.y*11+n.z*8+i));b=mx(b,LAND[i][3]+w-a);}return b;}
static float bump(float b){return ss(-.02f,.10f,b)*.065f+ss(.12f,.35f,b)*.02f-.02f;}
// ground radius along n; the ground tilts to meet each object that leans
static int NG=0;
static float ground(V n,float b,int sea){float r0=R0+(sea?-.012f:bump(b)),r=r0;float gate=sea?1-ss(-.10f,-.015f,b):ss(-.05f,.03f,b);if(gate<=0)return r;for(int i=0;i<NG;i++){Obj*o=OB+i;if(!(o->fl&FLAT)||!o->rb||((o->fl&SEA)!=0)!=sea)continue;float a=acosf(mx(-1,mn(1,dot(n,o->F.o))))*R0;if(a>o->rb*1.8f)continue;float pl=(R0+o->lift)*dot(o->F.o,o->F.u)/mx(.3f,dot(n,o->F.u));float w=1-ss(o->rb*(sea?.35f:.85f),o->rb*1.8f,a);r+=w*gate*(pl-r);}if(!sea){float lo=R0+mn(bump(b),.030f),k=.02f,h=mx(k-fabsf(lo-r),0)/k;if(b>-.01f)r=mx(lo,r)+h*h*k*.25f;}return r;}
static void scene_init(void){hairinit();for(int i=0;i<NO;i++){NG=i;Obj*o=OB+i;V n0=nrm(o->n);V n=nrm(add(n0,v(0,o->up,0)));V fw=n.y>.62f||n.y<-.8f?v(0,.18f,1):v(0,-1,0);V z=nrm(sub(fw,mul(n,dot(fw,n))));V x=cross(n,z);float c=cosf(o->yaw),s=sinf(o->yaw);o->F=(B3){add(mul(x,c),mul(z,-s)),n,add(mul(z,c),mul(x,s)),n0};
   if(!(o->fl&AIR)){float b=land(n0);if(o->fl&SEA)o->lift=-.010f;else{o->lift=ground(n0,b,0)-R0-.004f;if(o->fl&FLAT)o->lift+=o->rb*o->up*.22f;if(!(o->fl&FLAT))o->lift-=.012f;}if(!strcmp(o->nm,"ice"))o->lift=.0f;}
   o->c=add(mul(o->F.o,R0+o->lift),mul(o->F.u,o->cy*o->sc));o->R=o->rad*o->sc;}NG=NO;}
static inline V loc(V p,const Obj*o){p=sub(p,mul(o->F.o,R0+o->lift));float k=1/o->sc;return v(dot(p,o->F.r)*k,dot(p,o->F.u)*k,dot(p,o->F.f)*k);}
static inline void eval(const Obj*o,V p,M*m){SC=o->sc;ND=0;EM=0;PX=0;o->f(m,loc(p,o));SC=1;}
