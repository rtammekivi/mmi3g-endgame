/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar.h"

#define UAR_FILE "sss/SW/uniaudioreader/uar_svccomp.c"

int uarGetIndicator(struct uar *uar, int *var)
{
    int value = 0;

    if (uar == 0)
        uarError(0, 1, "uarGetIndicator(), invalid parameter \"uar\"", UAR_FILE, 2058);
    else if (var == 0)
        uarError(uar->cdispatcher, 1, "uarGetIndicator(), invalid parameter \"var\"", UAR_FILE, 2063);
    else {
        if (StarRec_PAL_MutexWait(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, "uarGetIndicator(), function call StarRec_PAL_MutexWait() failed", UAR_FILE,
                     2070);
        value = *var;
        if (StarRec_PAL_MutexSignal(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, "uarGetIndicator(), function call StarRec_PAL_MutexSignal() failed", UAR_FILE,
                     2080);
    }
    return value;
}

void uarSetIndicator(struct uar *uar, int *var, int value)
{
    if (uar == 0)
        uarError(0, 1, "uarSetIndicator(), invalid parameter \"uar\"", UAR_FILE, 2119);
    else if (var == 0)
        uarError(uar->cdispatcher, 1, "uarSetIndicator(), invalid parameter \"var\"", UAR_FILE, 2124);
    else {
        if (StarRec_PAL_MutexWait(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, "uarSetIndicator(), function call StarRec_PAL_MutexWait() failed", UAR_FILE,
                     2131);
        *var = value;
        if (StarRec_PAL_MutexSignal(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, "uarSetIndicator(), function call StarRec_PAL_MutexSignal() failed", UAR_FILE,
                     2141);
    }
}

int uarSetStatus(struct uar *uar, unsigned int status)
{
    int ret = 0;

    if (uar == 0)
        uarError(0, 1, "uarSetStatus(), invalid parameter \"uar\"", UAR_FILE, 1939);
    else if (uar->mutexFlags == 0)
        uarError(uar->cdispatcher, 1, "uarGetStatus(), invalid parameter \"uar->mutexFlags\"", UAR_FILE, 1944);
    else {
        if (StarRec_PAL_MutexWait(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, "uarSetStatus(), function call StarRec_PAL_MutexWait() failed", UAR_FILE,
                     1951);
        uar->status = status;
        if (StarRec_PAL_MutexSignal(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, "uarSetStatus(), function call StarRec_PAL_MutexSignal() failed", UAR_FILE,
                     1963);
        ret = 1;
    }
    return ret;
}

unsigned int uarGetStatus(struct uar *uar)
{
    unsigned int status = 1;

    if (uar == 0)
        uarError(0, 1, "uarGetStatus(), invalid parameter \"uar\"", UAR_FILE, 1998);
    else if (uar->mutexFlags == 0)
        uarError(uar->cdispatcher, 1, "uarGetStatus(), invalid parameter \"uar->mutexFlags\"", UAR_FILE, 2003);
    else {
        if (StarRec_PAL_MutexWait(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, "uarGetStatus(), function call StarRec_PAL_MutexWait() failed", UAR_FILE,
                     2010);
        status = uar->status;
        if (StarRec_PAL_MutexSignal(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, "uarGetStatus(), function call StarRec_PAL_MutexSignal() failed", UAR_FILE,
                     2021);
    }
    return status;
}

void *uarMalloc(struct uar *uar, unsigned int size)
{
    void *data = 0;

    if (uar == 0)
        uarError(0, 1, "uarMalloc(), invalid parameter \"uar\"", UAR_FILE, 2374);
    else if (uar->memoryMgr == 0)
        uarError(uar->cdispatcher, 1, "uarMalloc(), invalid parameter \"uar->memoryMgr\"", UAR_FILE, 2379);
    else if (uar->mutexMemAccess == 0)
        uarError(uar->cdispatcher, 1, "uarMalloc(), invalid parameter \"uar->cdispatcher\"", UAR_FILE, 2384);
    else if (StarRec_PAL_MutexWait(uar->mutexMemAccess) != 0)
        uarError(uar->cdispatcher, 1, "uarMalloc(), function StarRec_PAL_MutexWait() failed", UAR_FILE, 2389);
    else {
        data = MemMgr_Malloc(uar->memoryMgr, size, 0);
        if (StarRec_PAL_MutexSignal(uar->mutexMemAccess) != 0)
            uarError(uar->cdispatcher, 1, "uarMalloc(), function StarRec_PAL_MutexSignal() failed", UAR_FILE, 2405);
    }
    return data;
}

void uarFree(struct uar *uar, void *data)
{
    if (uar == 0)
        uarError(0, 1, "uarFree(), invalid parameter \"uar\"", UAR_FILE, 2449);
    else if (uar->memoryMgr == 0)
        uarError(uar->cdispatcher, 1, "uarFree(), invalid parameter \"uar->memoryMgr\"", UAR_FILE, 2454);
    else if (data == 0)
        uarError(uar->cdispatcher, 1, "uarFree(), invalid parameter \"data\"", UAR_FILE, 2459);
    else if (uar->mutexMemAccess == 0)
        uarError(uar->cdispatcher, 1, "uarFree(), invalid parameter \"uar->cdispatcher\"", UAR_FILE, 2464);
    else if (StarRec_PAL_MutexWait(uar->mutexMemAccess) != 0)
        uarError(uar->cdispatcher, 1, "uarFree(), function StarRec_PAL_MutexWait() failed", UAR_FILE, 2469);
    else {
        MemMgr_Free__(uar->memoryMgr, &data);
        if (StarRec_PAL_MutexSignal(uar->mutexMemAccess) != 0)
            uarError(uar->cdispatcher, 1, "uarFree(), function StarRec_PAL_MutexSignal() failed", UAR_FILE, 2484);
    }
}

int uarFreeMsgQueueSysCallMessage(struct uar *uar, struct uarSysCallMsg *msg)
{
    int ret = 1;
    unsigned int i;

    if (uar == 0) {
        ret = 0;
        uarError(0, 1, "uarFreeMsgQueueSysCallMessage(), invalid parameter \"uar\"", UAR_FILE, 1820);
    } else if (msg == 0)
        uarInfo(uar->cdispatcher, "uarFreeMsgQueueSysCallMessage(), no message to delete");
    else {
        switch (msg->type) {
        case 0:
        case 1:
            if (msg->u.play.files != 0) {
                for (i = 0; i < msg->u.play.count; i++) {
                    if (msg->u.play.files[i] != 0) {
                        uarFree(uar, msg->u.play.files[i]);
                        msg->u.play.files[i] = 0;
                    }
                }
                uarFree(uar, msg->u.play.files);
                msg->u.play.files = 0;
            }
            break;
        case 2:
        case 3:
        case 4:
            break;
        default:
            ret = 0;
            uarError(uar->cdispatcher, 1, "uarFreeMsgQueueSysCallMessage(), invalid message type", UAR_FILE, 1891);
            break;
        }
        uarFree(uar, msg);
    }
    return ret;
}
