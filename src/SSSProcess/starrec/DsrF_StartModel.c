/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    int f0[471];
    int model;
    int modelType;
    int modelValue;
};

extern char s_08160628[];

int Srec_FindModel(void *srec, const char *name, int *index) __asm__("FUN_080b5cc4");
int Srec_StartWords(void *srec, int index, int value) __asm__("FUN_080b9748");
int Srec_StartNet(void *srec, int kind, int index, int value) __asm__("FUN_080bb2fc");
int DsrF_ReportModel(int code, char *message, const char *name) __asm__("FUN_080af078");
int DsrF_StartModel(int handle, const char *name, int value) __asm__("FUN_080af564");

static inline int Srec_MapError(int error)
{
    switch (error) {
    case 0:
    case -5:
    case -10:
    case -13:
        return error;
    }
    return -30000;
}

int DsrF_StartModel(int handle, const char *name, int value)
{
    int ret = 0;
    int err = DsrF_CheckState(handle, 4, DSR_END_STATES);
    void *srec;
    int index;
    int type;

    if (err != 0)
        return err;
    srec = DSR_handles[handle]->srec;
    type = Srec_FindModel(srec, name, &index);
    if (type == 5) {
        ret = Srec_StartWords(srec, index, value);
        if (ret == -12) {
            ret = Srec_StartNet(srec, 2, index, value);
            if (ret == 0)
                DSR_handles[handle]->state = 14;
        }
    } else if (type == 7 || type == 11) {
        ret = Srec_StartNet(srec, 0, index, value);
        if (ret == 0)
            DSR_handles[handle]->state = 15;
    } else if (type < 0)
        ret = -13;
    if (ret == 0) {
        DSR_handles[handle]->config->modelType = type;
        DSR_handles[handle]->config->model = index;
        DSR_handles[handle]->config->modelValue = value;
    }
    if (ret == -7) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160628);
        err = 21;
    } else {
        err = DsrF_ReportModel(Srec_MapError(ret), DSR_handles[handle]->message, name);
    }
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    return err;
}
