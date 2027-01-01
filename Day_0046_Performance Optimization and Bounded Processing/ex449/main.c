#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
static unsigned visit(uint32_t mask,uint32_t *seen){
    unsigned n=0;*seen=0;while(mask){uint32_t bit=mask & (UINT32_C(0)-mask);
    *seen|=bit; mask &= mask-1U; ++n;}return n;
}
int main(void){ uint32_t seen; uint32_t mask=UINT32_C(0x80000089);
    unsigned n=visit(mask,&seen);CHECK(n==4 && seen==mask);
    printf("Mask=%08" PRIX32 " visits=%u\n",mask,n);
    for(uint32_t m=0;m<=UINT16_MAX;++m){unsigned expected=0;for(unsigned i=0;i<16;++i)expected+=(unsigned)((m>>i)&1U);CHECK(visit(m,&seen)==expected&&seen==m);}
    puts("65536 masks: PASS"); }
