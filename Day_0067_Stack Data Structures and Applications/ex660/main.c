/* Exercise 660: Balanced delimiter validation */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static bool valid(const char *p,size_t n){char stack[8];size_t top=0;for(size_t i=0;i<n;++i){char c=p[i],expect=0;switch(c){case '(':expect=')';break;case '[':expect=']';break;case '{':expect='}';break;default:break;}if(expect){if(top==sizeof stack)return false;stack[top++]=expect;}else if(c==')'||c==']'||c=='}'){if(!top||stack[--top]!=c)return false;}}return top==0;}
int main(void){const char *a[]={"","a[2]+(b)","{[()]}","([)]","(",")","((((((((( )))))))))","123"};const bool ok[]={true,true,true,false,false,false,false,true};for(size_t i=0;i<sizeof a/sizeof a[0];++i)assert(valid(a[i],strlen(a[i]))==ok[i]);puts("8 delimiter cases; mismatch and depth limit: PASS");}
