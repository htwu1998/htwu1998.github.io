#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef struct{float x,y,z;}V;
#define v(a,b,c) ((V){a,b,c})
static inline V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);}static inline V sub(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);}static inline V mul(V a,float s){return v(a.x*s,a.y*s,a.z*s);}static inline V had(V a,V b){return v(a.x*b.x,a.y*b.y,a.z*b.z);}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}static inline float len(V a){return sqrtf(dot(a,a));}static inline V nrm(V a){return mul(a,1/len(a));}static inline V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static inline float mx(float a,float b){return a>b?a:b;}static inline float mn(float a,float b){return a<b?a:b;}static inline float cl(float a){return a<0?0:a>1?1:a;}static inline float ss(float a,float b,float x){x=cl((x-a)/(b-a));return x*x*(3-2*x);}
static inline float sph(V p,V c,float r){return len(sub(p,c))-r;}
static inline float ell(V p,V c,V r){V q=sub(p,c);float k0=len(v(q.x/r.x,q.y/r.y,q.z/r.z)),k1=len(v(q.x/(r.x*r.x),q.y/(r.y*r.y),q.z/(r.z*r.z)));return k1<1e-6f?-mn(r.x,mn(r.y,r.z)):k0*(k0-1)/k1;}
static inline float box(V p,V c,V h,float r){V q=sub(p,c);q=v(fabsf(q.x)-h.x+r,fabsf(q.y)-h.y+r,fabsf(q.z)-h.z+r);return len(v(mx(q.x,0),mx(q.y,0),mx(q.z,0)))+mn(mx(q.x,mx(q.y,q.z)),0)-r;}
static inline float cap(V p,V a,V b,float r0,float r1){V pa=sub(p,a),ba=sub(b,a);float h=cl(dot(pa,ba)/dot(ba,ba));return len(sub(pa,mul(ba,h)))-(r0+(r1-r0)*h);}
static inline float cyl(V p,V c,float r,float h,float e){V q=sub(p,c);float a=sqrtf(q.x*q.x+q.z*q.z)-r+e,b=fabsf(q.y)-h+e;return mn(mx(a,b),0)+sqrtf(mx(a,0)*mx(a,0)+mx(b,0)*mx(b,0))-e;}
static inline float tor(V p,V c,float R,float r){V q=sub(p,c);float a=sqrtf(q.x*q.x+q.y*q.y)-R;return sqrtf(a*a+q.z*q.z)-r;}
static inline float sm(float a,float b,float k){float h=mx(k-fabsf(a-b),0)/k;return mn(a,b)-h*h*k*.25f;}
static inline V ry(V p,float a){float c=cosf(a),s=sinf(a);return v(c*p.x-s*p.z,p.y,s*p.x+c*p.z);}
static inline V rx(V p,float a){float c=cosf(a),s=sinf(a);return v(p.x,c*p.y-s*p.z,s*p.y+c*p.z);}
#define HX(h) v(powf(((h>>16)&255)/255.f,2.2f),powf(((h>>8)&255)/255.f,2.2f),powf((h&255)/255.f,2.2f))
static inline V mixv(V a,V b,float t){return add(mul(a,1-t),mul(b,t));}
