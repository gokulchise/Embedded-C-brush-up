#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
static bool index_for(uint32_t counter,uint32_t cap,uint32_t *out){
    if(!out||!cap||(cap&(cap-1U)))return false;
    *out=counter&(cap-1U);return true;
}
int main(void){uint32_t idx=0;for(unsigned k=0;k<32;++k){uint32_t cap=UINT32_C(1)<<k;
    for(uint32_t i=0;i<1024;++i){uint32_t x=UINT32_MAX-i;CHECK(index_for(x,cap,&idx)&&idx==x%cap);}}
    CHECK(index_for(UINT32_MAX,8,&idx)&&idx==7);printf("UINT32_MAX %% 8 = %" PRIu32 "\n",idx);
    CHECK(index_for(0,8,&idx)&&idx==0);CHECK(!index_for(0,6,&idx));puts("32768 equivalence checks: PASS");}
