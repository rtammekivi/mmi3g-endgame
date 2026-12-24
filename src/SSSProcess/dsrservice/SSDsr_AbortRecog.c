/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int StarRec_PAL_fclose(void *file);
int StarRec_PAL_remove(const char *name);
int RecogFile_Close(void **file) __asm__("FUN_080f2484");
int DsrF_SetParam(int handle, int no, ...) __asm__("FUN_080aa180");
int DsrF_GetStarRecStatus(int handle, u16 *state) __asm__("FUN_080aee18");
int DsrF_AbortRecog(int handle) __asm__("FUN_080ad894");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");

extern char s_08166660[], s_08168184[], s_08168198[], s_08168380[], s_081683d4[], s_081683fc[], s_08168bbc[];
extern char s_08168be0[], s_08168bfc[], s_08168c38[], s_08168c74[], s_08168cac[], s_08168ce8[], s_08168d38[];
extern char s_08168d88[], s_08168db4[];

int SSDsr_AbortRecog(struct SSDsr *dsr)
{
    struct { u16 state; } s;

    if (dsr == 0)
        return 3;
    if (dsr->handle < 0)
    {
        if (SSDsr_SetErrorMsg(dsr, s_08168bbc, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08168db4);
        return 3;
    }
    if (StarRec_PAL_MutexWait(dsr->lock) != 0)
    {
        if (SSDsr_SetErrorMsg(dsr, s_08168380, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08168db4);
        return 3;
    }
    if (dsr->started == 1) {
        dsr->started = 0;
        if (dsr->resultState == 1) {
            dsr->resultState = 3;
            if (StarRec_PAL_SemaSignal(dsr->sema) != 0) {
                if (StarRec_PAL_MutexSignal(dsr->lock) != 0)
                {
                    if (SSDsr_SetErrorMsg(dsr, s_08168be0, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_08168db4);
                    return 3;
                }
                {
                    if (SSDsr_SetErrorMsg(dsr, s_08168d88, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_08168db4);
                    return 3;
                }
            }
        }
        if (dsr->handle >= 0) {
            if (DsrF_GetStarRecStatus(dsr->handle, &s.state) != 0) {
                if (StarRec_PAL_MutexSignal(dsr->lock) != 0)
                {
                    if (SSDsr_SetErrorMsg(dsr, s_081683d4, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_08168db4);
                    return 3;
                }
                {
                    if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_08168db4);
                    return 3;
                }
            }
            if (s.state == 5 || s.state == 10 || s.state == 12) {
                if (DsrF_AbortRecog(dsr->handle) != 0) {
                    if (StarRec_PAL_MutexSignal(dsr->lock) != 0)
                    {
                        if (SSDsr_SetErrorMsg(dsr, s_081683d4, 0) != 1)
                            CDispatcher_SendError2Router(dsr->router, s_08168db4);
                        return 3;
                    }
                    {
                        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                            CDispatcher_SendError2Router(dsr->router, s_08168db4);
                        return 3;
                    }
                }
                if (SSDsr_SendEvent2Router(dsr, s_08168184) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_08168198);
                if (DsrF_GetStarRecStatus(dsr->handle, &s.state) != 0) {
                    CDispatcher_SendError2Router(dsr->router, s_08168bfc);
                } else if (s.state == 3 || s.state == 4 || s.state == 14 || s.state == 11 || s.state == 13) {
                    if (DsrF_SetParam(dsr->handle, 0x113, s_08166660) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08168c38);
                    else if (dsr->f128[0] != 0)
                        StarRec_PAL_remove((char *)dsr->f128[0]);
                }
            }
            if (dsr->audioState == 1) {
                StarRec_PAL_MutexWait(dsr->fileLock);
                if (dsr->file == 0) {
                    if (dsr->audio->control(dsr->audio, 2, 0) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08168c74);
                    else
                        dsr->audioState = 0;
                }
                StarRec_PAL_MutexSignal(dsr->fileLock);
            }
            if (DsrF_RegisterCallbackEx(dsr->handle, 0, 0, 0) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08168cac);
            if (DsrF_RegisterCallbackEx(dsr->handle, 7, 0, 0) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08168cac);
            if (dsr->vqv != 0)
                RecogFile_Close(&dsr->vqv);
            if (dsr->f200[0] == 1) {
                if (DsrF_SetParam(dsr->handle, 30000, 0) != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08168ce8);
                else
                    dsr->f200[0] = 0;
            }
            if (dsr->f200[1] == 1) {
                if (DsrF_SetParam(dsr->handle, 30001, 0) != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08168d38);
                else
                    dsr->f200[1] = 0;
            }
        }
    } else if (dsr->started == 2) {
        if (dsr->resultState == 1) {
            dsr->started = 0;
            dsr->resultState = 3;
            if (StarRec_PAL_SemaSignal(dsr->sema) != 0) {
                if (StarRec_PAL_MutexSignal(dsr->lock) != 0)
                {
                    if (SSDsr_SetErrorMsg(dsr, s_081683d4, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_08168db4);
                    return 3;
                }
                {
                    if (SSDsr_SetErrorMsg(dsr, s_08168d88, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_08168db4);
                    return 3;
                }
            }
        }
    }
    if (dsr->resultState == 2)
        dsr->resultState = 3;
    if (StarRec_PAL_MutexSignal(dsr->lock) != 0)
    {
        if (SSDsr_SetErrorMsg(dsr, s_081683d4, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08168db4);
        return 3;
    }
    StarRec_PAL_MutexWait(dsr->fileLock);
    if (dsr->file != 0) {
        StarRec_PAL_fclose(dsr->file);
        dsr->file = 0;
    }
    if (dsr->recording != 0)
        RecogFile_Close(&dsr->recording);
    StarRec_PAL_MutexSignal(dsr->fileLock);
    return 0;
}
