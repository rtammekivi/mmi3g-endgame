/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int StarRec_PAL_MutexDeInit(void **mutex);
int Tracer_Save(void *tracer);
int Tracer_DeInit(void **tracer);
int dynstring_deInit(char ***str);
int SPMConvert_Destroy(void **converter) __asm__("FUN_08077c28");
int SPMMatch_Destroy(void **matcher) __asm__("FUN_08080bdc");
int SCLList_Destroy(void **lists) __asm__("FUN_08083f14");
int SPM_DeInit(struct SPM **instance) __asm__("FUN_08074b6c");

int SPM_DeInit(struct SPM **instance)
{
    struct SPM *spm;

    if (instance == 0 || *instance == 0)
        return 1;
    spm = *instance;
    if (spm->converter != 0 && SPMConvert_Destroy(&spm->converter) != 1)
        return 1;
    if (spm->matcher != 0 && SPMMatch_Destroy(&spm->matcher) != 1)
        return 1;
    if (spm->lists != 0 && SCLList_Destroy(&spm->lists) != 1)
        return 1;
    if (spm->tracing == 1) {
        if (spm->traceMutex != 0)
            StarRec_PAL_MutexWait(spm->traceMutex);
        if (spm->tracer != 0) {
            Tracer_Save(spm->tracer);
            if (Tracer_DeInit(&spm->tracer) != 0)
                return 1;
        }
        if (spm->traceMutex != 0) {
            StarRec_PAL_MutexSignal(spm->traceMutex);
            StarRec_PAL_MutexDeInit(&spm->traceMutex);
        }
    }
    if (spm->confMatrix != 0)
        internStarRec_PAL_free(spm->confMatrix);
    if (spm->confMatrixPath != 0)
        internStarRec_PAL_free(spm->confMatrixPath);
    if (spm->text != 0)
        dynstring_deInit(&spm->text);
    internStarRec_PAL_free(*instance);
    *instance = 0;
    return 0;
}
