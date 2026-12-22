#ifndef DEVICE_H
#define DEVICE_H

#include <stdint.h>
#include <sys/iofunc.h>
#include <hw/pci.h>

typedef struct area {
    uint32_t base;
    uint32_t size;
    uintptr_t vaddr;
    struct area *next;
} area_t;

typedef struct cpu_area {
    uint32_t base;
    uint32_t size;
    uintptr_t vaddr;
    struct cpu_area *next;
} cpu_area_t;

typedef enum { DEV_PCI, DEV_CPU } dev_type_t;
typedef enum { ACCESS_RMW = 1, ACCESS_WO, ACCESS_WOC, ACCESS_RO } access_t;
typedef enum { INIT_NO = 1, INIT_YES, INIT_POWERON } init_t;
typedef enum { NEGATE_NO = 1, NEGATE_YES } negate_t;
typedef enum { VISIBLE_NO = 1, VISIBLE_YES } visible_t;
typedef enum { WIDTH_8 = 1, WIDTH_16 = 2, WIDTH_32 = 4 } width_t;

typedef enum { SECTION_NONE, SECTION_VALID, SECTION_DONE } section_state_t;

typedef struct device {
    int index;
    const char *name;
    iofunc_attr_t *attr;
    uint32_t offset;
    uintptr_t reg;
    dev_type_t type;
    cpu_area_t *cpu;
    area_t *pci;
    uint32_t value;
    uint16_t bits;
    uint16_t shift;
    access_t access;
    init_t init;
    negate_t negate;
    visible_t visible;
    width_t width;
    int own_shadow;
    uint32_t *shadow;
    int (*devctl)();
    struct device *next;
} device_t;

typedef struct {
    iofunc_attr_t attr;
    device_t *dev;
} device_attr_t;

uint32_t device_get(device_t *dev, int *len, int shadow);
uint32_t device_set(device_t *dev, uint32_t value, int *len, int shadow);
void device_preset(device_t *dev);
int fpga_attach(void **handle, uint16_t vendor, uint16_t device, area_t *area);
uintptr_t cpu_map(uint32_t base, uint32_t size);
int parse_options(int argc, char *argv[], area_t *areas);
int add_area(area_t *area, uint32_t base, uint32_t size);
int register_dma_channels(int opcode, unsigned flags, int vendor, int device, uint32_t offset);
uint32_t *find_shadow(device_t *dev, uint32_t offset);
device_t *parse_line(void **handle, char *text, int *state, area_t *areas, int line, int *errors);
int read_config(void **handle, int fd, device_t **devices, int *num, area_t *areas);
int status_devctl(device_t *dev, int op, uint32_t value, size_t *len, char *buffer, uint32_t offset);
void status_device_add(device_t **devices, int *num);

extern device_t *devices;
extern device_t **device_list;
extern area_t *areas;
extern cpu_area_t *cpu_areas;
extern int num_devices;
extern int status_len;
extern int status_size;

#endif
