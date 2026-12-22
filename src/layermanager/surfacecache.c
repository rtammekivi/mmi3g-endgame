#include "surfacecache.h"
#include "hblog.h"
#include <stdlib.h>
#include <string.h>

void cacheReset(void)
{
    memset(cache, 0, sizeof(cache));
    cacheCount = 0;
}

int cacheGetUsedMemory(void)
{
    return usedMemory;
}

int cacheGetCachedMemory(void)
{
    return cachedMemory;
}

void waitBeforeFree(gf_surface_t surface)
{
    if (surface != NULL)
    {
        gf_context_set_surface(gfContext, surface);
        if (gf_draw_begin(gfContext) != GF_ERR_OK)
        {
            hb_error("waitBeforeFree: gf_draw_begin() failed");
            gf_context_unset_surface(gfContext);
            return;
        }
        gf_draw_finish(gfContext);
        gf_draw_end(gfContext);
        gf_context_unset_surface(gfContext);
    }
    else
    {
        gf_context_unset_surface(gfContext);
    }
}

void cacheFlush(void)
{
    int i = 0;
    gf_surface_info_t info;

    for (i = 0; i < CACHE_ENTRIES; i++)
    {
        if (cache[i].used != 0)
        {
            gf_surface_get_info(cache[i].surface, &info);
            usedMemory -= info.h * info.stride;
            cachedMemory -= info.h * info.stride;
            waitBeforeFree(cache[i].surface);
            gf_surface_free(cache[i].surface);
        }
    }
    cacheReset();
}

void cacheInit(CacheMode mode, int limit)
{
    cacheMode = mode;
    if (limit >= 0)
        memoryLimit = limit;
    cacheFlush();
}

int cacheCreateSurface(gf_surface_t *surface, gf_dev_t device, gf_layer_t *layer, int layers, int w, int h,
                       gf_format_t format, unsigned flags)
{
    gf_surface_info_t info;
    int result = 0;
    int i;

    switch (cacheMode)
    {
    case CACHE_NORMAL:
        if (layers != 0)
            result = gf_surface_create_layer(surface, layer, layers, 0, w, h, format, NULL, flags);
        else
            result = gf_surface_create(surface, device, w, h, format, NULL, flags);
        if (result == GF_ERR_OK)
        {
            gf_surface_get_info(*surface, &info);
            usedMemory += info.h * info.stride;
        }
        break;
    case CACHE_LIMIT_BY_MEMORY:
    {
        int size;
        int found = -1;

        for (i = 0; i < CACHE_ENTRIES; i++)
        {
            if ((cache[i].used != 0) && (cache[i].layers == layers) && (cache[i].w == w) && (cache[i].h == h) &&
                ((cache[i].format | 0x300) == (format | 0x300)) && ((cache[i].flags & flags) != 0))
            {
                found = i;
                break;
            }
        }

        if (found != -1)
        {
            cacheCount--;
            *surface = cache[found].surface;
            gf_surface_get_info(*surface, &info);
            cachedMemory -= info.h * info.stride;
            memset(&cache[found], 0, sizeof(cache[found]));
            result = GF_ERR_OK;
            break;
        }

        size = w * h;
        switch (format)
        {
        case GF_FORMAT_BGRA8888:
            size *= 4;
            break;
        case GF_FORMAT_PACK_RGB565:
        case GF_FORMAT_PACK_ARGB1555:
            size *= 2;
            break;
        case GF_FORMAT_BYTE:
            break;
        default:
            return 7;
        }

        result = 1;
        if (usedMemory + size <= memoryLimit)
        {
            if (layers != 0)
                result = gf_surface_create_layer(surface, layer, layers, 0, w, h, format, NULL, flags);
            else
                result = gf_surface_create(surface, device, w, h, format, NULL, flags);
            if (result == GF_ERR_OK)
            {
                gf_surface_get_info(*surface, &info);
                usedMemory += info.h * info.stride;
            }
        }

        if (result != GF_ERR_OK)
        {
            cacheFlush();
            result = 1;
            if (size <= memoryLimit)
            {
                if (layers != 0)
                    result = gf_surface_create_layer(surface, layer, layers, 0, w, h, format, NULL, flags);
                else
                    result = gf_surface_create(surface, device, w, h, format, NULL, flags);
                if (result == GF_ERR_OK)
                {
                    gf_surface_get_info(*surface, &info);
                    usedMemory += info.h * info.stride;
                }
            }
        }
        break;
    }
    case CACHE_LIMIT_BY_ENTRY:
    {
        int found = -1;

        for (i = 0; i < CACHE_ENTRIES; i++)
        {
            if ((cache[i].used != 0) && (cache[i].layers == layers) && (cache[i].w == w) && (cache[i].h == h) &&
                ((cache[i].format | 0x300) == (format | 0x300)) && ((cache[i].flags & flags) != 0))
            {
                found = i;
                break;
            }
        }

        if (found != -1)
        {
            cacheCount--;
            *surface = cache[found].surface;
            gf_surface_get_info(*surface, &info);
            cachedMemory -= info.h * info.stride;
            memset(&cache[found], 0, sizeof(cache[found]));
            result = GF_ERR_OK;
            break;
        }

        if (layers != 0)
            result = gf_surface_create_layer(surface, layer, layers, 0, w, h, format, NULL, flags);
        else
            result = gf_surface_create(surface, device, w, h, format, NULL, flags);
        if (result == GF_ERR_OK)
        {
            gf_surface_get_info(*surface, &info);
            usedMemory += info.h * info.stride;
            break;
        }

        if (dumpOnAllocate & 1)
        {
            
            hb_info("Try to allocate => width: %d | height: %d ", w, h);
            hb_info("CACHE Entries");
            for (i = 0; i < CACHE_ENTRIES; i++)
            {
                if (cache[i].used != 0)
                {
                    *surface = cache[i].surface;
                    gf_surface_get_info(*surface, &info);
                    hb_info("    i: %d | SID: %d | layers: %d, width: %d, height: %d", i, info.sid, cache[i].layers,
                            cache[i].w, cache[i].h);
                }
            }
            hb_info("LMGR status");
            dumpStatus(statusBuffer, sizeof(statusBuffer));
            hb_info("%s", statusBuffer);
        }

        cacheFlush();
        if (layers != 0)
            result = gf_surface_create_layer(surface, layer, layers, 0, w, h, format, NULL, flags);
        else
            result = gf_surface_create(surface, device, w, h, format, NULL, flags);
        if (result == GF_ERR_OK)
        {
            gf_surface_get_info(*surface, &info);
            usedMemory += info.h * info.stride;
        }
        break;
    }
    }

    return result;
}

int surfaceCreate(gf_surface_t *surface, gf_dev_t device, int w, int h, gf_format_t format,
                  const gf_palette_t *palette, unsigned flags)
{
    return cacheCreateSurface(surface, device, NULL, 0, w, h, format, flags);
}

int surfaceCreateLayer(gf_surface_t *surface, gf_layer_t *layer, int layers, unsigned hint, int w, int h,
                       gf_format_t format, const gf_palette_t *palette, unsigned flags)
{
    return cacheCreateSurface(surface, NULL, layer, layers, w, h, format, flags);
}

void surfaceFree(gf_surface_t surface, int layers, int noCache)
{
    gf_surface_info_t info;

    if (surface == NULL)
        return;

    if (alwaysCache == 1)
        noCache = 0;

    waitBeforeFree(surface);
    gf_surface_get_info(surface, &info);

    switch (cacheMode)
    {
    case CACHE_NORMAL:
        usedMemory -= info.h * info.stride;
        gf_surface_free(surface);
        break;
    case CACHE_LIMIT_BY_MEMORY:
        if ((cacheCount < CACHE_ENTRIES) && (noCache == 0))
        {
            int i;

            cacheCount++;
            for (i = 0; i < CACHE_ENTRIES; i++)
            {
                if (cache[i].used == 0)
                {
                    cache[i].used = 1;
                    cache[i].layers = layers;
                    cache[i].surface = surface;
                    cache[i].w = info.w;
                    cache[i].h = info.h;
                    cache[i].format = info.format;
                    cache[i].flags = info.flags;
                    cachedMemory += info.h * info.stride;
                    break;
                }
            }
        }
        else
        {
            usedMemory -= info.h * info.stride;
            gf_surface_free(surface);
        }
        break;
    case CACHE_LIMIT_BY_ENTRY:
        if ((cacheCount < CACHE_ENTRIES) && (noCache == 0))
        {
            int i;

            cacheCount++;
            for (i = 0; i < CACHE_ENTRIES; i++)
            {
                if (cache[i].used == 0)
                {
                    cache[i].used = 1;
                    cache[i].layers = layers;
                    cache[i].surface = surface;
                    cache[i].w = info.w;
                    cache[i].h = info.h;
                    cache[i].format = info.format;
                    cache[i].flags = info.flags;
                    cachedMemory += info.h * info.stride;
                    break;
                }
            }
        }
        else
        {
            usedMemory -= info.h * info.stride;
            gf_surface_free(surface);
        }
        break;
    }
}
