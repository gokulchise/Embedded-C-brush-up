#include "module.h"

void modify(const Reg *r,uint32_t mask,uint32_t value){uint32_t old=r->read(r->ctx);r->write(r->ctx,(old&~mask)|(value&mask));}
