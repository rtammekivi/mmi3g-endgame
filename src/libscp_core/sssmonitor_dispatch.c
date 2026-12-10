#include "scp.h"

typedef struct SSSMonDisp {
    int a0;
    int a4;
    StarRec_PAL_Mutex mutex;
    int a12[7];
    int x40;
    int a44[5];
    int x64;
} SSSMonDisp;

extern SSSMonDisp *sssMonitor __asm__("d_00059c4c") __attribute__((visibility("hidden")));

int sSSSMonitor_SendA(int a, int b, int c, int d, int e) __asm__("FUN_0001f39c");
int sSSSMonitor_SendB(int a, int b, int c, int d, int e, int f, int g) __asm__("FUN_0001f4dc");
int sSSSMonitor_Dispatch(int kind, int a, int b, int c, int d, int e, int f, int g) __asm__("FUN_0001f7c0");

int sSSSMonitor_Dispatch(int kind, int a, int b, int c, int d, int e, int f, int g)
{
    int ret = 0;

    if (sssMonitor == NULL) {
        ret = 1;
    } else if (a == 0) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(sssMonitor->mutex) != 0) {
        ret = 3;
    } else {
        if (kind == 0) {
            ret = sSSSMonitor_SendA(a, c, d, e, f);
        } else if (kind == 1) {
            if (sssMonitor->x40 != 0) {
                ret = sSSSMonitor_SendB(a, b, c, d, e, f, g);
            } else if (sssMonitor->x64 > 0) {
                ret = sSSSMonitor_SendB(a, b, c, d, e, f, g);
            }
        } else {
            ret = 3;
        }
        if (StarRec_PAL_MutexSignal(sssMonitor->mutex) != 0) {
            ret = 3;
        }
    }
    return ret;
}
