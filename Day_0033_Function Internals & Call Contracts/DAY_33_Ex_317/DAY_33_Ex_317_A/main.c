#include "check.h"
#include <stdint.h>
#include <inttypes.h>
typedef struct {int32_t value;const char *label;} Sample;
static Sample adjust(Sample s)
{
    if(s.value<=INT32_MAX-10) s.value+=10;
    return s;
}
int main(void)
{
    char name[]="TEMP";Sample a={365,name};Sample b=adjust(a);
    CHECK(a.value==365&&b.value==375&&a.label==b.label);
    printf("Original=%" PRId32 " Returned=%" PRId32 "\n",a.value,b.value);
    name[0]='X';CHECK(b.label[0]=='X'&&a.label[0]=='X');
    CHECK(adjust((Sample){INT32_MAX,name}).value==INT32_MAX);
    puts("Value semantics and shared pointer member: PASS");return 0;
}
