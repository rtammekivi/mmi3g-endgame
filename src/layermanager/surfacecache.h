#ifndef SURFACECACHE_H
#define SURFACECACHE_H

#include "gf.h"

#define CACHE_ENTRIES 64

typedef enum {
    CACHE_NORMAL = 0,
    CACHE_LIMIT_BY_MEMORY = 1,
    CACHE_LIMIT_BY_ENTRY = 2
} CacheMode;

typedef struct {
    int used;
    int layers;
    gf_surface_t surface;
    int w;
    int h;
    gf_format_t format;
    unsigned flags;
} CacheEntry;

extern gf_context_t gfContext __asm__("d_0805af14");
extern CacheEntry cache[CACHE_ENTRIES] __asm__("d_0805a714");
extern int cachedMemory __asm__("d_0805448c");
extern int usedMemory __asm__("d_08054490");
extern int cacheCount __asm__("d_08054494");
extern int memoryLimit __asm__("d_08054498");
extern CacheMode cacheMode __asm__("d_0805449c");
extern int dumpOnAllocate __asm__("d_080543f8");
extern int alwaysCache __asm__("d_080543fc");

extern char statusBuffer[0x2000] __asm__("d_08058714");

void dumpStatus(char *buffer, int size) __asm__("FUN_0804c810");

void cacheReset(void) __asm__("FUN_0805052c");
int cacheGetUsedMemory(void) __asm__("FUN_08050558");
int cacheGetCachedMemory(void) __asm__("FUN_08050570");
void waitBeforeFree(gf_surface_t surface) __asm__("FUN_08050588");
void cacheFlush(void) __asm__("FUN_08050618");
void cacheInit(CacheMode mode, int limit) __asm__("FUN_08050694");
int cacheCreateSurface(gf_surface_t *surface, gf_dev_t device, gf_layer_t *layer, int layers, int w, int h,
                       gf_format_t format, unsigned flags) __asm__("FUN_080506bc");
int surfaceCreate(gf_surface_t *surface, gf_dev_t device, int w, int h, gf_format_t format,
                  const gf_palette_t *palette, unsigned flags) __asm__("FUN_08050bbc");
int surfaceCreateLayer(gf_surface_t *surface, gf_layer_t *layer, int layers, unsigned hint, int w, int h,
                       gf_format_t format, const gf_palette_t *palette, unsigned flags) __asm__("FUN_08050be4");
void surfaceFree(gf_surface_t surface, int layers, int noCache) __asm__("FUN_08050c04");

#define freeLayerSurface(surface, noCache)                                                          \
    do {                                                                                            \
        if (chip == CHIP_VMWARE || chip == CHIP_ATLAS || chip == CHIP_FPGA || chip == CHIP_FPGA16) \
            surfaceFree(surface, 1, noCache);                                                       \
        else                                                                                        \
            surfaceFree(surface, 1, noCache);                                                       \
    } while (0)

#endif
