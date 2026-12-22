/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

extern char s_0815f174[];

int Srec_FindModel(void *srec, const char *name, int *index) __asm__("FUN_080b5cc4");
int DsrF_ReportModel(int code, char *message, const char *name) __asm__("FUN_080af078");
int Srec_LoadWords(void *srec, int index, int value, int a, int b) __asm__("FUN_080bd30c");
int Srec_LoadNet(void *srec, int index, int value) __asm__("FUN_080be3bc");
int DsrF_LoadModel(int handle, const char *name, int value) __asm__("FUN_080af244");

int DsrF_LoadModel(int handle, const char *name, int value)
{
    int ret = 0;
    int err = DsrF_CheckState(handle, 4, 11, 13, DSR_END_STATES);
    void *srec;
    int index;
    int type;

    if (err != 0)
        return err;
    if (name == 0) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f174);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 21;
    }
    srec = DSR_handles[handle]->srec;
    type = Srec_FindModel(srec, name, &index);
    if (type == 5)
        ret = Srec_LoadWords(srec, index, value, 1, 0);
    else if (type == 7 || type == 11)
        ret = Srec_LoadNet(srec, index, value);
    else if (type < 0)
        ret = -21;
    ret = DsrF_ReportModel(ret, DSR_handles[handle]->message, name);
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    return ret;
}
