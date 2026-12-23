/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

struct PdbInit {
    int f0;
    int f4;
    int handle;
};

int StarRec_PAL_strlen(const char *s);
int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int StarRec_Pdb_Init(void **pdb, struct PdbInit *init) __asm__("FUN_080a49a4");
int DsrF_Initialize(void) __asm__("FUN_080ac104");
int DsrF_GetStarRecStatus(int handle, short *state) __asm__("FUN_080aee18");
int DsrF_AbortEnroll(int handle) __asm__("FUN_080af980");
int DsrF_GetParam(int handle, int no, ...) __asm__("FUN_080aacb0");
int DsrF_SetParams(int handle, const char *params) __asm__("FUN_080a99f8");
int DsrF_LoadParams(int handle) __asm__("FUN_080aaf0c");
int DsrF_LoadApplicationData(int handle, int *info) __asm__("FUN_080ab304");
int DsrF_SetAdaptiveParams(int handle, void *params, u16 *size) __asm__("FUN_080ab6d4");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int SSDsr_Finish(struct SSDsr *dsr) __asm__("FUN_080e9970");
int SSDSR_GetGrammarMMAPPath(struct SSDsr *dsr, void *mgr, const char *name, char **path)
    __asm__("FUN_080e6b40");
int SSDsr_Initialize(const char *brd, const char *ard, struct SSDsr *dsr) __asm__("FUN_080e9d74");

extern char s_081683fc[], s_081691f8[], s_08169224[], s_0816924c[], s_08169270[], s_08169294[], s_081692d0[];
extern char s_0816930c[], s_0816932c[], s_0816934c[], s_08169380[], s_081693ac[], s_081693d8[], s_081693e4[];
extern char s_0816940c[], s_0816943c[], s_0816944c[], s_08169474[], s_08169498[], s_081694b8[], s_081694cc[];
extern char s_081694dc[], s_08169500[], s_08169558[], s_0816957c[], s_08169594[], s_081695bc[];

int SSDsr_Initialize(const char *brd, const char *ard, struct SSDsr *dsr)
{
    char *brdPath = 0;
    char *ardPath = 0;
    int err = 0;
    int info = 0;
    int rate = 0;
    u16 size = 0;
    struct DynString *params = 0;
    int ardMapped = 0;
    int brdMapped = 0;
    struct PdbInit init;
    struct { short state; } s;

    if (dsr == 0)
        return 3;
    if (dsr->router == 0) {
        SSDsr_SetErrorMsg(dsr, s_081691f8, 0);
        return 3;
    }
    if (dsr->audioLock == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08169224, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    if (brd == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816924c, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    if (ard == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08169270, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    if (dsr->handle >= 0) {
        if (StarRec_PAL_MutexWait(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08169294);
        if (SSDsr_HandleTimeout(dsr) != 0) {
            if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0)
                CDispatcher_SendError2Router(dsr->router, s_081692d0);
            return 3;
        }
        if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_081692d0);
        if (DsrF_GetStarRecStatus(dsr->handle, &s.state) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08169380);
            return 3;
        }
        if (s.state == 14) {
            if (DsrF_AbortEnroll(dsr->handle) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_08169380);
                return 3;
            }
        }
        if (SSDsr_Finish(dsr) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08169380);
            return 3;
        }
        dsr->f36 = 0;
    }
    if (StarRec_PAL_strlen(brd) == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816930c, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    if (StarRec_PAL_strlen(ard) == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816932c, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    dsr->handle = DsrF_Initialize();
    if (dsr->handle < 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816934c, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    if (dsr->f128[4] != 0) {
        if (SSDSR_GetGrammarMMAPPath(dsr, (void *)dsr->f128[4], brd, &brdPath) != 0)
            CDispatcher_SendError2Router(dsr->router, s_081693ac);
    }
    if (brdPath == 0) {
        if (SS_GetFilePath(dsr->router, s_081693d8, brd, &brdPath) != 1) {
            if (SSDsr_SetErrorMsg(dsr, s_081693e4, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08169380);
            SS_FreePath(brdPath);
            return 3;
        }
    } else {
        brdMapped = 1;
    }
    if (dsr->f128[3] != 0) {
        if (SSDSR_GetGrammarMMAPPath(dsr, (void *)dsr->f128[3], ard, &ardPath) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816940c);
    }
    if (ardPath == 0) {
        if (SS_GetFilePath(dsr->router, s_0816943c, ard, &ardPath) != 1) {
            if (SSDsr_SetErrorMsg(dsr, s_0816944c, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08169380);
            SS_FreePath(brdPath);
            SS_FreePath(ardPath);
            return 3;
        }
    } else {
        ardMapped = 1;
    }
    init.handle = dsr->handle;
    init.f0 = 0;
    init.f4 = 0;
    if (StarRec_Pdb_Init(&dsr->pdb, &init) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08169474, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        SS_FreePath(brdPath);
        SS_FreePath(ardPath);
        return 3;
    }
    if (dynstring_init(&params) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08169498, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        SS_FreePath(brdPath);
        SS_FreePath(ardPath);
        return 3;
    }
    if (dynstring_append(params, s_081694b8) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081694dc, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        SS_FreePath(brdPath);
        SS_FreePath(ardPath);
        dynstring_deInit(&params);
        return 3;
    }
    if (dynstring_append(params, brdPath) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081694dc, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        SS_FreePath(brdPath);
        SS_FreePath(ardPath);
        dynstring_deInit(&params);
        return 3;
    }
    if (dynstring_append(params, s_081694cc) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081694dc, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        SS_FreePath(brdPath);
        SS_FreePath(ardPath);
        dynstring_deInit(&params);
        return 3;
    }
    if (dynstring_append(params, ardPath) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081694dc, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        SS_FreePath(brdPath);
        SS_FreePath(ardPath);
        dynstring_deInit(&params);
        return 3;
    }
    if (dynstring_append(params, s_08169500) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081694dc, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        SS_FreePath(brdPath);
        SS_FreePath(ardPath);
        dynstring_deInit(&params);
        return 3;
    }
    SS_FreePath(brdPath);
    SS_FreePath(ardPath);
    if (DsrF_SetParams(dsr->handle, params->text) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        dynstring_deInit(&params);
        return 3;
    }
    if (dynstring_deInit(&params) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08169558, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    if (brdMapped == 1) {
        if (DsrF_SetParams(dsr->handle, s_0816957c) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08169380);
            return 3;
        }
    }
    if (DsrF_LoadParams(dsr->handle) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    if (DsrF_GetParam(dsr->handle, 0x201, &rate) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    if (rate != dsr->f8) {
        if (SSDsr_SetErrorMsg(dsr, s_08169594, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    if (ardMapped != brdMapped) {
        if (DsrF_SetParams(dsr->handle, ardMapped ? s_0816957c : s_081695bc) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08169380);
            return 3;
        }
    }
    if (DsrF_LoadApplicationData(dsr->handle, &info) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    if (ardMapped == 1) {
        if (DsrF_SetParams(dsr->handle, s_081695bc) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08169380);
            return 3;
        }
    }
    err = DsrF_SetAdaptiveParams(dsr->handle, 0, &size);
    if (err != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169380);
        return 3;
    }
    dsr->paramSize = size;
    dsr->f36 = 1;
    return 0;
}
