#include "check.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
typedef struct {const uint8_t *data;size_t len;} Span;
static bool subspan(Span s,size_t offset,size_t n,Span *out)
{
    if(!out || (!s.data && s.len) || offset>s.len || n>s.len-offset) return false;
    Span v={s.data ? s.data+offset : NULL,n};*out=v;return true;
}
int main(void)
{
    const uint8_t bytes[]={10,20,30,40,50};Span all={bytes,5},part={NULL,0};
    CHECK(subspan(all,1,3,&part)&&part.data==bytes+1&&part.len==3);
    printf("Subview: %u %u %u\n",(unsigned)part.data[0],(unsigned)part.data[1],(unsigned)part.data[2]);
    CHECK(!subspan(all,1,SIZE_MAX,&part)&&part.data==bytes+1&&part.len==3);
    CHECK(!subspan(all,6,0,&part));CHECK(!subspan(all,0,1,NULL));
    CHECK(subspan(all,5,0,&part)&&part.data==bytes+5&&part.len==0);
    CHECK(subspan((Span){NULL,0},0,0,&part)&&part.data==NULL);
    CHECK(!subspan((Span){NULL,1},0,0,&part));
    puts("Bounds and transactional subviews: PASS");return 0;
}
