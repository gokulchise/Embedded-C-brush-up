#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool layout(size_t count,size_t stack,size_t overhead,size_t cap,size_t *out);
#endif
