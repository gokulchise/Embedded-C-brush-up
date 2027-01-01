#include "module.h"
#include "demo.h"

typedef enum {DATA,OK,ERROR,URC} Kind;
static Kind classify(const char *s){if(!strcmp(s,"OK"))return OK;if(!strcmp(s,"ERROR"))return ERROR;if(!strncmp(s,"+CEREG:",7))return URC;return DATA;}
void run_demo(void){const char *a[]={"OK","ERROR","+CEREG: 1","OKAY","ERRORX","+CEREG","","+CSQ: 10,99"};const Kind ref[]={OK,ERROR,URC,DATA,DATA,DATA,DATA,DATA};for(unsigned i=0;i<8;++i)CHECK(classify(a[i])==ref[i]);puts("8 AT routing cases: PASS");}
