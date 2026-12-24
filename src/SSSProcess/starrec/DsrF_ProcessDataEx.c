/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    int f0[476];
    void (*notify)(int handle, int code, unsigned short *words, void *arg);
    int f1908;
    void *arg;
    unsigned int nwords;
};

extern char s_08160204[], s_0816023c[], s_08160260[], s_08160290[], s_081602a8[], s_081602c0[];
extern char s_081602e4[], s_0816030c[], s_08160334[];

const char *Srec_GetError(void *srec) __asm__("FUN_080bffb8");
void Srec_SetInput(void *srec, void *data, int size) __asm__("FUN_080b69f0");
void Srec_SetReference(void *srec, void *data, int size) __asm__("FUN_080b6a94");
int Srec_ProcessInput(void *srec, int last) __asm__("FUN_080b6d48");
int Srec_ProcessRecorded(void *srec, int type) __asm__("FUN_080b7958");
int Srec_HasReference(void *srec) __asm__("FUN_080c0ef4");
int Srec_GetDataTypes(void *srec) __asm__("FUN_080c1128");
int Srec_IsOffline(void *srec) __asm__("FUN_080c114c");
int Srec_SetBusy(void *srec, int state) __asm__("FUN_080c11ac");
void Srec_RestoreState(void *srec, int state) __asm__("FUN_080c1248");
int DsrF_UpdateState(int handle) __asm__("FUN_080ae7e4");
int DsrF_GetEvent(int handle, unsigned short **words) __asm__("FUN_080adb3c");
int DsrF_ProcessDataEx(int handle, void *data, unsigned int size, void *reference, unsigned int referenceSize) __asm__("FUN_080aea40");

static inline int DsrF_RunRecorded(int handle, struct DsrConfig *config)
{
    unsigned short *words;
    unsigned int count;
    int ret;

    if ((Srec_GetDataTypes(DSR_handles[handle]->srec) & 64) == 0) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160260);
        return 21;
    }
    ret = Srec_ProcessRecorded(DSR_handles[handle]->srec, 4);
    if (ret == 1) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160290);
        return 68;
    }
    if (ret == 2) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081602a8);
        return 68;
    }
    if (ret == 3) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081602c0);
        return 68;
    }
    if (config->notify == 0)
        return 0;
    ret = DsrF_GetEvent(handle, &words);
    if (ret != 0)
        return ret;
    count = *words;
    if (config->nwords != count && count != 0) {
        config->notify(handle, 0, words, config->arg);
        config->nwords = count;
    }
    return 0;
}

static inline int DsrF_ProcessPcm(int handle, void *data, unsigned int size, void *reference, unsigned int referenceSize)
{
    int state;
    int ret;

    for (;;) {
        state = Srec_SetBusy(DSR_handles[handle]->srec, 13);
        if (size <= 512) {
            Srec_SetInput(DSR_handles[handle]->srec, data, size);
        } else if (size != 0) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081602e4);
            ret = 13;
            break;
        }
        if (Srec_HasReference(DSR_handles[handle]->srec)) {
            if (referenceSize - 1 <= 511) {
                Srec_SetReference(DSR_handles[handle]->srec, reference, referenceSize);
            } else if (referenceSize != 0) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0816030c);
                ret = 13;
                break;
            }
        }
        ret = Srec_ProcessInput(DSR_handles[handle]->srec, DSR_handles[handle]->state);
        if (ret != 0) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0816023c);
            StarRec_PAL_strcat(DSR_handles[handle]->message, Srec_GetError(DSR_handles[handle]->srec));
        }
        break;
    }
    Srec_RestoreState(DSR_handles[handle]->srec, state);
    return ret;
}

int DsrF_ProcessDataEx(int handle, void *data, unsigned int size, void *reference, unsigned int referenceSize)
{
    int ret = DsrF_CheckState(handle, 1, 2, 3, DSR_ANY_STATE);

    if (ret != 0)
        goto done;
    if (Srec_IsOffline(DSR_handles[handle]->srec)) {
        if (data != 0 || reference != 0 || size != 0 || referenceSize != 0) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160204);
            ret = 5;
        } else {
            int state = Srec_SetBusy(DSR_handles[handle]->srec, 14);

            ret = DsrF_RunRecorded(handle, DSR_handles[handle]->config);
            Srec_RestoreState(DSR_handles[handle]->srec, state);
        }
    } else {
        if (referenceSize == 0 && reference == 0 && Srec_HasReference(DSR_handles[handle]->srec) == 0) {
            ret = DsrF_ProcessPcm(handle, data, size, reference, referenceSize);
        } else {
            ret = 21;
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160334);
        }
        if (ret == 0)
            ret = DsrF_UpdateState(handle);
    }
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);

done:
    return ret;
}
