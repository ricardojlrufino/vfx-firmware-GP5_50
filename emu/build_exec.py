"""Build C switch labels from mnemonic literals (no external input/dependencies)."""
from pathlib import Path
src=r'''
int nds32_step(nds32_cpu *c){
 c->status=NDS32_OK;c->error[0]=0;
 for(unsigned i=0;i<c->nbreaks;i++)if(c->breaks[i]==c->pc)return NDS32_BREAKPOINT;
 for(unsigned i=0;i<c->nhooks;i++)if(c->hooks[i].pc==c->pc){uint32_t lp=c->r[30];int result=c->hooks[i].cb(c,c->hooks[i].user);if(result<0)return NDS32_HOOK_STOP;if(!result)c->pc=lp;c->count++;return NDS32_OK;}
 region *m=find(c,c->pc,2);if(!m||!m->data||c->pc&1)return fail(c,NDS32_MEMORY,"invalid instruction fetch",c->pc);
 size_t avail=(size_t)((uint64_t)m->base+m->size-c->pc);uint8_t *p=m->data+c->pc-m->base;insn d;
 if(!decode(p,avail,&d))return fail(c,NDS32_MEMORY,"truncated instruction",c->pc);
 if(c->trace)fprintf(stderr,"%08x %0*x %s\n",c->pc,d.size*2,d.raw,d.name);
 uint32_t *r=c->r,t=d.t,a=d.a,b=d.b,A=r[a],B=r[b],T=r[t],next=c->pc+d.size,v=0,addr=0;int cond=0;
 /* All memory widths use little endian data and permit unaligned access. */
 if(d.kind==K_MEM||d.kind==K_POST||d.kind==K_INDEX||d.kind==K_IPOST||d.kind==K_GP||d.kind==K_SP){
 unsigned width=d.name[1]=='w'?4:d.name[1]=='h'?2:1;int store=d.name[0]=='s';
 uint32_t delta=(d.kind==K_INDEX||d.kind==K_IPOST)?B<<(d.imm&31):(uint32_t)d.imm;
 uint32_t base=d.kind==K_GP?r[29]:d.kind==K_SP?r[31]:A;
 addr=(d.kind==K_POST||d.kind==K_IPOST)?base:base+delta;
 if(store)wr(c,addr,width,T);else{v=rd(c,addr,width);if(d.name[2]=='s')v=width==1?(uint32_t)(int32_t)(int8_t)v:(uint32_t)(int32_t)(int16_t)v;if(!c->status)r[t]=v;}
 if(!c->status&&(d.kind==K_POST||d.kind==K_IPOST))r[a]=base+delta;
 }else switch(hash(d.name)){
 CASE("mov55") r[t]=A;break;
 CASE("movi55") CASE("movi") CASE("movpi45") r[t]=(uint32_t)d.imm;break;
 CASE("sethi") r[t]=(uint32_t)d.imm<<12;break;
 CASE("movd44") setpair(c,t,pair(c,a));break;
 CASE("addi.gp") r[t]=r[29]+d.imm;break;
 CASE("addri36.sp") r[t]=r[31]+d.imm;break;
 CASE("lwi45.fe") r[t]=rd(c,r[28]+d.imm,4);break;
 CASE("addi10.sp") r[31]+=d.imm;break;
 CASE("add45") r[t]=T+A;break;
 CASE("sub45") r[t]=T-A;break;
 CASE("addi45") r[t]=T+d.imm;break;
 CASE("subi45") r[t]=T-d.imm;break;
 CASE("add") CASE("add333") r[t]=A+B;break;
 CASE("sub") CASE("sub333") r[t]=A-B;break;
 CASE("addi") CASE("addi333") r[t]=A+d.imm;break;
 CASE("subi333") r[t]=A-d.imm;break;
 CASE("subri") r[t]=(uint32_t)d.imm-A;break;
 CASE("slli") CASE("slli333") r[t]=A<<(d.imm&31);break;
 CASE("srli") r[t]=A>>(d.imm&31);break;
 CASE("srai") r[t]=(uint32_t)((int32_t)A>>(d.imm&31));break;
 CASE("srli45") r[t]=T>>(d.imm&31);break;
 CASE("srai45") r[t]=(uint32_t)((int32_t)T>>(d.imm&31));break;
 CASE("sll") r[t]=A<<(B&31);break;
 CASE("srl") r[t]=A>>(B&31);break;
 CASE("sra") r[t]=(uint32_t)((int32_t)A>>(B&31));break;
 CASE("rotri") v=d.imm&31;r[t]=v?(A>>v)|(A<<(32-v)):A;break;
 CASE("rotr") v=B&31;r[t]=v?(A>>v)|(A<<(32-v)):A;break;
 CASE("add_slli") r[t]=A+(B<<(d.imm&31));break;
 CASE("sub_slli") r[t]=A-(B<<(d.imm&31));break;
 CASE("and_slli") r[t]=A&(B<<(d.imm&31));break;
 CASE("or_slli") r[t]=A|(B<<(d.imm&31));break;
 CASE("xor_slli") r[t]=A^(B<<(d.imm&31));break;
 CASE("add_srli") r[t]=A+(B>>(d.imm&31));break;
 CASE("sub_srli") r[t]=A-(B>>(d.imm&31));break;
 CASE("and_srli") r[t]=A&(B>>(d.imm&31));break;
 CASE("or_srli") r[t]=A|(B>>(d.imm&31));break;
 CASE("xor_srli") r[t]=A^(B>>(d.imm&31));break;
 CASE("and") r[t]=A&B;break;
 CASE("or") r[t]=A|B;break;
 CASE("xor") r[t]=A^B;break;
 CASE("nor") r[t]=~(A|B);break;
 CASE("bitc") r[t]=A&~B;break;
 CASE("andi") r[t]=A&(uint32_t)d.imm;break;
 CASE("ori") r[t]=A|(uint32_t)d.imm;break;
 CASE("xori") r[t]=A^(uint32_t)d.imm;break;
 CASE("bitci") r[t]=A&~(uint32_t)d.imm;break;
 CASE("neg33") r[t]=0u-A;break;
 CASE("not33") r[t]=~A;break;
 CASE("mul33") r[t]=T*A;break;
 CASE("or33") r[t]=T|A;break;
 CASE("and33") r[t]=T&A;break;
 CASE("xor33") r[t]=T^A;break;
 CASE("zeb33") r[t]=A&255;break;
 CASE("zeh33") CASE("zeh") r[t]=A&65535;break;
 CASE("seb33") CASE("seb") r[t]=(uint32_t)(int32_t)(int8_t)A;break;
 CASE("seh33") CASE("seh") r[t]=(uint32_t)(int32_t)(int16_t)A;break;
 CASE("xlsb33") r[t]=A&1;break;
 CASE("x11b33") r[t]=A&0x7ffu;break;
 CASE("bmski33") r[t]=T&(1u<<(d.imm&31));break;
 CASE("fexti33") r[t]=T&((2u<<(d.imm&31))-1);break;
 CASE("slt") r[t]=A<B;break;
 CASE("slts") r[t]=(int32_t)A<(int32_t)B;break;
 CASE("slti") r[t]=A<(uint32_t)d.imm;break;
 CASE("sltsi") r[t]=(int32_t)A<d.imm;break;
 CASE("slt45") r[15]=T<A;break;
 CASE("slts45") r[15]=(int32_t)T<(int32_t)A;break;
 CASE("slti45") r[15]=T<(uint32_t)d.imm;break;
 CASE("sltsi45") r[15]=(int32_t)T<d.imm;break;
 CASE("cmovz") if(!B)r[t]=A;break;
 CASE("cmovn") if(B)r[t]=A;break;
 CASE("bset") r[t]=A|(1u<<d.imm);break;
 CASE("bclr") r[t]=A&~(1u<<d.imm);break;
 CASE("btgl") r[t]=A^(1u<<d.imm);break;
 CASE("btst") r[t]=(A>>d.imm)&1;break;
 CASE("clz") r[t]=A?(uint32_t)__builtin_clz(A):32;break;
 CASE("clo") r[t]=~A?(uint32_t)__builtin_clz(~A):32;break;
 CASE("abs") r[t]=(int32_t)A<0?0u-A:A;break;
 CASE("min") r[t]=(int32_t)A<(int32_t)B?A:B;break;
 CASE("max") r[t]=(int32_t)A>(int32_t)B?A:B;break;
 CASE("mul") r[t]=A*B;break;
 CASE("maddr32") r[t]=T+A*B;break;
 CASE("msubr32") r[t]=T-A*B;break;
 CASE("mulr64") setpair(c,t,(uint64_t)A*B);break;
 CASE("mulsr64") setpair(c,t,(uint64_t)((int64_t)(int32_t)A*(int32_t)B));break;
 CASE("smmul") r[t]=(uint32_t)((uint64_t)((int64_t)(int32_t)A*(int32_t)B)>>32);break;
 CASE("add64") setpair(c,t,pair(c,a)+pair(c,b));break;
 CASE("sub64") setpair(c,t,pair(c,a)-pair(c,b));break;
 CASE("divr") if(!B)return fail(c,NDS32_UNSUPPORTED,"division by zero",d.raw);r[t]=A/B;r[d.c]=A%B;break;
 CASE("divsr") if(!B)return fail(c,NDS32_UNSUPPORTED,"division by zero",d.raw);if(A==0x80000000&&B==0xffffffff){r[t]=A;r[d.c]=0;}else{r[t]=(uint32_t)((int32_t)A/(int32_t)B);r[d.c]=(uint32_t)((int32_t)A%(int32_t)B);}break;
 CASE("j") CASE("j8") next=c->pc+d.imm;break;
 CASE("jal") r[30]=next;next=c->pc+d.imm;break;
 CASE("jr") CASE("jr5") CASE("ret") CASE("ret5") next=A;break;
 CASE("jral5") r[30]=next;next=A;break;
 CASE("jral") r[t]=next;next=A;break;
 CASE("beqz38") CASE("beqz") cond=!T;goto branch;
 CASE("bnez38") CASE("bnez") cond=!!T;goto branch;
 CASE("beqs38") cond=T==r[5];goto branch;
 CASE("bnes38") cond=T!=r[5];goto branch;
 CASE("beqzs8") cond=!r[15];goto branch;
 CASE("bnezs8") cond=!!r[15];goto branch;
 CASE("beq") cond=T==A;goto branch;
 CASE("bne") cond=T!=A;goto branch;
 CASE("beqc") cond=T==a;goto branch;
 CASE("bnec") cond=T!=a;goto branch;
 CASE("bgez") cond=(int32_t)T>=0;goto branch;
 CASE("bltz") cond=(int32_t)T<0;goto branch;
 CASE("bgtz") cond=(int32_t)T>0;goto branch;
 CASE("blez") cond=(int32_t)T<=0;goto branch;
 CASE("bgezal") cond=(int32_t)T>=0;if(cond)r[30]=next;goto branch;
 CASE("bltzal") cond=(int32_t)T<0;if(cond)r[30]=next;goto branch;
 branch:if(cond)next=c->pc+d.imm;break;
 CASE("push25") CASE("pop25") {
 unsigned regs[12],n=0;for(unsigned i=6;i<=t;i++)regs[n++]=i;regs[n++]=28;regs[n++]=29;regs[n++]=30;
 int pop=d.raw&128;addr=r[31]+(pop?d.imm:0)-(pop?0:n*4);uint32_t vals[12];
 if(pop){for(unsigned i=0;i<n;i++)vals[i]=rd(c,addr+i*4,4);if(!c->status){for(unsigned i=0;i<n;i++)r[regs[i]]=vals[i];r[31]=addr+n*4;next=r[30];}}
 else {for(unsigned i=0;i<n;i++)wr(c,addr+i*4,4,r[regs[i]]);if(!c->status)r[31]=addr-d.imm;}break;}
 CASE("lmw.bi") CASE("lmw.bd") CASE("lmw.ai") CASE("lmw.ad") CASE("lmw.bim") CASE("lmw.bdm") CASE("lmw.aim") CASE("lmw.adm")
 CASE("smw.bi") CASE("smw.bd") CASE("smw.ai") CASE("smw.ad") CASE("smw.bim") CASE("smw.bdm") CASE("smw.aim") CASE("smw.adm") {
 unsigned regs[36],n=0,mode=(d.raw>>2)&7;for(unsigned i=t;i<=b&&i<28;i++)regs[n++]=i;
 for(unsigned i=0;i<4;i++)if(d.imm&(8u>>i))regs[n++]=28+i;
 int down=mode&1,after=mode&2,modify=mode&4,store=d.raw&32;
 uint32_t start=down?A-n*4+(after?0:4):A+(after?4:0);uint32_t vals[36];
 for(unsigned i=0;i<n;i++){if(store)wr(c,start+i*4,4,r[regs[i]]);else vals[i]=rd(c,start+i*4,4);if(c->status)break;}
 if(!c->status){if(!store)for(unsigned i=0;i<n;i++)r[regs[i]]=vals[i];if(modify)r[a]=down?A-n*4:A+n*4;}break;}
 CASE("fmfdr") setpair(c,t,c->fd[a]);break;
 CASE("fmtdr") c->fd[a]=pair(c,t);break;
 CASE("fmfsr") r[t]=fs(c,a);break;
 CASE("fmtsr") setfs(c,a,T);break;
 CASE("fcpysd") c->fd[t]=(c->fd[a]&0x8000000000000000ULL)|(c->fd[b]&0x7fffffffffffffffULL);break;
 CASE("fcpynsd") c->fd[t]=(~c->fd[a]&0x8000000000000000ULL)|(c->fd[b]&0x7fffffffffffffffULL);break;
 CASE("fcpyss") setfs(c,t,(fs(c,a)&0x80000000u)|(fs(c,b)&0x7fffffffu));break;
 CASE("fcpynss") setfs(c,t,(~fs(c,a)&0x80000000u)|(fs(c,b)&0x7fffffffu));break;
 CASE("flsi") CASE("fssi") CASE("fldi") CASE("fsdi") CASE("flsi.bi") CASE("fssi.bi") CASE("fldi.bi") CASE("fsdi.bi") {
 int post=!!(d.raw&0x1000),store=d.name[1]=='s',dbl=d.name[2]=='d';addr=A+(post?0:d.imm);
 if(store){uint64_t x=dbl?c->fd[t]:fs(c,t);wr(c,addr,4,(uint32_t)x);if(dbl)wr(c,addr+4,4,(uint32_t)(x>>32));}
 else {uint64_t x=rd(c,addr,4);if(dbl)x|=(uint64_t)rd(c,addr+4,4)<<32;if(!c->status){if(dbl)c->fd[t]=x;else setfs(c,t,(uint32_t)x);}}
 if(!c->status&&post)r[a]=A+d.imm;break;}
 CASE("mfsr") r[t]=c->sr[d.imm];break;
 CASE("mtsr") c->sr[d.imm]=T;break;
 CASE("nop") CASE("nop16") CASE("dsb") CASE("isb") break;
 CASE("break") CASE("break16") return NDS32_BREAKPOINT;
 default:{int unknown=!strcmp(d.name,"*unknown*");fail(c,unknown?NDS32_UNKNOWN:NDS32_UNSUPPORTED,unknown?"unknown instruction":"unsupported instruction",d.raw);fprintf(stderr,"%s bytes=",c->error);for(unsigned i=0;i<d.size;i++)fprintf(stderr,"%02x",p[i]);fprintf(stderr," %s\n",d.name);return c->status;}
 }
 if(c->status)return c->status;
 c->pc=next;c->count++;return NDS32_OK;
}
int nds32_run(nds32_cpu *c,uint64_t limit){for(uint64_t i=0;i<limit;i++){int result=nds32_step(c);if(result)return result;}return NDS32_LIMIT;}
'''
import re
def h(s):
 v=2166136261
 for b in s.encode(): v=((v^b)*16777619)&0xffffffff
 return v
seen={}
for s in re.findall(r'CASE\("([^"]+)"\)',src):
 v=h(s)
 assert v not in seen or seen[v]==s
 seen[v]=s
src=re.sub(r'CASE\("([^"]+)"\)',lambda m:f'case 0x{h(m[1]):08x}u: /* {m[1]} */',src)
Path(__file__).with_name('execute.inc').write_text(src)
