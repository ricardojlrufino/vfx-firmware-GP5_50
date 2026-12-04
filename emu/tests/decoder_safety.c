/* Deterministic decoder bounds/contract checks; this is not an ISA oracle. */
#include "../decode.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static uint64_t calls;
static void check(uint32_t w) {
    uint8_t raw[4] = {(uint8_t)(w>>24),(uint8_t)(w>>16),(uint8_t)(w>>8),(uint8_t)w};
    unsigned size=(raw[0]&128)?2:4;
    uint32_t opcode=size==2?w>>16:w;
    for(size_t n=0;n<=4;n++) {
        nds32_decoded d;
        memset(&d,0xa5,sizeof(d));
        int result=nds32_decode(0xfffffffcu,raw,n,&d);
        calls++;
        if(n<size) {
            assert(result==0);
            assert(d.size==0);
        } else {
            assert(result==(int)size||result==-1);
            assert(d.size==size&&d.opcode==opcode);
            assert(memchr(d.name,0,sizeof(d.name)));
            assert(memchr(d.operands,0,sizeof(d.operands)));
        }
    }
}
int main(void) {
    nds32_decoded d;
    assert(nds32_decode(0,NULL,4,&d)==0);
    uint8_t bytes[4]={0};
    assert(nds32_decode(0,bytes,4,NULL)==0);
    for(uint32_t i=0x8000;i<0x10000;i++)check(i<<16);
    uint32_t state=0x12345678;
    for(unsigned i=0;i<200000;i++) {
        state^=state<<13;state^=state>>17;state^=state<<5;
        check(state);
    }
    printf("{\"calls\":%llu,\"generated_words\":232768,\"failed\":0}\n",(unsigned long long)calls);
    return 0;
}
