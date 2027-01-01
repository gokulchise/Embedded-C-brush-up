#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Resumable insertion sorting */
typedef struct { size_t i,j; } Sort;
static bool step(Sort *s,int *a,size_t n){
    if(s->i>=n)return true;
    if(s->j&&a[s->j-1]>a[s->j]){int x=a[s->j];a[s->j]=a[s->j-1];a[s->j-1]=x;--s->j;}
    else{++s->i;s->j=s->i;}
    return s->i>=n;
}

int main(void)
{
for(unsigned code=0;code<729;code++){
    unsigned v=code;int a[6];unsigned hist[3]={0},ref[3]={0};
    for(size_t i=0;i<6;i++){a[i]=(int)(v%3);++ref[v%3];v/=3;}
    Sort s={1,1};size_t calls=1;while(!step(&s,a,6))++calls;assert(calls<=20);
    for(size_t i=0;i<6;i++){if(i)assert(a[i-1]<=a[i]);++hist[(unsigned)a[i]];}
    assert(!memcmp(hist,ref,sizeof hist));}
puts("729 arrays; bounded sort steps: PASS");
return 0;
}
