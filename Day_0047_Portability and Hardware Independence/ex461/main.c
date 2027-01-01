#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
typedef enum{START,STOP,RESET} Command;
static bool encode(Command c,uint8_t *out){if(!out)return false;switch(c){case START:*out=0x10;return true;case STOP:*out=0x2A;return true;case RESET:*out=0x64;return true;default:return false;}}
static bool decode(uint8_t id,Command *out){if(!out)return false;switch(id){case 0x10:*out=START;return true;case 0x2A:*out=STOP;return true;case 0x64:*out=RESET;return true;default:return false;}}
int main(void){unsigned valid=0;for(unsigned i=0;i<256;++i){Command c=STOP;if(decode((uint8_t)i,&c)){uint8_t id;CHECK(encode(c,&id)&&id==i);++valid;}else CHECK(c==STOP);}CHECK(valid==3);printf("Native enum=%zu bytes; valid IDs=10 2A 64 (hex)\n",sizeof(Command));puts("All 256 wire IDs: PASS");}
