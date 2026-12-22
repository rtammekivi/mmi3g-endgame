#ifndef CCB_H
#define CCB_H

#include <stdint.h>

#define CCB_SG_LIST 0x00000010
#define CCB_DATA_PHYS 0x00200000

typedef struct {
    uint32_t va;
    uint32_t pa;
} ccb_map_entry_t;

typedef struct {
    uint32_t va;
    uint32_t len;
} ccb_sg_t;

typedef struct {
    uint32_t reserved00[3];
    int count;
    ccb_map_entry_t *entry;
} ccb_map_t;

typedef struct {
    uint32_t reserved00[3];
    uint32_t flags;
    uint32_t reserved10[2];
    ccb_map_t *map;
    uint32_t reserved1c;
    void *data;
    uint32_t len;
    uint32_t reserved28;
    uint16_t reserved2c;
    uint16_t sg_count;
} ccb_t;

#endif
