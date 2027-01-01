#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Capstone: budgeted fair telemetry processor */
enum { C=3, CAP=4 };
typedef struct { uint16_t a[CAP];size_t h,n;uint64_t count,sum; } Channel;
typedef struct { Channel q[C];size_t next; } Service;
static bool submit(Service *s,size_t ch,uint16_t v){
    if(ch>=C||v>4095)return false;
    Channel *q=&s->q[ch];if(q->n==CAP)return false;
    q->a[(q->h+q->n)%CAP]=v;++q->n;return true;
}
static size_t run(Service *s,size_t budget){
    size_t work=0;
    while(work<budget){size_t k=0;
        while(k<C&&!s->q[(s->next+k)%C].n)++k;
        if(k==C)break;
        size_t i=(s->next+k)%C;Channel *q=&s->q[i];
        q->sum+=q->a[q->h];++q->count;q->h=(q->h+1)%CAP;--q->n;
        s->next=(i+1)%C;++work;
    }
    return work;
}

int main(void)
{
unsigned cases=0;
for(size_t a=0;a<=CAP;a++)for(size_t b=0;b<=CAP;b++)for(size_t c=0;c<=CAP;c++)for(size_t budget=1;budget<=6;budget++){
    Service s={0};size_t sizes[C]={a,b,c},pos[C]={0},next=0;uint64_t sums[C]={0};
    for(size_t i=0;i<C;i++)for(size_t j=0;j<sizes[i];j++)assert(submit(&s,i,(uint16_t)(i*100+j+1)));
    while(pos[0]+pos[1]+pos[2]<a+b+c){size_t work=0;
        while(work<budget){size_t k=0;while(k<C&&pos[(next+k)%C]==sizes[(next+k)%C])++k;if(k==C)break;
            size_t i=(next+k)%C;sums[i]+=i*100+pos[i]+1;++pos[i];next=(i+1)%C;++work;}
        assert(run(&s,budget)==work&&s.next==next);
        for(size_t i=0;i<C;i++)assert(s.q[i].count==pos[i]&&s.q[i].sum==sums[i]&&s.q[i].n==sizes[i]-pos[i]);}
    assert(run(&s,budget)==0);++cases;
}
Service s={0};for(size_t j=0;j<CAP;j++)assert(submit(&s,0,1));assert(!submit(&s,0,1)&&!submit(&s,3,1)&&!submit(&s,1,4096));assert(run(&s,0)==0);
printf("%u occupancy/budget configurations; FIFO, fairness and budget: PASS\n",cases);
return 0;
}
