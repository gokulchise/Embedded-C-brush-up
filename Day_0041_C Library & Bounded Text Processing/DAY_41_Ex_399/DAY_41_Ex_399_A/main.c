#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#include <ctype.h>
static bool command(const uint8_t *p,size_t n){if(!p||!n)return false;for(size_t i=0;i<n;++i){uint8_t c=p[i];if(!((c>=0x41U&&c<=0x5AU)||(i>0&&c>=0x30U&&c<=0x39U)|| (i>0&&c==0x5FU)))return false;}return true;}
int main(void){uint8_t good[]={0x54,0x45,0x4D,0x50,0x31};uint8_t bad[]={0x41,0xFF};assert(command(good,sizeof good));assert(!command(bad,sizeof bad));assert(!command(good,0));char raw=(char)0xFF;int classification=isalpha((unsigned char)raw);(void)classification;puts("ASCII TEMP1 accepted; non-ASCII and empty rejected: PASS");}
