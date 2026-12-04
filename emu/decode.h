/* SPDX-License-Identifier: GPL-3.0-or-later; see DECODER-NOTES.md. */
#ifndef NDS32_DECODE_H
#define NDS32_DECODE_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct nds32_decoded {
    char name[32];
    char operands[160];
    unsigned size;
    uint32_t opcode;
} nds32_decoded;
/* Returns instruction size (2/4), 0 for invalid/truncated input, -1 for an
 * unsupported encoding. On unsupported input size/opcode remain available.
 * Instruction bytes are most-significant-byte first, independently of data
 * endianness. No alignment requirement, allocation, or external state. */
int nds32_decode(uint32_t pc, const uint8_t *bytes, size_t available,
                 nds32_decoded *out);
#ifdef __cplusplus
}
#endif
#endif
