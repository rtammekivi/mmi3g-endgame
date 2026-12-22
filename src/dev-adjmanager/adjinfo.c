#include <stdio.h>
#include <stdlib.h>
#include "adjblock.h"
#include "adjinfo.h"
#include "flash.h"
#include "slogcode.h"

static inline void setAccessMode(unsigned *mode, unsigned value)
{
    if (value > ACCESS_DIRECT)
        *mode = ACCESS_FFS;
    else
        *mode = value;
}

int devAdjGetInfo(adj_info_t *info, int useCache)
{
    unsigned start, length;
    int err;

    if (info == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s input parameter info given as null pointer [%s:%d] ", progname,
              "dev-adjmanager.c", 511);
        return -1;
    }
    if (cacheEnabled == 1 && useCache == 1) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s read adjinfo from cache ", progname);
        info->error = cachedInfo.error;
        info->start = cachedInfo.start;
        info->length = cachedInfo.length;
    } else {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s: read adjinfo from flash ", progname);
        setAccessMode(&accessMode, info->accessMode);
        err = 0;
        start = 0;
        length = 0;
        if (verbose > 0)
            printf("** DevAdj_GetInfo: executing DevAdj_GetInfo\n");
        err = bcGetAdjustInfo(&start, &length);
        info->error = err;
        info->start = start;
        info->length = length;
        if (info->error != 0) {
            if (flashError != 0) {
                info->error = flashError;
                slogf(SLOG_ERROR, TRACE_ERROR, "%s flashio_err in DevAdj_GetInfo [%s:%d] ", progname,
                      "dev-adjmanager.c", 556);
            } else {
                info->error = 2;
                slogf(SLOG_ERROR, TRACE_ERROR, "%s no adjinfo available in DevAdj_GetInfo [%s:%d] ", progname,
                      "dev-adjmanager.c", 562);
            }
            info->start = 0;
            info->length = 0;
            return -1;
        }
    }
    return 0;
}
