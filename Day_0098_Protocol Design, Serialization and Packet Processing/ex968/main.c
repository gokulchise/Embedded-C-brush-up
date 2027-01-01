#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void){for(size_t cap=0;cap<=12;++cap)for(size_t pos=0;pos<=12;++pos){uint8_t a[12];memset(a,0xA5,sizeof a);Writer w={a,cap,pos};bool ok=append(&w,0x12,0x3456);assert(ok==(pos<=cap&&cap-pos>=3));assert(w.pos==pos+(ok?3U:0U));for(size_t i=0;i<12;++i){uint8_t want=0xA5;if(ok&&i>=pos&&i<pos+3)want=(uint8_t)(0x12U+0x22U*(unsigned)(i-pos));assert(a[i]==want);}}puts("169 cursor/capacity combinations: PASS");}
