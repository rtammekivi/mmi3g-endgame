/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int StarRec_PAL_strlen(const char *s);
void *StarRec_PAL_fopen(const char *path, const char *mode);
int StarRec_PAL_fwrite(const void *data, int size, int count, void *file);
int StarRec_PAL_fclose(void *file);
int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int DsrF_GetAdaptiveParams(int handle, void *params) __asm__("FUN_080aba54");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int DSR_GetSpeakerParams(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080ec51c");

extern char s_08168338[], s_081683fc[], s_081688b8[], s_081688c4[], s_0816aeb4[], s_0816af00[], s_0816af30[];
extern char s_0816af48[], s_0816afe4[], s_0816b06c[], s_0816b0a0[], s_0816b0d4[], s_0816b100[], s_0816b134[];
extern char s_0816b170[], s_0816b1a4[], s_0816b1c4[], s_0816b1c8[], s_0816b1e4[], s_0816b218[], s_0816b25c[];

static inline int SSDsr_GetSpeakerParams(struct SSDsr *dsr, const char *name)
{
    char *path = 0;
    void *params;
    int err;

    if (name == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816af00, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816b170);
        return 3;
    }
    if (StarRec_PAL_strlen(name) != 0 && dsr->paramSize != 0) {
        if (SS_GetFilePath(dsr->router, s_0816af30, name, &path) != 1) {
            if (SSDsr_SetErrorMsg(dsr, s_08168338, name) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816b0a0);
            SS_FreePath(path);
            return 3;
        }
        params = internStarRec_PAL_malloc(dsr->paramSize);
        if (params == 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816b1a4, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816b0a0);
            SS_FreePath(path);
            return 3;
        }
        err = DsrF_GetAdaptiveParams(dsr->handle, params);
        if (err != 0) {
            internStarRec_PAL_free(params);
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816b0a0);
            SS_FreePath(path);
            return 3;
        }
        dsr->paramFile = StarRec_PAL_fopen(path, s_0816b1c4);
        if (dsr->paramFile == 0) {
            internStarRec_PAL_free(params);
            if (SSDsr_SetErrorMsg(dsr, s_0816af48, path) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816b0a0);
            SS_FreePath(path);
            return 3;
        }
        if ((u16)StarRec_PAL_fwrite(params, 1, dsr->paramSize, dsr->paramFile) < dsr->paramSize) {
            internStarRec_PAL_free(params);
            StarRec_PAL_fclose(dsr->paramFile);
            if (SSDsr_SetErrorMsg(dsr, s_0816b1c8, path) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816b0a0);
            SS_FreePath(path);
            return 3;
        }
        internStarRec_PAL_free(params);
        SS_FreePath(path);
        if (dsr->paramFile != 0) {
            StarRec_PAL_fclose(dsr->paramFile);
            dsr->paramFile = 0;
        }
    } else {
        if (SSDsr_SetErrorMsg(dsr, s_0816b1e4, name) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816b0a0);
        return 3;
    }
    return 0;
}

int DSR_GetSpeakerParams(struct SSDsr *handle, struct DsrMessage *msg)
{
    const char *name = 0;
    void *response = 0;
    struct SSDsr *dsr = handle;
    int err;

    if (handle == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816b06c);
        return 1;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(dsr->router, s_0816b0a0);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816b0d4);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816b100);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0816aeb4, &name) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816b134);
        return 1;
    }
    if (SSDsr_GetSpeakerParams(dsr, name) != 0)
        err = GCFStruct_AppendIdentFV(response, s_0816afe4, s_081688b8);
    else
        err = GCFStruct_AppendIdentFV(response, s_0816afe4, s_081688c4);
    if (err != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816b218);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816b25c);
        return 1;
    }
    return 0;
}
