/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_GetInteger(struct DsrMessage *msg, const char *name, int **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
void *StarRec_PAL_fopen(const char *name, const char *mode);
unsigned int StarRec_PAL_fwrite(const void *data, unsigned int size, unsigned int num, void *file);
int StarRec_PAL_fclose(void *file);
int StarRec_PAL_remove(const char *name);
int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int DsrF_GetTrainingParams(int handle, int user, unsigned int *size, void **data) __asm__("FUN_080b19a0");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int DSR_GetTrainingParams(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080ed298");

extern char s_081683fc[], s_081688b8[], s_081688c4[], s_0816a610[], s_0816b1c4[], s_0816ba6c[], s_0816baa8[];
extern char s_0816bb94[], s_0816c2e8[], s_0816c31c[], s_0816c350[], s_0816c37c[], s_0816c3b4[], s_0816c3ec[];
extern char s_0816c3f8[], s_0816c434[], s_0816c484[], s_0816c4d0[], s_0816c500[], s_0816c554[], s_0816c5bc[];
extern char s_0816c604[], s_0816c63c[], s_0816c6a0[], s_0816c6a8[], s_0816c6c4[], s_0816c728[], s_0816c740[];
extern char s_0816c788[], s_0816c7dc[], s_0816c830[], s_0816c84c[], s_0816c8ac[], s_0816c8cc[], s_0816c930[];
extern char s_0816c94c[], s_0816c9b0[], s_0816c9e4[], s_0816ca40[], s_0816caa8[], s_0816caf8[];

static inline int SSDsr_GetTrainingParams(struct SSDsr *dsr, int user, const char *file)
{
    int ret = 0;
    char *path = 0;
    void *data = 0;
    unsigned int size = 0;

    if (dsr->router == 0) {
        ret = 3;
    } else if (user < 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816bb94, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816c434);
        CDispatcher_SendError2Router(dsr->router, s_0816c484);
        ret = 3;
    } else if (file == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816c4d0, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816c434);
        CDispatcher_SendError2Router(dsr->router, s_0816c500);
        ret = 3;
    } else if (dsr->sdtLock == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816baa8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816c434);
        CDispatcher_SendError2Router(dsr->router, s_0816c554);
        ret = 3;
    } else {
        if (StarRec_PAL_MutexWait(dsr->sdtLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816c5bc);
        if (dsr->training == 0) {
            unsigned int len = StarRec_PAL_strlen(file);

            if (len < 5) {
                if (SSDsr_SetErrorMsg(dsr, s_0816c604, file) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816c434);
                CDispatcher_SendError2Router(dsr->router, s_0816c63c);
                ret = 3;
            } else if (StarRec_PAL_strncmp(file + len - 4, s_0816c6a0, 4) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816c6a8, file) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816c434);
                CDispatcher_SendError2Router(dsr->router, s_0816c6c4);
                ret = 3;
            } else if (SS_GetFilePath(dsr->router, s_0816c728, file, &path) != 1) {
                if (SSDsr_SetErrorMsg(dsr, s_0816c740, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816c434);
                CDispatcher_SendError2Router(dsr->router, s_0816c788);
                ret = 3;
            } else if (DsrF_GetTrainingParams(dsr->handle, user, &size, &data) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816c434);
                CDispatcher_SendError2Router(dsr->router, s_0816c7dc);
                ret = 3;
            } else if (data != 0) {
                void *fp = StarRec_PAL_fopen(path, s_0816b1c4);

                if (fp == 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_0816c830, path) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816c434);
                    CDispatcher_SendError2Router(dsr->router, s_0816c84c);
                    ret = 3;
                } else {
                    if (size > StarRec_PAL_fwrite(data, 1, size, fp)) {
                        if (SSDsr_SetErrorMsg(dsr, s_0816c8ac, path) != 1)
                            CDispatcher_SendError2Router(dsr->router, s_0816c434);
                        CDispatcher_SendError2Router(dsr->router, s_0816c8cc);
                        ret = 3;
                    }
                    if (StarRec_PAL_fclose(fp) != 0) {
                        if (SSDsr_SetErrorMsg(dsr, s_0816c930, path) != 1)
                            CDispatcher_SendError2Router(dsr->router, s_0816c434);
                        CDispatcher_SendError2Router(dsr->router, s_0816c94c);
                        ret = 3;
                    }
                }
            } else {
                StarRec_PAL_remove(path);
            }
            if (path != 0)
                SS_FreePath(path);
        } else {
            if (SSDsr_SetErrorMsg(dsr, s_0816c9b0, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816c434);
            CDispatcher_SendError2Router(dsr->router, s_0816c9e4);
            ret = 3;
        }
        if (StarRec_PAL_MutexSignal(dsr->sdtLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816ca40);
    }
    return ret;
}

int DSR_GetTrainingParams(struct SSDsr *handle, struct DsrMessage *msg)
{
    struct SSDsr *dsr = 0;
    void *response = 0;
    int *user = 0;
    const char *file = 0;
    int ret = 0;

    if (handle == 0) {
        ret = 1;
        goto out;
    }
    dsr = handle;
    if (dsr->router == 0) {
        ret = 1;
        goto done;
    }
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816c2e8);
        ret = 1;
        goto done;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816c31c);
        ret = 1;
        goto done;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816c350);
        ret = 1;
        goto done;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816c37c);
        ret = 1;
        goto done;
    }
    if (GCFStruct_GetInteger(msg, s_0816ba6c, &user) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816c3b4);
        ret = 1;
        goto done;
    }
    if (GCFStruct_GetString(msg, s_0816c3ec, &file) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816c3f8);
        ret = 1;
        goto done;
    }
    if (SSDsr_GetTrainingParams(dsr, *user, file) != 0) {
        if (GCFStruct_AppendIdentFV(response, s_0816a610, s_081688b8) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816caa8);
            ret = 1;
            goto done;
        }
        if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816caf8);
            ret = 1;
            goto done;
        }
        response = 0;
    } else {
        if (GCFStruct_AppendIdentFV(response, s_0816a610, s_081688c4) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816caa8);
            ret = 1;
            goto done;
        }
        if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816caf8);
            ret = 1;
            goto done;
        }
        response = 0;
    }
done:
    if (response != 0)
        GCFStruct_FreeGCFStruct(response);
out:
    return ret;
}
