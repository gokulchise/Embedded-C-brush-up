#include "module.h"

bool bind(Dispatcher *d,Callback fn,void *ctx){if(!d||d->busy)return false; d->fn=fn;d->ctx=ctx;return true;}
bool emit(Dispatcher *d,unsigned v){if(!d||d->busy||!d->fn)return false;d->busy=true;d->fn(d->ctx,v);d->busy=false;return true;}
