/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

struct DsrQueue {
    int f0[6];
    int (*alloc)(void *queue, int type, void **msg, int size);
    int (*put)(void *queue, void *msg, int timeout);
};

int StarRec_PAL_ThreadWait(void *thread, int *status);
int StarRec_PAL_ThreadDeInit(void **thread);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_TimerDeInit(void **timer);
int StarRec_PAL_TimerUninitializeTiming(void);
int StarRec_PAL_fclose(void *file);
int StarRec_PAL_remove(const char *name);
int AmxSvcComp_RemoveOutputChannel(int comp, void *channel) __asm__("FUN_0806fad0");
int DsrF_GetStarRecStatus(int handle, u16 *state) __asm__("FUN_080aee18");
int DsrF_AbortRecog(int handle) __asm__("FUN_080ad894");
int DsrF_AbortEnroll(int handle) __asm__("FUN_080af980");
int DsrF_SetParam(int handle, int no, ...) __asm__("FUN_080aa180");
int DsrF_Abort(int handle) __asm__("FUN_080afa84");
int StarRec_Pdb_DeInit(void **pdb) __asm__("FUN_080a4a08");
int SSDsr_Destroy(struct SSDsr **handle) __asm__("FUN_080e6d44");

extern char s_08166660[];

int SSDsr_Destroy(struct SSDsr **handle)
{
    int ret = 0;
    struct SSDsr *dsr;
    struct SSDsr *service;
    void *msg;
    int audioStatus;
    int eventStatus;
    struct { u16 state; } s;

    if (handle == 0 || *handle == 0) {
        ret = 1;
        goto out;
    }
    dsr = *handle;
    service = dsr;
    msg = 0;

    if (dsr->audio != 0 && dsr->f56[0] != 0) {
        ((struct DsrQueue *)dsr->audio)->alloc(dsr->audio, 7, &msg, 0);
        ((struct DsrQueue *)dsr->audio)->put(dsr->audio, msg, 100);
    }
    if (service->f56[0] != 0)
        StarRec_PAL_ThreadWait((void *)service->f56[0], &audioStatus);
    if (service->f56[1] != 0)
        StarRec_PAL_ThreadWait((void *)service->f56[1], &eventStatus);
    if (service->sema != 0)
        StarRec_PAL_SemaDeInit(&service->sema);
    if (service->resetSema != 0)
        StarRec_PAL_SemaDeInit(&service->resetSema);
    if (service->resetLock != 0)
        StarRec_PAL_MutexDeInit(&service->resetLock);
    if (service->f96 != 0)
        StarRec_PAL_MutexDeInit((void **)&service->f96);
    if (service->sdtLock != 0)
        StarRec_PAL_MutexDeInit(&service->sdtLock);
    if (service->eventLock != 0)
        StarRec_PAL_MutexDeInit(&service->eventLock);
    if (service->audioLock != 0)
        StarRec_PAL_MutexDeInit(&service->audioLock);
    if (service->lock != 0)
        StarRec_PAL_MutexDeInit(&service->lock);
    if (service->file != 0)
        StarRec_PAL_fclose(service->file);
    if (service->fileLock != 0)
        StarRec_PAL_MutexDeInit(&service->fileLock);
    if (service->respLock != 0)
        StarRec_PAL_MutexDeInit(&service->respLock);
    if (service->timer != 0) {
        if (StarRec_PAL_TimerDeInit(&service->timer) == 0)
            service->timer = 0;
    }
    if (service->timerLock != 0)
        StarRec_PAL_MutexDeInit(&service->timerLock);
    if (service->f164[0] == 1) {
        if (StarRec_PAL_TimerUninitializeTiming() == 0)
            service->f164[0] = 0;
    }
    if (service->errorMsg != 0)
        dynstring_deInit(&service->errorMsg);
    if (service->id != 0)
        dynstring_deInit(&service->id);
    if (service->paramFile != 0)
        StarRec_PAL_fclose(service->paramFile);
    if (service->f164[1] != 0) {
        internStarRec_PAL_free((void *)service->f164[1]);
        service->f164[1] = 0;
    }
    StarRec_PAL_ThreadDeInit((void **)&dsr->f56[0]);
    StarRec_PAL_ThreadDeInit((void **)&dsr->f56[1]);
    if (dsr->handle >= 0) {
        DsrF_GetStarRecStatus(dsr->handle, &s.state);
        if (s.state == 5 || s.state == 10 || s.state == 12) {
            DsrF_AbortRecog(dsr->handle);
            DsrF_SetParam(dsr->handle, 0x113, s_08166660);
            if (dsr->f128[0] != 0)
                StarRec_PAL_remove((const char *)dsr->f128[0]);
        }
        if (DsrF_GetStarRecStatus(dsr->handle, &s.state) == 0) {
            if (s.state == 14 || s.state == 11 || s.state == 13 || s.state == 15)
                DsrF_AbortEnroll(dsr->handle);
        }
        if (dsr->pdb != 0)
            StarRec_Pdb_DeInit(&dsr->pdb);
        DsrF_Abort(dsr->handle);
    }
    if (dsr->f128[0] != 0) {
        internStarRec_PAL_free((void *)dsr->f128[0]);
        dsr->f128[0] = 0;
    }
    if (dsr->audio != 0)
        AmxSvcComp_RemoveOutputChannel(dsr->f4, dsr->audio);
    if (dsr->response != 0)
        GCFStruct_FreeGCFStruct(dsr->response);
    if (dsr->f128[1] != 0) {
        internStarRec_PAL_free((void *)dsr->f128[1]);
        dsr->f128[1] = 0;
    }
    if (dsr->f128[2] != 0) {
        internStarRec_PAL_free((void *)dsr->f128[2]);
        dsr->f128[2] = 0;
    }
    if (dsr->f128[3] != 0) {
        internStarRec_PAL_free((void *)dsr->f128[3]);
        dsr->f128[3] = 0;
    }
    if (dsr->f128[4] != 0) {
        internStarRec_PAL_free((void *)dsr->f128[4]);
        dsr->f128[4] = 0;
    }
    dsr->audio = 0;
    dsr->event = 0;
    dsr->router = 0;
    dsr->f16[2] = 0;
    dsr->response = 0;
    dsr->errorMsg = 0;
    dsr->id = 0;
    dsr->file = 0;
    dsr->paramFile = 0;
    dsr->f128[0] = 0;
    dsr->f164[1] = 0;
    dsr->params = 0;
    dsr->detected = 0;
    dsr->confirmed = 0;
    dsr->closed = 0;
    dsr->busy = 0;
    dsr->training = 0;
    dsr->f192 = 0;
    dsr->audioState = 0;
    dsr->f200[0] = 0;
    dsr->f200[1] = 0;
    dsr->f40 = 0;
    dsr->timer = 0;
    dsr->f164[0] = 0;
    dsr->timerStarted = 0;
    dsr->monitorWrite = 0;
    dsr->grammars = 0;
    internStarRec_PAL_free(dsr);
    dsr = 0;
    *handle = dsr;
    ret = 0;
out:
    return ret;
}
