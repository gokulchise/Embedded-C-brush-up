#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "protocol.h"
int main(void){uint8_t table[256];for(unsigned i=0;i<256;++i)table[i]=crc_step((uint8_t)i);for(unsigned c=0;c<256;++c)for(unsigned b=0;b<256;++b)CHECK(table[c^b]==crc_step((uint8_t)(c^b)));const uint8_t a[]="123456789";uint8_t c=0;for(size_t i=0;i<9;++i)c=table[c^a[i]];CHECK(c==0xF4&&crc8(a,9)==c);printf("CRC-8=%02X; 65536 transitions: PASS\n",(unsigned)c);}
