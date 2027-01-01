#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
const int expected[3][4]={{READY,-1,-1,-1},{-1,RUN,-1,OFF},{-1,-1,READY,-1}}; for(unsigned i=0;i<3;i++) for(unsigned j=0;j<4;j++){State s=(State)i; int r=expected[i][j]; assert(transition(&s,(Event)j)==(r>=0)); assert(s==(State)(r>=0?r:(int)i));} puts("12 lifecycle transitions: PASS");
return 0;
}
