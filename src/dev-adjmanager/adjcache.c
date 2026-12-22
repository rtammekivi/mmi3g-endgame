#include <stdio.h>
#include <stdlib.h>
#include "adjblock.h"
#include "adjinfo.h"
#include "flash.h"
#include "slogcode.h"

int adjustCacheRead(int reread)
{
    unsigned start, length;

    if (reread == 1) {
        slogf(SLOG_TRACE, TRACE_DEBUG, "%s new read of adjust cache", progname);
        if (cache == NULL)
            free(cache);
    }
    cachedInfo.start = 0;
    cachedInfo.length = 0;
    cachedInfo.accessMode = accessMode;
    cachedInfo.error = -1;
    slogf(SLOG_TRACE, TRACE_DEBUG, "%s: adjust_cache_mode: 0x%08X, flash_access_mode:0x%08X", progname,
          cacheEnabled, accessMode);
    slogf(SLOG_TRACE, TRACE_DEBUG, "%s: flash_data_width:  0x%02X", progname, dataWidth);
    devAdjGetInfo(&cachedInfo, 0);
    if (cachedInfo.error != 0) {
        if (cachedInfo.error == 2) {
            slogf(SLOG_ERROR, TRACE_ERROR, "%s: no adjdata found to cache [%s:%d] ", progname,
                  "dev-adjmanager.c", 1359);
            return 0;
        }
        slogf(SLOG_ERROR, TRACE_ERROR, "%s: violation with flash acces mode [%s:%d] ", progname,
              "dev-adjmanager.c", 1365);
        return 1;
    }
    slogf(SLOG_TRACE, TRACE_DEBUG, "%s: adjblock found at: 0x%08X, len: 0x%08X, err: 0x%08X", progname,
          cachedInfo.start, cachedInfo.length, cachedInfo.error);
    start = cachedInfo.start - sizeof(adj_header_t);
    length = cachedInfo.length + sizeof(adj_header_t);
    cache = malloc(length);
    if (cache == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s: malloc for adjdata cache failed [%s:%d] ", progname,
              "dev-adjmanager.c", 1381);
        return 1;
    }
    if (flashRawIo(0, FLASH_READ, start, length, cache) != 0) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s: flashrd_err caching adj data [%s:%d] ", progname,
              "dev-adjmanager.c", 1389);
        return 1;
    }
    slogf(SLOG_TRACE, TRACE_DEBUG, "%s: adjust data cached sucessful", progname);
    return 0;
}
