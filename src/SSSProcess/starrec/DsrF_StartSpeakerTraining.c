/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

extern char s_0815f660[], s_0815f680[], s_08160c40[], s_08160c5c[];

int Srec_IsTrainingActive(void *srec) __asm__("FUN_080b896c");
int Srec_IsAdapting(void *srec) __asm__("FUN_080b8d6c");
int Srec_StartTraining(void *srec, int speaker) __asm__("FUN_080b8890");
int DsrF_StartSpeakerTraining(int handle, int speaker) __asm__("FUN_080b1450");

int DsrF_StartSpeakerTraining(int handle, int speaker)
{
    int ret = DsrF_CheckState(handle, 4, DSR_END_STATES);
    void *srec;
    int err;

    if (ret == 0) {
        srec = DSR_handles[handle]->srec;
        if (Srec_IsAdapting(srec) == 1 && Srec_IsTrainingActive(srec) == 1) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160c40);
            ret = 63;
        }
        if (ret == 0) {
            if (speaker < 0) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160c5c);
                ret = 5;
            } else {
                err = Srec_StartTraining(srec, speaker);
                if (err == 1) {
                    StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f660);
                    ret = 62;
                } else if (err == 2) {
                    StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f680);
                    ret = 9;
                }
            }
        }
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
