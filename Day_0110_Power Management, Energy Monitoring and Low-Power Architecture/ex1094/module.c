#include "module.h"

bool wake_delay(const Timer *a,size_t n,uint32_t now,uint32_t max,uint32_t *out){if(!out||(!a&&n)||n>4||max>INT32_MAX)return false;uint32_t best=max;for(size_t i=0;i<n;++i){if(!a[i].active)continue;if(a[i].duration>INT32_MAX)return false;uint32_t elapsed=now-a[i].start;uint32_t left=elapsed>=a[i].duration?0:a[i].duration-elapsed;if(left<best)best=left;}*out=best;return true;}
