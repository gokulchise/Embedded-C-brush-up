#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=18};
typedef struct {uint8_t next[26];bool terminal;} Node;
typedef struct {Node a[CAP];size_t n;} Trie;
static bool put(Trie *t,const char *s,size_t len)
{
    if(!s || !len || len>8)return false;
    for(size_t i=0;i<len;++i)if(s[i]<'A'||s[i]>'Z')return false;
    size_t u=0,i=0;
    for(;i<len;++i){uint8_t v=t->a[u].next[(unsigned)(s[i]-'A')];if(!v)break;u=v;}
    if(len-i>CAP-t->n)return false;
    for(;i<len;++i){size_t v=t->n++;t->a[v]=(Node){0};t->a[u].next[(unsigned)(s[i]-'A')]=(uint8_t)v;u=v;}
    t->a[u].terminal=true;return true;
}
static bool get(const Trie *t,const char *s,size_t len)
{
    if(!s || !len || len>8)return false;
    size_t u=0;
    for(size_t i=0;i<len;++i){if(s[i]<'A'||s[i]>'Z')return false;u=t->a[u].next[(unsigned)(s[i]-'A')];if(!u)return false;}
    return t->a[u].terminal;
}
int main(void)
{
    Trie t={.n=1};assert(put(&t,"SET",3));assert(put(&t,"STATUS",6));assert(get(&t,"SET",3));assert(!get(&t,"ST",2));assert(!get(&t,"SETX",4));
    size_t before=t.n;assert(!put(&t,"a",1));assert(t.n==before);
    assert(put(&t,"ABCDEFGH",8));before=t.n;assert(!put(&t,"ZZ",2));assert(t.n==before && !get(&t,"Z",1));
    assert(get(&t,"STATUS",6)&&get(&t,"ABCDEFGH",8));puts("Exact lookup, shared prefixes, invalid/full rollback: PASS");
}
