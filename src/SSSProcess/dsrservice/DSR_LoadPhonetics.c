/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int DsrF_SetParam(int handle, int no, ...) __asm__("FUN_080aa180");
int DsrF_LoadUserDictionaries(int handle) __asm__("FUN_080b1b94");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int SSDsr_GetStringListFromGCFStruct(struct SSDsr *dsr, struct DsrMessage *msg, const char *name, char ***list)
    __asm__("FUN_080e6844");
int DSR_LoadPhonetics(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080ec9e0");

extern char s_0816b55c[], s_0816b58c[], s_0816b5bc[], s_0816b5e4[], s_0816b618[], s_0816b624[], s_0816b658[];
extern char s_0816b664[], s_0816b698[], s_0816b6e0[], s_0816b734[], s_0816b76c[], s_0816b7c4[], s_0816b824[];
extern char s_0816b86c[], s_0816b8d0[], s_0816b920[], s_0816b930[], s_0816b97c[], s_081683fc[], s_081688b8[];
extern char s_081688c4[], s_08166660[];

static inline int SSDsr_LoadPhonetics(struct SSDsr *dsr, char **list)
{
    unsigned int index = 0;
    int done = 0;
    char *name = 0;
    int ret = 0;
    char *path = 0;
    char **p = list;
    char empty[1];

    empty[0] = s_08166660[0];

    if (dsr->router == 0) {
        ret = 3;
    } else {
        do {
            if (done == 0) {
                if (list != 0) {
                    if (*p != 0) {
                        if (StarRec_PAL_strlen(*p) != 0) {
                            if (SS_GetFilePath(dsr->router, s_0816b658, *p, &path) != 1) {
                                if (SSDsr_SetErrorMsg(dsr, s_0816b664, 0) != 1)
                                    CDispatcher_SendError2Router(dsr->router, s_0816b698);
                                ret = 3;
                                CDispatcher_SendError2Router(dsr->router, s_0816b6e0);
                            } else {
                                name = path;
                            }
                        } else {
                            name = empty;
                        }
                        if (index == 31 && list[32] != 0) {
                            if (SSDsr_SetErrorMsg(dsr, s_0816b734, 0) != 1)
                                CDispatcher_SendError2Router(dsr->router, s_0816b698);
                            ret = 3;
                            CDispatcher_SendError2Router(dsr->router, s_0816b76c);
                        }
                    } else {
                        done = 1;
                        name = empty;
                    }
                } else {
                    done = 1;
                    name = empty;
                }
            } else {
                name = empty;
            }
            if (ret != 3) {
                if (DsrF_SetParam(dsr->handle, 0x115, index, name) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816b7c4);
                    ret = 3;
                    CDispatcher_SendError2Router(dsr->router, s_0816b824);
                }
                p++;
                index++;
            }
            if (path != 0) {
                SS_FreePath(path);
                path = 0;
            }
            name = 0;
        } while (index < 32 && ret != 3);
        if (ret != 3) {
            if (DsrF_LoadUserDictionaries(dsr->handle) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816b86c);
                CDispatcher_SendError2Router(dsr->router, s_0816b8d0);
                ret = 3;
            }
        }
    }
    return ret;
}

int DSR_LoadPhonetics(struct SSDsr *handle, struct DsrMessage *msg)
{
    struct SSDsr *dsr = 0;
    void *response = 0;
    char **list = 0;
    int ret = 0;
    int err;

    if (handle == 0) {
        ret = 1;
    } else {
        dsr = handle;
        if (dsr->router == 0) {
            ret = 1;
        } else if (msg == 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816b55c);
            ret = 1;
        } else if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816b58c);
            ret = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816b5bc);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816b5e4);
            ret = 1;
        } else if (SSDsr_GetStringListFromGCFStruct(dsr, msg, s_0816b618, &list) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816b624);
            ret = 1;
        } else {
            if (SSDsr_LoadPhonetics(dsr, list) != 0)
                err = GCFStruct_AppendIdentFV(response, s_0816b920, s_081688b8);
            else
                err = GCFStruct_AppendIdentFV(response, s_0816b920, s_081688c4);
            if (err != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816b930);
                ret = 1;
            } else if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816b97c);
                ret = 1;
            } else {
                response = 0;
            }
            if (list != 0)
                SSDsr_FreeList(&list);
        }
        if (response != 0)
            GCFStruct_FreeGCFStruct(response);
    }
    return ret;
}
