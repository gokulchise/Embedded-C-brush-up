/* Exercise 666: Capstone: Streaming nested command validator */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct{char expect[4];size_t depth,len;bool bad;unsigned accepted,rejected;}Parser;
static void feed(Parser*p,const char*data,size_t n){for(size_t i=0;i<n;++i){char c=data[i];if(c=='\n'){if(!p->bad&&p->depth==0&&p->len>0)++p->accepted;else ++p->rejected;p->depth=0;p->len=0;p->bad=false;continue;}if(p->bad)continue;if(p->len==16){p->bad=true;continue;}++p->len;char close=0;switch(c){case '(':close=')';break;case '[':close=']';break;case '{':close='}';break;default:break;}if(close){if(p->depth==4)p->bad=true;else p->expect[p->depth++]=close;}else if(c==')'||c==']'||c=='}'){if(!p->depth||p->expect[p->depth-1]!=c)p->bad=true;else --p->depth;}}}
int main(void){const char text[]="SET(1)\n([)]\nREAD[0]\n(((((\n12345678901234567\nOK\n\n";size_t n=sizeof text-1;for(size_t k=0;k<=n;++k){Parser p={0};feed(&p,text,k);feed(&p,text+k,n-k);assert(p.accepted==3&&p.rejected==4&&p.depth==0&&p.len==0&&!p.bad);}printf("%zu split positions; 3 accepted, 4 rejected: PASS\n",n+1);}
