#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t base,size; } Window;
typedef struct { uint32_t addr,count,width; } Desc;
bool valid(Window w, Desc d);

#endif
