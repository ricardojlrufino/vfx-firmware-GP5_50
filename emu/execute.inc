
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
 case 0x5f87f543u: /* mov55 */ r[t]=A;break;
 case 0x62b9aa5eu: /* movi55 */ case 0x0c4aed30u: /* movi */ case 0x413ef399u: /* movpi45 */ r[t]=(uint32_t)d.imm;break;
 case 0x77607cc8u: /* sethi */ r[t]=(uint32_t)d.imm<<12;break;
 case 0xe7a9a067u: /* movd44 */ setpair(c,t,pair(c,a));break;
 case 0xde84673cu: /* addi.gp */ r[t]=r[29]+d.imm;break;
 case 0xb9902db1u: /* addri36.sp */ r[t]=r[31]+d.imm;break;
 case 0xa83cdea7u: /* lwi45.fe */ r[t]=rd(c,r[28]+d.imm,4);break;
 case 0xe2a392e3u: /* addi10.sp */ r[31]+=d.imm;break;
 case 0x569b4fafu: /* add45 */ r[t]=T+A;break;
 case 0xce90e1b2u: /* sub45 */ r[t]=T-A;break;
 case 0x883ef0d4u: /* addi45 */ r[t]=T+d.imm;break;
 case 0x6704016fu: /* subi45 */ r[t]=T-d.imm;break;
 case 0x3b391274u: /* add */ case 0x54c3b7e3u: /* add333 */ r[t]=A+B;break;
 case 0xdc4e3915u: /* sub */ case 0xd0292c00u: /* sub333 */ r[t]=A-B;break;
 case 0x57d783a7u: /* addi */ case 0xdeac9eaau: /* addi333 */ r[t]=A+d.imm;break;
 case 0xe9938923u: /* subi333 */ r[t]=A-d.imm;break;
 case 0x873edea4u: /* subri */ r[t]=(uint32_t)d.imm-A;break;
 case 0x73978ac1u: /* slli */ case 0x0b7f9144u: /* slli333 */ r[t]=A<<(d.imm&31);break;
 case 0x50ed3427u: /* srli */ r[t]=A>>(d.imm&31);break;
 case 0x2cd2b7feu: /* srai */ r[t]=(uint32_t)((int32_t)A>>(d.imm&31));break;
 case 0x69415554u: /* srli45 */ r[t]=T>>(d.imm&31);break;
 case 0x06975591u: /* srai45 */ r[t]=(uint32_t)((int32_t)T>>(d.imm&31));break;
 case 0xc03846b2u: /* sll */ r[t]=A<<(B&31);break;
 case 0xdc3ceff4u: /* srl */ r[t]=A>>(B&31);break;
 case 0xd13cdea3u: /* sra */ r[t]=(uint32_t)((int32_t)A>>(B&31));break;
 case 0xddc44267u: /* rotri */ v=d.imm&31;r[t]=v?(A>>v)|(A<<(32-v)):A;break;
 case 0x313b9034u: /* rotr */ v=B&31;r[t]=v?(A>>v)|(A<<(32-v)):A;break;
 case 0xa5c9ba6du: /* add_slli */ r[t]=A+(B<<(d.imm&31));break;
 case 0x8e5b2a5au: /* sub_slli */ r[t]=A-(B<<(d.imm&31));break;
 case 0x6129b33bu: /* and_slli */ r[t]=A&(B<<(d.imm&31));break;
 case 0x6d3f2a9du: /* or_slli */ r[t]=A|(B<<(d.imm&31));break;
 case 0x0fe05883u: /* xor_slli */ r[t]=A^(B<<(d.imm&31));break;
 case 0xd98f221bu: /* add_srli */ r[t]=A+(B>>(d.imm&31));break;
 case 0x050e30e0u: /* sub_srli */ r[t]=A-(B>>(d.imm&31));break;
 case 0x2ae9e28du: /* and_srli */ r[t]=A&(B>>(d.imm&31));break;
 case 0x060b25ebu: /* or_srli */ r[t]=A|(B>>(d.imm&31));break;
 case 0x876bf405u: /* xor_srli */ r[t]=A^(B>>(d.imm&31));break;
 case 0x0f29c2a6u: /* and */ r[t]=A&B;break;
 case 0x5d342984u: /* or */ r[t]=A|B;break;
 case 0xcc6bdb7eu: /* xor */ r[t]=A^B;break;
 case 0x23b19318u: /* nor */ r[t]=~(A|B);break;
 case 0xb26248a9u: /* bitc */ r[t]=A&~B;break;
 case 0xadbdabddu: /* andi */ r[t]=A&(uint32_t)d.imm;break;
 case 0xa61e0017u: /* ori */ r[t]=A|(uint32_t)d.imm;break;
 case 0xe4c9e535u: /* xori */ r[t]=A^(uint32_t)d.imm;break;
 case 0x90b88640u: /* bitci */ r[t]=A&~(uint32_t)d.imm;break;
 case 0x8e88fc9fu: /* neg33 */ r[t]=0u-A;break;
 case 0x3afb2198u: /* not33 */ r[t]=~A;break;
 case 0x093004dfu: /* mul33 */ r[t]=T*A;break;
 case 0xa4b46cd2u: /* or33 */ r[t]=T|A;break;
 case 0xef0617f4u: /* and33 */ r[t]=T&A;break;
 case 0x3059544cu: /* xor33 */ r[t]=T^A;break;
 case 0xa73b859cu: /* zeb33 */ r[t]=A&255;break;
 case 0xedf2f51eu: /* zeh33 */ case 0xab8b6e10u: /* zeh */ r[t]=A&65535;break;
 case 0x5fd60563u: /* seb33 */ case 0xbc26f745u: /* seb */ r[t]=(uint32_t)(int32_t)(int8_t)A;break;
 case 0x04466e6du: /* seh33 */ case 0xc22700b7u: /* seh */ r[t]=(uint32_t)(int32_t)(int16_t)A;break;
 case 0x5577c5bau: /* xlsb33 */ r[t]=A&1;break;
 case 0x8378700fu: /* x11b33 */ r[t]=A&0x7ffu;break;
 case 0x48c8eba3u: /* bmski33 */ r[t]=T&(1u<<(d.imm&31));break;
 case 0xb0159b51u: /* fexti33 */ r[t]=T&((2u<<(d.imm&31))-1);break;
 case 0xd8386c7au: /* slt */ r[t]=A<B;break;
 case 0x69d2122bu: /* slts */ r[t]=(int32_t)A<(int32_t)B;break;
 case 0x73d221e9u: /* slti */ r[t]=A<(uint32_t)d.imm;break;
 case 0xd7b2bde6u: /* sltsi */ r[t]=(int32_t)A<d.imm;break;
 case 0x345deb6du: /* slt45 */ r[15]=T<A;break;
 case 0x6d0a7868u: /* slts45 */ r[15]=(int32_t)T<(int32_t)A;break;
 case 0xa20d1496u: /* slti45 */ r[15]=T<(uint32_t)d.imm;break;
 case 0x5b6a0399u: /* sltsi45 */ r[15]=(int32_t)T<d.imm;break;
 case 0x0e9e2ffeu: /* cmovz */ if(!B)r[t]=A;break;
 case 0x229e4f7au: /* cmovn */ if(B)r[t]=A;break;
 case 0xe790cea3u: /* bset */ r[t]=A|(1u<<d.imm);break;
 case 0x23f9f3d8u: /* bclr */ r[t]=A&~(1u<<d.imm);break;
 case 0xbc670940u: /* btgl */ r[t]=A^(1u<<d.imm);break;
 case 0xc4852aecu: /* btst */ r[t]=(A>>d.imm)&1;break;
 case 0xfa901fa0u: /* clz */ r[t]=A?(uint32_t)__builtin_clz(A):32;break;
 case 0x0f9040afu: /* clo */ r[t]=~A?(uint32_t)__builtin_clz(~A):32;break;
 case 0x2a48023bu: /* abs */ r[t]=(int32_t)A<0?0u-A:A;break;
 case 0xc98f4557u: /* min */ r[t]=(int32_t)A<(int32_t)B?A:B;break;
 case 0xd7a2e319u: /* max */ r[t]=(int32_t)A>(int32_t)B?A:B;break;
 case 0xeb84ed81u: /* mul */ r[t]=A*B;break;
 case 0x595d7bbeu: /* maddr32 */ r[t]=T+A*B;break;
 case 0xfa049dc9u: /* msubr32 */ r[t]=T-A*B;break;
 case 0x852a51dbu: /* mulr64 */ setpair(c,t,(uint64_t)A*B);break;
 case 0xddb0c7ceu: /* mulsr64 */ setpair(c,t,(uint64_t)((int64_t)(int32_t)A*(int32_t)B));break;
 case 0xad305549u: /* smmul */ r[t]=(uint32_t)((uint64_t)((int64_t)(int32_t)A*(int32_t)B)>>32);break;
 case 0x599fd196u: /* add64 */ setpair(c,t,pair(c,a)+pair(c,b));break;
 case 0x5b963cd7u: /* sub64 */ setpair(c,t,pair(c,a)-pair(c,b));break;
 case 0x54538c4eu: /* divr */ if(!B)return fail(c,NDS32_UNSUPPORTED,"division by zero",d.raw);r[t]=A/B;r[d.c]=A%B;break;
 case 0xe587de69u: /* divsr */ if(!B)return fail(c,NDS32_UNSUPPORTED,"division by zero",d.raw);if(A==0x80000000&&B==0xffffffff){r[t]=A;r[d.c]=0;}else{r[t]=(uint32_t)((int32_t)A/(int32_t)B);r[d.c]=(uint32_t)((int32_t)A%(int32_t)B);}break;
 case 0xef0c3a7du: /* j */ case 0x953fba9fu: /* j8 */ next=c->pc+d.imm;break;
 case 0xdfedcae8u: /* jal */ r[30]=next;next=c->pc+d.imm;break;
 case 0x5f3f659du: /* jr */ case 0x98cd0778u: /* jr5 */ case 0x30f467acu: /* ret */ case 0xa9bf15dbu: /* ret5 */ next=A;break;
 case 0x71a39f07u: /* jral5 */ r[30]=next;next=A;break;
 case 0x9f932508u: /* jral */ r[t]=next;next=A;break;
 case 0xf85d0a80u: /* beqz38 */ case 0x9279685bu: /* beqz */ cond=!T;goto branch;
 case 0xcf0d3451u: /* bnez38 */ case 0x450355d2u: /* bnez */ cond=!!T;goto branch;
 case 0x25b10113u: /* beqs38 */ cond=T==r[5];goto branch;
 case 0x20905a76u: /* bnes38 */ cond=T!=r[5];goto branch;
 case 0x77be7040u: /* beqzs8 */ cond=!r[15];goto branch;
 case 0x4e6e9a11u: /* bnezs8 */ cond=!!r[15];goto branch;
 case 0x5dae5b63u: /* beq */ cond=T==A;goto branch;
 case 0x71c8be5cu: /* bne */ cond=T!=A;goto branch;
 case 0x79794100u: /* beqc */ cond=T==a;goto branch;
 case 0x5e037d2du: /* bnec */ cond=T!=a;goto branch;
 case 0x6b765f39u: /* bgez */ cond=(int32_t)T>=0;goto branch;
 case 0x6dffa655u: /* bltz */ cond=(int32_t)T<0;goto branch;
 case 0x719ccc84u: /* bgtz */ cond=(int32_t)T>0;goto branch;
 case 0x63d4b590u: /* blez */ cond=(int32_t)T<=0;goto branch;
 case 0xa7ad9becu: /* bgezal */ cond=(int32_t)T>=0;if(cond)r[30]=next;goto branch;
 case 0xcb77ae10u: /* bltzal */ cond=(int32_t)T<0;if(cond)r[30]=next;goto branch;
 branch:if(cond)next=c->pc+d.imm;break;
 case 0x31c58b98u: /* push25 */ case 0x42884e89u: /* pop25 */ {
 unsigned regs[12],n=0;for(unsigned i=6;i<=t;i++)regs[n++]=i;regs[n++]=28;regs[n++]=29;regs[n++]=30;
 int pop=d.raw&128;addr=r[31]+(pop?d.imm:0)-(pop?0:n*4);uint32_t vals[12];
 if(pop){for(unsigned i=0;i<n;i++)vals[i]=rd(c,addr+i*4,4);if(!c->status){for(unsigned i=0;i<n;i++)r[regs[i]]=vals[i];r[31]=addr+n*4;next=r[30];}}
 else {for(unsigned i=0;i<n;i++)wr(c,addr+i*4,4,r[regs[i]]);if(!c->status)r[31]=addr-d.imm;}break;}
 case 0xd05455aeu: /* lmw.bi */ case 0xcd5450f5u: /* lmw.bd */ case 0xb8566e7du: /* lmw.ai */ case 0xab565a06u: /* lmw.ad */ case 0xb7c301f9u: /* lmw.bim */ case 0xd3badf48u: /* lmw.bdm */ case 0x400f4330u: /* lmw.aim */ case 0x23f05671u: /* lmw.adm */
 case 0x848973adu: /* smw.bi */ case 0x77895f36u: /* smw.bd */ case 0x5c86f61eu: /* smw.ai */ case 0x5986f165u: /* smw.ad */ case 0x64613740u: /* smw.bim */ case 0x88411c41u: /* smw.bdm */ case 0x1b75f709u: /* smw.aim */ case 0xf76d6f98u: /* smw.adm */ {
 unsigned regs[36],n=0,mode=(d.raw>>2)&7;for(unsigned i=t;i<=b&&i<28;i++)regs[n++]=i;
 for(unsigned i=0;i<4;i++)if(d.imm&(8u>>i))regs[n++]=28+i;
 int down=mode&1,after=mode&2,modify=mode&4,store=d.raw&32;
 uint32_t start=down?A-n*4+(after?0:4):A+(after?4:0);uint32_t vals[36];
 for(unsigned i=0;i<n;i++){if(store)wr(c,start+i*4,4,r[regs[i]]);else vals[i]=rd(c,start+i*4,4);if(c->status)break;}
 if(!c->status){if(!store)for(unsigned i=0;i<n;i++)r[regs[i]]=vals[i];if(modify)r[a]=down?A-n*4:A+n*4;}break;}
 case 0xbf2d37c4u: /* fmfdr */ setpair(c,t,c->fd[a]);break;
 case 0x0669dbd2u: /* fmtdr */ c->fd[a]=pair(c,t);break;
 case 0xb15c7fefu: /* fmfsr */ r[t]=fs(c,a);break;
 case 0x00408459u: /* fmtsr */ setfs(c,a,T);break;
 case 0x34025e4eu: /* fcpysd */ c->fd[t]=(c->fd[a]&0x8000000000000000ULL)|(c->fd[b]&0x7fffffffffffffffULL);break;
 case 0xa1562102u: /* fcpynsd */ c->fd[t]=(~c->fd[a]&0x8000000000000000ULL)|(c->fd[b]&0x7fffffffffffffffULL);break;
 case 0x270249d7u: /* fcpyss */ setfs(c,t,(fs(c,a)&0x80000000u)|(fs(c,b)&0x7fffffffu));break;
 case 0x8c55fff3u: /* fcpynss */ setfs(c,t,(~fs(c,a)&0x80000000u)|(fs(c,b)&0x7fffffffu));break;
 case 0xd80d6407u: /* flsi */ case 0x2d3aba1au: /* fssi */ case 0xcfe40968u: /* fldi */ case 0x0d5adb65u: /* fsdi */ case 0x5fb3b506u: /* flsi.bi */ case 0x17d51d09u: /* fssi.bi */ case 0xc07878dbu: /* fldi.bi */ case 0x84491520u: /* fsdi.bi */ {
 int post=!!(d.raw&0x1000),store=d.name[1]=='s',dbl=d.name[2]=='d';addr=A+(post?0:d.imm);
 if(store){uint64_t x=dbl?c->fd[t]:fs(c,t);wr(c,addr,4,(uint32_t)x);if(dbl)wr(c,addr+4,4,(uint32_t)(x>>32));}
 else {uint64_t x=rd(c,addr,4);if(dbl)x|=(uint64_t)rd(c,addr+4,4)<<32;if(!c->status){if(dbl)c->fd[t]=x;else setfs(c,t,(uint32_t)x);}}
 if(!c->status&&post)r[a]=A+d.imm;break;}
 case 0x019c72dbu: /* mfsr */ r[t]=c->sr[d.imm];break;
 case 0x50807745u: /* mtsr */ c->sr[d.imm]=T;break;
 case 0x25b1963eu: /* nop */ case 0x8b77c831u: /* nop16 */ case 0xc1235e46u: /* dsb */ case 0x9a09d855u: /* isb */ break;
 case 0xc9648178u: /* break */ case 0x4a67bae7u: /* break16 */ return NDS32_BREAKPOINT;
 default:{int unknown=!strcmp(d.name,"*unknown*");fail(c,unknown?NDS32_UNKNOWN:NDS32_UNSUPPORTED,unknown?"unknown instruction":"unsupported instruction",d.raw);fprintf(stderr,"%s bytes=",c->error);for(unsigned i=0;i<d.size;i++)fprintf(stderr,"%02x",p[i]);fprintf(stderr," %s\n",d.name);return c->status;}
 }
 if(c->status)return c->status;
 c->pc=next;c->count++;return NDS32_OK;
}
int nds32_run(nds32_cpu *c,uint64_t limit){for(uint64_t i=0;i<limit;i++){int result=nds32_step(c);if(result)return result;}return NDS32_LIMIT;}
