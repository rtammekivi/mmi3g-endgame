#include "scp.h"

typedef struct RmssStop {
    char a0[276];
    char msg[12];
    int stopped;
    int a292;
    void *sub;
} RmssStop;

typedef struct RmssStopCh {
    int a0[4];
    RmssStop *priv;
} RmssStopCh;

extern const char rmssFile2[] __asm__("d_00055c2c") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int sRmss_Detach(RmssStop *p) __asm__("FUN_0003b474");
int sRmss_SubDestroy(RmssStop *p, void *sub) __asm__("FUN_0003ad84");
int sRmss_ChStop(RmssStopCh *ch) __asm__("FUN_0003b63c");

int sRmss_ChStop(RmssStopCh *ch)
{
    int ret = 0;
    RmssStop *p;
    register RmssStop *t __asm__("r4");

    if (ch == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_ChStop(): invalid parameter \"pChannel\".", rmssFile2, 651, 1, 1);
        ret = 2;
    } else if ((t = ch->priv) == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_ChStop(): invalid parameter \"pChannel->privateData\".", rmssFile2, 657, 1, 1);
        ret = 2;
    } else if (p = t, p->stopped != 0) {
        CDM_ThrowMsg(p->msg, "sRmss_ChStop(): invalid channel state: \"CHANNEL_STATE_STOPPED\".", rmssFile2, 673, 1,
                     1);
        ret = 4;
    } else if (sRmss_Detach(p) != 0) {
        CDM_ThrowMsg(p->msg, "sRmss_ChStop(): sRmss_Detach() failed.", rmssFile2, 682, 1, 1);
        ret = 4;
    } else {
        p->stopped = 1;
        while (p->sub != NULL && ret == 0) {
            if (sRmss_SubDestroy(p, p->sub) != 0) {
                CDM_ThrowMsg(p->msg, "sRmss_ChStop(): sRmss_SubDestroy() failed.", rmssFile2, 701, 1, 1);
                ret = 4;
            }
        }
    }
    return ret;
}
