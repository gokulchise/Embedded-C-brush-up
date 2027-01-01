#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Incremental block histogram */
typedef struct { size_t pos;unsigned hist[4]; } Scan;
static bool step(Scan *s,const uint8_t *a,size_t n,size_t budget){
    while(s->pos<n&&budget){uint8_t x=a[s->pos];if(x>=4)return false;
        ++s->hist[x];++s->pos;--budget;}
    return true;
}

int main(void)
{
uint8_t a[]={0,1,2,3,1,2,1,0};
for(size_t b=1;b<=8;b++){Scan s={0};while(s.pos<8){size_t p=s.pos;assert(step(&s,a,8,b)&&s.pos-p<=b);}assert(s.hist[0]==2&&s.hist[1]==3&&s.hist[2]==2&&s.hist[3]==1);}
Scan s={0};a[3]=4;assert(!step(&s,a,8,8)&&s.pos==3);puts("8 budgets; invalid category stops scan: PASS");
return 0;
}
