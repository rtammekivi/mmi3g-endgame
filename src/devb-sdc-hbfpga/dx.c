#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/mman.h>
#include "cache.h"
#include "ccb.h"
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

static inline int append_va(dx_t *dx, char *va, uint32_t len)
{
    uint32_t left = len;
    off64_t off;
    size_t clen;
    int r;
    while (left != 0) {
        if ((r = mem_offset64(va, NOFD, left, &off, &clen)) < 0) {
            LOG_ERROR("mem_offset (va=%p, len=%d): %s", va, left, strerror(errno));
            return r;
        }
        clen = min(clen, left);
        if ((r = append_pa(dx, va, off, clen)) < 0) {
            LOG_ERROR("append_pa (va=%p, off=%llx, clen=%d): failed", va, off, clen);
            return r;
        }
        va += clen;
        left -= clen;
    }
    return len;
}

int dx_from_SG_VA(dx_t *dx, const dx_sg_t *sg, unsigned n)
{
    int total = 0;
    unsigned i;
    int r;

    ASSERT(dx != NULL && sg != NULL);
    dx->nregion = 0;
    for (i = 0; i < n; i++) {
        if ((r = append_va(dx, sg[i].va, sg[i].len)) < 0)
            return r;
        total += r;
    }
    dx->cur = 0;
    return total;
}

int dx_from_VA(dx_t *dx, void *va, uint32_t len)
{
    dx_sg_t sg;

    sg.va = va;
    sg.len = len;
    return dx_from_SG_VA(dx, &sg, 1);
}

static inline uint32_t ccb_mphys(ccb_t *ccb, uint32_t va, unsigned i)
{
    ccb_map_entry_t *entry;
    off64_t off;
    int n;

    if (ccb->flags & CCB_DATA_PHYS)
        return va;
    if (ccb->map != NULL) {
        entry = ccb->map->entry;
        if (entry[i].va == va)
            return entry[i].pa;
        for (n = ccb->map->count; n != 0; n--, entry++)
            if (entry->va == va)
                return entry->pa;
    }
    return mem_offset64((void *)va, NOFD, 1, &off, NULL) == 0 ? off : 0;
}

static inline int append_ccb_va(dx_t *dx, ccb_t *ccb, uint32_t va, uint32_t len, unsigned i)
{
    uint64_t off = ccb_mphys(ccb, va, i);
    int r;

    if (off == 0) {
        LOG_ERROR("append_ccb_va: drvr_mphys failed");
        return -1;
    }
    LOG_INFO("append_ccb_va: off:%llx", off);
    if ((r = append_pa(dx, (void *)va, off, len)) < 0) {
        LOG_ERROR("append_ccb_va: append_pa failed");
        return r;
    }
    LOG_INFO("append_ccb_va: return %d", len);
    return len;
}

static inline int dx_from_CCB_VA(dx_t *dx, ccb_t *ccb)
{
    int total = 0;
    unsigned i;
    unsigned n = ccb->sg_count;
    ccb_sg_t *sg;
    int r;

    dx->nregion = 0;
    for (i = 0; i < n; i++) {
        sg = (ccb_sg_t *)ccb->data + i;
        if ((r = append_ccb_va(dx, ccb, sg->va, sg->len, i)) < 0) {
            LOG_ERROR("%s: append_ccb_va failed", __FUNCTION__);
            return r;
        }
        total += r;
    }
    dx->cur = 0;
    LOG_INFO("%s: return %d", __FUNCTION__, total);
    return total;
}

int dx_from_CCB(dx_t *dx, ccb_t *ccb)
{
    int r = -1;

    ASSERT(dx != NULL && ccb != NULL);
    if ((ccb->flags & (CCB_DATA_PHYS | CCB_SG_LIST)) == (CCB_DATA_PHYS | CCB_SG_LIST)) {
        LOG_INFO("%s: physical w/  SG list", __FUNCTION__);
        r = dx_from_SG_PA(dx, ccb->data, ccb->sg_count);
    } else if ((ccb->flags & (CCB_DATA_PHYS | CCB_SG_LIST)) == CCB_DATA_PHYS) {
        LOG_INFO("%s: physical w/o SG list", __FUNCTION__);
        r = dx_from_PA(dx, (uint32_t)ccb->data, ccb->len);
    } else if ((ccb->flags & (CCB_DATA_PHYS | CCB_SG_LIST)) == CCB_SG_LIST) {
        LOG_INFO("%s: virtual  w/  SG list", __FUNCTION__);
        r = dx_from_CCB_VA(dx, ccb);
    } else {
        LOG_INFO("%s: virtual  w/o SG list", __FUNCTION__);
        r = dx_from_VA(dx, ccb->data, ccb->len);
    }
    LOG_INFO("%s: dx->nregion:%d", __FUNCTION__, dx->nregion);
    return r;
}

static struct cache_ctrl cache;

void dx_cache_init(void)
{
    if (cache.fd == 0) {
        cache.fd = NOFD;
        cache_init(0, &cache, NULL);
    }
}

void dx_cache_flush(dx_t *dx)
{
    dx_region_t *r, *end;

    ASSERT(dx != NULL);
    r = dx->region;
    end = r + dx->nregion;
    if (r->va == NULL)
        return;
    dx_cache_init();
    for (; r < end; r++)
        cache_flush(&cache, r->va, r->pa, r->len);
}

void dx_cache_invalidate(dx_t *dx)
{
    dx_region_t *r, *end;

    ASSERT(dx != NULL);
    r = dx->region;
    end = r + dx->nregion;
    if (r->va == NULL)
        return;
    dx_cache_init();
    for (; r < end; r++)
        cache_invalidate(&cache, r->va, r->pa, r->len);
}

uint32_t dx_pcidma_reload(dx_t *dx, uint32_t *src, uint32_t *dst)
{
    uint32_t len = 0;
    unsigned cur;
    uint32_t chunk;
    dx_region_t *r;
    ASSERT(dx != NULL && dst != NULL && src != NULL);
    cur = dx->cur;
    chunk = dx->chunk;
    if (dx->nregion > cur) {
        r = &dx->region[cur];
        *dst = dx->fifo_pa;
        *src = r->pa;
        len = r->len;
        if (chunk != 0) {
            if (len > chunk)
                len = chunk;
        }
        r->len -= len;
        r->pa += len;
        if (r->len == 0)
            dx->cur = cur + 1;
    }
    return len;
}

int dx_pio_read(dx_t *dx)
{
    volatile uint32_t *fifo;
    dx_region_t *r, *end;
    uint32_t *p, *pend;

    ASSERT(dx != NULL);
    fifo = dx->fifo;
    r = dx->region;
    end = r + dx->nregion;
    LOG_INFO("dx_pio_read: nregion:%d", dx->nregion);
    for (; r < end; r++) {
        if (r->va != NULL)
            p = r->va;
        else {
            p = mmap(NULL, r->len, PROT_WRITE | PROT_NOCACHE, MAP_PHYS | MAP_SHARED, NOFD, r->pa);
            if (p == MAP_FAILED)
                return -1;
        }
        pend = (uint32_t *)((char *)p + r->len);
        LOG_INFO("dx_pio_read: dst:%p dend:%p len:%d", p, pend, r->len);
        while (p < pend)
            *p++ = *fifo;
        if (r->va == NULL && munmap(p, r->len) != 0)
            return -1;
    }
    return 0;
}

int dx_pio_write(dx_t *dx)
{
    volatile uint32_t *fifo;
    dx_region_t *r, *end;
    uint32_t *p, *pend;

    ASSERT(dx != NULL);
    fifo = dx->fifo;
    r = dx->region;
    end = r + dx->nregion;
    LOG_INFO("dx_pio_write: nregion:%d", dx->nregion);
    for (; r < end; r++) {
        if (r->va != NULL)
            p = r->va;
        else {
            p = mmap(NULL, r->len, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_PHYS | MAP_SHARED, NOFD, r->pa);
            if (p == MAP_FAILED)
                return -1;
        }
        pend = (uint32_t *)((char *)p + r->len);
        LOG_INFO("dx_pio_write: src:%p send:%p len:%d", p, pend, r->len);
        while (p < pend)
            *fifo = *p++;
        if (r->va == NULL && munmap(p, r->len) != 0)
            return -1;
    }
    return 0;
}
