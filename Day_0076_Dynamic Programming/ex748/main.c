#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static uint64_t ways(unsigned n){uint64_t a=1,b=1;for(unsigned i=2;i<=n;++i){uint64_t c=a+b;a=b;b=c;}return b;}
int main(void){uint64_t dp[41]={1,1};for(unsigned i=2;i<=40;++i)dp[i]=dp[i-1]+dp[i-2];for(unsigned i=0;i<=40;++i)assert(ways(i)==dp[i]);printf("Ways(10)=%llu; 41 cases: PASS\n",(unsigned long long)ways(10));}

