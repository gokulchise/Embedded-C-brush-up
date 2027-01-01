#include "module.h"

Result exchange(const Spi *s,uint8_t tx,uint8_t *rx){if(!s->select(s->ctx,true))return SPI_SELECT;uint8_t tmp=0;bool ok=s->transfer(s->ctx,tx,&tmp);if(!s->select(s->ctx,false))return SPI_CLEANUP;if(!ok)return SPI_IO;*rx=tmp;return SPI_OK;}
