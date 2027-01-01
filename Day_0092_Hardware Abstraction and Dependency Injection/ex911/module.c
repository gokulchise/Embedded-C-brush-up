#include "module.h"

Tx send_step(const Uart *u,const uint8_t *a,size_t n,size_t *off){if(!u||!u->write||!off||*off>n||(!a&&n))return TX_ERROR;if(*off==n)return TX_DONE;size_t k=u->write(u->ctx,a+*off,n-*off);if(k>n-*off)return TX_ERROR;*off+=k;return *off==n?TX_DONE:TX_PENDING;}
