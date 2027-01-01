#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
typedef void *(*Alloc)(size_t);
static bool replace(uint16_t **owner,size_t *length,const uint16_t *src,size_t n,Alloc alloc)
{
    if(!owner || !length || !alloc || (!src && n) || n>SIZE_MAX/sizeof(uint16_t)) return false;
    if(n==0U){free(*owner);*owner=NULL;*length=0;return true;}
    uint16_t *p=alloc(n*sizeof *p);if(!p) return false;
    memcpy(p,src,n*sizeof *p);free(*owner);*owner=p;*length=n;return true;
}
static void *fail_alloc(size_t n){(void)n;return NULL;}
int main(void)
{
    uint16_t *a=NULL;size_t n=0;const uint16_t src[]={10,20,30};
    CHECK(replace(&a,&n,src,3,malloc)&&n==3&&a[2]==30);
    uint16_t *old=a;CHECK(!replace(&a,&n,src,3,fail_alloc)&&a==old&&n==3);
    CHECK(!replace(&a,&n,src,SIZE_MAX,malloc)&&a==old);
    CHECK(replace(&a,&n,a+1,2,malloc)&&n==2&&a[0]==20&&a[1]==30);
    printf("Replacement: %u %u\n",(unsigned)a[0],(unsigned)a[1]);
    CHECK(replace(&a,&n,NULL,0,malloc)&&a==NULL&&n==0);
    puts("Ownership, aliasing and failure: PASS");return 0;
}
