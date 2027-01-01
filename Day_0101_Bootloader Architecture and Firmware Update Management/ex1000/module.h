#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef enum { ADMIT, WRONG_BOARD, ROLLBACK, NOT_UPGRADE } Decision;
Decision admit(unsigned board, uint32_t version, uint32_t current, uint32_t floor);
#endif
