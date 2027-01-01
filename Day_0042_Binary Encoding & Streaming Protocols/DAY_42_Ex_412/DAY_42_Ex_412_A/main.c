#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "protocol.h"
int main(void){uint8_t a[]={0,1,0xF2,3,0xF4,0xF5,0xF6,0xF7};Sum all={0};sum_update(&all,a,sizeof a);uint16_t c=sum_finish(all);CHECK(c==0x220D);for(size_t i=0;i<=sizeof a;++i){Sum s={0};sum_update(&s,a,i);sum_update(&s,a+i,sizeof a-i);CHECK(sum_finish(s)==c);}Sum odd={0};sum_update(&odd,a+1,1);CHECK(sum_finish(odd)==0xFEFF);printf("Checksum=%04X; every split and odd byte: PASS\n",(unsigned)c);}
