/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

int Srec_PrepareTraining(void *srec) __asm__("FUN_080b8bd4");
int Srec_IsTrainingReady(void *srec) __asm__("FUN_080b8d28");
int Srec_StartTraining(void *srec, int speaker) __asm__("FUN_080b8890");
int DsrF_StartTraining(int handle) __asm__("FUN_080b18c4");

extern char s_0815f660[], s_0815f680[], s_08160c40[];

int DsrF_StartTraining(int handle)
{
    int ret = DsrF_CheckState(handle, 4, DSR_END_STATES);
    int err;

    if (ret == 0) {
        err = Srec_PrepareTraining(DSR_handles[handle]->srec);
        if (err == 1) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160c40);
            ret = 63;
        } else if (err == 2) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f680);
            ret = 9;
        } else if (Srec_IsTrainingReady(DSR_handles[handle]->srec) == 1) {
            err = Srec_StartTraining(DSR_handles[handle]->srec, -1);
            if (err == 1) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f660);
                ret = 62;
            } else if (err == 2) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f680);
                ret = 9;
            }
        }
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
