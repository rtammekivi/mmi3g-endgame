#ifndef DX_H
#define DX_H

#include <stdint.h>
#include "ccb.h"

typedef struct {
    uint32_t len;
    void *va;
    uint32_t pa;
} dx_region_t;

typedef struct {
    void *va;
    uint32_t len;
} dx_sg_t;

typedef struct {
    uint32_t pa;
    uint32_t len;
} dx_sg_pa_t;

typedef struct {
    int flags;
    volatile uint32_t *fifo;
    uint32_t fifo_pa;
    dx_region_t *region;
    unsigned nregion;
    unsigned maxregion;
    volatile unsigned cur;
    int dma;
    uint32_t chunk;
} dx_t;

void dx_init(dx_t *dx, volatile uint32_t *fifo, uint32_t fifo_pa, uint32_t chunk);
void dx_fini(dx_t *dx);
void dx_dump(dx_t *dx);
int dx_from_SG_PA(dx_t *dx, const dx_sg_pa_t *sg, unsigned n);
int dx_from_PA(dx_t *dx, uint32_t pa, uint32_t len);
int dx_from_SG_VA(dx_t *dx, const dx_sg_t *sg, unsigned n);
int dx_from_VA(dx_t *dx, void *va, uint32_t len);
int dx_from_CCB(dx_t *dx, ccb_t *ccb);
void dx_cache_init(void);
void dx_cache_flush(dx_t *dx);
void dx_cache_invalidate(dx_t *dx);
uint32_t dx_pcidma_reload(dx_t *dx, uint32_t *src, uint32_t *dst);

int dx_pio_read(dx_t *dx);
int dx_pio_write(dx_t *dx);

#endif
