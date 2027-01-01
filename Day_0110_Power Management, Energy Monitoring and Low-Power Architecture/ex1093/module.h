#ifndef EX1093_MODULE_H
#define EX1093_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

bool allowed(unsigned required,unsigned idle,unsigned leases,bool pending,bool wake);
#endif
