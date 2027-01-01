#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool slack(uint32_t release,uint32_t now,uint16_t deadline,uint16_t work,int64_t *out);
#endif
