#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static void prefix(const uint8_t *p, size_t m, size_t *pi)
{
    if (!m) return;
    pi[0] = 0;
    for (size_t i = 1; i < m; ++i) {
        size_t j = pi[i - 1];
        while (j && p[i] != p[j]) j = pi[j - 1];
        if (p[i] == p[j]) ++j;
        pi[i] = j;
    }
}

enum {K=3,MAX=5};
static const uint8_t pat[K][MAX]={{'O','K'},{'E','R','R','O','R'},{'R','E','A','D','Y'}};
static const size_t len[K]={2,5,5};
typedef struct{size_t pi[K][MAX],j[K];} Detector;
static void init(Detector *d){*d=(Detector){0};for(size_t k=0;k<K;++k)prefix(pat[k],len[k],d->pi[k]);}
static unsigned feed(Detector *d,uint8_t b)
{
    unsigned mask=0;
    for(size_t k=0;k<K;++k){size_t j=d->j[k];while(j&&b!=pat[k][j])j=d->pi[k][j-1];if(b==pat[k][j])++j;
        if(j==len[k]){mask|=1U<<k;j=d->pi[k][j-1];}d->j[k]=j;}
    return mask;
}
static unsigned oracle(const uint8_t *s,size_t n){unsigned mask=0;for(size_t k=0;k<K;++k)if(n>=len[k]&&!memcmp(s+n-len[k],pat[k],len[k]))mask|=1U<<k;return mask;}
int main(void)
{
    const uint8_t s[]="OK\r\nERROR\r\nREADYOK"; const size_t n=sizeof s-1;size_t checks=0;
    for(size_t cut=0;cut<=n;++cut){Detector d;init(&d);unsigned hits=0;
        for(size_t i=0;i<cut;++i){unsigned m=feed(&d,s[i]);assert(m==oracle(s,i+1));if(m)++hits;++checks;}
        for(size_t i=cut;i<n;++i){unsigned m=feed(&d,s[i]);assert(m==oracle(s,i+1));if(m)++hits;++checks;}assert(hits==4);}
    for(unsigned x=0;x<4096;++x){Detector d;init(&d);uint8_t a[8];for(size_t i=0;i<8;++i){a[i]=(uint8_t)"OKER"[(x>>(2*(i%6)))&3U];assert(feed(&d,a[i])==oracle(a,i+1));++checks;}}
    printf("%zu fragmentation splits; %zu byte-mask comparisons passed.\n",n+1,checks);
}
