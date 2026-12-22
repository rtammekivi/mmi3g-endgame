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
    uint32_t reserved00;
    uint16_t reserved04;
    uint8_t function;
    volatile uint8_t status;
    uint8_t path;
    uint8_t reserved09;
    uint8_t target;
    uint8_t lun;
    uint32_t flags;
    uint32_t reserved10[2];
    ccb_map_t *map;
    uint32_t reserved1c;
    void *data;
    uint32_t len;
    uint8_t *sense;
    uint16_t reserved2c;
    uint16_t sg_count;
    uint32_t reserved30;
    uint8_t scsi_status;
    uint8_t reserved35[7];
    uint8_t cdb[16];
} ccb_t;

typedef struct {
    uint32_t reserved00;
    uint16_t reserved04;
    uint8_t function;
    volatile uint8_t status;
    uint8_t reserved08[8];
    uint8_t version;
    uint8_t inquiry;
    uint8_t target_mode;
    uint8_t misc;
    uint16_t engines;
    uint8_t vendor_flags[14];
    uint32_t async_flags;
    uint32_t reserved28;
    uint8_t reserved2c;
    uint8_t initiator;
    uint8_t reserved2e[2];
    char vendor[16];
} ccb_path_inq_t;

typedef struct {
    uint32_t reserved00;
    uint16_t reserved04;
    uint8_t function;
    volatile uint8_t status;
    uint32_t reserved08[7];
    uint32_t dcmd;
    int result;
    uint32_t reserved2c;
    void *data;
    uint32_t size;
} ccb_devctl_t;

#endif
