/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_remove(const char *path);
void *StarRec_PAL_fopen(const char *path, const char *mode);
int StarRec_PAL_fread(void *data, int size, int count, void *file);
int StarRec_PAL_fseek(void *file, int offset, int whence);
int StarRec_PAL_ftell(void *file);
int StarRec_PAL_fclose(void *file);
int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int DsrF_SetAdaptiveParams(int handle, void *params, u16 *size) __asm__("FUN_080ab6d4");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int DSR_SetSpeakerParams(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080ec1cc");

extern char s_08166660[], s_08168338[], s_081683fc[], s_08168434[], s_081688b8[], s_081688c4[], s_08169bc4[];
extern char s_0816adec[], s_0816ae20[], s_0816ae54[], s_0816ae80[], s_0816aeb4[], s_0816aec4[], s_0816af00[];
extern char s_0816af30[], s_0816af48[], s_0816af60[], s_0816af74[], s_0816af94[], s_0816afb0[], s_0816afe4[];
extern char s_0816aff4[], s_0816b038[];

static inline int SSDsr_SetSpeakerParams(struct SSDsr *dsr, const char *name)
{
    int err = 0;
    int length = 0;
    char *path = 0;
    u16 size = 0;
    int start;
    void *params;

    if (name == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816af00, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816afb0);
        return 3;
    }
    if (StarRec_PAL_strcmp(name, s_08166660) == 0) {
        err = DsrF_SetAdaptiveParams(dsr->handle, 0, &size);
        if (err != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816ae20);
            SS_FreePath(path);
            return 3;
        }
    } else if (StarRec_PAL_strlen(name) != 0) {
        if (SS_GetFilePath(dsr->router, s_0816af30, name, &path) != 1) {
            if (SSDsr_SetErrorMsg(dsr, s_08168338, name) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816ae20);
            SS_FreePath(path);
            return 3;
        }
        dsr->paramFile = StarRec_PAL_fopen(path, s_08169bc4);
        if (dsr->paramFile == 0) {
            StarRec_PAL_remove(path);
            if (SSDsr_SetErrorMsg(dsr, s_0816af48, path) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816ae20);
            SS_FreePath(path);
            return 3;
        }
        SS_FreePath(path);
        start = StarRec_PAL_ftell(dsr->paramFile);
        StarRec_PAL_fseek(dsr->paramFile, start, 2);
        length = StarRec_PAL_ftell(dsr->paramFile);
        if (length <= 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816af60, path) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816ae20);
            StarRec_PAL_fclose(dsr->paramFile);
            return 3;
        }
        StarRec_PAL_fseek(dsr->paramFile, start, 0);
        params = internStarRec_PAL_malloc(length);
        if (params == 0) {
            if (SSDsr_SetErrorMsg(dsr, s_08168434, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816ae20);
            StarRec_PAL_fclose(dsr->paramFile);
            return 3;
        }
        if (StarRec_PAL_fread(params, 1, length, dsr->paramFile) == 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816af74, path) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816ae20);
            StarRec_PAL_fclose(dsr->paramFile);
            internStarRec_PAL_free(params);
            return 3;
        }
        if (dsr->paramFile != 0) {
            StarRec_PAL_fclose(dsr->paramFile);
            dsr->paramFile = 0;
        }
        err = DsrF_SetAdaptiveParams(dsr->handle, params, &size);
        internStarRec_PAL_free(params);
        if (err != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816ae20);
            return 3;
        }
        dsr->paramSize = length;
    } else {
        if (SSDsr_SetErrorMsg(dsr, s_0816af94, name) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816afb0);
        return 3;
    }
    if (dsr->f36 == 0)
        dsr->f36 = 1;
    return 0;
}

int DSR_SetSpeakerParams(struct SSDsr *handle, struct DsrMessage *msg)
{
    const char *name = 0;
    void *response = 0;
    struct SSDsr *dsr = handle;
    int err;

    if (handle == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816adec);
        return 1;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(dsr->router, s_0816ae20);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816ae54);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816ae80);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0816aeb4, &name) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816aec4);
        return 1;
    }
    if (SSDsr_SetSpeakerParams(dsr, name) != 0)
        err = GCFStruct_AppendIdentFV(response, s_0816afe4, s_081688b8);
    else
        err = GCFStruct_AppendIdentFV(response, s_0816afe4, s_081688c4);
    if (err != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816aff4);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816b038);
        return 1;
    }
    return 0;
}
