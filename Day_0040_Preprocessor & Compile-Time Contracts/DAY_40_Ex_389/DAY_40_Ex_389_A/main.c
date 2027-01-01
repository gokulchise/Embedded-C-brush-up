#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
typedef struct {volatile uint32_t ctrl;
#ifdef BAD_LAYOUT
uint16_t reserved;
#else
uint32_t reserved;
#endif
volatile uint32_t status; volatile uint32_t data;} Regs;
_Static_assert(sizeof(((Regs *)0)->reserved)==4U,"reserved word width");
_Static_assert(offsetof(Regs,ctrl)==0U,"CTRL offset");
_Static_assert(offsetof(Regs,status)==8U,"STATUS offset");
_Static_assert(offsetof(Regs,data)==12U,"DATA offset");
_Static_assert(sizeof(Regs)==16U,"block size");
int main(void){Regs r={0};r.ctrl=1U;assert(r.ctrl==1U);printf("CTRL=%zu STATUS=%zu DATA=%zu SIZE=%zu; PASS\n",offsetof(Regs,ctrl),offsetof(Regs,status),offsetof(Regs,data),sizeof r);}
