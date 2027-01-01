#include "allocator.h"
#define CONT UINT8_MAX
bool Alloc_Valid(const Allocator *a)
{
    if(!a)return false;
    size_t i=0;
    while(i<BLOCKS){size_t n=a->tags[i],s=a->sizes[i];if(!n){if(s)return false;++i;continue;}
        if(n==CONT || n>BLOCKS-i || !s || s>n*BLOCK_SIZE || s<=(n-1U)*BLOCK_SIZE)return false;
        for(size_t j=1;j<n;++j)if(a->tags[i+j]!=CONT || a->sizes[i+j]!=0U)return false;
        i+=n;
    }return true;
}
bool Alloc_Reserve(Allocator *a,size_t bytes,Handle *out)
{
    if(!out||!bytes||bytes>BLOCKS*BLOCK_SIZE||!Alloc_Valid(a))return false;
    size_t n=(bytes-1U)/BLOCK_SIZE+1U;
    for(size_t i=0;i<=BLOCKS-n;++i){size_t j=0;while(j<n && a->tags[i+j]==0)++j;if(j!=n)continue;
        a->tags[i]=(uint8_t)n;a->sizes[i]=bytes;for(j=1;j<n;++j)a->tags[i+j]=CONT;
        *out=(Handle){i*BLOCK_SIZE,bytes};return true;
    }return false;
}
static bool handle_valid(const Allocator *a,Handle h)
{
    if(!Alloc_Valid(a)||!h.size||h.offset>=BLOCKS*BLOCK_SIZE||h.offset%BLOCK_SIZE)return false;
    size_t i=h.offset/BLOCK_SIZE;return a->tags[i]!=0 && a->tags[i]!=CONT && a->sizes[i]==h.size;
}
uint8_t *Alloc_Data(Allocator *a,Handle h){return handle_valid(a,h)?a->data+h.offset:NULL;}
bool Alloc_Release(Allocator *a,Handle h){if(!handle_valid(a,h))return false;size_t i=h.offset/BLOCK_SIZE,n=a->tags[i];for(size_t j=0;j<n;++j){a->tags[i+j]=0;a->sizes[i+j]=0;}return true;}
