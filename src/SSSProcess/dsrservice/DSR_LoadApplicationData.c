/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strlen(const char *s);
int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int DsrF_SetParam(int handle, int no, ...) __asm__("FUN_080aa180");
int DsrF_SetParams(int handle, const char *params) __asm__("FUN_080a99f8");
int DsrF_LoadApplicationData(int handle, int *info) __asm__("FUN_080ab304");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int SSDSR_GetGrammarMMAPPath(struct SSDsr *dsr, void *mgr, const char *name, char **path)
    __asm__("FUN_080e6b40");
int SSDsr_GetStarRecParam(struct SSDsr *dsr, const char *name, char **value) __asm__("FUN_080eb3fc");
int DSR_LoadApplicationData(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080ebe50");

extern char s_08168338[], s_08168380[], s_081683fc[], s_081688b8[], s_081688c4[], s_0816943c[], s_0816957c[];
extern char s_081695bc[], s_0816a7a8[], s_0816a914[], s_0816aad0[], s_0816aae4[], s_0816abc4[], s_0816abfc[];
extern char s_0816ac30[], s_0816ac60[], s_0816ac98[], s_0816acd4[], s_0816ad00[], s_0816ad24[], s_0816ad5c[];
extern char s_0816ad6c[], s_0816adb4[];

static inline int SSDSR_LoadApplicationData(struct SSDsr *dsr, const char *name)
{
    int err = 0;
    int info = 0;
    char *path = 0;
    int mapped = 0;

    if (name == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816acd4, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816abfc);
        return 3;
    }
    if (StarRec_PAL_strlen(name) == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816ad00, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816abfc);
        return 3;
    }
    if (dsr->f128[3] != 0) {
        if (SSDSR_GetGrammarMMAPPath(dsr, (void *)dsr->f128[3], name, &path) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816ad24);
    }
    if (path == 0) {
        if (SS_GetFilePath(dsr->router, s_0816943c, name, &path) != 1) {
            if (SSDsr_SetErrorMsg(dsr, s_08168338, name) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816abfc);
            SS_FreePath(path);
            return 3;
        }
    } else {
        mapped = 1;
    }
    if (StarRec_PAL_MutexWait(dsr->audioLock) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08168380, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816abfc);
        SS_FreePath(path);
        return 3;
    }
    err = DsrF_SetParam(dsr->handle, 0x102, path);
    if (err != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816abfc);
        StarRec_PAL_MutexSignal(dsr->audioLock);
        SS_FreePath(path);
        return 3;
    }
    dsr->f36 = 0;
    SS_FreePath(path);
    if (mapped == 1) {
        char *value = 0;

        err = SSDsr_GetStarRecParam(dsr, s_0816aad0, &value);
        if (err != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816abfc);
        } else {
            if (StarRec_PAL_strcmp(value, s_0816aae4) == 0) {
                mapped = 0;
            } else if (DsrF_SetParams(dsr->handle, s_0816957c) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816a914);
                return 3;
            }
            if (value != 0) {
                internStarRec_PAL_free(value);
                value = 0;
            }
        }
    }
    if (DsrF_LoadApplicationData(dsr->handle, &info) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816abfc);
        StarRec_PAL_MutexSignal(dsr->audioLock);
        return 3;
    }
    if (mapped == 1) {
        if (DsrF_SetParams(dsr->handle, s_081695bc) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816abfc);
            return 3;
        }
    }
    StarRec_PAL_MutexSignal(dsr->audioLock);
    return 0;
}

int DSR_LoadApplicationData(struct SSDsr *handle, struct DsrMessage *msg)
{
    const char *name = 0;
    void *response = 0;
    struct SSDsr *dsr = handle;
    int err;

    if (handle == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816abc4);
        return 1;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(dsr->router, s_0816abfc);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816ac30);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816ac60);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0816a7a8, &name) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816ac98);
        return 1;
    }
    if (SSDSR_LoadApplicationData(dsr, name) != 0)
        err = GCFStruct_AppendIdentFV(response, s_0816ad5c, s_081688b8);
    else
        err = GCFStruct_AppendIdentFV(response, s_0816ad5c, s_081688c4);
    if (err != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816ad6c);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816adb4);
        return 1;
    }
    return 0;
}
