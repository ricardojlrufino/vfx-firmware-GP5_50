#include "nds32.h"
#include "decode.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct region { uint32_t base; size_t size; unsigned char *data; int rom; nds32_mmio_read read; nds32_mmio_write write; void *user; struct region *next; } region;
typedef struct hook { uint32_t pc; nds32_hook fn; void *user; struct hook *next; } hook;
static int sx(unsigned v,unsigned bits) { return (int32_t)(v << (32-bits)) >> (32-bits); }
static unsigned r4(unsigned v) { v &= 15; return v<12?v:v+4; }
nds32_cpu *nds32_create(void) { return calloc(1,sizeof(nds32_cpu)); }
void nds32_destroy(nds32_cpu *c) { if(!c)return; region *r=c->regions; while(r){region *n=r->next;free(r->data);free(r);r=n;} hook *h=c->hooks;while(h){hook *n=h->next;free(h);h=n;}free(c); }
static int add_region(nds32_cpu *c,region *r) { if(!r->size || (uint64_t)r->base+r->size>UINT64_C(0x100000000))return -1; for(region *p=c->regions;p;p=p->next) if((uint64_t)r->base+r->size>p->base && (uint64_t)p->base+p->size>r->base)return -1; r->next=c->regions;c->regions=r;return 0; }
int nds32_map(nds32_cpu *c,uint32_t base,size_t size,int rom,const void *data) {region *r=calloc(1,sizeof(*r));if(!r)return -1;r->base=base;r->size=size;r->rom=rom;if(add_region(c,r)){free(r);return -1;}r->data=calloc(1,size);if(!r->data){c->regions=r->next;free(r);return -1;}if(data)memcpy(r->data,data,size);return 0;}
int nds32_map_mmio(nds32_cpu *c,uint32_t base,size_t size,nds32_mmio_read rd,nds32_mmio_write wr,void *u) { region *r=calloc(1,sizeof(*r));if(!r)return -1;r->base=base;r->size=size;r->read=rd;r->write=wr;r->user=u;if(add_region(c,r)){free(r);return -1;}return 0; }
static region *lookup(nds32_cpu *c,uint32_t addr,unsigned size) {if(size!=1&&size!=2&&size!=4)return NULL;for(region *r=c->regions;r;r=r->next)if(addr>=r->base && (uint64_t)addr+size<=(uint64_t)r->base+r->size)return r;return NULL;}
static void fault(nds32_cpu *c,uint32_t a,unsigned s,const char *op){c->status=NDS32_MEMORY;snprintf(c->error,sizeof(c->error),"%s fault pc=%08x address=%08x size=%u",op,c->pc,a,s);}
uint32_t nds32_read(nds32_cpu *c,uint32_t addr,unsigned size){region *r=lookup(c,addr,size);if(!r){fault(c,addr,size,"read");return 0;}if(!r->data){if(r->read){uint32_t v=r->read(r->user,addr,size);return size==4?v:v&((1u<<(size*8))-1);}fault(c,addr,size,"MMIO read");return 0;}uint32_t v=0;for(unsigned i=0;i<size;i++)v|=(uint32_t)r->data[addr-r->base+i]<<(8*i);return v;}
void nds32_write(nds32_cpu *c,uint32_t addr,unsigned size,uint32_t v){region *r=lookup(c,addr,size);if(!r){fault(c,addr,size,"write");return;}if(!r->data){if(r->write){if(size!=4)v&=(1u<<(size*8))-1;r->write(r->user,addr,size,v);return;}fault(c,addr,size,"MMIO write");return;}if(r->rom){fault(c,addr,size,"ROM write");return;}for(unsigned i=0;i<size;i++)r->data[addr-r->base+i]=(unsigned char)(v>>(8*i));}
int nds32_read_block(nds32_cpu *c,uint32_t a,void *buf,size_t n){unsigned char *p=buf;int before=c->status;for(size_t i=0;i<n;i++){p[i]=(unsigned char)nds32_read(c,a+(uint32_t)i,1);if(c->status!=before)return -1;}return 0;}
int nds32_write_block(nds32_cpu *c,uint32_t a,const void *buf,size_t n){const unsigned char *p=buf;int before=c->status;for(size_t i=0;i<n;i++){nds32_write(c,a+(uint32_t)i,1,p[i]);if(c->status!=before)return -1;}return 0;}
int nds32_add_hook(nds32_cpu *c,uint32_t pc,nds32_hook fn,void *u){if(!fn)return -1;for(hook *h=c->hooks;h;h=h->next)if(h->pc==pc){h->fn=fn;h->user=u;return 0;}hook *h=malloc(sizeof(*h));if(!h)return -1;*h=(hook){pc,fn,u,c->hooks};c->hooks=h;return 0;}
void nds32_set_stop(nds32_cpu *c,uint32_t pc,int enable){c->stop_address=pc;c->stop_enabled=enable;}
void nds32_set_trace(nds32_cpu *c,nds32_trace fn,void *u){c->trace=fn;c->trace_user=u;}
void nds32_enable_irq(nds32_cpu *c,int on){c->irq_delivery=!!on;}
void nds32_clear_irq(nds32_cpu *c,unsigned n){if(n<32)c->irq_pending&=~(UINT32_C(1)<<n);}
int nds32_raise_irq(nds32_cpu *c,unsigned n){if(n>=32)return -1;c->irq_pending|=UINT32_C(1)<<n;if(c->irq_delivery)return 0;snprintf(c->error,sizeof(c->error),"IRQ %u pending: interrupt delivery not implemented",n);return NDS32_IRQ_UNSUPPORTED;}
static int exec16(nds32_cpu *c,unsigned w,uint32_t *next){uint32_t *r=c->r;unsigned d=(w>>6)&7,a=(w>>3)&7,b=w&7,t=r4(w>>5),s=w&31;uint32_t v,addr;int take;
 switch(w>>9){
 case 0x40: if(w==0x83ff)return -1;r[(w>>5)&31]=r[s];return 0;
 case 0x41:r[(w>>5)&31]=r[s];return 0;
 case 0x42:case 0x43:r[(w>>5)&31]=(uint32_t)sx(s,5);return 0;
 case 0x44:r[t]+=r[s];return 0;
 case 0x45:r[t]-=r[s];return 0;
 case 0x46:r[t]+=s;return 0;
 case 0x47:r[t]-=s;return 0;
 case 0x48:r[t]=(uint32_t)((int32_t)r[t]>>s);return 0;
 case 0x49:r[t]>>=s;return 0;
 case 0x4a:r[d]=r[a]<<b;return 0;
 case 0x4b:switch(b){case 0:r[d]=r[a]&255;break;case 1:r[d]=r[a]&65535;break;case 2:r[d]=(int8_t)r[a];break;case 3:r[d]=(int16_t)r[a];break;case 4:r[d]=r[a]&1;break;case 5:r[d]=r[a]&2047;break;case 6:r[d]&=UINT32_C(1)<<a;break;case 7:r[d]&=(UINT32_C(1)<<(a+1))-1;break;}return 0;
 case 0x4c:r[d]=r[a]+r[b];return 0;
 case 0x4d:r[d]=r[a]-r[b];return 0;
 case 0x4e:r[d]=r[a]+b;return 0;
 case 0x4f:r[d]=r[a]-b;return 0;
 case 0x50:case 0x51:case 0x52:case 0x53:case 0x54:case 0x55:case 0x56:case 0x57:{unsigned op=(w>>9)-0x50,size=(op==3||op==7)?1:(op==2||op==6)?2:4;addr=r[a]+b*size;if(op==1||op==5)addr=r[a];if(op>=4)nds32_write(c,addr,size,r[d]);else r[d]=nds32_read(c,addr,size);if(op==1||op==5)r[a]+=b*4;return 0;}
 case 0x58:r[(w>>6)&7]=r[31]+(w&63)*4;return 0;
 case 0x59:r[t]=nds32_read(c,r[28]+(uint32_t)(sx(s,5)*4),4);return 0;
 case 0x5a:r[t]=nds32_read(c,r[s],4);return 0;
 case 0x5b:nds32_write(c,r[s],4,r[t]);return 0;
 case 0x5c:case 0x5d:case 0x5e:case 0x5f:addr=r[28]+(w&127)*4;if(w&128)nds32_write(c,addr,4,r[(w>>8)&7]);else r[(w>>8)&7]=nds32_read(c,addr,4);return 0;
 case 0x60:case 0x61:case 0x62:case 0x63:case 0x64:case 0x65:case 0x66:case 0x67:case 0x68:case 0x69:case 0x6a:case 0x6b:case 0x6c:case 0x6d:case 0x6e:case 0x6f:
  if((w&0xff00)==0xd500){*next=c->pc+sx(w&255,8)*2;return 0;}
  if((w&0xff00)==0xdd00){switch((w>>5)&7){case 0:*next=r[s];return 0;case 1:v=r[s];r[30]=*next;*next=v;return 0;case 4:*next=r[s];return 0;case 5:r[s]+=c->pc;return 0;default:return -1;}}
  switch((w>>11)&3){case 0:take=r[(w>>8)&7]==0;break;case 1:take=r[(w>>8)&7]!=0;break;case 2:take=r[(w>>8)&7]==r[5];break;default:take=r[(w>>8)&7]!=r[5];break;}if(take)*next=c->pc+sx(w&255,8)*2;return 0;
 case 0x70:r[15]=(int32_t)r[t]<(int32_t)r[s];return 0;
 case 0x71:r[15]=r[t]<r[s];return 0;
 case 0x72:r[15]=(int32_t)r[t]<(int32_t)s;return 0;
 case 0x73:r[15]=r[t]<s;return 0;
 case 0x74:if((w&0xff00)==0xe800? r[15]==0:r[15]!=0)*next=c->pc+sx(w&255,8)*2;return 0;
 case 0x75:return -1; /* break16 / EX9 require exception/table semantics */
 case 0x76:case 0x77:r[31]+=sx(w&1023,10);return 0;
 case 0x78:case 0x79:case 0x7a:case 0x7b:addr=r[31]+(w&127)*4;if(w&128)nds32_write(c,addr,4,r[(w>>8)&7]);else r[(w>>8)&7]=nds32_read(c,addr,4);return 0;
 case 0x7c:return -1; /* ifcall9 */
 case 0x7d:r[t]=s+16;return 0;
 case 0x7e:if(w&256){d=((w>>4)&15)*2;a=(w&15)*2;v=r[a];r[d+1]=r[a+1];r[d]=v;return 0;}else{static const unsigned ends[]={6,8,10,14};unsigned end=ends[(w>>5)&3],count=end-6+4,extra=(w&31)*8;int pop=(w&128)!=0;addr=pop?r[31]+extra:r[31]-count*4;uint32_t start=addr-extra;unsigned regs[12],n=0;for(unsigned i=6;i<=end;i++)regs[n++]=i;regs[n++]=28;regs[n++]=29;regs[n++]=30;for(unsigned i=0;i<n;i++){if(pop)r[regs[i]]=nds32_read(c,addr,4);else nds32_write(c,addr,4,r[regs[i]]);addr+=4;if(c->status)return 0;}if(pop){r[31]+=count*4+extra;*next=r[30];}else r[31]=start;return 0;}
 case 0x7f:switch(w&7){case 2:r[d]=0-r[a];return 0;case 3:r[d]=~r[a];return 0;case 4:r[d]*=r[a];return 0;case 5:r[d]^=r[a];return 0;case 6:r[d]&=r[a];return 0;case 7:r[d]|=r[a];return 0;default:return -1;}
 default:return -1;}}
int nds32_step(nds32_cpu *c){if(c->status)return c->status;if(c->stop_enabled&&c->pc==c->stop_address)return c->status=NDS32_STOP;
 if(c->irq_delivery&&(c->sr[0x80]&1)&&!c->sr[1022]){
  /* IVIC: interrupt source n (INT_MASK2/INT_PEND2 bit n) uses vector 9+n. The software interrupt is source 5:
   * it is pending when INT_PEND bit 16 is set and enabled by INT_MASK2 bit 5 (firmware: 57dba(5), vector 14). */
  uint32_t pend=c->irq_pending&c->sr[0xc1];
  if((c->sr[0xc8]&0x10000u)&&(c->sr[0xc1]&0x20u))pend|=0x20u;
  if(pend){unsigned n=0;while(!((pend>>n)&1))n++;uint32_t ivb=c->sr[0x89];unsigned esz=4u<<(2*((ivb>>14)&3));
   c->sr[1022]=1;c->sr[0xa9]=c->pc;c->sr[0x81]=c->sr[0x80];c->sr[0x99]=n;c->sr[0x80]=(c->sr[0x80]&~1u)+2u;/* GIE=0, INTL+1 (PSW bits 2:1): the stub's 'psw-1' then re-enables GIE and restores INTL */c->pc=(ivb&0xffff0000u)+(9u+n)*esz;}
 }
 for(hook *h=c->hooks;h;h=h->next)if(h->pc==c->pc){uint32_t old=c->pc;h->fn(c,h->user);if(c->pc==old)c->pc=c->r[30];c->instructions++;return c->status;}
 unsigned char bytes[4]={0};if(c->pc&1){fault(c,c->pc,2,"unaligned instruction");return c->status;}bytes[0]=nds32_read(c,c->pc,1);bytes[1]=nds32_read(c,c->pc+1,1);if(c->status)return c->status;unsigned size=(bytes[0]&128)?2:4;if(size==4){bytes[2]=nds32_read(c,c->pc+2,1);bytes[3]=nds32_read(c,c->pc+3,1);}if(c->status)return c->status;uint32_t w=size==2?((uint32_t)bytes[0]<<8)|bytes[1]:((uint32_t)bytes[0]<<24)|((uint32_t)bytes[1]<<16)|((uint32_t)bytes[2]<<8)|bytes[3],next=c->pc+size;
 if(c->trace){nds32_decoded d;nds32_decode(c->pc,bytes,size,&d);c->trace(c->trace_user,c->pc,w,d.name);}
 int rc=size==2?exec16(c,w,&next):nds32_exec32(c,w,&next);if(rc<0){c->status=NDS32_UNKNOWN;snprintf(c->error,sizeof(c->error),"unknown instruction pc=%08x bytes=%02x %02x %02x %02x size=%u",c->pc,bytes[0],bytes[1],bytes[2],bytes[3],size);fprintf(stderr,"%s\n",c->error);return c->status;}if(c->status==NDS32_ARITHMETIC){snprintf(c->error,sizeof(c->error),"arithmetic fault pc=%08x opcode=%08x",c->pc,w);}if(!c->status||c->status==NDS32_WFI){c->pc=next;c->instructions++;}return c->status;}
int nds32_run(nds32_cpu *c,uint64_t max){for(uint64_t i=0;i<max;i++)if(nds32_step(c))break;return c->status;}
