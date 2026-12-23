/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

#include <stddef.h>

struct DsrCallback {
    void *call;
    void *arg;
    int handle;
};

struct SrecCallbacks {
    int f0[182];
    struct DsrCallback slots[8];
};

struct DsrConfig {
    int f0[476];
    void *call;
    int f1908;
    void *arg;
};

extern char s_08160a10[];

int DsrF_RegisterCallbackEx(int handle, unsigned int type, void *call, void *arg) __asm__("FUN_080b026c");

int DsrF_RegisterCallbackEx(int handle, unsigned int type, void *call, void *arg)
{
    struct SrecCallbacks *srec;
    struct DsrCallback *slot;
    int off;
    int ret = DsrF_CheckState(handle, DSR_ANY_STATE);

    if (ret == 0) {
        switch (type) {
        case 136:
            srec = DSR_handles[handle]->srec;
            srec->slots[7].handle = handle;
            srec->slots[7].call = call;
            srec->slots[7].arg = arg;
            break;
        case 0:
            DSR_handles[handle]->config->call = call;
            DSR_handles[handle]->config->arg = arg;
            break;
        case 10:
            srec = DSR_handles[handle]->srec;
            off = offsetof(struct SrecCallbacks, slots[0]);
            slot = (struct DsrCallback *)((char *)srec + off);
            slot->call = call;
            slot->handle = handle;
            slot->arg = arg;
            break;
        case 2:
            srec = DSR_handles[handle]->srec;
            off = offsetof(struct SrecCallbacks, slots[1]);
            slot = (struct DsrCallback *)((char *)srec + off);
            slot->call = call;
            slot->handle = handle;
            slot->arg = arg;
            break;
        case 3:
            srec = DSR_handles[handle]->srec;
            off = offsetof(struct SrecCallbacks, slots[2]);
            slot = (struct DsrCallback *)((char *)srec + off);
            slot->call = call;
            slot->handle = handle;
            slot->arg = arg;
            break;
        case 4:
            srec = DSR_handles[handle]->srec;
            off = offsetof(struct SrecCallbacks, slots[3]);
            slot = (struct DsrCallback *)((char *)srec + off);
            slot->call = call;
            slot->handle = handle;
            slot->arg = arg;
            break;
        case 5:
            srec = DSR_handles[handle]->srec;
            off = offsetof(struct SrecCallbacks, slots[4]);
            slot = (struct DsrCallback *)((char *)srec + off);
            slot->call = call;
            slot->handle = handle;
            slot->arg = arg;
            break;
        case 6:
            srec = DSR_handles[handle]->srec;
            off = offsetof(struct SrecCallbacks, slots[5]);
            slot = (struct DsrCallback *)((char *)srec + off);
            slot->call = call;
            slot->handle = handle;
            slot->arg = arg;
            break;
        case 7:
            srec = DSR_handles[handle]->srec;
            off = offsetof(struct SrecCallbacks, slots[6]);
            slot = (struct DsrCallback *)((char *)srec + off);
            slot->call = call;
            slot->handle = handle;
            slot->arg = arg;
            break;
        default:
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160a10);
            ret = 21;
            break;
        }
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
