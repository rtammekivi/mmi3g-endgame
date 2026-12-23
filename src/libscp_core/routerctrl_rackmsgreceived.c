#include "scp.h"

typedef struct RaChan {
    unsigned int pending;
    int a4;
    int a8;
    struct RaChan *next;
} RaChan;

typedef struct RaRouter {
    int a0[7];
    const char *name;
    int a32;
    RaChan *first;
    RaChan *source;
    int a44[4];
    void (*monitor)(void *arg, char *msg);
    void *monitorArg;
} RaRouter;

typedef struct RaOwner {
    int a0[6];
    RaRouter *router;
} RaOwner;

extern const char *kCtrlRack __asm__("d_00059b9c") __attribute__((visibility("hidden")));
extern const char *kCtrlEnd __asm__("d_00059ba0") __attribute__((visibility("hidden")));

int sRouter_SendCallback(RaOwner *o, const char *text, char *msg, int c) __asm__("FUN_0000982c");
int sRouter_AllocBuf(RaOwner *o, int size, char **out) __asm__("FUN_000093c0");
int sMemMgr_Release(RaOwner *o, char *data) __asm__("FUN_00009288");
int sNotify_One(RaOwner *o, RaChan *node, char *msg) __asm__("FUN_00009310");
int sGCFRouterCtrl_CtrlRackMsgReceived(RaOwner *o, RaChan *chan, char *msg, void *res) __asm__("FUN_000098d4");

int sGCFRouterCtrl_CtrlRackMsgReceived(RaOwner *o, RaChan *chan, char *msg, void *res)
{
    int ret = 0;
    char *buf = NULL;
    int all = 1;
    RaRouter *r;
    RaChan *n;
    int len;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlRackMsgReceived(): invalid parameter 'pGcfMsg'.", NULL, 0);
        ret = 2;
    } else if (res == NULL) {
        sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlRackMsgReceived(): invalid parameter 'pParserResult'.", msg,
                             0);
        ret = 2;
    } else {
        r = o->router;
        if (r == NULL) {
            sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlRackMsgReceived(): invalid parameter 'pRouterData'.",
                                 msg, 0);
            ret = 2;
        } else if (chan == r->source) {
            sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlRackMsgReceived(): source channel is default channel.",
                                 msg, 0);
            ret = 12;
        } else if (chan->pending != 0) {
            sRouter_SendCallback(o, "INFO CTRL RSET message confirmed.", msg, 1);
            for (n = r->first; n != NULL; n = n->next) {
                if (n != r->source && n != chan) {
                    if (n->pending >= chan->pending) {
                        all = 0;
                    }
                }
            }
            chan->pending--;
            if (all == 1) {
                len = StarRec_PAL_strlen(kCtrlRack);
                len += StarRec_PAL_strlen(r->name);
                len += StarRec_PAL_strlen(kCtrlEnd);
                ret = sRouter_AllocBuf(o, len, &buf);
                if (ret != 0) {
                    sRouter_SendCallback(
                        o, "ERROR sGCFRouterCtrl_CtrlRackMsgReceived(): sGCFRouter_RequestMsgBuffer() failed.", msg, 0);
                } else {
                    StarRec_PAL_strcpy(buf, kCtrlRack);
                    StarRec_PAL_strcat(buf, r->name);
                    StarRec_PAL_strcat(buf, kCtrlEnd);
                    if (r->monitor != NULL) {
                        r->monitor(r->monitorArg, buf);
                    }
                    if (r->source != NULL) {
                        sNotify_One(o, r->source, buf);
                    }
                    ret = sMemMgr_Release(o, buf);
                    if (ret != 0) {
                        sRouter_SendCallback(
                            o, "ERROR sGCFRouterCtrl_CtrlRsetMsgReceived(): sGCFRouter_ReleaseMsgBuffer() failed.", msg,
                            0);
                    }
                }
            }
        } else {
            sRouter_SendCallback(o, "ERROR CTRL RACK received without running RSET", msg, 0);
        }
        if ((ret == 0) & (r != NULL)) {
            if (r->monitor != NULL) {
                r->monitor(r->monitorArg, msg);
            }
        }
    }
    return ret;
}
