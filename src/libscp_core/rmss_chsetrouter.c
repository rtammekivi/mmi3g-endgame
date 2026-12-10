#include "scp.h"

typedef struct RmssSubState {
    int a[2];
    void *router;
    int state;
} RmssSubState;

typedef struct RmssSubPriv {
    int a[11];
    RmssSubState *sub;
} RmssSubPriv;

typedef struct RmssSubCh {
    int a[4];
    RmssSubPriv *priv;
} RmssSubCh;

static const char kChannel[] __attribute__((aligned(4))) = "sRmssSub_ChSetRouter(): invalid parameter \"pChannel\".";
const char rmssFile[] __asm__("d_000572c0") __attribute__((aligned(4), visibility("hidden"))) =
    "sss/SW/starrec_rmss/starrec_rmss_sub.c";
static const char kPriv[] __attribute__((aligned(4))) =
    "sRmssSub_ChSetRouter(): invalid parameter \"pChannel->privateData\".";
static const char kRouter[] __attribute__((aligned(4))) = "sRmssSub_ChSetRouter(): invalid parameter \"pRouter\".";
static const char kRequest[] __attribute__((aligned(4))) =
    "sRmssSub_ChSetRouter(): invalid parameter \"pRouter->fpRequestMsgBuffer\".";
static const char kRelease[] __attribute__((aligned(4))) =
    "sRmssSub_ChSetRouter(): invalid parameter \"pRouter->fpReleaseMsgBuffer\".";
static const char kRoute[] __attribute__((aligned(4))) =
    "sRmssSub_ChSetRouter(): invalid parameter \"pRouter->fpRouteMsg\".";
static const char kTry[] __attribute__((aligned(4))) =
    "sRmssSub_ChSetRouter(): invalid parameter \"pRouter->fpTryRouteMsg\".";
static const char kError[] __attribute__((aligned(4))) =
    "sRmssSub_ChSetRouter(): invalid parameter \"pRouter->fpSendError\".";
static const char kInfo[] __attribute__((aligned(4))) =
    "sRmssSub_ChSetRouter(): invalid parameter \"pRouter->fpSendInfo\".";
static const char kState[] __attribute__((aligned(4))) =
    "sRmssSub_ChSetRouter(): invalid channel state: \"CHANNEL_STATE_RUNNING\".";
static const char kSet[] __attribute__((aligned(4))) = "sRmssSub_ChSetRouter(): GCFRouter handle already set.";

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int sRmssSub_ChSetRouter(RmssSubCh *c, int *r) __asm__("FUN_0003c400");

int sRmssSub_ChSetRouter(RmssSubCh *c, int *r)
{
    int ret = 0;
    RmssSubState *sub;

    if (c == NULL) {
        CDM_ThrowMsg(c, kChannel, rmssFile, 195, 1, 1);
        ret = 2;
    } else if (c->priv == NULL) {
        CDM_ThrowMsg(c->priv, kPriv, rmssFile, 201, 1, 1);
        ret = 2;
    } else if (r == NULL) {
        CDM_ThrowMsg(NULL, kRouter, rmssFile, 207, 1, 1);
        ret = 2;
    } else if (r[0] == 0) {
        CDM_ThrowMsg(NULL, kRequest, rmssFile, 216, 1, 1);
        ret = 2;
    } else if (r[1] == 0) {
        CDM_ThrowMsg(NULL, kRelease, rmssFile, 222, 1, 1);
        ret = 2;
    } else if (r[2] == 0) {
        CDM_ThrowMsg(NULL, kRoute, rmssFile, 228, 1, 1);
        ret = 2;
    } else if (r[3] == 0) {
        CDM_ThrowMsg(NULL, kTry, rmssFile, 234, 1, 1);
        ret = 2;
    } else if (r[4] == 0) {
        CDM_ThrowMsg(NULL, kError, rmssFile, 240, 1, 1);
        ret = 2;
    } else if (r[5] == 0) {
        CDM_ThrowMsg(NULL, kInfo, rmssFile, 246, 1, 1);
        ret = 2;
    } else if ((sub = c->priv->sub)->state != 1) {
        CDM_ThrowMsg(NULL, kState, rmssFile, 263, 1, 1);
        ret = 4;
    } else if (sub->router != NULL) {
        CDM_ThrowMsg(NULL, kSet, rmssFile, 272, 1, 1);
        ret = 4;
    } else {
        sub->router = r;
    }
    return ret;
}
