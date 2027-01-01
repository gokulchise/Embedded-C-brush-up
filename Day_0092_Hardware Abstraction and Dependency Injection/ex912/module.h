#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef bool (*Select)(void *,bool);
typedef bool (*Transfer)(void *,uint8_t,uint8_t *);
typedef struct { Select select; Transfer transfer; void *ctx; } Spi;
typedef enum { SPI_OK,SPI_SELECT,SPI_IO,SPI_CLEANUP } Result;
Result exchange(const Spi *s,uint8_t tx,uint8_t *rx);
#endif
