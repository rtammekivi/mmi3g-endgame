#ifndef UNALIGNED_H
#define UNALIGNED_H

#include <inttypes.h>

typedef struct {
    uint32_t v;
} __attribute__((packed)) un32_t;

#define unaligned_ret32(p) (((const un32_t *)(p))->v)

#endif
