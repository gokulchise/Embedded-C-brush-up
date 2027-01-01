#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "protocol.h"
typedef struct {uint32_t seq;int32_t a,b;} Frame;
static bool decode(const uint8_t *p,size_t n,Frame *out){if(!p||!out||n<6||p[0]!=1||crc8(p,n-1)!=p[n-1])return false;Frame f;size_t used;if(!leb(p+1,n-2,&f.seq,&used)||used!=n-5||!unpack12(p+1+used,3,&f.a,&f.b))return false;*out=f;return true;}
int main(void){uint8_t a[]={1,0xAC,2,0,0,0,0};CHECK(pack12(-365,1250,a+3));a[6]=crc8(a,6);Frame f={0};CHECK(decode(a,sizeof a,&f)&&f.seq==300&&f.a==-365&&f.b==1250);for(size_t i=0;i<sizeof a;++i){CHECK(!decode(a,i,&f)&&f.seq==300);}for(size_t i=0;i<sizeof a;++i)for(unsigned b=0;b<8;++b){a[i]^=(uint8_t)(1U<<b);CHECK(!decode(a,sizeof a,&f)&&f.seq==300&&f.a==-365&&f.b==1250);a[i]^=(uint8_t)(1U<<b);}uint8_t noncanonical[]={1,0x80,0,0,0,0,0};noncanonical[6]=crc8(noncanonical,6);CHECK(!decode(noncanonical,7,&f));for(size_t i=0;i<sizeof a;++i)printf("%02X%s",(unsigned)a[i],i+1==sizeof a?"\n":" ");printf("Sequence=%" PRIu32 " samples=%" PRId32 ",%" PRId32 "; 56 bit flips and truncations: PASS\n",f.seq,f.a,f.b);}
