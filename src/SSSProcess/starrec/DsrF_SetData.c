/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct SrecLevels {
    int f0;
    int low;
    int high;
};

struct SrecSignal {
    int f0[4];
    struct SrecLevels *levels;
};

struct Srec {
    int f0[47];
    struct SrecSignal *signal;
};

int Srec_SetFrame(void *srec, void *data, int count) __asm__("FUN_080b7414");
int DsrF_SetData(int handle, int kind, void *data, short count) __asm__("FUN_080ad950");

extern char s_081600fc[];

int DsrF_SetData(int handle, int kind, void *data, short count)
{
    int ret = DsrF_CheckState(handle, DSR_ANY_STATE);
    struct Dsr *dsr;

    if (ret == 0) {
        dsr = DSR_handles[handle];
        if (dsr->state >= 1 && dsr->state <= 3) {
            DsrF_ReportState(handle);
            ret = 2;
        } else if (dsr->state == 5 || dsr->state == 10 || dsr->state == 12) {
            if (kind == 1) {
                if (Srec_SetFrame(dsr->srec, data, count) != 0) {
                    StarRec_PAL_strcpy(dsr->message, s_081600fc);
                    ret = 21;
                }
            } else if (kind == 4) {
                ((struct Srec *)dsr->srec)->signal->levels->low = *(int *)data;
            } else if (kind == 5) {
                ((struct Srec *)dsr->srec)->signal->levels->high = *(int *)data;
            }
        }
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
