#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Maximum peripheral matching */
static bool visit(const unsigned a[4],unsigned j,int owner[4],unsigned *seen){for(unsigned c=0;c<4;c++){unsigned b=1U<<c;if(!(a[j]&b)||(*seen&b))continue;*seen|=b;if(owner[c]<0||visit(a,(unsigned)owner[c],owner,seen)){owner[c]=(int)j;return true;}}return false;}
static unsigned match(const unsigned a[4]){int owner[4]={-1,-1,-1,-1};unsigned n=0;for(unsigned j=0;j<4;j++){unsigned seen=0;if(visit(a,j,owner,&seen))++n;}return n;}

int main(void)
{
for(unsigned m=0;m<65536;m++){unsigned a[4];for(unsigned i=0;i<4;i++)a[i]=(m>>(4*i))&15U;unsigned ref=0;for(unsigned p=0;p<625;p++){unsigned x=p,used=0,n=0;bool ok=true;for(unsigned j=0;j<4;j++){unsigned c=x%5;x/=5;if(c==4)continue;unsigned b=1U<<c;if((used&b)||!(a[j]&b)){ok=false;break;}used|=b;++n;}if(ok&&n>ref)ref=n;}assert(match(a)==ref);}puts("65536 compatibility matrices; maximum matching: PASS");
return 0;
}
