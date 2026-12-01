#include <string.h>
#include "hg.h"

int hgErrorInit(HGError *e)
{
    e->code = 0;
    e->msg[0] = 0;
    return 0;
}

int hgErrorSet(HGError *e, int code, const char *msg)
{
    e->code = code;
    strncpy(e->msg, msg, 127);
    return 0;
}

int hgErrorReport(HGError *e, void *ctx)
{
    switch (e->code) {
    case 0:
        return 0;
    case 3:
        hgOutOfMemory(ctx);
        break;
    default:
        hgError(ctx, e->code, e->msg);
        break;
    }
    return 0;
}
