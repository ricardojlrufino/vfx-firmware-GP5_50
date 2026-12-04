#ifndef NDS32_H
#define NDS32_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct nds32_cpu nds32_cpu;
typedef uint32_t (*nds32_mmio_read)(void *,uint32_t,unsigned);
typedef void (*nds32_mmio_write)(void *,uint32_t,unsigned,uint32_t);
typedef void (*nds32_hook)(nds32_cpu *,void *);
typedef void (*nds32_trace)(void *,uint32_t,uint32_t,const char *);
enum { NDS32_OK=0,NDS32_STOP=1,NDS32_UNKNOWN=2,NDS32_MEMORY=3,NDS32_IRQ_UNSUPPORTED=4,NDS32_ARITHMETIC=5,NDS32_WFI=6 };
struct nds32_cpu {
 uint32_t r[32],pc,sr[1024]; uint64_t fd[32],instructions;
 int status; uint32_t stop_address,irq_pending,vector_base; int stop_enabled;
 nds32_trace trace; void *trace_user; void *regions; void *hooks;
 char error[192];
 uint32_t fcsr;
 uint32_t usr[1024]; /* user special registers (mfusr/mtusr), flat storage */
 int irq_delivery;    /* 0: raise_irq only marks pending (legacy); 1: deliver interrupts and exceptions */
};
nds32_cpu *nds32_create(void);
void nds32_destroy(nds32_cpu *);
int nds32_map(nds32_cpu *,uint32_t,size_t,int,const void *);
int nds32_map_mmio(nds32_cpu *,uint32_t,size_t,nds32_mmio_read,nds32_mmio_write,void *);
uint32_t nds32_read(nds32_cpu *,uint32_t,unsigned);
void nds32_write(nds32_cpu *,uint32_t,unsigned,uint32_t);
int nds32_read_block(nds32_cpu *,uint32_t,void *,size_t);
int nds32_write_block(nds32_cpu *,uint32_t,const void *,size_t);
int nds32_add_hook(nds32_cpu *,uint32_t,nds32_hook,void *);
void nds32_set_stop(nds32_cpu *,uint32_t,int);
void nds32_set_trace(nds32_cpu *,nds32_trace,void *);
int nds32_step(nds32_cpu *);
int nds32_run(nds32_cpu *,uint64_t);
int nds32_raise_irq(nds32_cpu *,unsigned);
void nds32_enable_irq(nds32_cpu *,int);
void nds32_clear_irq(nds32_cpu *,unsigned);
int nds32_exec32(nds32_cpu *,uint32_t,uint32_t *);
#ifdef __cplusplus
}
#endif
#endif
