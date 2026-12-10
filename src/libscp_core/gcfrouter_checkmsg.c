#include "scp.h"

typedef struct CheckAddr {
    const char *name;
} CheckAddr;

typedef struct CheckMsg {
    int type;
    int a[2];
    CheckAddr *dest;
} CheckMsg;

int GCFParse_ParseHeader(void *parser, const char *text, CheckMsg **result);
int GCFParse_FreeGCFStruct(void *parser, CheckMsg *msg);
int sCfg_Lookup2(void *a, const char *name, int *out) __asm__("FUN_0000c438");

int GCFRouter_CheckGCFMsg(GCFRouterIf *router, const char *text);

int GCFRouter_CheckGCFMsg(GCFRouterIf *router, const char *text)
{
    int ret = 0;
    CheckMsg *hdr = NULL;
    int out = 0;
    GCFRouterData *d;

    if (router == NULL) {
        ret = 2;
    } else if (text == NULL) {
        ret = 2;
    } else if ((d = router->data) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(d->listMutex) != 0) {
        ret = 12;
    } else {
        if (GCFParse_ParseHeader(d->parser, text, &hdr) != 0) {
            ret = 12;
        } else {
            if (hdr->type == 1) {
                ret = sCfg_Lookup2(d->table, hdr->dest->name, &out);
            }
            if (GCFParse_FreeGCFStruct(d->parser, hdr) != 0) {
                ret = 12;
            }
        }
        if (StarRec_PAL_MutexSignal(d->listMutex) != 0) {
            ret = 12;
        }
    }
    return ret;
}
