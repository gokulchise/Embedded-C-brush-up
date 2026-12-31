#ifndef FLASH_H
#define FLASH_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#define BLOCK 32U
#define BLOCKS 4U
#define FLASH_SIZE (BLOCK * BLOCKS)
typedef struct { uint8_t bytes[FLASH_SIZE]; unsigned erases[BLOCKS]; } Flash;
static inline void flash_init(Flash *f)
{
    memset(f->bytes, 0xFF, sizeof f->bytes);
    memset(f->erases, 0, sizeof f->erases);
}
/* Simulated atomic block erase. No actual MCU timing or endurance model. */
static inline bool flash_erase(Flash *f, size_t block)
{
    if (block >= BLOCKS || f->erases[block] == UINT32_MAX) return false;
    memset(f->bytes + block * BLOCK, 0xFF, BLOCK);
    ++f->erases[block];
    return true;
}
/* One-byte programming: only 1->0 transitions allowed. */
static inline bool flash_program(Flash *f, size_t addr, uint8_t value)
{
    if (addr >= FLASH_SIZE || (f->bytes[addr] & value) != value) return false;
    f->bytes[addr] = value;
    return true;
}
#endif
