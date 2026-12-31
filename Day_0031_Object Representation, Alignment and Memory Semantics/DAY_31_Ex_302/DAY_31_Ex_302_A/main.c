#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint8_t id; uint32_t value; } Sample;
static bool equal(const Sample *a,const Sample *b) { return a->id==b->id && a->value==b->value; }
int main(void) {
    Sample a,b; memset(&a,0,sizeof a); memset(&b,0,sizeof b);
    a.id=b.id=2; a.value=b.value=100;
    /* Change only bytes outside member representations, if the ABI has padding. */
    unsigned char *bytes=(unsigned char *)&b;
    for(size_t i=0;i<sizeof b;++i) {
        bool id=i-offsetof(Sample,id)<sizeof b.id;
        bool val=i>=offsetof(Sample,value) && i-offsetof(Sample,value)<sizeof b.value;
        if(!id&&!val) bytes[i]=(unsigned char)(((const unsigned char *)&a)[i]^0xFFU);
    }
    printf("Semantic equality=%s; byte equality=%s\n",equal(&a,&b)?"YES":"NO",memcmp(&a,&b,sizeof a)==0?"YES":"NO");
    assert(equal(&a,&b)); b.value=101; assert(!equal(&a,&b)); puts("Member comparison: PASS");
}
