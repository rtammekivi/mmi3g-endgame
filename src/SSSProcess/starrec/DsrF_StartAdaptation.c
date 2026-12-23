/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    int f0[267];
    int f1068;
    int f1072[2];
    char f1080[257];
    char f1337[257];
    char f1594[282];
    int f1876;
    int f1880;
    int f1884[350];
    int f3284;
    int f3288[406];
    int f4912;
};

extern char s_0815f5e0[], s_0815f634[], s_0815f660[], s_0815f680[], s_0815f69c[], s_0815f6ac[], s_0815f6d4[];

int DsrF_IsBusy(int handle) __asm__("FUN_080a908c");
const char *Srec_GetError(void *srec) __asm__("FUN_080bffb8");
int Srec_IsLoading(void *srec) __asm__("FUN_080b8daa");
int Srec_LoadSpeaker(void *srec, int f1068, char *a, char *b, char *c, int d, int e, int f, int g) __asm__("FUN_080b5d18");
int Srec_IsTrainingReady(void *srec) __asm__("FUN_080b8d28");
int Srec_IsAdapting(void *srec) __asm__("FUN_080b8d6c");
int Srec_StartTraining(void *srec, int speaker) __asm__("FUN_080b8890");
int Srec_RestartTraining(void *srec) __asm__("FUN_080b8de8");
unsigned int Srec_GetSaveSize(void *srec) __asm__("FUN_080b56a4");
int Srec_SetAdaptiveParams(void *srec, void *data) __asm__("FUN_080b56fc");
int Srec_Adapt(void *srec) __asm__("FUN_080b8ea4");
int DsrF_StartAdaptation(int handle, void *data, unsigned short *size) __asm__("FUN_080ab6d4");

int DsrF_StartAdaptation(int handle, void *data, unsigned short *size)
{
    unsigned int state;
    int err;
    int ret = DsrF_CheckState(handle, 1, 2, 5, 10, 12, 15, DSR_ANY_STATE);

    if (ret != 0)
        return ret;
    state = DSR_handles[handle]->state;
    if (Srec_IsLoading(DSR_handles[handle]->srec) == 1) {
        DsrF_ReportState(handle);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 2;
    }
    if (DsrF_IsBusy(handle) && DSR_handles[handle]->config->f1876 == 0) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f5e0);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 2;
    }
    if (DSR_handles[handle]->state == 4 || DSR_handles[handle]->state == 14 || DSR_handles[handle]->state == 11 || DSR_handles[handle]->state == 13)
        DSR_handles[handle]->state = 3;
    ret = Srec_LoadSpeaker(DSR_handles[handle]->srec, DSR_handles[handle]->config->f1068, DSR_handles[handle]->config->f1080,
                           DSR_handles[handle]->config->f1337, DSR_handles[handle]->config->f1594, DSR_handles[handle]->config->f1876,
                           DSR_handles[handle]->config->f1880, DSR_handles[handle]->config->f3284, DSR_handles[handle]->config->f4912);
    if (ret != 0) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f634);
        StarRec_PAL_strcat(DSR_handles[handle]->message, Srec_GetError(DSR_handles[handle]->srec));
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return ret;
    }
    if (Srec_IsTrainingReady(DSR_handles[handle]->srec) == 1) {
        if (Srec_IsAdapting(DSR_handles[handle]->srec) == 0) {
            err = Srec_StartTraining(DSR_handles[handle]->srec, -1);
            if (err == 1) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f660);
                DsrParam_MutexSignal(DSR_handles[handle]->mutex);
                return 62;
            }
            if (err == 2) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f680);
                DsrParam_MutexSignal(DSR_handles[handle]->mutex);
                return 9;
            }
        } else {
            err = Srec_RestartTraining(DSR_handles[handle]->srec);
            if (err == 1) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f680);
                DsrParam_MutexSignal(DSR_handles[handle]->mutex);
                return 9;
            }
            if (err == 2) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f69c);
                DsrParam_MutexSignal(DSR_handles[handle]->mutex);
                return 69;
            }
        }
    }
    if (data == 0) {
        *size = Srec_GetSaveSize(DSR_handles[handle]->srec);
    } else {
        int code = Srec_SetAdaptiveParams(DSR_handles[handle]->srec, data);

        if (code != 0) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f6ac);
            StarRec_PAL_strcat(DSR_handles[handle]->message, Srec_GetError(DSR_handles[handle]->srec));
            DsrParam_MutexSignal(DSR_handles[handle]->mutex);
            return code;
        }
        if (Srec_IsTrainingReady(DSR_handles[handle]->srec) == 1) {
            if (Srec_Adapt(DSR_handles[handle]->srec) != 0) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f6d4);
                StarRec_PAL_strcat(DSR_handles[handle]->message, Srec_GetError(DSR_handles[handle]->srec));
                DsrParam_MutexSignal(DSR_handles[handle]->mutex);
                return 69;
            }
        }
    }
    if (state == 14 || state == 11 || state == 13)
        DSR_handles[handle]->state = state;
    else
        DSR_handles[handle]->state = 4;
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    return 0;
}
