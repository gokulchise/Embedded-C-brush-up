#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Rolling integer variance numerator */
typedef struct{int16_t a[4];size_t h,n;int64_t sum,sq;} Window;
static int64_t step(Window *w,int16_t v){if(w->n==4){int64_t old=w->a[w->h];w->sum-=old;w->sq-=old*old;}else ++w->n;w->a[w->h]=v;w->h=(w->h+1)%4;int64_t x=v;w->sum+=x;w->sq+=x*x;return (int64_t)w->n*w->sq-w->sum*w->sum;}

int main(void)
{
Window w={0};int16_t a[256];for(size_t i=0;i<256;i++){a[i]=(int16_t)(i%3==0?INT16_MIN:i%3==1?INT16_MAX:(int)i);size_t l=i<3?0:i-3;int64_t ref=0;for(size_t j=l;j<=i;j++)for(size_t k=j+1;k<=i;k++){int64_t d=(int64_t)a[j]-a[k];ref+=d*d;}assert(step(&w,a[i])==ref);}puts("256 rolling variance numerators: PASS");
return 0;
}
