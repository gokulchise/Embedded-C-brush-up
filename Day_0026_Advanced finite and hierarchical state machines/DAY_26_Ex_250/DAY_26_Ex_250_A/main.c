#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "record.h"
int main(void)
{
    for(size_t cut=0;cut<=REC_SIZE;cut++){
        Flash f; flash_init(&f); Record out={0},r={1U,250U,1U};
        assert(write_record(&f,0,r,cut)==(cut==REC_SIZE));
        assert(read_record(&f,0,&out)==(cut==REC_SIZE));
        if(cut==REC_SIZE)assert(out.interval==250U);
    }
    Flash f; flash_init(&f); Record r={1U,250U,1U},out;
    assert(write_record(&f,0,r,REC_SIZE)&&flash_erase(&f,0));
    assert(!write_record(&f,0,r,5)&&!read_record(&f,0,&out));
    puts("12 partial writes rejected; erased old single slot lost: PASS");
}
