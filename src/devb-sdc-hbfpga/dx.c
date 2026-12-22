#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "log.h"
#include "dx.h"

void dx_init(dx_t *dx, volatile uint32_t *fifo, uint32_t fifo_pa, uint32_t chunk)
{
    ASSERT(dx != NULL);
    memset(dx, 0, sizeof(*dx));
    dx->fifo = fifo;
    dx->fifo_pa = fifo_pa;
    dx->chunk = chunk;
}

void dx_fini(dx_t *dx)
{
    ASSERT(dx != NULL);
    free(dx->region);
    dx->region = NULL;
    dx->nregion = 0;
}

void dx_dump(dx_t *dx)
{
    int size = 0;
    unsigned n = dx->nregion;
    unsigned i;

    for (i = 0; i < n; i++)
        size += dx->region[i].len;
    LOG_DEBUG("dx size:%d nregion=%d", size, n);
}

dx_region_t *dx_grow(dx_t *dx)
{
    dx_region_t *region = dx->region;
    unsigned n = dx->maxregion ? 2 * dx->maxregion + 1 : 7;
    region = realloc(region, n * sizeof(*region));
    if (region == NULL)
        return NULL;
    dx->maxregion = n;
    dx->region = region;
    return &region[dx->nregion - 1];
}

int append_pa(dx_t *dx, void *va, uint32_t pa, uint32_t len)
{
    unsigned n = dx->nregion;
    dx_region_t *r = &dx->region[n] - 1;

    if (va != NULL && n != 0 && (char *)r->va + r->len == va && r->pa + r->len == pa) {
        r->len += len;
        return len;
    }
    if (n >= dx->maxregion && (r = dx_grow(dx)) == NULL)
        return -1;
    r++;
    dx->nregion = n + 1;
    r->va = va;
    r->pa = pa;
    r->len = len;
    return len;
}

int dx_from_SG_PA(dx_t *dx, const dx_sg_pa_t *sg, unsigned n)
{
    int total = 0;
    unsigned i;
    int r;

    ASSERT(dx != NULL && sg != NULL);
    dx->nregion = 0;
    for (i = 0; i < n; i++) {
        if ((r = append_pa(dx, NULL, sg[i].pa, sg[i].len)) < 0)
            return r;
        total += r;
    }
    dx->cur = 0;
    return total;
}

int dx_from_PA(dx_t *dx, uint32_t pa, uint32_t len)
{
    dx_sg_pa_t sg;

    sg.pa = pa;
    sg.len = len;
    return dx_from_SG_PA(dx, &sg, 1);
}
