#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool load_native(const unsigned char *data,size_t len,size_t off,uint32_t *out) {
    if (!data||!out||off>len||len-off<sizeof *out) return false;
    uint32_t temp; memcpy(&temp,data+off,sizeof temp); *out=temp; return true;
}
int main(void) {
    _Alignas(uint32_t) unsigned char data[1+sizeof(uint32_t)]={0};
    uint32_t x=UINT32_C(0x12345678),r=0; memcpy(data+1,&x,sizeof x);
    assert(load_native(data,sizeof data,1,&r)&&r==x);
    printf("Native load=0x%08" PRIX32 "\n",r);
    assert(!load_native(data,sizeof data,2,&r)&&r==x);
    assert(!load_native(data,sizeof data,SIZE_MAX,&r)&&r==x);
    assert(!load_native(NULL,sizeof data,1,&r)); assert(!load_native(data,sizeof data,1,NULL));
    puts("Unaligned load and bounds: PASS");
}
