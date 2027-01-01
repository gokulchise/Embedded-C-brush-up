#include "module.h"
#include <string.h>

#define MAGIC UINT32_C(0x424f4f54)
void set_request(Request *r){*r=(Request){MAGIC,~MAGIC};}
bool consume(Request *r){bool ok=r->magic==MAGIC && r->inverse==~MAGIC;*r=(Request){0};return ok;}
