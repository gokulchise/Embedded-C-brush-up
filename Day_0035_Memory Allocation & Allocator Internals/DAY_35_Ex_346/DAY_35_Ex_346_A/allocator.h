#ifndef ALLOCATOR_H
#define ALLOCATOR_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define BLOCKS 16U
#define BLOCK_SIZE 8U
/* Byte storage, not a general typed-object allocator. */
typedef struct {uint8_t data[BLOCKS*BLOCK_SIZE];uint8_t tags[BLOCKS];size_t sizes[BLOCKS];} Allocator;
typedef struct {size_t offset,size;} Handle;
bool Alloc_Valid(const Allocator *a);
bool Alloc_Reserve(Allocator *a,size_t bytes,Handle *out);
bool Alloc_Release(Allocator *a,Handle h);
uint8_t *Alloc_Data(Allocator *a,Handle h);
#endif
