/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_GetInteger(struct DsrMessage *msg, const char *name, int **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
void *StarRec_PAL_fopen(const char *name, const char *mode);
int StarRec_PAL_fread(void *data, unsigned int size, unsigned int num, void *file);
int StarRec_PAL_fseek(void *file, int offset, int whence);
int StarRec_PAL_ftell(void *file);
int StarRec_PAL_fclose(void *file);
int StarRec_PAL_remove(const char *name);
void *internStarRec_PAL_calloc(unsigned int num, unsigned int size);
int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int DsrF_SetTrainingParams(int handle, int user, void *data) __asm__("FUN_080b1a50");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int DSR_SetTrainingParams(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080ed6d0");

extern char s_081683fc[], s_081688b8[], s_081688c4[], s_08169bc4[], s_0816a318[], s_0816ba6c[], s_0816baa8[];
extern char s_0816bb94[], s_0816c3ec[], s_0816c4d0[], s_0816c604[], s_0816c6a0[], s_0816c6a8[], s_0816c728[];
extern char s_0816c740[], s_0816c830[], s_0816c930[], s_0816c9b0[], s_0816cb30[], s_0816cb64[], s_0816cb98[];
extern char s_0816cbc4[], s_0816cbfc[], s_0816cc34[], s_0816cc70[], s_0816ccc0[], s_0816cd0c[], s_0816cd60[];
extern char s_0816cdc8[], s_0816ce10[], s_0816ce74[], s_0816ced8[], s_0816cf2c[], s_0816cf48[], s_0816cfac[];
extern char s_0816d00c[], s_0816d054[], s_0816d0a8[], s_0816d0e4[], s_0816d134[], s_0816d188[], s_0816d1d8[];
extern char s_0816d254[], s_0816d290[], s_0816d2f8[], s_0816d34c[], s_0816d3b0[], s_0816d408[], s_0816d464[];
extern char s_0816d4cc[], s_0816d51c[];

static inline int SSDsr_SetTrainingParams(struct SSDsr *dsr, int user, const char *file)
{
    int ret = 0;
    char *path = 0;

    if (dsr->router == 0) {
        ret = 3;
    } else if (user < -1) {
        if (SSDsr_SetErrorMsg(dsr, s_0816bb94, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816cc70);
        CDispatcher_SendError2Router(dsr->router, s_0816ccc0);
        ret = 3;
    } else if (file == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816c4d0, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816cc70);
        CDispatcher_SendError2Router(dsr->router, s_0816cd0c);
        ret = 3;
    } else if (dsr->sdtLock == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816baa8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816cc70);
        CDispatcher_SendError2Router(dsr->router, s_0816cd60);
        ret = 3;
    } else {
        if (StarRec_PAL_MutexWait(dsr->sdtLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816cdc8);
        if (dsr->training == 0) {
            unsigned int len = StarRec_PAL_strlen(file);

            if (len != 0) {
                if (len < 5) {
                    if (SSDsr_SetErrorMsg(dsr, s_0816c604, file) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                    CDispatcher_SendError2Router(dsr->router, s_0816ce10);
                    ret = 3;
                } else if (StarRec_PAL_strncmp(file + len - 4, s_0816c6a0, 4) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_0816c6a8, file) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                    CDispatcher_SendError2Router(dsr->router, s_0816ce74);
                    ret = 3;
                } else {
                    if (SS_GetFilePath(dsr->router, s_0816c728, file, &path) != 1) {
                        if (SSDsr_SetErrorMsg(dsr, s_0816c740, 0) != 1)
                            CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                        CDispatcher_SendError2Router(dsr->router, s_0816ced8);
                        ret = 3;
                    }
                    if (user == -1) {
                        if (StarRec_PAL_remove(path) != 0) {
                            if (SSDsr_SetErrorMsg(dsr, s_0816cf2c, path) != 1)
                                CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                            CDispatcher_SendError2Router(dsr->router, s_0816cf48);
                            ret = 3;
                        }
                    } else {
                        void *fp = StarRec_PAL_fopen(path, s_08169bc4);

                        if (fp == 0) {
                            StarRec_PAL_remove(path);
                            if (SSDsr_SetErrorMsg(dsr, s_0816c830, path) != 1)
                                CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                            CDispatcher_SendError2Router(dsr->router, s_0816cfac);
                            ret = 3;
                        } else {
                            if (StarRec_PAL_fseek(fp, 0, 2) != 0) {
                                if (SSDsr_SetErrorMsg(dsr, s_0816d00c, path) != 1)
                                    CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                                CDispatcher_SendError2Router(dsr->router, s_0816d054);
                                ret = 3;
                            } else {
                                int size = StarRec_PAL_ftell(fp);

                                if (size <= 0) {
                                    if (SSDsr_SetErrorMsg(dsr, s_0816d0a8, path) != 1)
                                        CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                                    CDispatcher_SendError2Router(dsr->router, s_0816d0e4);
                                    ret = 3;
                                } else if (StarRec_PAL_fseek(fp, 0, 0) != 0) {
                                    if (SSDsr_SetErrorMsg(dsr, s_0816d00c, path) != 1)
                                        CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                                    CDispatcher_SendError2Router(dsr->router, s_0816d134);
                                    ret = 3;
                                } else {
                                    void *data = internStarRec_PAL_calloc(size, 1);

                                    if (data == 0) {
                                        if (SSDsr_SetErrorMsg(dsr, s_0816d188, 0) != 1)
                                            CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                                        CDispatcher_SendError2Router(dsr->router, s_0816d1d8);
                                        ret = 3;
                                    } else if (size > StarRec_PAL_fread(data, 1, size, fp)) {
                                        if (SSDsr_SetErrorMsg(dsr, s_0816d254, path) != 1)
                                            CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                                        CDispatcher_SendError2Router(dsr->router, s_0816d290);
                                        ret = 3;
                                    } else if (DsrF_SetTrainingParams(dsr->handle, user, data) != 0) {
                                        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                                            CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                                        CDispatcher_SendError2Router(dsr->router, s_0816d2f8);
                                        ret = 3;
                                    }
                                    if (data != 0)
                                        internStarRec_PAL_free(data);
                                }
                            }
                            if (fp != 0) {
                                if (StarRec_PAL_fclose(fp) != 0) {
                                    if (SSDsr_SetErrorMsg(dsr, s_0816c930, path) != 1)
                                        CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                                    CDispatcher_SendError2Router(dsr->router, s_0816d34c);
                                    ret = 3;
                                }
                            }
                        }
                    }
                }
                if (path != 0)
                    SS_FreePath(path);
            } else {
                if (DsrF_SetTrainingParams(dsr->handle, user, 0) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816cc70);
                    CDispatcher_SendError2Router(dsr->router, s_0816d3b0);
                    ret = 3;
                }
            }
        } else {
            if (SSDsr_SetErrorMsg(dsr, s_0816c9b0, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816cc70);
            CDispatcher_SendError2Router(dsr->router, s_0816d408);
            ret = 3;
        }
        if (StarRec_PAL_MutexSignal(dsr->sdtLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816d464);
    }
    return ret;
}

int DSR_SetTrainingParams(struct SSDsr *handle, struct DsrMessage *msg)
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
        CDispatcher_SendError2Router(dsr->router, s_0816cb30);
        ret = 1;
        goto done;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816cb64);
        ret = 1;
        goto done;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816cb98);
        ret = 1;
        goto done;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816cbc4);
        ret = 1;
        goto done;
    }
    if (GCFStruct_GetInteger(msg, s_0816ba6c, &user) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816cbfc);
        ret = 1;
        goto done;
    }
    if (GCFStruct_GetString(msg, s_0816c3ec, &file) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816cc34);
        ret = 1;
        goto done;
    }
    if (SSDsr_SetTrainingParams(dsr, *user, file) != 0) {
        if (GCFStruct_AppendIdentFV(response, s_0816a318, s_081688b8) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816d4cc);
            ret = 1;
            goto done;
        }
        if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816d51c);
            ret = 1;
            goto done;
        }
        response = 0;
    } else {
        if (GCFStruct_AppendIdentFV(response, s_0816a318, s_081688c4) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816d4cc);
            ret = 1;
            goto done;
        }
        if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816d51c);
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
