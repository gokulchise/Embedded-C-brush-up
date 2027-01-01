#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define CONT UINT8_MAX
static bool valid(const uint8_t tags[8]){if(!tags)return false;size_t i=0;while(i<8){uint8_t n=tags[i];if(n==0){++i;continue;}if(n==CONT||n>8U-i)return false;for(size_t j=1;j<n;++j)if(tags[i+j]!=CONT)return false;i+=n;}return true;}
int main(void){uint8_t tags[8]={3,CONT,CONT,0,2,CONT,0,0};assert(valid(tags));tags[1]=0;assert(!valid(tags));tags[1]=CONT;tags[3]=CONT;assert(!valid(tags));tags[3]=0;tags[4]=7;assert(!valid(tags));tags[4]=2;assert(valid(tags));puts("Missing/orphan continuation and run overflow rejected: PASS");}

