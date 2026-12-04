#ifndef NDS32_H
#define NDS32_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct nds32 nds32;
enum { NDS_OK=0, NDS_STOP=1, NDS_UNKNOWN=2, NDS_MEMORY=3, NDS_UNSUPPORTED=4, NDS_LIMIT=5 };
typedef uint32_t (*nds_read_cb)(void *, uint32_t, unsigned);
typedef void (*nds_write_cb)(void *, uint32_t, unsigned, uint32_t);
/* Hook: return 0 to resume at lp; 1 to keep callback-selected pc; negative to stop. */
typedef int (*nds_hook_cb)(nds32 *, void *);
typedef void (*nds_trace_cb)(void *, uint32_t, uint32_t, const char *);
typedef struct { uint32_t opcode; unsigned size; char mnemonic[32]; char operands[160]; int supported; } nds_decoded;
nds32 *nds_create(void);
void nds_destroy(nds32 *);
void nds_reset(nds32 *);
uint32_t nds_get_reg(nds32 *, unsigned);
void nds_set_reg(nds32 *, unsigned, uint32_t);
uint32_t nds_get_pc(nds32 *);
void nds_set_pc(nds32 *, uint32_t);
uint32_t nds_get_sys(nds32 *, unsigned);
void nds_set_sys(nds32 *, unsigned, uint32_t);
uint64_t nds_get_fd(nds32 *, unsigned);
void nds_set_fd(nds32 *, unsigned, uint64_t);
int nds_map(nds32 *, uint32_t, uint32_t, int readonly);
int nds_mmio(nds32 *, uint32_t, uint32_t, nds_read_cb, nds_write_cb, void *);
/* Host writes can initialize ROM; guest stores cannot. Ranges cannot overlap. */
int nds_read(nds32 *, uint32_t, void *, size_t);
int nds_write(nds32 *, uint32_t, const void *, size_t);
int nds_hook(nds32 *, uint32_t, nds_hook_cb, void *);
void nds_stop_at(nds32 *, uint32_t, int enabled);
void nds_trace(nds32 *, nds_trace_cb, void *);
int nds_decode(const uint8_t *, size_t, uint32_t pc, nds_decoded *);
int nds_step(nds32 *);
int nds_run(nds32 *, uint64_t max_instr);
uint64_t nds_count(nds32 *);
const char *nds_error(nds32 *);
/* IRQ skeleton: records pending bit only; does not deliver an interrupt. */
int nds_raise_irq(nds32 *, unsigned);
uint32_t nds_pending_irq(nds32 *);
#ifdef __cplusplus
}
#endif
#endif
