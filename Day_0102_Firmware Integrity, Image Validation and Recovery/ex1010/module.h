#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { unsigned family, min_rev, max_rev, min_boot; } ImageInfo;
bool compatible(ImageInfo i,unsigned family,unsigned rev,unsigned boot);
#endif
