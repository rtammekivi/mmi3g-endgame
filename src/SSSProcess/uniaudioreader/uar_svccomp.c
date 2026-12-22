/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar.h"

extern char s_0815b1b0[], s_0815b1dc[], s_0815b208[], s_0815b248[], s_0815b26c[], s_0815b2b0[], s_0815b2dc[],
    s_0815b308[], s_0815b348[], s_0815b38c[], s_0815b3b4[], s_0815b3e8[], s_0815b428[], s_0815b468[], s_0815b490[],
    s_0815b4d0[], s_0815b510[], s_0815b538[], s_0815b568[], s_0815b59c[], s_0815b5d4[], s_0815b60c[], s_0815b630[],
    s_0815b660[], s_0815b684[], s_0815b6b4[], s_0815b6e8[], s_0815b720[], s_0815b75c[], s_0815b794[];

int uarGetIndicator(struct uar *uar, int *var)
{
    int value = 0;

    if (uar == 0)
        uarError(0, 1, s_0815b1b0, s_0815b248, 2058);
    else if (var == 0)
        uarError(uar->cdispatcher, 1, s_0815b1dc, s_0815b248, 2063);
    else {
        if (StarRec_PAL_MutexWait(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, s_0815b208, s_0815b248, 2070);
        value = *var;
        if (StarRec_PAL_MutexSignal(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, s_0815b26c, s_0815b248, 2080);
    }
    return value;
}

void uarSetIndicator(struct uar *uar, int *var, int value)
{
    if (uar == 0)
        uarError(0, 1, s_0815b2b0, s_0815b248, 2119);
    else if (var == 0)
        uarError(uar->cdispatcher, 1, s_0815b2dc, s_0815b248, 2124);
    else {
        if (StarRec_PAL_MutexWait(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, s_0815b308, s_0815b248, 2131);
        *var = value;
        if (StarRec_PAL_MutexSignal(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, s_0815b348, s_0815b248, 2141);
    }
}

int uarSetStatus(struct uar *uar, unsigned int status)
{
    int ret = 0;

    if (uar == 0)
        uarError(0, 1, s_0815b38c, s_0815b248, 1939);
    else if (uar->mutexFlags == 0)
        uarError(uar->cdispatcher, 1, s_0815b3b4, s_0815b248, 1944);
    else {
        if (StarRec_PAL_MutexWait(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, s_0815b3e8, s_0815b248, 1951);
        uar->status = status;
        if (StarRec_PAL_MutexSignal(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, s_0815b428, s_0815b248, 1963);
        ret = 1;
    }
    return ret;
}

unsigned int uarGetStatus(struct uar *uar)
{
    unsigned int status = 1;

    if (uar == 0)
        uarError(0, 1, s_0815b468, s_0815b248, 1998);
    else if (uar->mutexFlags == 0)
        uarError(uar->cdispatcher, 1, s_0815b3b4, s_0815b248, 2003);
    else {
        if (StarRec_PAL_MutexWait(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, s_0815b490, s_0815b248, 2010);
        status = uar->status;
        if (StarRec_PAL_MutexSignal(uar->mutexFlags) != 0)
            uarError(uar->cdispatcher, 1, s_0815b4d0, s_0815b248, 2021);
    }
    return status;
}

void *uarMalloc(struct uar *uar, unsigned int size)
{
    void *data = 0;

    if (uar == 0)
        uarError(0, 1, s_0815b510, s_0815b248, 2374);
    else if (uar->memoryMgr == 0)
        uarError(uar->cdispatcher, 1, s_0815b538, s_0815b248, 2379);
    else if (uar->mutexMemAccess == 0)
        uarError(uar->cdispatcher, 1, s_0815b568, s_0815b248, 2384);
    else if (StarRec_PAL_MutexWait(uar->mutexMemAccess) != 0)
        uarError(uar->cdispatcher, 1, s_0815b59c, s_0815b248, 2389);
    else {
        data = MemMgr_Malloc(uar->memoryMgr, size, 0);
        if (StarRec_PAL_MutexSignal(uar->mutexMemAccess) != 0)
            uarError(uar->cdispatcher, 1, s_0815b5d4, s_0815b248, 2405);
    }
    return data;
}

void uarFree(struct uar *uar, void *data)
{
    if (uar == 0)
        uarError(0, 1, s_0815b60c, s_0815b248, 2449);
    else if (uar->memoryMgr == 0)
        uarError(uar->cdispatcher, 1, s_0815b630, s_0815b248, 2454);
    else if (data == 0)
        uarError(uar->cdispatcher, 1, s_0815b660, s_0815b248, 2459);
    else if (uar->mutexMemAccess == 0)
        uarError(uar->cdispatcher, 1, s_0815b684, s_0815b248, 2464);
    else if (StarRec_PAL_MutexWait(uar->mutexMemAccess) != 0)
        uarError(uar->cdispatcher, 1, s_0815b6b4, s_0815b248, 2469);
    else {
        MemMgr_Free__(uar->memoryMgr, &data);
        if (StarRec_PAL_MutexSignal(uar->mutexMemAccess) != 0)
            uarError(uar->cdispatcher, 1, s_0815b6e8, s_0815b248, 2484);
    }
}

int uarFreeMsgQueueSysCallMessage(struct uar *uar, struct uarSysCallMsg *msg)
{
    int ret = 1;
    unsigned int i;

    if (uar == 0) {
        ret = 0;
        uarError(0, 1, s_0815b720, s_0815b248, 1820);
    } else if (msg == 0)
        uarInfo(uar->cdispatcher, s_0815b75c);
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
            uarError(uar->cdispatcher, 1, s_0815b794, s_0815b248, 1891);
            break;
        }
        uarFree(uar, msg);
    }
    return ret;
}
