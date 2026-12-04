/* NDS32 V3 32-bit execution. Instruction words use instruction (big-endian)
 * byte order; data accesses go through the CPU's little-endian memory API.
 * Unimplemented encodings return -1, never silently execute as a nop.
 */
#include "nds32.h"
#include <stdint.h>
#include <limits.h>
#include <string.h>

static int32_t sx32(uint32_t v,unsigned n) {
 uint32_t sign=UINT32_C(1)<<(n-1); return (int32_t)((v^sign)-sign);
}
static uint32_t asr32(uint32_t v,unsigned n) {
 n&=31; return n ? (v>>n)|((v&0x80000000u)?(~0u<<(32-n)):0) : v;
}
static uint32_t ror32(uint32_t v,unsigned n) {
 n&=31; return n ? (v>>n)|(v<<(32-n)):v;
}
static uint64_t pair(const nds32_cpu *c,unsigned r) {
 return c->r[r]|((uint64_t)c->r[(r+1)&31]<<32);
}
static void putpair(nds32_cpu *c,unsigned r,uint64_t v) {
 c->r[r]=(uint32_t)v;c->r[(r+1)&31]=(uint32_t)(v>>32);
}
/* Single registers alias doubles in most-significant-half first order. */
static uint32_t fsbits(const nds32_cpu *c,unsigned r) {
 return (uint32_t)(c->fd[r>>1]>>((r&1)?0:32));
}
static void putfs(nds32_cpu *c,unsigned r,uint32_t v) {
 unsigned sh=(r&1)?0:32;uint64_t mask=UINT64_C(0xffffffff)<<sh;
 c->fd[r>>1]=(c->fd[r>>1]&~mask)|((uint64_t)v<<sh);
}
static float getfloat(const nds32_cpu *c,unsigned r) {
 uint32_t v=fsbits(c,r);float f;memcpy(&f,&v,4);return f;
}
static void putfloat(nds32_cpu *c,unsigned r,float f) {
 uint32_t v;memcpy(&v,&f,4);putfs(c,r,v);
}
static double getdouble(const nds32_cpu *c,unsigned r) {
 double f;memcpy(&f,&c->fd[r],8);return f;
}
static void putdouble(nds32_cpu *c,unsigned r,double f) {
 memcpy(&c->fd[r],&f,8);
}
static int transfer(nds32_cpu *c,unsigned t,uint32_t addr,unsigned size,
                    int store,int sign) {
 if(store) nds32_write(c,addr,size,c->r[t]);
 else {uint32_t v=nds32_read(c,addr,size);if(c->status)return 0;
  if(sign){v=(uint32_t)sx32(v,size*8);}c->r[t]=v;}
 return 0;
}
static int fptransfer(nds32_cpu *c,unsigned t,uint32_t addr,int dbl,int store) {
 if(store) {
  uint64_t v=dbl?c->fd[t]:fsbits(c,t);
  nds32_write(c,addr,4,(uint32_t)v);
  if(dbl&&!c->status)nds32_write(c,addr+4,4,(uint32_t)(v>>32));
 }else {
  uint64_t v=nds32_read(c,addr,4);if(c->status)return 0;
  if(dbl){v|=(uint64_t)nds32_read(c,addr+4,4)<<32;if(c->status)return 0;c->fd[t]=v;}
  else putfs(c,t,(uint32_t)v);
 }
 return 0;
}

int nds32_exec32(nds32_cpu *c,uint32_t w,uint32_t *next) {
 unsigned op=w>>25,t=(w>>20)&31,a=(w>>15)&31,b=(w>>10)&31,
          d=(w>>5)&31,f=w&31;
 uint32_t x=c->r[a],y=c->r[b],v,addr;
 int32_t imm=sx32(w&32767,15);
 /* Immediate load/store, including post-increment and signed byte/half. */
 if(op<=0x15 && (op<0x10||op==0x10||op==0x11||op==0x14||op==0x15)) {
  unsigned scale=op&3,size=1u<<scale;int post=!!(op&4);
  if(scale==3)return -1;
  uint32_t off=(uint32_t)imm<<scale;
  addr=post?x:x+off;
  transfer(c,t,addr,size,!!(op&8),!!(op&16));
  if(post&&!c->status)c->r[a]=x+off;
  return 0;
 }
 switch(op) {
 case 0x17: /* byte gp-relative: bit 19 selects signed load */
  return transfer(c,t,c->r[29]+(uint32_t)sx32(w&0x7ffff,19),1,0,!!(w&0x80000));
 case 0x18:case 0x19:case 0x1a:case 0x1b: {
  uint32_t off=(uint32_t)sx32(w&4095,12)<<2;int post=!!(w&0x1000);
  /* Bits 14:13 are reserved, not part of the displacement. */
  if(w&0x6000)return -1;
  fptransfer(c,t,post?x:x+off,op>=0x1a,op&1);
  if(post&&!c->status)c->r[a]=x+off;
  return 0;
 }
 case 0x1c: {
  unsigned sub=w&255,scale=sub&3,size=1u<<scale;
  if(sub>21||scale==3||(sub>=16&&(sub&8)))return -1;
  uint32_t off=y<<((w>>8)&3);int post=!!(sub&4);
  transfer(c,t,post?x:x+off,size,!!(sub&8),!!(sub&16));
  if(post&&!c->status)c->r[a]=x+off;
  return 0;
 }
 case 0x1d: {
  /* Register range excludes fp/gp/lp/sp: the four enable bits select them.
   * Range 31..31 is the architectural empty range used by leaf prologues. */
  if((w&3)!=0&&(w&3)!=2)return -1;   /* low bits 2 = 'zb' variant (lmwzb/smwzb): store stops after the first zero byte */
  int zb=(w&3)==2;
  unsigned mask=(w>>6)&15,regs[32],n=0;
  if(t<=b&&t<28){if(b>=28)return -1;for(unsigned r=t;r<=b;r++)regs[n++]=r;}
  else if(t!=31||b!=31)return -1;
  for(unsigned r=28;r<32;r++)if(mask&(8u>>(r-28)))regs[n++]=r;
  int dec=!!(w&8),after=!!(w&16),modify=!!(w&4),store=!!(w&32);
  /* Address modes describe when base changes; registers remain ascending. */
  addr=dec?x-4*n+(after?0:4):x+(after?4:0);
  if(zb&&store){
   int done=0;
   for(unsigned i=0;i<n&&!done;i++){
    uint32_t val=c->r[regs[i]];
    for(unsigned k=0;k<4&&!done;k++){
     uint8_t byte=(uint8_t)(val>>(8*k));
     nds32_write(c,addr+4*i+k,1,byte);if(c->status)return 0;
     if(byte==0)done=1;
    }
   }
  } else
  for(unsigned i=0;i<n;i++) {
   transfer(c,regs[i],addr+4*i,4,store,0);if(c->status)return 0;
  }
  if(modify)c->r[a]=dec?x-4*n:x+4*n;
  return 0;
 }
 case 0x1e: {
  unsigned mode=(w>>18)&3;
  unsigned size=mode==3?4:2;
  unsigned bits=mode==3?17:18;
  addr=c->r[29]+((uint32_t)sx32(w&((1u<<bits)-1),bits)<<(size==4?2:1));
  return transfer(c,t,addr,size,mode==2||(mode==3&&(w&0x20000)),mode==1);
 }
 case 0x1f:
  v=c->r[29]+(uint32_t)sx32(w&0x7ffff,19);
  if(w&0x80000)c->r[t]=v;else nds32_write(c,v,1,c->r[t]);return 0;
 case 0x20:
  switch(f) {
  case 0:v=x+(y<<d);break;case 1:v=x-(y<<d);break;
  case 2:v=x&(y<<d);break;case 3:v=x^(y<<d);break;case 4:v=x|(y<<d);break;
  case 5:if(d)return -1;v=~(x|y);break;
  case 6:if(d)return -1;v=x<y;break;
  case 7:if(d)return -1;v=(int32_t)x<(int32_t)y;break;
  case 8:if(d)return -1;v=x<<b;break;
  case 9:if(d)return -1;v=x>>b;break;
  case 10:if(d)return -1;v=asr32(x,b);break;
  case 11:if(d)return -1;v=ror32(x,b);break;
  case 12:if(d)return -1;v=x<<(y&31);break;
  case 13:if(d)return -1;v=x>>(y&31);break;
  case 14:if(d)return -1;v=asr32(x,y);break;
  case 15:if(d)return -1;v=ror32(x,y);break;
  case 16:v=(uint32_t)sx32(x&255,8);break;
  case 17:v=(uint32_t)sx32(x&65535,16);break;
  case 18:v=x&~y;break;case 19:v=x&65535;break;
  case 20:v=((x&0xff00ffu)<<8)|((x>>8)&0xff00ffu);break;
  case 21:v=x|(y>>d);break;
  case 22:case 23: {
   if(!y){c->status=NDS32_ARITHMETIC;return 0;}
   uint32_t q,r;
   if(f==22){
    if(x==0x80000000u&&y==UINT32_MAX){q=x;r=0;}
    else {q=(uint32_t)((int32_t)x/(int32_t)y);r=(uint32_t)((int32_t)x%(int32_t)y);}
   }else{q=x/y;r=x%y;}
   c->r[d]=r;c->r[t]=q;return 0;
  }
  case 26:if(y==0)c->r[t]=x;return 0;
  case 27:if(y!=0)c->r[t]=x;return 0;
  case 28:v=x+(y>>d);break;case 29:v=x-(y>>d);break;
  case 30:v=x&(y>>d);break;case 31:v=x^(y>>d);break;
  default:return -1;
  }c->r[t]=v;return 0;
 case 0x21:
  if((w&0x7f)==0x4e){ /* ffbi Rt,Ra,imm8 (imm8 = bits 14:7) */
   unsigned imm=(w>>7)&0xff;v=0;
   for(unsigned i=0;i<4;i++)if(((x>>(8*i))&0xff)==imm){v=(uint32_t)((int)i-4);break;}
   c->r[t]=v;return 0;}
  switch(w&1023) {
  /* Andes byte-search ops: result = (byte index, 0 = least significant) - 4, or 0 when nothing is found */
  case 0x0e:case 0x0f:case 0x17:case 0x4f:{
   int found=0;unsigned sub=w&1023;int idx=0;
   for(int i=0;i<4;i++){
    unsigned xa=(x>>(8*i))&0xff,xb=(y>>(8*i))&0xff,hit;
    if(sub==0x0e)hit=xa==(y&0xff);
    else if(sub==0x0f||sub==0x4f)hit=xa!=xb;
    else hit=(xa!=xb)||xa==0;
    if(hit){found=1;idx=i;if(sub!=0x4f)break;}
   }
   c->r[t]=found?(uint32_t)(idx-4):0;return 0;}
  case 0x20:c->r[t]=c->usr[(w>>10)&1023];return 0;                  /* mfusr */
  case 0x21:c->usr[(w>>10)&1023]=c->r[t];return 0;                  /* mtusr */
  case 0:v=(int32_t)x>(int32_t)y?x:y;break;
  case 1:v=(int32_t)x<(int32_t)y?x:y;break;
  case 2:v=(uint32_t)(((int64_t)(int32_t)x+(int32_t)y+1)>>1);break;
  case 3:v=(int32_t)x<0?0u-x:x;break;
  case 4:{int64_t hi=(INT64_C(1)<<b)-1,lo=-(INT64_C(1)<<b),z=(int32_t)x;
   v=(uint32_t)(z>hi?hi:z<lo?lo:z);break;}
  case 5:{uint32_t hi=b==31?0x7fffffffu:(1u<<b)-1;
   v=(int32_t)x<0?0:x>hi?hi:x;break;}
  case 6:case 7:{uint32_t z=(w&1)?x:~x;v=0;
   if(!z)v=32;else while(!(z&0x80000000u)){v++;z<<=1;}break;}
  case 8:v=x|(1u<<b);break;case 9:v=x&~(1u<<b);break;
  case 10:v=x^(1u<<b);break;case 11:v=(x>>b)&1;break;
  case 0x24:v=x*y;break;
  case 0x30:putpair(c,t,pair(c,a)+pair(c,b));return 0;
  case 0x34:putpair(c,t,pair(c,a)-pair(c,b));return 0;
  case 0x68:putpair(c,t,(uint64_t)((int64_t)(int32_t)x*(int32_t)y));return 0;
  case 0x69:putpair(c,t,(uint64_t)x*y);return 0;
  case 0x73:v=c->r[t]+x*y;break;case 0x75:v=c->r[t]-x*y;break;
  case 0xb8:v=(uint32_t)(((int64_t)(int32_t)x*(int32_t)y)>>32);break;
  case 0xc8:case 0xc9:case 0xca:case 0xcb:{ /* DSP ext pkxx16: Rt = {Ra.H[hi] : Rb.H[lo]}; 0xcb bb, 0xca bt, 0xc9 tb, 0xc8 tt */
   unsigned sub=w&3;   /* bit1: Ra half (1 = bottom), bit0: Rb half (1 = bottom) */
   uint32_t hi=(x>>((sub&2)?0:16))&0xffff,lo=(y>>((sub&1)?0:16))&0xffff;
   v=hi<<16|lo;break;}
  case 0x8f:case 0x9f:{ /* DSP ext: sunpkd8xy / zunpkd8xy, Rb field selects (hi,lo) byte: 810 820 830 831 832 */
   static const unsigned char hl[5][2]={{1,0},{2,0},{3,0},{3,1},{3,2}};
   if(b>4)return -1;
   uint32_t hi=(x>>(8*hl[b][0]))&0xff,lo=(x>>(8*hl[b][1]))&0xff;
   if(!(w&0x10)){hi=(uint32_t)(int32_t)(int8_t)hi&0xffff;lo=(uint32_t)(int32_t)(int8_t)lo&0xffff;}
   v=hi<<16|lo;break;}
  default:return -1;
  }c->r[t]=v;return 0;
 case 0x22:c->r[t]=(uint32_t)sx32(w&0xfffff,20);return 0;
 case 0x23:c->r[t]=(w&0xfffff)<<12;return 0;
 case 0x24:
  if(w&0x1000000)c->r[30]=c->pc+4;
  *next=c->pc+((uint32_t)sx32(w&0xffffff,24)<<1);return 0;
 case 0x25:
  { unsigned op=w&0x3ff; /* rb (bits 14:10) is the target; low bits select jr / jral / ret (bit 5 = return hint) */
   if(op==3){uint32_t tgt=y;c->r[t]=c->pc+4;if(tgt)*next=tgt;return 0;}   /* jralnez: link always written, jump only if Rb!=0 */
   if(op!=0&&op!=1&&op!=0x20&&op!=0x21)return -1; }
  *next=y;if(w&1)c->r[t]=c->pc+4;return 0;
 case 0x26:
  if((c->r[t]==x)!=!!(w&0x4000))*next=c->pc+((uint32_t)sx32(w&0x3fff,14)<<1);
  return 0;
 case 0x27: {
  unsigned sub=(w>>16)&15;int take;
  switch(sub){case 2:take=c->r[t]==0;break;case 3:take=c->r[t]!=0;break;
  case 4:case 12:take=(int32_t)c->r[t]>=0;break;
  case 5:case 13:take=(int32_t)c->r[t]<0;break;
  case 6:take=(int32_t)c->r[t]>0;break;case 7:take=(int32_t)c->r[t]<=0;break;
  default:return -1;}
  if(take){if(sub>=12)c->r[30]=c->pc+4;*next=c->pc+((uint32_t)sx32(w&65535,16)<<1);}return 0;
 }
 case 0x28:c->r[t]=x+(uint32_t)imm;return 0;
 case 0x29:c->r[t]=(uint32_t)imm-x;return 0;
 case 0x2a:c->r[t]=x&(w&32767);return 0;
 case 0x2b:c->r[t]=x^(w&32767);return 0;
 case 0x2c:c->r[t]=x|(w&32767);return 0;
 case 0x2d:
  if((c->r[t]==(uint32_t)sx32((w>>8)&0x7ff,11))!=!!(w&0x80000))
   *next=c->pc+((uint32_t)sx32(w&255,8)<<1);
  return 0;
 case 0x2e:c->r[t]=x<(uint32_t)imm;return 0;
 case 0x2f:c->r[t]=(int32_t)x<imm;return 0;
 case 0x32: {
  /* SYS group. Cache, TLB, barriers and power-down have no architectural effect on this flat,
   * identity-mapped machine model: they are accepted as no-ops (documented in README). */
  unsigned sub=w&1023;
  if(sub==2){unsigned i=(w>>10)&1023;c->r[t]=(i==0xc9&&c->irq_delivery)?c->irq_pending:c->sr[i];return 0;}   /* mfsr */
  if(sub==3){ /* mtsr; INT_PEND2 (0xc9) is write-1-to-clear on the pending lines */
   unsigned i=(w>>10)&1023;
   if(i==0xc9&&c->irq_delivery){c->irq_pending&=~c->r[t];}
   else{c->sr[i]=c->r[t];}
   return 0;
  }
  if(sub==0x43){ /* setgie.e / setgie.d: PSW.GIE is bit 0 of PSW (sr 0x80) */
   if(w&0x100000)c->sr[0x80]|=1;else c->sr[0x80]&=~1u;return 0;}
  if(sub==8||sub==9)return 0;                                      /* dsb / isb */
  if((sub&0x1f)==0xa){c->usr[1022]++;return 0;}                    /* break #n: SDK trap markers; no-op, counted in usr[1022] */
  if((sub&0x3f)==0x2e)return 0;                                    /* tlbop (identity map; no TLB model) */
  if((sub&0x1f)==1)return 0;                           /* cctl (no cache model) */
  if(sub==4){*next=c->sr[0xa9];c->sr[0x80]=c->sr[0x81];c->sr[1022]=0;return 0;}  /* sr[1022]: emulator-private 'interrupt in service' flag */   /* iret: pc=IPC, PSW=IPSW */
  if(sub==0||sub==0x20){if(c->irq_delivery)c->status=NDS32_WFI;return 0;} /* standby: idle until an interrupt (the host advances time) */
  return -1;
 }
 case 0x33:c->r[t]=x&~(w&32767);return 0;
 case 0x35: {
  unsigned sub=w&1023;
  if(sub==0x301 && a==0 && b==1){c->r[t]=c->fcsr;return 0;}
  if(sub==0x309 && a==0 && b==1){c->fcsr=c->r[t];return 0;}
  if(sub==1){c->r[t]=fsbits(c,a);return 0;}
  if(sub==9){putfs(c,a,c->r[t]);return 0;}
  if(sub==0x41){if(t==31)return -1;putpair(c,t,c->fd[a]);return 0;}
  if(sub==0x49){if(t==31)return -1;c->fd[a]=pair(c,t);return 0;}
  if(sub==0xc0||sub==0x80){
   v=(fsbits(c,a)&0x7fffffffu)|(fsbits(c,b)&0x80000000u);
   if(sub==0x80){v^=0x80000000u;}putfs(c,t,v);return 0;
  }
  if(sub==0xc8||sub==0x88){
   c->fd[t]=(c->fd[a]&UINT64_C(0x7fffffffffffffff))|(c->fd[b]&UINT64_C(0x8000000000000000));
   if(sub==0x88){c->fd[t]^=UINT64_C(0x8000000000000000);}return 0;
  }
  /* Indexed floating memory uses a general-register base/index. */
  if((w&0x7f)==2||(w&0x7f)==3||(w&0x7f)==10||(w&0x7f)==11){
   unsigned k=w&0x7f;uint32_t off=y<<((w>>8)&3);int post=!!(w&0x80);
   fptransfer(c,t,post?x:x+off,k&1,!!(k&8));
   if(post&&!c->status){c->r[a]=x+off;}return 0;
  }
  if(sub==0||sub==0x40||sub==0x300||sub==0x340){
   float fa=getfloat(c,a),fb=getfloat(c,b),fr;
   if(sub==0)fr=fa+fb;else if(sub==0x40)fr=fa-fb;
   else if(sub==0x300)fr=fa*fb;else fr=fa/fb;
   putfloat(c,t,fr);return 0;
  }
  if(sub==8||sub==0x48||sub==0x308||sub==0x348){
   double fa=getdouble(c,a),fb=getdouble(c,b),fr;
   if(sub==8)fr=fa+fb;else if(sub==0x48)fr=fa-fb;
   else if(sub==0x308)fr=fa*fb;else fr=fa/fb;
   putdouble(c,t,fr);return 0;
  }
  if(sub==4||sub==0x84||sub==0x104){
   float fa=getfloat(c,a),fb=getfloat(c,b);
   putfs(c,t,sub==4?fa==fb:sub==0x84?fa<fb:fa<=fb);return 0;
  }
  if(sub==12||sub==0x8c||sub==0x10c){
   double fa=getdouble(c,a),fb=getdouble(c,b);
   putfs(c,t,sub==12?fa==fb:sub==0x8c?fa<fb:fa<=fb);return 0;
  }
  if(sub==0x1c0||sub==0x180){
   if((fsbits(c,b)==0)==(sub==0x1c0)){putfs(c,t,fsbits(c,a));}return 0;
  }
  /* Conversion selector occupies bits 14:10; source is fs[a]. */
  if(sub==0x3c0){
   switch(b){
   case 8:putfloat(c,t,(float)fsbits(c,a));return 0;
   case 12:putfloat(c,t,(float)(int32_t)fsbits(c,a));return 0;
   case 20:case 28:{float z=getfloat(c,a);
    /* Reject NaN/out-of-range explicitly, avoiding host cast UB. */
    if(z!=z||(b==20?(z<0||z>=4294967296.0f):(z< -2147483648.0f||z>=2147483648.0f))){c->status=NDS32_ARITHMETIC;return 0;}
    putfs(c,t,b==20?(uint32_t)z:(uint32_t)(int32_t)z);return 0;
   }
   default:return -1;
   }
  }
  return -1;
 }
 default:return -1;
 }
}
