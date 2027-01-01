#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {uint8_t *data;size_t cap;size_t offset;} Buffer;
static bool resize(Buffer *b,size_t cap)
{
    if(!b || !cap || b->offset>=cap)return false;
    uint8_t *next=realloc(b->data,cap);
    if(!next)return false;
    b->data=next;b->cap=cap;return true;
}
int main(void){Buffer b={malloc(8),8,3};assert(b.data);memset(b.data,0,b.cap);b.data[b.offset]=42;assert(resize(&b,64));assert(b.data[b.offset]==42);assert(!resize(&b,3) && b.cap==64);printf("Capacity=%zu offset=%zu value=%u; PASS\n",b.cap,b.offset,(unsigned)b.data[b.offset]);free(b.data);}

