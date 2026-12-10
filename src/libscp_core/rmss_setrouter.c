#include "scp.h"

typedef struct RmssSetPriv {
    char a[0x11c];
    void *router;
    int state;
} RmssSetPriv;

typedef struct RmssSetCh {
    int a[4];
    RmssSetPriv *priv;
} RmssSetCh;

static const char kChannel[] __attribute__((aligned(4))) = "sRmss_ChSetRouter(): invalid parameter \"pChannel\".";
const char rmssFile2[] __asm__("d_00055c2c") __attribute__((aligned(4), visibility("hidden"))) =
    "sss/SW/starrec_rmss/starrec_rmss.c";
static const char kPriv[] __attribute__((aligned(4))) =
    "sRmss_ChSetRouter(): invalid parameter \"pChannel->privateData\".";
static const char kRouter[] __attribute__((aligned(4))) = "sRmss_ChSetRouter(): invalid parameter \"pRouter\".";
static const char kRequest[] __attribute__((aligned(4))) =
    "sRmss_ChSetRouter(): invalid parameter \"pRouter->fpRequestMsgBuffer\".";
static const char kRelease[] __attribute__((aligned(4))) =
    "sRmss_ChSetRouter(): invalid parameter \"pRouter->fpReleaseMsgBuffer\".";
static const char kRoute[] __attribute__((aligned(4))) =
    "sRmss_ChSetRouter(): invalid parameter \"pRouter->fpRouteMsg\".";
static const char kTry[] __attribute__((aligned(4))) =
    "sRmss_ChSetRouter(): invalid parameter \"pRouter->fpTryRouteMsg\".";
static const char kError[] __attribute__((aligned(4))) =
    "sRmss_ChSetRouter(): invalid parameter \"pRouter->fpSendError\".";
static const char kInfo[] __attribute__((aligned(4))) =
    "sRmss_ChSetRouter(): invalid parameter \"pRouter->fpSendInfo\".";
static const char kState[] __attribute__((aligned(4))) =
    "sRmss_ChSetRouter(): invalid channel state: \"CHANNEL_STATE_RUNNING\".";
static const char kSet[] __attribute__((aligned(4))) = "sRmss_ChSetRouter(): GCFRouter handle already set.";

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int sRmssSet_ChSetRouter(RmssSetCh *c, int *r) __asm__("FUN_0003a6d8");

int sRmssSet_ChSetRouter(RmssSetCh *c, int *r)
{
    int ret = 0;
    RmssSetPriv *p;

    if (c == NULL) {
        CDM_ThrowMsg(c, kChannel, rmssFile2, 256, 1, 1);
        ret = 2;
    } else if (c->priv == NULL) {
        CDM_ThrowMsg(c->priv, kPriv, rmssFile2, 262, 1, 1);
        ret = 2;
    } else if (r == NULL) {
        CDM_ThrowMsg(NULL, kRouter, rmssFile2, 268, 1, 1);
        ret = 2;
    } else if (r[0] == 0) {
        CDM_ThrowMsg(NULL, kRequest, rmssFile2, 277, 1, 1);
        ret = 2;
    } else if (r[1] == 0) {
        CDM_ThrowMsg(NULL, kRelease, rmssFile2, 283, 1, 1);
        ret = 2;
    } else if (r[2] == 0) {
        CDM_ThrowMsg(NULL, kRoute, rmssFile2, 289, 1, 1);
        ret = 2;
    } else if (r[3] == 0) {
        CDM_ThrowMsg(NULL, kTry, rmssFile2, 295, 1, 1);
        ret = 2;
    } else if (r[4] == 0) {
        CDM_ThrowMsg(NULL, kError, rmssFile2, 301, 1, 1);
        ret = 2;
    } else if (r[5] == 0) {
        CDM_ThrowMsg(NULL, kInfo, rmssFile2, 307, 1, 1);
        ret = 2;
    } else if ((p = c->priv)->state != 1) {
        CDM_ThrowMsg(NULL, kState, rmssFile2, 323, 1, 1);
        ret = 4;
    } else if (p->router != NULL) {
        CDM_ThrowMsg(NULL, kSet, rmssFile2, 332, 1, 1);
        ret = 4;
    } else {
        p->router = r;
    }
    return ret;
}
