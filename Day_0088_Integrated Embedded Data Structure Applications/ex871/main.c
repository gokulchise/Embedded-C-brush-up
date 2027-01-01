#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Priority alarm selection */
static unsigned select_alarm(unsigned active,const unsigned severity[8]){unsigned best=8;for(unsigned i=0;i<8;i++)if((active&(1U<<i))&&(best==8||severity[i]>severity[best]))best=i;return best;}

int main(void)
{
unsigned s[]={1,3,2,3,0,2,1,3};for(unsigned m=0;m<256;m++){unsigned b=8;for(int p=3;p>=0&&b==8;p--)for(unsigned i=0;i<8;i++)if((m&(1U<<i))&&s[i]==(unsigned)p){b=i;break;}assert(select_alarm(m,s)==b);}puts("256 active alarm masks: PASS");
return 0;
}
