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

typedef struct { uint8_t p[8]; size_t pi[8],m,j; } Matcher;
static bool init(Matcher *s,const uint8_t *p,size_t m)
{
    if(!p || !m || m>8) return false;
    *s=(Matcher){0}; memcpy(s->p,p,m); s->m=m; prefix(s->p,m,s->pi); return true;
}
static bool feed(Matcher *s,uint8_t b)
{
    while(s->j && b!=s->p[s->j]) s->j=s->pi[s->j-1];
    if(b==s->p[s->j]) ++s->j;
    if(s->j!=s->m) return false;
    s->j=s->pi[s->j-1]; return true;
}
int main(void)
{
    const uint8_t a[]="ABABABA", p[]="ABA";
    for(size_t split=0;split<=7;++split) {
        Matcher s; assert(init(&s,p,3)); unsigned hits=0;
        for(size_t i=0;i<split;++i) if(feed(&s,a[i])) ++hits;
        for(size_t i=split;i<7;++i) if(feed(&s,a[i])) ++hits;
        assert(hits==3);
    }
    puts("8 fragmentation splits; 3 overlapping matches each: PASS");
}
