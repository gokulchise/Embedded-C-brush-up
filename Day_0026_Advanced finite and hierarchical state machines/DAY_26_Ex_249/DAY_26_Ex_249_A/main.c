#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "record.h"
int main(void)
{
    Flash f; flash_init(&f); Record r={UINT32_MAX,100U,1U},out={0};
    assert(write_record(&f,0,r,REC_SIZE)); r.generation=0; r.interval=200;
    assert(write_record(&f,1,r,REC_SIZE));
    assert(select_latest(&f,&out)==1 && out.interval==200U);
    assert(order(0,UINT32_MAX)==NEWER && order(UINT32_MAX,0)==OLDER);
    assert(order(0,UINT32_C(0x80000000))==AMBIGUOUS);
    assert(flash_erase(&f,0)); r.generation=UINT32_C(0x80000000);
    assert(write_record(&f,0,r,REC_SIZE)&&select_latest(&f,&out)==-2);
    assert(flash_erase(&f,0)); r.generation=0; r.interval=300;
    assert(write_record(&f,0,r,REC_SIZE)&&select_latest(&f,&out)==-2);
    puts("Generation 0 newer than UINT32_MAX; ambiguity rejected: PASS");
}
