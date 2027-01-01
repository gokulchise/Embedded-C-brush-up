/* Exercise 661: Checked postfix expression evaluator */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static bool eval(const char *p,int32_t *out){int32_t a[8];size_t n=0;if(!p||!out)return false;for(size_t i=0;p[i];++i){char c=p[i];if(c==' ')continue;if(p[i+1]&&p[i+1]!=' ')return false;if(c>='0'&&c<='9'){if(n==8)return false;a[n++]=(int32_t)(c-'0');continue;}if(n<2)return false;int64_t x=a[n-2],y=a[n-1],z;switch(c){case '+':z=x+y;break;case '-':z=x-y;break;case '*':z=x*y;break;case '/':if(!y)return false;z=x/y;break;default:return false;}if(z<INT32_MIN||z>INT32_MAX)return false;a[n-2]=(int32_t)z;--n;}if(n!=1)return false;*out=a[0];return true;}
int main(void){int32_t v=0;assert(eval("2 3 + 4 *",&v)&&v==20);printf("Result=%ld\n",(long)v);const char *bad[]={"2 0 /","2 +","1 2","12","1 2 ?","","1 1 1 1 1 1 1 1 1","9 9 * 9 * 9 * 9 * 9 * 9 * 9 * 9 * 9 *"};for(size_t i=0;i<sizeof bad/sizeof bad[0];++i)assert(!eval(bad[i],&v)&&v==20);puts("8 invalid expressions; rollback: PASS");}
