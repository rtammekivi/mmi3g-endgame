/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrResult {
    unsigned int count;
    int f4[3];
    int *f16;
    int *f20;
    int f24[2];
    int *f32;
    int *f36;
    int *f40;
    int *f44;
    short *f48;
    int *f52;
    int inVoc;
};

extern char s_081601bc[], s_081601cc[], s_081601dc[], s_08160204[];

int uint2dezstr(unsigned int value, char *dest);
int DsrResult_Get(unsigned int handle, unsigned int index, int param, void *value) __asm__("FUN_080ae600");

#define RESULT(handle) ((struct DsrResult *)DSR_handles[handle]->f540[105])

int DsrResult_Get(unsigned int handle, unsigned int index, int param, void *value)
{
    struct Dsr **dsr;
    char *message;
    int ret;

    if (handle >= 64 || *(dsr = &DSR_handles[handle]) == 0)
        return 1;
    DsrParam_MutexWait((*dsr)->mutex);
    if ((*dsr)->state - 1 < 3) {
        DsrF_ReportState(handle);
        DsrParam_MutexSignal((*dsr)->mutex);
        return 2;
    }
    if (index >= ((struct DsrResult *)(*dsr)->f540[105])->count) {
        message = StarRec_PAL_strcpy((*dsr)->message, s_081601bc);
        uint2dezstr(index, message + StarRec_PAL_strlen(message));
        StarRec_PAL_strcat(message, s_081601cc);
        DsrParam_MutexSignal((*dsr)->mutex);
        return 6;
    }
    ret = 0;
    switch (param) {
    case 1:
        *(int *)value = RESULT(handle)->f16[index];
        break;
    case 2:
        *(int *)value = RESULT(handle)->f20[index];
        break;
    case 3:
        *(int *)value = RESULT(handle)->f32[index];
        break;
    case 4:
        *(int *)value = RESULT(handle)->f36[index];
        break;
    case 5:
        *(int *)value = RESULT(handle)->f40[index];
        break;
    case 6:
        *(int *)value = RESULT(handle)->f52[index];
        break;
    case 7:
        *(short *)value = RESULT(handle)->f48[index];
        break;
    case 8:
        if (index == 0) {
            *(int *)value = RESULT(handle)->inVoc;
        } else {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081601dc);
            ret = 5;
        }
        break;
    case 9:
        *(int *)value = RESULT(handle)->f44[index];
        break;
    default:
        StarRec_PAL_strcpy((*dsr)->message, s_08160204);
        ret = 5;
        break;
    }
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    return ret;
}
