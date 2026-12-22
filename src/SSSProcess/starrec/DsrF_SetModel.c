/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

extern char s_0815f174[];

int Srec_FindModel(void *srec, const char *name, int *index) __asm__("FUN_080b5cc4");
int DsrF_ReportModel(int code, char *message, const char *name) __asm__("FUN_080af078");
int Srec_SetModel(void *srec, int index, int value) __asm__("FUN_080bb054");
int DsrF_SetModel(int handle, const char *name, int value) __asm__("FUN_080af46c");

int DsrF_SetModel(int handle, const char *name, int value)
{
    int ret = 0;
    int err = DsrF_CheckState(handle, 4, 11, 13, DSR_END_STATES);
    void *srec;
    int index;

    if (err != 0)
        return err;
    if (name == 0) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f174);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 21;
    }
    srec = DSR_handles[handle]->srec;
    if (Srec_FindModel(srec, name, &index) < 0) {
        ret = -21;
        ret = DsrF_ReportModel(ret, DSR_handles[handle]->message, name);
    }
    if (ret == 0) {
        ret = Srec_SetModel(srec, index, value);
        ret = DsrF_ReportModel(ret, DSR_handles[handle]->message, name);
        if (ret == 49)
            ret = 50;
    }
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    return ret;
}
