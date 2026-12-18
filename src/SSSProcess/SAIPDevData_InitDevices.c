/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"


int SAIPConfData_SetDevPrefixKey(void *conf, int n, const char **dev) __asm__("FUN_08099418");
int SAIPConfData_GetDevParam(void *conf, int i, const char **val, unsigned int *len) __asm__("FUN_08099530");
int SAIP_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08048248");
int SAIP_atoi(const char *s, unsigned int n, int *v) __asm__("FUN_0804b01c");
int SAIPDevCBData_Init(struct SAIPDevCBData **out, const char *id, void *f36, void *trace, int f48, int f72,
                       int instId) __asm__("FUN_080f8ed8");
int SAIPDevCBData_DeInit(struct SAIPDevCBData **pd) __asm__("FUN_080f8df4");
int SAIPDevCBData_InitDemux(struct SAIPDevCBData *d, int x) __asm__("FUN_080f9328");
int SAIPDevCBData_SetCaptureMode(struct SAIPDevCBData *d, int v) __asm__("FUN_080f907e");
int SAIPDevCBData_SetChannelCnt(struct SAIPDevCBData *d, int v) __asm__("FUN_080f9048");
int SAIPDevCBData_SetDevType(struct SAIPDevCBData *d, int v) __asm__("FUN_080f8f8c");
int SAIPDevCBData_SetFrameSize(struct SAIPDevCBData *d, int v) __asm__("FUN_080f8fde");
int SAIPDevCBData_SetSampleSize(struct SAIPDevCBData *d, int v) __asm__("FUN_080f937c");
int SAIPDevCBData_SetSampleRate(struct SAIPDevCBData *d, int v) __asm__("FUN_080f9098");
int SAIPDevCBData_SetBufferSize(struct SAIPDevCBData *d, int v) __asm__("FUN_080f902e");
int SAIPDevCBData_SetFlags(struct SAIPDevCBData *d, int v) __asm__("FUN_080f9014");
int SAIPDevData_DevDataInitAMX(struct SAIPDevData **out, struct SAIPDevCBData *cb, void *fn, void *amx, int x) __asm__("FUN_080f7e5c");
int SAIPDevData_DevDataInitPAL(struct SAIPDevData **out, struct SAIPDevCBData *cb, void *fn, int x) __asm__("FUN_080f7d9c");
int SAIPDevData_DevDataListAppend(struct SAIPDevDataList *l, struct SAIPDevData *e) __asm__("FUN_080f7cc4");
void SAIPDevCBData_AMXPacketCapturedCB() __asm__("FUN_080f88ec");
void SAIPDevCBData_PALPacketCapturedCB() __asm__("FUN_080f8c58");

static __inline__ int saip_InitDeviceCB(void *conf, void *trace, struct SAIPDevCBData **cb, const char *dev, void *fn,
                                        int f48, int idx, int instId)
{
    int ret;
    unsigned int i;
    const char *val;
    unsigned int len;
    int ival;
    int mode;
    int missing;

    ret = 1;
    i = 0;
    val = 0;
    len = 0;
    ival = 0;
    mode = 0;
    missing = 0;
    if (conf == 0 || trace == 0 || cb == 0 || dev == 0 || fn == 0)
        ret = 4;
    else if (SAIPDevCBData_Init(cb, dev, fn, trace, f48, idx, instId) != 1)
        ret = 3;
    else {
        do {
            ret = SAIPConfData_GetDevParam(conf, i, &val, &len);
            if (ret != 1) {
                SAIP_TraceError(trace, 0, instId, "saip_InitDeviceCB(): SAIPConfData_GetDevParam() failed.");
                ret = 6;
            } else if (val == 0 && len == 0) {
                missing = 1;
                SAIP_TraceError(trace, 0, instId, "saip_InitDeviceCB(): required device parameter not found by SAIPConfData_GetDevParam().");
                ret = 6;
            } else {
                switch (i) {
                case 0:
                    if (SAIP_strncmp(val, "PAL", len) == 0)
                        ret = SAIPDevCBData_SetDevType(*cb, 1);
                    else if (SAIP_strncmp(val, "AMX", len) == 0)
                        ret = SAIPDevCBData_SetDevType(*cb, 0);
                    else
                        ret = 6;
                    break;
                case 1:
                    ret = 3;
                    if (SAIP_atoi(val, len, &ival) == 1)
                        ret = SAIPDevCBData_SetChannelCnt(*cb, ival);
                    break;
                case 2:
                    if (SAIP_strncmp(val, "FRAME", len) == 0)
                        mode = 1;
                    else if (SAIP_strncmp(val, "SAMPLE", len) == 0)
                        mode = 0;
                    else
                        ret = 6;
                    if (ret == 1)
                        ret = SAIPDevCBData_SetCaptureMode(*cb, mode);
                    break;
                case 3:
                    ret = 3;
                    if (SAIP_atoi(val, len, &ival) == 1) {
                        if (ival == 0)
                            ret = 6;
                        else
                            ret = SAIPDevCBData_SetFrameSize(*cb, ival);
                    }
                    break;
                case 4:
                    ret = 3;
                    if (SAIP_atoi(val, len, &ival) == 1) {
                        if (ival == 0)
                            ret = 6;
                        else
                            ret = SAIPDevCBData_SetSampleRate(*cb, ival);
                    }
                    break;
                case 5:
                    ret = 3;
                    if (SAIP_atoi(val, len, &ival) == 1)
                        ret = SAIPDevCBData_SetBufferSize(*cb, ival);
                    break;
                case 6:
                    ret = 3;
                    if (SAIP_atoi(val, len, &ival) == 1)
                        ret = SAIPDevCBData_SetFlags(*cb, ival);
                    break;
                case 7:
                    ret = 3;
                    if (SAIP_atoi(val, len, &ival) == 1)
                        ret = SAIPDevCBData_SetSampleSize(*cb, ival);
                    break;
                }
                i++;
            }
        } while (ret == 1 && missing == 0 && i < 8);
        if (ret == 1)
            ret = SAIPDevCBData_InitDemux(*cb, instId);
    }
    return ret;
}

int SAIPDevData_InitDevices(void *conf, void *trace, void *fn, struct SAIPDevDataList *list, int f48, void *amx,
                            int *count, int *amxUsed, int instId) __asm__("FUN_080f7f3c");

int SAIPDevData_InitDevices(void *conf, void *trace, void *fn, struct SAIPDevDataList *list, int f48, void *amx,
                            int *count, int *amxUsed, int instId)
{
    int ret;
    const char *dev;
    struct SAIPDevCBData *cb;
    int type;
    struct SAIPDevData *e;
    int n;
    int done;

    ret = 1;
    dev = 0;
    n = 0;
    cb = 0;
    e = 0;
    done = 0;
    type = 1;
    if (conf == 0 || trace == 0 || count == 0 || fn == 0 || list == 0 || f48 == 0)
        ret = 4;
    else {
    do {
        ret = SAIPConfData_SetDevPrefixKey(conf, n, &dev);
        if (ret != 1)
            SAIP_TraceError(trace, 0, instId, "SAIPDevData_InitDevices(): SAIPConfData_SetDevPrefixKey() failed.");
        else if (dev == 0)
            done = 1;
        if (ret == 1 && done == 0) {
            ret = saip_InitDeviceCB(conf, trace, &cb, dev, fn, f48, n + 1, instId);
            if (ret == 1) {
                if (SAIPDevCBData_GetDevType(cb, &type) != 1)
                    ret = 3;
                else {
                    switch (type) {
                    case 0:
                        ret = SAIPDevData_DevDataInitAMX(&e, cb, SAIPDevCBData_AMXPacketCapturedCB, amx, instId);
                        if (ret == 1)
                            *amxUsed = ret;
                        break;
                    case 1:
                        ret = SAIPDevData_DevDataInitPAL(&e, cb, SAIPDevCBData_PALPacketCapturedCB, instId);
                        break;
                    }
                    if (ret == 1)
                        ret = SAIPDevData_DevDataListAppend(list, e);
                    else if (cb != 0)
                        SAIPDevCBData_DeInit(&cb);
                }
            }
            n++;
        }
    } while (ret == 1 && done == 0);
    *count = n;
    }
    return ret;
}
