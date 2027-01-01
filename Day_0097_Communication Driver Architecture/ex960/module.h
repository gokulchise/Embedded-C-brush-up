#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Select)(void *, bool);
typedef bool (*Transfer)(void *, const uint8_t *, size_t);
typedef struct { Select select; Transfer transfer; void *ctx; } Bus;
typedef struct { const uint8_t *data; size_t n; } Segment;
typedef enum { OK, INVALID, SELECT_FAIL, IO_FAIL, CLEANUP_FAIL, IO_AND_CLEANUP } Status;
Status execute(Bus b, const Segment *a, size_t n);

#endif
