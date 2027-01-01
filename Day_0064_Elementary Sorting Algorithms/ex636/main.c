#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { CAP = 6, MAX_PRIORITY = 2 };
typedef struct { unsigned id, priority; uint16_t mv; } Record;
static bool sort_records(Record *a, size_t n)
{
    if ((!a && n) || n > CAP) return false;
    for (size_t i=0; i<n; ++i) if(a[i].priority>MAX_PRIORITY) return false;
    for (size_t i=1; i<n; ++i) {
        Record x=a[i]; size_t j=i;
        while(j && a[j-1].priority<x.priority) { a[j]=a[j-1]; --j; }
        a[j]=x;
    }
    return true;
}
int main(void)
{
    unsigned cases=0, patterns=1;
    for(size_t n=0; n<=CAP; ++n) {
        for(unsigned p=0; p<patterns; ++p) {
            Record a[CAP]={{0}}, ref[CAP]={{0}}, src[CAP]={{0}};
            unsigned k=p;
            for(size_t i=0; i<n; ++i) { a[i]=(Record){(unsigned)i,k%3U,(uint16_t)(100U+i)}; k/=3U; }
            memcpy(src,a,sizeof a);
            size_t m=0;
            for(unsigned pr=3; pr>0; --pr)
                for(size_t i=0; i<n; ++i) if(src[i].priority==pr-1) ref[m++]=src[i];
            assert(m==n && sort_records(a,n));
            for(size_t i=0;i<n;++i) assert(a[i].id==ref[i].id && a[i].priority==ref[i].priority && a[i].mv==ref[i].mv);
            ++cases;
        }
        patterns*=3U;
    }
    Record invalid[]={{1,1,100},{2,3,200}};
    assert(!sort_records(invalid,2));
    assert(invalid[0].id==1 && invalid[0].priority==1 && invalid[0].mv==100);
    assert(invalid[1].id==2 && invalid[1].priority==3 && invalid[1].mv==200);
    assert(!sort_records(invalid,CAP+1U));
    assert(sort_records(NULL,0)); assert(!sort_records(NULL,1));
    Record demo[]={{10,0,100},{11,2,200},{12,2,300},{13,1,400}};
    assert(sort_records(demo,4));
    printf("Priority order: %u %u %u %u\n",demo[0].id,demo[1].id,demo[2].id,demo[3].id);
    printf("%u priority histories; validation rollback: PASS\n",cases);
}
