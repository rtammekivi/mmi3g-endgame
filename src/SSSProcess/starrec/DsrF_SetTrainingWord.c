/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

int Srec_SetTrainingWord(void *srec, void *word) __asm__("FUN_080b8aa4");
int DsrF_SetTrainingWord(int handle, void *word) __asm__("FUN_080b1824");

extern char s_0815f69c[], s_08160c40[];

int DsrF_SetTrainingWord(int handle, void *word)
{
    int ret = DsrF_CheckState(handle, 4, 5, DSR_END_STATES);
    int err;

    if (ret == 0) {
        err = Srec_SetTrainingWord(DSR_handles[handle]->srec, word);
        if (err == -30) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160c40);
            ret = 63;
        } else if (err != 0) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f69c);
            ret = 21;
        }
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
