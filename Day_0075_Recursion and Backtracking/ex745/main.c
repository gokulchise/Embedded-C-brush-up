#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned queens(unsigned n,unsigned row,unsigned cols,unsigned d1,unsigned d2){if(row==n)return 1;unsigned total=0;for(unsigned c=0;c<n;++c){unsigned a=1U<<c,b=1U<<(row+c),d=1U<<(row+n-1-c);if(!(cols&a)&&!(d1&b)&&!(d2&d))total+=queens(n,row+1,cols|a,d1|b,d2|d);}return total;}
int main(void){const unsigned e[]={1,0,0,2,10,4,40,92};for(unsigned n=1;n<=8;++n)assert(queens(n,0,0,0,0)==e[n-1]);puts("8 board sizes; 8 queens=92 solutions: PASS");}

