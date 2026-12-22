/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrRun {
    unsigned int state;
    char message[520];
    struct {
        int f0[479];
        int started;
    } *config;
    struct {
        int f0[141];
        int mode;
    } *srec;
    int f532[100];
    short stop;
    short f934;
    int f936[98];
    int recording;
};

void Srec_Stop(void *srec) __asm__("FUN_080b68f4");
int DsrF_AbortRecog(int handle) __asm__("FUN_080ad894");

int DsrF_AbortRecog(int handle)
{
    struct DsrRun *dsr;
    int ret = DsrF_CheckState(handle, 5, 10, 12, DSR_END_STATES);

    if (ret != 0)
        return ret;
    Srec_Stop(DSR_handles[handle]->srec);
    dsr = (struct DsrRun *)DSR_handles[handle];
    if (dsr->recording != 0) {
        dsr->state = 4;
        dsr->stop = 2;
    } else {
        dsr->config->started = 0;
        if (dsr->state == 5)
            dsr->state = 4;
        else if (dsr->state == 10)
            dsr->state = 14;
        else if (dsr->state == 12)
            dsr->state = dsr->srec->mode == 1 ? 11 : 13;
    }
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    return 0;
}
