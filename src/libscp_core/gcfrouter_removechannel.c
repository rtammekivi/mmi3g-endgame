#include "scp.h"

int sGCFRouter_RemoveChannel(GCFRouterData *r, void *channel) __asm__("sGCFRouter_RemoveChannelPub");
int sGCFRouter_FindChannel(GCFRouterData *r, void *channel, GCFRouterNode **found) __asm__("sGCFRouter_FindChannelPub");
int sGCFRouter_CheckIf(void **fn) __asm__("sGCFRouter_CheckIfPub");
int sNotify_One(void *o, void *node, char *msg) __asm__("FUN_00009310");
int sRouter_AllocBuf(void *o, int size, char **out) __asm__("FUN_000093c0");
int sMemMgr_Release(void *o, char *data) __asm__("FUN_00009288");
int sNcList_Collect(void *table, GCFRouterNode *key, unsigned int *count, char ***out) __asm__("FUN_0000c5e4");
int sRbList_RemoveKey(void *table, GCFRouterNode *key) __asm__("FUN_0000c6ec");
int sPtrArray_Free(void *table, unsigned int *count, char ***array) __asm__("FUN_0000c560");
extern const char *kCtrlUrgs __asm__("d_00059bac") __attribute__((visibility("hidden")));
extern const char *kCtrlUrgsEnd __asm__("d_00059bb0") __attribute__((visibility("hidden")));

int GCFRouter_RemoveChannel(GCFRouterIf *router, void **channel)
{
    int ret = 0;
    GCFRouterNode *node = NULL;
    char **names = NULL;
    char *buf = NULL;
    unsigned int count = 0;
    GCFRouterData *r;
    unsigned int i;
    int len;

    if (router == NULL) {
        ret = 1;
    } else if (channel == NULL) {
        ret = 1;
    } else if (sGCFRouter_CheckIf(channel) != 0) {
        ret = 12;
    } else if ((r = router->data) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_SemaWait(r->sema) != 0) {
        ret = 12;
    } else {
        ret = sGCFRouter_FindChannel(r, channel, &node);
        if (ret == 0) {
            node->b = 1;
            if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
                ret = 12;
            } else {
                if (r->defChannel != NULL) {
                    ret = sNcList_Collect(r->table, node, &count, &names);
                    if (ret == 3) {
                        ret = 0;
                    }
                }
                if (ret == 0) {
                    ret = sRbList_RemoveKey(r->table, node);
                }
                if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                    ret = 12;
                }
            }
        }
        if (StarRec_PAL_SemaSignal(r->sema) != 0) {
            ret = 12;
        }
        if (ret == 0) {
            if (((int (*)(void *))channel[3])(channel) != 0) {
                ret = 12;
            } else if (StarRec_PAL_SemaWait(r->sema) != 0) {
                ret = 12;
            } else {
                ret = sGCFRouter_RemoveChannel(r, channel);
                if (ret == 0 && r->defChannel != NULL && names != NULL) {
                    for (i = 0; (i < count) & (ret == 0); i++) {
                        len = StarRec_PAL_strlen(kCtrlUrgs);
                        len += StarRec_PAL_strlen(names[i]);
                        len += StarRec_PAL_strlen(kCtrlUrgsEnd);
                        ret = sRouter_AllocBuf(router, len + 1, &buf);
                        if (ret == 0) {
                            StarRec_PAL_strcpy(buf, kCtrlUrgs);
                            StarRec_PAL_strcat(buf, names[i]);
                            StarRec_PAL_strcat(buf, kCtrlUrgsEnd);
                            if (r->monitorCb != NULL) {
                                ((void (*)(void *, char *))r->monitorCb)(r->monitorArg, buf);
                            }
                            ret = sNotify_One(router, r->defChannel, buf);
                            if (sMemMgr_Release(router, buf) != 0) {
                                ret = 12;
                            }
                        }
                    }
                }
                if (StarRec_PAL_SemaSignal(r->sema) != 0) {
                    ret = 12;
                }
            }
        }
        if (count != 0) {
            if (sPtrArray_Free(r->table, &count, &names) != 0) {
                ret = 12;
            }
        }
    }
    return ret;
}
