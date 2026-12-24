/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
char *StarRec_PAL_strcpy(char *dst, const char *src);
int StarRec_PAL_fclose(void *file);
int StarRec_PAL_remove(const char *name);
int FileExtension_Check(const char *name, const char *ext);
int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int RecogFile_Close(void **file) __asm__("FUN_080f2484");
int RecogFile_OpenWrite(void **file, const char *name, void *router) __asm__("FUN_080f266c");
int DsrF_SetParam(int handle, int no, ...) __asm__("FUN_080aa180");
int DsrF_GetStarRecStatus(int handle, u16 *state) __asm__("FUN_080aee18");
int DsrF_StartRecog(int handle) __asm__("FUN_080ad090");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
void SSDsr_EventCallback(int handle, int type, struct DsrFrame *frame, struct SSDsr *dsr) __asm__("FUN_080e946c");
int SSDsr_StartRecog(struct SSDsr *dsr, const char *rules, int max_results, int init_timeout, int fin_timeout,
    int max_timeout, const char *file, int training) __asm__("FUN_080e8be8");

extern char s_081682a0[], s_081682c8[], s_081682f8[], s_08168300[], s_08168324[], s_08168338[], s_08168360[];
extern char s_08168380[], s_081683a8[], s_081683d4[], s_081683fc[], s_08168404[], s_08168434[], s_08168454[];
extern char s_0816849c[], s_081684e8[], s_0816850c[], s_08168548[], s_08168588[], s_081685c4[], s_08168600[];
extern char s_08168638[];

static inline int SSDsr_SignalizeStartAMXAudioInput(void *handle)
{
    struct SSDsr *dsr = handle;
    int ret = 0;

    if (dsr == 0) {
        ret = DSR_ERROR;
    } else if (dsr->audioLock == 0) {
        ret = DSR_ERROR;
    } else if (dsr->f4 == 0) {
        ret = DSR_ERROR;
    } else if (dsr->audio == 0) {
        ret = DSR_ERROR;
    } else if (dsr->audio->control == 0) {
        ret = DSR_ERROR;
    } else if (StarRec_PAL_MutexWait(dsr->audioLock) != 0) {
        ret = DSR_ERROR;
    } else {
        if (dsr->audioState == 0) {
            if (dsr->audio->control(dsr->audio, 0, 0) != 0)
                ret = DSR_ERROR;
            else
                dsr->audioState = 1;
        }
        StarRec_PAL_MutexSignal(dsr->audioLock);
    }
    return ret;
}

int SSDsr_StartRecog(struct SSDsr *dsr, const char *rules, int max_results, int init_timeout, int fin_timeout,
    int max_timeout, const char *file, int training)
{
    int err = 0;
    char *path = 0;
    struct { u16 state; } s;
    int vqv = 0;

    if (dsr == 0)
        return 3;
    if (max_results <= 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081682a0, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081683a8);
        return 3;
    }
    if (file == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081682c8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081683a8);
        return 3;
    }
    if (StarRec_PAL_strlen(file) != 0) {
        if (StarRec_PAL_strcmp(file, (const char *)dsr->f128[1]) != 0) {
            if (FileExtension_Check(file, s_081682f8) == 1) {
                if (dsr->vqv != 0)
                    RecogFile_Close(&dsr->vqv);
                if (RecogFile_OpenWrite(&dsr->vqv, file, dsr->router) != 1) {
                    if (SSDsr_SetErrorMsg(dsr, s_08168300, file) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_081683a8);
                    return 3;
                }
            }
            if (dsr->vqv == 0) {
                if (SS_GetFilePath(dsr->router, s_08168324, file, &path) != 1) {
                    if (SSDsr_SetErrorMsg(dsr, s_08168338, file) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_081683a8);
                    SS_FreePath(path);
                    return 3;
                }
            }
        } else {
            vqv = 1;
        }
    }
    dsr->f16[3] = max_results;
    if (rules != 0) {
        if (DsrF_SetParam(dsr->handle, 0x105, rules) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_081683a8);
            SS_FreePath(path);
            return 3;
        }
    }
    if (init_timeout >= 0) {
        if (DsrF_SetParam(dsr->handle, 0x107, init_timeout) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_081683a8);
            SS_FreePath(path);
            return 3;
        }
    }
    if (max_timeout >= 0) {
        if (DsrF_SetParam(dsr->handle, 0x10b, max_timeout) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_081683a8);
            SS_FreePath(path);
            return 3;
        }
    }
    if (training == 0) {
        if (fin_timeout >= 0) {
            if (DsrF_SetParam(dsr->handle, 0x108, fin_timeout) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_081683a8);
                SS_FreePath(path);
                return 3;
            }
        }
    } else {
        if (fin_timeout >= 0) {
            if (DsrF_SetParam(dsr->handle, 0x10d, fin_timeout) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_081683a8);
                SS_FreePath(path);
                return 3;
            }
        }
    }
    if (DsrF_GetStarRecStatus(dsr->handle, &s.state) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_08168360);
        SS_FreePath(path);
        return 3;
    }
    if (path != 0) {
        if (StarRec_PAL_strlen(path) != 0) {
            if (s.state == 3 || s.state == 4 || s.state == 14 || s.state == 11 || s.state == 13) {
                if (dsr->f128[0] != 0) {
                    internStarRec_PAL_free((void *)dsr->f128[0]);
                    dsr->f128[0] = 0;
                }
                if (StarRec_PAL_MutexWait(dsr->lock) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_08168380, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_081683a8);
                }
                StarRec_PAL_remove(path);
                if (StarRec_PAL_MutexSignal(dsr->lock) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_081683d4, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_081683a8);
                }
                if (DsrF_SetParam(dsr->handle, 0x113, path) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_081683a8);
                    SS_FreePath(path);
                    return 3;
                }
            } else {
                if (SSDsr_SetErrorMsg(dsr, s_08168404, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_081683a8);
                SS_FreePath(path);
                return 3;
            }
            dsr->f128[0] = (int)internStarRec_PAL_malloc(StarRec_PAL_strlen(path) + 1);
            if (dsr->f128[0] == 0) {
                if (SSDsr_SetErrorMsg(dsr, s_08168434, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_081683a8);
                SS_FreePath(path);
                return 3;
            }
            StarRec_PAL_strcpy((char *)dsr->f128[0], path);
        }
        SS_FreePath(path);
    } else if (vqv == 1) {
        if (StarRec_PAL_MutexWait(dsr->audioLock) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_08168454, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_081683a8);
        }
        if (dsr->f200[0] == 0) {
            if (DsrF_SetParam(dsr->handle, 30000, 1) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_081683a8);
                return 3;
            }
        } else {
            if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816849c, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_081683a8);
            }
            if (SSDsr_SetErrorMsg(dsr, s_081684e8, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_081683a8);
            return 3;
        }
        dsr->f200[0] = 1;
        if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816849c, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_081683a8);
        }
    }
    err = DsrF_StartRecog(dsr->handle);
    if (err != 0) {
        if (dsr->f128[0] != 0) {
            internStarRec_PAL_free((void *)dsr->f128[0]);
            dsr->f128[0] = 0;
        }
        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081683a8);
        if ((vqv == 1) & (dsr->f200[0] == 1)) {
            DsrF_SetParam(dsr->handle, 30000, 0);
            dsr->f200[0] = 0;
        }
        return 3;
    }
    dsr->event = 0;
    dsr->f16[1] = 0;
    dsr->f16[0] = 0;
    if (training == 0) {
        dsr->eventValue = 0;
        if (SSDsr_RegisterDSRCallbackEventChange(dsr, SSDsr_EventCallback, dsr) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_081683a8);
            if ((vqv == 1) & (dsr->f200[0] == 1)) {
                DsrF_SetParam(dsr->handle, 30000, 0);
                dsr->f200[0] = 0;
            }
            return 3;
        }
        if (dsr->vqv != 0) {
            if (DsrF_RegisterCallbackEx(dsr->handle, 7, SSDsr_RecogCallback, dsr) != 0)
                CDispatcher_SendError2Router(dsr->router, s_0816850c);
        } else {
            if (DsrF_RegisterCallbackEx(dsr->handle, 7, 0, 0) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08168548);
        }
    }
    if (SSDsr_SignalizeStartAMXAudioInput(dsr) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08168588, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081683a8);
        CDispatcher_SendError2Router(dsr->router, s_081685c4);
    }
    if (StarRec_PAL_MutexWait(dsr->fileLock) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08168600, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081683a8);
    }
    if (dsr->file != 0) {
        StarRec_PAL_fclose(dsr->file);
        dsr->file = 0;
    }
    if (StarRec_PAL_MutexSignal(dsr->fileLock) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08168638, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081683a8);
    }
    if (StarRec_PAL_MutexWait(dsr->lock) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08168380, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081683a8);
    }
    if (dsr->started != 3) {
        if (training == 0)
            dsr->started = 1;
        else
            dsr->started = 0;
    }
    if (StarRec_PAL_MutexSignal(dsr->lock) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081683d4, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081683a8);
    }
    return 0;
}
