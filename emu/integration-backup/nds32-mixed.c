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
int nds32_add_hook(nds32_cpu *c,uint32_t pc,nds32_hook fn,void *u){if(!fn)return -1;for(hook *h=c->hooks;h;h=h->next)if(h->pc==pc){h->fn=fn;h->user=u;return 0;}hook *h=malloc(sizeof(*h));if(!h)return -1;*h=(hook){pc,fn,u,c->hooks};c->hooks=h;return 0;}
void nds32_set_stop(nds32_cpu *c,uint32_t pc,int enable){c->stop_address=pc;c->stop_enabled=enable;}
void nds32_set_trace(nds32_cpu *c,nds32_trace fn,void *u){c->trace=fn;c->trace_user=u;}
int nds32_raise_irq(nds32_cpu *c,unsigned n){if(n>=32)return -1;c->irq_pending|=UINT32_C(1)<<n;snprintf(c->error,sizeof(c->error),"IRQ %u pending: interrupt delivery not implemented",n);return NDS32_IRQ_UNSUPPORTED;}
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
 case 0x4b:switch(b){case 0:r[d]=r[a]&255;break;case 1:r[d]=r[a]&65535;break;case 2:r[d]=(int8_t)r[a];break;case 3:r[d]=(int16_t)r[a];break;case 4:r[d]=r[a]&1;break;case 5:r[d]=r[a]&2047;break;case 6:r[d]=UINT32_C(1)<<a;break;case 7:r[d]&=(UINT32_C(1)<<(a+1))-1;break;}return 0;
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
int nds32_step(nds32_cpu *c){if(c->status)return c->status;if(c->stop_enabled&&c->pc==c->stop_address)return c->status=NDS32_STOP;for(hook *h=c->hooks;h;h=h->next)if(h->pc==c->pc){uint32_t old=c->pc;h->fn(c,h->user);if(c->pc==old)c->pc=c->r[30];c->instructions++;return c->status;}
 unsigned char bytes[4]={0};if(c->pc&1){fault(c,c->pc,2,"unaligned instruction");return c->status;}bytes[0]=nds32_read(c,c->pc,1);bytes[1]=nds32_read(c,c->pc+1,1);if(c->status)return c->status;unsigned size=(bytes[0]&128)?2:4;if(size==4){bytes[2]=nds32_read(c,c->pc+2,1);bytes[3]=nds32_read(c,c->pc+3,1);}if(c->status)return c->status;uint32_t w=size==2?((uint32_t)bytes[0]<<8)|bytes[1]:((uint32_t)bytes[0]<<24)|((uint32_t)bytes[1]<<16)|((uint32_t)bytes[2]<<8)|bytes[3],next=c->pc+size;
 if(c->trace){nds32_decoded d;nds32_decode(c->pc,bytes,size,&d);c->trace(c->trace_user,c->pc,w,d.name);}
 int rc=size==2?exec16(c,w,&next):nds32_exec32(c,w,&next);if(rc<0){c->status=NDS32_UNKNOWN;snprintf(c->error,sizeof(c->error),"unknown instruction pc=%08x bytes=%02x %02x %02x %02x size=%u",c->pc,bytes[0],bytes[1],bytes[2],bytes[3],size);fprintf(stderr,"%s\n",c->error);return c->status;}if(!c->status){c->pc=next;c->instructions++;}return c->status;}
int nds32_run(nds32_cpu *c,uint64_t max){for(uint64_t i=0;i<max;i++)if(nds32_step(c))break;return c->status;}
typedef struct {uint32_t base,size;int ro;uint8_t *data;nds32_read_cb read;nds32_write_cb write;void *user;} region;
typedef struct {uint32_t pc;nds32_hook_cb cb;void *user;} hook;
struct nds32_cpu {uint32_t r[32],pc,sr[SREGS],pending,fcsr;uint64_t fd[32],count;region mem[REGIONS];unsigned nmem;hook hooks[HOOKS];unsigned nhooks;uint32_t breaks[BREAKS];unsigned nbreaks;int trace,status;char error[192];};
nds32_cpu *nds32_create(void){return calloc(1,sizeof(nds32_cpu));}
void nds32_destroy(nds32_cpu *c){if(c){for(unsigned i=0;i<c->nmem;i++)free(c->mem[i].data);free(c);}}
void nds32_reset(nds32_cpu *c){memset(c->r,0,sizeof(c->r));memset(c->sr,0,sizeof(c->sr));memset(c->fd,0,sizeof(c->fd));c->pc=c->pending=c->fcsr=0;c->count=0;c->status=0;c->error[0]=0;}
uint32_t nds32_get_reg(nds32_cpu *c,unsigned n){return n<32?c->r[n]:0;}
void nds32_set_reg(nds32_cpu *c,unsigned n,uint32_t v){if(n<32)c->r[n]=v;}
uint32_t nds32_get_pc(nds32_cpu *c){return c->pc;}
void nds32_set_pc(nds32_cpu *c,uint32_t v){c->pc=v;}
uint32_t nds32_get_sr(nds32_cpu *c,unsigned n){return n<SREGS?c->sr[n]:0;}
void nds32_set_sr(nds32_cpu *c,unsigned n,uint32_t v){if(n<SREGS)c->sr[n]=v;}
uint64_t nds32_get_fd(nds32_cpu *c,unsigned n){return n<32?c->fd[n]:0;}
void nds32_set_fd(nds32_cpu *c,unsigned n,uint64_t v){if(n<32)c->fd[n]=v;}
static int fail(nds32_cpu *c,int status,const char *what,uint32_t addr){c->status=status;snprintf(c->error,sizeof(c->error),"%s at pc=0x%08x addr/op=0x%08x",what,c->pc,addr);return status;}
static region *find(nds32_cpu *c,uint32_t addr,size_t n){if(n>UINT32_MAX||(uint64_t)addr+n>0x100000000ULL)return NULL;for(unsigned i=0;i<c->nmem;i++){region *m=c->mem+i;if(addr>=m->base&&(uint64_t)addr+n<=(uint64_t)m->base+m->size)return m;}return NULL;}
static int addregion(nds32_cpu *c,uint32_t base,uint32_t size){if(!size||c->nmem==REGIONS||(uint64_t)base+size>0x100000000ULL)return -1;for(unsigned i=0;i<c->nmem;i++){region *m=c->mem+i;if((uint64_t)base+size>m->base&&(uint64_t)m->base+m->size>base)return -1;}return 0;}
int nds32_map(nds32_cpu *c,uint32_t base,uint32_t size,int ro){if(addregion(c,base,size))return -1;uint8_t *p=calloc(1,size);if(!p)return -1;c->mem[c->nmem++]=(region){.base=base,.size=size,.ro=ro,.data=p};return 0;}
int nds32_map_mmio(nds32_cpu *c,uint32_t base,uint32_t size,nds32_read_cb rd,nds32_write_cb wr,void *u){if(addregion(c,base,size))return -1;c->mem[c->nmem++]=(region){.base=base,.size=size,.read=rd,.write=wr,.user=u};return 0;}
int nds32_read(nds32_cpu *c,uint32_t addr,void *buf,size_t n){region *m=find(c,addr,n);if(!m)return -1;if(m->data){memcpy(buf,m->data+(addr-m->base),n);return 0;}if(!m->read)return -1;uint8_t *b=buf;for(size_t i=0;i<n;i++)b[i]=(uint8_t)m->read(m->user,addr+i,1);return 0;}
int nds32_load(nds32_cpu *c,uint32_t addr,const void *buf,size_t n){region *m=find(c,addr,n);if(!m||!m->data)return -1;memcpy(m->data+(addr-m->base),buf,n);return 0;}
static uint32_t rd(nds32_cpu *c,uint32_t addr,unsigned n){region *m=find(c,addr,n);uint32_t v=0;if(!m){fail(c,NDS32_MEMORY,"unmapped read",addr);return 0;}if(!m->data){if(!m->read)fail(c,NDS32_MEMORY,"MMIO read without callback",addr);else v=m->read(m->user,addr,n);return v;}for(unsigned i=0;i<n;i++)v|=(uint32_t)m->data[addr-m->base+i]<<(8*i);return v;}
static void wr(nds32_cpu *c,uint32_t addr,unsigned n,uint32_t v){region *m=find(c,addr,n);if(!m){fail(c,NDS32_MEMORY,"unmapped write",addr);return;}if(!m->data){if(m->write)m->write(m->user,addr,n,v);else fail(c,NDS32_MEMORY,"MMIO write without callback",addr);return;}if(m->ro){fail(c,NDS32_MEMORY,"ROM write",addr);return;}for(unsigned i=0;i<n;i++)m->data[addr-m->base+i]=(uint8_t)(v>>(8*i));}
int nds32_hook(nds32_cpu *c,uint32_t pc,nds32_hook_cb cb,void *u){for(unsigned i=0;i<c->nhooks;i++)if(c->hooks[i].pc==pc){c->hooks[i]=(hook){pc,cb,u};return 0;}if(c->nhooks==HOOKS||!cb)return -1;c->hooks[c->nhooks++]=(hook){pc,cb,u};return 0;}
int nds32_breakpoint(nds32_cpu *c,uint32_t pc,int on){for(unsigned i=0;i<c->nbreaks;i++)if(c->breaks[i]==pc){if(!on)c->breaks[i]=c->breaks[--c->nbreaks];return 0;}if(!on)return 0;if(c->nbreaks==BREAKS)return -1;c->breaks[c->nbreaks++]=pc;return 0;}
uint64_t nds32_count(nds32_cpu *c){return c->count;}
const char *nds32_error(nds32_cpu *c){return c->error;}
void nds32_trace(nds32_cpu *c,int on){c->trace=on;}
int nds32_raise_irq(nds32_cpu *c,unsigned n){if(n<32)c->pending|=1u<<n;return -1;}
uint32_t nds32_pending_irq(nds32_cpu *c){return c->pending;}
static uint32_t hash(const char *s){uint32_t h=2166136261u;while(*s)h=(h^(unsigned char)*s++)*16777619u;return h;}
static uint64_t pair(nds32_cpu *c,unsigned n){return (uint64_t)c->r[n&31]|((uint64_t)c->r[(n+1)&31]<<32);}
static void setpair(nds32_cpu *c,unsigned n,uint64_t v){c->r[n&31]=(uint32_t)v;c->r[(n+1)&31]=(uint32_t)(v>>32);}
static uint32_t fs(nds32_cpu *c,unsigned n){return (uint32_t)(c->fd[n/2]>>((n&1)*32));}
static void setfs(nds32_cpu *c,unsigned n,uint32_t v){unsigned shift=(n&1)*32;c->fd[n/2]=(c->fd[n/2]&~(0xffffffffULL<<shift))|((uint64_t)v<<shift);}
/* Hash switch cases below are generated from literal mnemonic names, not firmware. */
#include "execute.inc"
