#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {unsigned fails,calls;} RetryMock;
static bool retry_read(void *ctx,uint16_t *out){RetryMock *m=ctx;*out=42;return m->calls++>=m->fails;}
int main(void) {
unsigned n=0;for(unsigned f=0;f<6;f++)for(unsigned a=0;a<6;a++){RetryMock m={f,0};uint16_t out=99;bool ok=a>f;assert(read_retry(retry_read,&m,a,&out)==ok);assert(out==(ok?42:99));assert(m.calls==(ok?f+1:a));++n;}
printf("%u failure/attempt combinations: PASS\n",n);
return 0;
}
