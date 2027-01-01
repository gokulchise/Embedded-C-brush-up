#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { NONE,FILL,DRAIN } Output;
Output select_output(bool fill,bool drain,bool inhibited);
#endif
