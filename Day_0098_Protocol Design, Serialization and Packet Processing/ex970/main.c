#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void){for(unsigned v=0;v<8192;++v){uint8_t a[]={1,2,(uint8_t)(v>>8),(uint8_t)v,2,1,1,9,1,0};Config c={77,false};bool ok=decode(&c,a,sizeof a);assert(ok==(v<=4095)&&c.threshold==(ok?v:77)&&c.enabled==ok);}const uint8_t bad[]={2,1,1,2,1,0};Config c={77,false};assert(!decode(&c,bad,sizeof bad)&&!c.enabled&&c.threshold==77);uint8_t short_msg[]={1,2,0};assert(!decode(&c,short_msg,3)&&c.threshold==77);puts("8192 TLV values; duplicate/truncation rollback: PASS");}
