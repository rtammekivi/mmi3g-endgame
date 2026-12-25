/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    char f0[0x73c];
    int f1852[8];
    int f1884;
    int mode;
    int f1892;
};

void Srec_Stop(void *srec) __asm__("FUN_080bb268");
void Srec_Finish(void *srec, int rule) __asm__("FUN_080bcdcc");
int DsrF_AbortEnroll(int handle) __asm__("FUN_080af980");

static inline int DsrF_StateIn(int state, int a, int b)
{
    return state == a || state == b;
}

int DsrF_AbortEnroll(int handle)
{
    int ret;
    struct Dsr *dsr;
    struct DsrConfig *cfg;
    int mode;
    int rule;

    ret = DsrF_CheckState(handle, (short)0xdf09);
    if (ret != 0)
        return ret;
    dsr = DSR_handles[handle];
    cfg = dsr->config;
    mode = cfg->mode;
    rule = cfg->f1884;
    if (rule < 0 || mode < 0) {
        DsrF_ReportState(handle);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 2;
    }

    {
        void *srec = dsr->srec;
        if (mode == 5) {
            if (DsrF_StateIn(dsr->state, 14, 10) || DsrF_StateIn(dsr->state, 11, 12) || dsr->state == 13)
                Srec_Stop(DSR_handles[handle]->srec);
        } else if (mode == 7 || mode == 11) {
            if (dsr->state != 15) {
                DsrF_ReportState(handle);
                DsrParam_MutexSignal(DSR_handles[handle]->mutex);
                return 2;
            }
            Srec_Finish(srec, rule);
        }
    }

    dsr = DSR_handles[handle];
    cfg = dsr->config;
    cfg->f1884 = -1;
    cfg->mode = -1;
    cfg->f1892 = -1;
    dsr->state = 4;
    DsrParam_MutexSignal(dsr->mutex);
    return 0;
}
