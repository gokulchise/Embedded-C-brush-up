#include "module.h"
#include <string.h>

bool eligible(Verify f,void *ctx,const uint8_t *image,size_t n,const uint8_t *manifest,size_t m)
{
    return f && image && n && manifest && m && f(ctx,image,n,manifest,m);
}
