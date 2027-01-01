#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool stack_ok(size_t offset,size_t n,size_t extent,size_t reserved);
#endif
