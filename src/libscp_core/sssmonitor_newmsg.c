#include "scp.h"

typedef struct SSSMsg {
    int type;
    void *text;
    int a8;
    void *data;
    int a16;
} SSSMsg;

typedef struct SSSMonAlloc {
    int a0;
    StarRec_PAL_Mutex mutex;
    int a8;
    void *memA;
    void *memB;
} SSSMonAlloc;

extern SSSMonAlloc *sssMonitor __asm__("d_00059c4c") __attribute__((visibility("hidden")));

int sSSSMonitor_NewMsg(int type, int size, int textLen, SSSMsg **out) __asm__("FUN_0001f1c0");

int sSSSMonitor_NewMsg(int type, int size, int textLen, SSSMsg **out)
{
    SSSMsg *msg = NULL;
    int ret = 0;
    void *mem = NULL;

    if (sssMonitor == NULL) {
        ret = 1;
    } else if (out == NULL || size == 0) {
        ret = 2;
    } else {
        switch (type) {
        default:
            ret = 2;
            break;
        case 0:
            mem = sssMonitor->memB;
            break;
        case 1:
            mem = sssMonitor->memA;
            break;
        }
        if (StarRec_PAL_MutexWait(sssMonitor->mutex) != 0) {
            ret = 3;
        } else {
            msg = MemMgr_Malloc(mem, 20, NULL);
            if (msg == NULL) {
                ret = 4;
            } else {
                msg->type = type;
                msg->data = NULL;
                msg->text = NULL;
                msg->a8 = 0;
                msg->a16 = 0;
                msg->data = MemMgr_Malloc(mem, size, NULL);
                if (msg->data == NULL) {
                    ret = 4;
                } else if (textLen != 0) {
                    msg->text = MemMgr_Calloc(mem, textLen + 1, NULL);
                    if (msg->text == NULL) {
                        ret = 4;
                    }
                }
            }
        }
        if (ret != 3 && StarRec_PAL_MutexSignal(sssMonitor->mutex) != 0) {
            ret = 3;
        }
        *out = msg;
    }
    return ret;
}
