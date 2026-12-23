/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_SemaWait(void *sema);
int SSDsr_SetTimer(struct SSDsr *dsr, void *call, void *arg) __asm__("FUN_080e6698");
int SSDsr_Finish(struct SSDsr *dsr) __asm__("FUN_080e9970");
int SSDsr_IsRecogResultActive(struct SSDsr *dsr, int *active) __asm__("FUN_080e8898");
int SSDsr_Reset(struct SSDsr *dsr) __asm__("FUN_080e9bc0");

extern char s_08169044[], s_08169068[], s_081690b4[], s_081690f4[], s_08169144[], s_08169180[], s_081691bc[];

int SSDsr_Reset(struct SSDsr *handle)
{
    struct SSDsr *dsr;
    int active = 1;
    int err;

    if (handle == 0)
        return 1;
    dsr = handle;
    if (dsr->handle >= 0) {
        if (dsr->timerStarted > 0)
            SSDsr_SetTimer(dsr, 0, 0);
        if (SSDsr_Finish(dsr) != 0 && dsr->router != 0)
            CDispatcher_SendError2Router(dsr->router, s_08169044);
    }
    if (dsr->resetLock != 0) {
        if (StarRec_PAL_MutexWait(dsr->resetLock) != 0) {
            if (dsr->router != 0)
                CDispatcher_SendError2Router(dsr->router, s_08169068);
        } else {
            err = SSDsr_IsRecogResultActive(dsr, &active);
            if (err != 0) {
                if (dsr->router != 0)
                    CDispatcher_SendError2Router(dsr->router, s_081690b4);
                if (StarRec_PAL_MutexSignal(dsr->resetLock) != 0 && dsr->router != 0)
                    CDispatcher_SendError2Router(dsr->router, s_081690f4);
            } else if (active == 1) {
                if (StarRec_PAL_SemaInit(&dsr->resetSema, 0) != 0) {
                    dsr->resetSema = 0;
                    if (StarRec_PAL_MutexSignal(dsr->resetLock) != 0 && dsr->router != 0)
                        CDispatcher_SendError2Router(dsr->router, s_081690f4);
                    if (dsr->router != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08169144);
                    return 0;
                }
                if (StarRec_PAL_MutexSignal(dsr->resetLock) != 0 && dsr->router != 0)
                    CDispatcher_SendError2Router(dsr->router, s_081690f4);
                if (StarRec_PAL_SemaWait(dsr->resetSema) != 0 && dsr->router != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08169180);
                if (StarRec_PAL_MutexWait(dsr->resetLock) != 0 && dsr->router != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08169068);
                if (StarRec_PAL_SemaDeInit(&dsr->resetSema) != 0 && dsr->router != 0)
                    CDispatcher_SendError2Router(dsr->router, s_081691bc);
                if (StarRec_PAL_MutexSignal(dsr->resetLock) != 0 && dsr->router != 0)
                    CDispatcher_SendError2Router(dsr->router, s_081690f4);
            } else {
                if (StarRec_PAL_MutexSignal(dsr->resetLock) != 0 && dsr->router != 0)
                    CDispatcher_SendError2Router(dsr->router, s_081690f4);
            }
        }
    }
    return 0;
}
