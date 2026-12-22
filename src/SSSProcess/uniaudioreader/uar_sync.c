/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar.h"

#define UAR_FILE "sss/SW/uniaudioreader/uar_sync.c"


int uarSyncInit(struct uarSync **syncHandle, int count)
{
    int ret = 1;
    struct uarSync *sync;

    if (syncHandle == 0) {
        uarError(0, 1, "uarSyncInit(), invalid parameter \"syncHandle\"", UAR_FILE, 88);
        ret = 0;
    } else if (*syncHandle != 0) {
        uarError(0, 1, "uarSyncInit(), invalid parameter \"*syncHandle\"", UAR_FILE, 94);
        ret = 0;
    } else {
        sync = internStarRec_PAL_malloc(sizeof(struct uarSync));
        if (sync == 0) {
            uarError(0, 1, "uarSyncInit(), function call StarRec_PAL_malloc() failed", UAR_FILE, 106);
            ret = 0;
        } else {
            sync->sema = 0;
            sync->mutex = 0;
            if (StarRec_PAL_SemaInit(&sync->sema, count) != 0) {
                uarError(0, 1, "uarSyncInit(), function call StarRec_PAL_SemaInit() failed", UAR_FILE, 119);
                ret = 0;
            } else if (StarRec_PAL_MutexInit(&sync->mutex) != 0) {
                uarError(0, 1, "uarSyncInit(), function call StarRec_PAL_MutexInit() failed", UAR_FILE, 125);
                ret = 0;
            } else
                sync->count = 0;
        }
        *syncHandle = sync;
    }
    return ret;
}

int uarSyncDeInit(struct uarSync **syncHandle)
{
    int ret = 1;
    struct uarSync *sync;

    if (syncHandle == 0) {
        uarError(0, 1, "uarSyncDeInit(), invalid parameter \"synchHandle\"", UAR_FILE, 173);
        ret = 0;
    } else if (*syncHandle == 0) {
        uarError(0, 1, "uarSyncDeInit(), invalid parameter \"*synchHandle\"", UAR_FILE, 179);
        ret = 0;
    } else {
        sync = *syncHandle;
        if (sync->sema != 0 && StarRec_PAL_SemaDeInit(&sync->sema) != 0) {
            uarError(0, 1, "uarSyncDeInit(), function call StarRec_PAL_SemaDeInit() failed", UAR_FILE, 193);
            ret = 0;
        }
        if (sync->mutex != 0 && StarRec_PAL_MutexDeInit(&sync->mutex) != 0) {
            uarError(0, 1, "uarSyncDeInit(), function call StarRec_PAL_MutexDeInit() failed", UAR_FILE, 203);
            ret = 0;
        }
        internStarRec_PAL_free(sync);
        sync = 0;
        *syncHandle = sync;
    }
    return ret;
}

int uarSyncAction(struct uarSync *handle, int action)
{
    int ret = 1;
    int ok = 1;
    struct uarSync *syncHandle = handle;

    if (syncHandle == 0) {
        uarError(0, 1, "uarSyncAction(), invalid parameter \"syncHandle\"", UAR_FILE, 253);
        ret = 0;
    } else if (action == 0) {
        if (StarRec_PAL_SemaWait(syncHandle->sema) != 0) {
            ret = 0;
            uarError(0, 1, "uarSyncAction(), function call StarRec_PAL_SemaWait(1) failed", UAR_FILE, 267);
        } else if (StarRec_PAL_MutexWait(syncHandle->mutex) != 0) {
            ret = 0;
            uarError(0, 1, "uarSyncAction(), function call StarRec_PAL_MutexWait(1) failed", UAR_FILE, 273);
        } else {
            syncHandle->count--;
            if (StarRec_PAL_MutexSignal(syncHandle->mutex) != 0) {
                ret = 0;
                uarError(0, 1, "uarSyncAction(), function call StarRec_PAL_MutexSignal(1) failed", UAR_FILE, 283);
            }
        }
    } else if (action == 1) {
        if (StarRec_PAL_MutexWait(syncHandle->mutex) != 0) {
            ret = 0;
            uarError(0, 1, "uarSyncAction(), function call StarRec_PAL_MutexWait(2) failed", UAR_FILE, 299);
        } else {
            syncHandle->count++;
            if (StarRec_PAL_SemaSignal(syncHandle->sema) != 0) {
                ret = 0;
                uarError(0, 1, "uarSyncAction(), function call StarRec_PAL_SemaSignal() failed", UAR_FILE, 309);
            }
            if (StarRec_PAL_MutexSignal(syncHandle->mutex) != 0) {
                ret = 0;
                uarError(0, 1, "uarSyncAction(), function call StarRec_PAL_MutexSignal(2) failed", UAR_FILE, 316);
            }
        }
    } else if (action == 2) {
        while (ok == 1 && syncHandle->count > 0) {
            if (StarRec_PAL_SemaWait(syncHandle->sema) != 0) {
                ret = 0;
                ok = 0;
                uarError(0, 1, "uarSyncAction(), function call StarRec_PAL_SemaWait(2) failed", UAR_FILE, 334);
            } else if (StarRec_PAL_MutexWait(syncHandle->mutex) != 0) {
                ret = 0;
                ok = 0;
                uarError(0, 1, "uarSyncAction(), function call StarRec_PAL_MutexWait(3) failed", UAR_FILE, 340);
            } else {
                syncHandle->count--;
                if (StarRec_PAL_MutexSignal(syncHandle->mutex) != 0) {
                    ret = 0;
                    ok = 0;
                    uarError(0, 1, "uarSyncAction(), function call StarRec_PAL_MutexSignal(3) failed", UAR_FILE, 350);
                }
            }
        }
    } else {
        ret = 0;
        uarError(0, 1, "uarSyncAction(), invalid action type", UAR_FILE, 362);
    }
    return ret;
}
