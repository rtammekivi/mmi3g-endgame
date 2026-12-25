/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrSrec {
    int f0[152];
    int ready;
};

struct DsrTiming {
    int f0[4];
    unsigned int *lengths;
    unsigned int **words;
    int f24[6];
    unsigned short *rejected;
    unsigned short **confidences;
};

struct DsrState {
    int f0[233];
    unsigned short f932;
    unsigned short nhyps;
    int f936[6];
    struct DsrTiming *timing;
};

#define STATE(handle) ((struct DsrState *)DSR_handles[handle])

extern char s_0815f680[], s_0815f69c[], s_0815f6d4[];

int Srec_IsAdapting(void *srec) __asm__("FUN_080b8d6c");
int Srec_SetTrainingWord(void *srec, void *word) __asm__("FUN_080b8aa4");
int Srec_Adapt(void *srec) __asm__("FUN_080b8ea4");
int DsrF_RequestResultAlternativeEx(unsigned int handle, unsigned int index, unsigned int *count, unsigned int **words,
    unsigned short **confidences, unsigned short *rejected) __asm__("FUN_080b1628");

static inline int DsrF_Adapt(int handle)
{
    int ret = DsrF_CheckState(handle, 4, DSR_END_STATES);
    void *srec;
    int err;

    if (ret == 0) {
        srec = DSR_handles[handle]->srec;
        if (Srec_IsAdapting(srec) == 1) {
            err = Srec_SetTrainingWord(srec, 0);
            if (err == 0) {
                switch (Srec_Adapt(srec)) {
                case 0:
                    break;
                case 1:
                    err = -30;
                    break;
                case 3:
                    err = -5;
                    break;
                default:
                    err = -64;
                    break;
                }
            }
            switch (err) {
            case 0:
            case -31:
                break;
            case -30:
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f6d4);
                ret = 63;
                break;
            default:
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f69c);
                ret = 21;
                break;
            case -5:
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f680);
                ret = 9;
                break;
            }
        }
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}

int DsrF_RequestResultAlternativeEx(unsigned int handle, unsigned int index, unsigned int *count, unsigned int **words,
    unsigned short **confidences, unsigned short *rejected)
{
    if (handle > 63 || DSR_handles[handle] == 0)
        return 1;
    if (DSR_handles[handle]->state >= 1 && DSR_handles[handle]->state <= 3) {
        DsrF_ReportState(handle);
        return 2;
    }
    if (index == 0 && STATE(handle)->nhyps != 0 && DSR_handles[handle]->state == 4) {
        int ret = DsrF_Adapt(handle);
        if (ret != 0 && ret != 63)
            return ret;
    }
    DsrParam_MutexWait(DSR_handles[handle]->mutex);
    if (((struct DsrSrec *)DSR_handles[handle]->srec)->ready == 1 && index < STATE(handle)->nhyps) {
        struct DsrTiming *timing = STATE(handle)->timing;
        *count = timing->lengths[index];
        *words = timing->words[index];
        *rejected = timing->rejected[index];
        *confidences = timing->confidences[index];
    } else {
        *count = 0;
        *rejected = -1;
        *words = 0;
        *confidences = 0;
    }
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    return 0;
}
