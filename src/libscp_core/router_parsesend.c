#include "scp.h"

int GCFParse_Parse(void *parser, const char *text, void **result);
int GCFParse_FreeGCFStruct(void *parser, void *msg);
int sGCFRouter_ReadLock(GCFRouterData *r);
int sGCFRouter_ReadUnlock(GCFRouterData *r);
int sGCFRouter_FindChannel(GCFRouterData *r, void *channel, GCFRouterNode **found) __asm__("sGCFRouter_FindChannelPub");
int sRouter_SendMsgBuf(void *o, void *key, char *buf, int timeout) __asm__("FUN_00009478");
int sRouter_ParseSend(GCFRouterIf *router, void *key, char *text, int timeout) __asm__("FUN_0000b080");

int sRouter_ParseSend(GCFRouterIf *router, void *key, char *text, int timeout)
{
    int ret = 0;
    GCFRouterNode *node = NULL;
    void *gcf = NULL;
    GCFRouterData *d;

    if (router == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 2;
    } else if (text == NULL) {
        ret = 2;
    } else if ((d = router->data) == NULL) {
        ret = 2;
    } else {
        if (StarRec_PAL_MutexWait(d->listMutex) != 0) {
            ret = 12;
        } else {
            if (GCFParse_Parse(d->parser, text, &gcf) != 0) {
                ret = 12;
            } else if (GCFParse_FreeGCFStruct(d->parser, gcf) != 0) {
                ret = 12;
            }
            if (StarRec_PAL_MutexSignal(d->listMutex) != 0) {
                ret = 12;
            }
        }
        if (ret == 0) {
            ret = 12;
            if (sGCFRouter_ReadLock(d) == 0) {
                ret = sGCFRouter_FindChannel(d, key, &node);
                if (sGCFRouter_ReadUnlock(d) != 0) {
                    ret = 12;
                }
                if (ret == 0) {
                    ret = sRouter_SendMsgBuf(router, key, text, timeout);
                }
            }
        }
    }
    return ret;
}
