#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "record.h"
int main(void)
{
    Flash initial; flash_init(&initial); Record old={0,100U,1U},next={0,200U,0U},out;
    assert(save(&initial,old,REC_SIZE));
    for(size_t cut=0;cut<=REC_SIZE;cut++){
        Flash f=initial; bool ok=save(&f,next,cut);
        assert(ok==(cut==REC_SIZE));
        assert(select_latest(&f,&out)==(cut==REC_SIZE?1:0));
        assert(out.interval==(cut==REC_SIZE?200U:100U));
        assert(out.generation==(cut==REC_SIZE?1U:0U));
    }
    puts("13 cut/completion boundaries: old or new record recovered: PASS");
}
