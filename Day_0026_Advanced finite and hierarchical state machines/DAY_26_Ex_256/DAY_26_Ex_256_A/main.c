#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "record.h"
int main(void)
{
    Flash f;flash_init(&f);Record out={0,100U,0U};assert(select_latest(&f,&out)==-1&&out.enabled==0U);
    assert(save(&f,(Record){0,100,1},REC_SIZE));
    assert(save(&f,(Record){0,200,1},REC_SIZE));
    Flash old=f;
    for(size_t cut=0;cut<=REC_SIZE;cut++){
        Flash copy=old;bool ok=save(&copy,(Record){0,300,0},cut);
        assert(ok==(cut==REC_SIZE));assert(select_latest(&copy,&out)>=0);
        assert(out.interval==(ok?300U:200U)&&out.enabled==(ok?0U:1U));
    }
    assert(!save(&f,(Record){0,0,1},REC_SIZE)&&memcmp(f.bytes,old.bytes,sizeof f.bytes)==0&&memcmp(f.erases,old.erases,sizeof f.erases)==0);
    assert(save(&f,(Record){0,300,0},REC_SIZE));int active=select_latest(&f,&out);assert(active==0&&out.generation==2U);
    printf("Latest: generation=%u interval=%u enabled=%u\n",(unsigned)out.generation,(unsigned)out.interval,(unsigned)out.enabled);
    f.bytes[0]^=1U;assert(select_latest(&f,&out)==1&&out.interval==200U);
    printf("Corruption recovery: interval=%u\n",(unsigned)out.interval);
    puts("Power cuts, invalid config, CRC fallback: PASS");
}
