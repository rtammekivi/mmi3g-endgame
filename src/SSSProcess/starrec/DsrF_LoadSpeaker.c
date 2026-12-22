/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

int Srec_LoadSpeaker(void *srec, void *name, void *data, int size) __asm__("FUN_080b8fe8");
int DsrF_LoadSpeaker(int handle, void *name, void *data, int size) __asm__("FUN_080b19a0");

extern char s_0815f680[], s_08160d34[];

int DsrF_LoadSpeaker(int handle, void *name, void *data, int size)
{
    int ret = DsrF_CheckState(handle, 4, DSR_END_STATES);
    int err;

    if (ret == 0) {
        err = Srec_LoadSpeaker(DSR_handles[handle]->srec, name, data, size);
        if (err == -1) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160d34);
            ret = 65;
        } else if (err == -2) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f680);
            ret = 9;
        }
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
