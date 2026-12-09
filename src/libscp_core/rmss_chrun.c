#include "scp.h"

typedef struct RmssState {
    int a[3];
    int state;
} RmssState;

typedef struct RmssPriv {
    int a[11];
    RmssState *sub;
} RmssPriv;

typedef struct RmssChannel {
    int a[4];
    RmssPriv *priv;
} RmssChannel;

extern const char rmssFile[] __asm__("d_000572c0") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int sRmssSub_ChRun(RmssChannel *c) __asm__("FUN_0003c634");

int sRmssSub_ChRun(RmssChannel *c)
{
    int ret = 0;

    if (c == NULL) {
        CDM_ThrowMsg(c, "sRmssSub_ChRun(): invalid parameter \"pChannel\".", rmssFile, 332, 1, 1);
        ret = 2;
    } else if (c->priv == NULL) {
        CDM_ThrowMsg(c->priv, "sRmssSub_ChRun(): invalid parameter \"pChannel->privateData\".", rmssFile, 338, 1, 1);
        ret = 2;
    } else if (c->priv->sub->state != 1) {
        CDM_ThrowMsg(c->priv->sub, "sRmssSub_ChRun(): invalid channel state: \"CHANNEL_STATE_RUNNING\".", rmssFile, 356, 1, 1);
        ret = 4;
    } else {
        c->priv->sub->state = ret;
    }
    return ret;
}
