#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "record.h"
int main(void)
{
    Flash f;flash_init(&f);Record out;
    for(uint32_t gen=0;gen<100U;++gen){
        size_t block=(size_t)(gen%BLOCKS);Record r={gen,100U,1U};
        assert(flash_erase(&f,block)&&write_record(&f,block,r,REC_SIZE));
        assert(read_record(&f,block,&out)&&out.generation==gen);
    }
    for(size_t i=0;i<BLOCKS;i++){assert(f.erases[i]==25U);printf("Block %zu: %u erases\n",i,f.erases[i]);}
    puts("100 writes balanced across four blocks: PASS");
}
