/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

struct RecogInfo {
    const char *name;
    int (*get)(struct SSDsr *dsr, unsigned int index, struct DynString *text, int flags);
};

extern char s_08166648[], s_0816664c[], s_08166654[], s_081688b8[], s_081688c4[], s_0816f7a4[], s_0816fc94[], s_081702a0[],
    s_081702d0[], s_08170300[], s_08170328[], s_0817035c[], s_08170390[], s_081703c0[], s_081703f4[], s_08170434[],
    s_0817043c[], s_0817047c[], s_081704c0[], s_08170538[], s_0817055c[], s_08170590[], s_081705e4[], s_08170638[],
    s_081706ac[], s_081706f0[], s_08170760[], s_081707a8[], s_081707f4[], s_0817080c[], s_0817085c[], s_0817087c[],
    s_081708c4[], s_0817092c[], s_08170970[], s_081709b4[], s_08170a30[], s_08170a44[], s_08170a7c[], s_08170ad4[],
    s_08170b0c[], s_08170b64[], s_08170b94[];
extern struct RecogInfo SSDsr_recogInfos[] __asm__("d_0817fc9c");

int StarRec_PAL_strcmp(const char *a, const char *b);
int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_InitListFV(void **list, const char *name);
int GCFStruct_AppendStringListFV(void *list, const char *value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int GCFStruct_AppendFV(void *msg, void *fv);
int GCFStruct_FreeFV(void *fv);
int DSR_GetRecogInfo(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080f002c");

static inline int SSDSR_GetRecogInfo(struct SSDsr *dsr, const char *id, void *response)
{
    struct RecogInfo *infos = SSDsr_recogInfos;
    unsigned int i = 0;
    unsigned int j = 0;
    struct DynString *text = 0;
    void *list = 0;
    int found = 0;
    int err = 0;
    const char *status = s_081688c4;

    if (dsr->router == 0) {
        err = 3;
    } else if (id == 0) {
        CDispatcher_SendError2Router(dsr->router, s_08170390);
        err = 3;
    } else if (response == 0) {
        CDispatcher_SendError2Router(dsr->router, s_081703c0);
        err = 3;
    } else {
        if (dynstring_init(&text) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_081703f4);
            err = 3;
        } else if (GCFStruct_InitListFV(&list, s_08170434) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0817043c, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0817047c);
            CDispatcher_SendError2Router(dsr->router, s_081704c0);
            err = 3;
        } else if (dsr->handle < 0) {
            if (SSDsr_SetErrorMsg(dsr, s_08170538, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0817047c);
            err = 3;
        } else {
            while (infos[i].name != 0 && !found) {
                if (StarRec_PAL_strcmp(id, infos[i].name) == 0)
                    found = 1;
                else
                    i++;
            }
            if (found == 1) {
                if (dsr->eventValue != 0) {
                    for (j = 0; j < dsr->eventValue; j++) {
                        if (infos[i].get(dsr, j, text, 0) != 0) {
                            if (SSDsr_SetErrorMsg(dsr, s_0817055c, 0) != 1)
                                CDispatcher_SendError2Router(dsr->router, s_0817047c);
                            CDispatcher_SendError2Router(dsr->router, s_08170590);
                            err = 3;
                            j = dsr->eventValue;
                        } else if (GCFStruct_AppendStringListFV(list, text->text) != 0) {
                            if (SSDsr_SetErrorMsg(dsr, s_081705e4, text->text) != 1)
                                CDispatcher_SendError2Router(dsr->router, s_0817047c);
                            CDispatcher_SendError2Router(dsr->router, s_08170638);
                            err = 3;
                            j = dsr->eventValue;
                        } else if (dynstring_reset(text) != 0) {
                            CDispatcher_SendError2Router(dsr->router, s_081706ac);
                            err = 3;
                            j = dsr->eventValue;
                        }
                    }
                } else if (infos[i].get(dsr, j, text, 0) != 0) {
                    CDispatcher_SendError2Router(dsr->router, s_081706f0);
                    err = 3;
                }
            } else {
                if (StarRec_PAL_strcmp(s_08166648, id) == 0) {
                    found = 1;
                    if (dynstring_append(text, s_0816fc94, dsr->f16[0]) != 0) {
                        CDispatcher_SendError2Router(dsr->router, s_08170760);
                        err = 3;
                    }
                } else if (StarRec_PAL_strcmp(s_0816664c, id) == 0) {
                    found = 1;
                    if (dynstring_append(text, s_0816fc94, dsr->f16[1]) != 0) {
                        CDispatcher_SendError2Router(dsr->router, s_081707a8);
                        err = 3;
                    }
                } else if (StarRec_PAL_strcmp(s_08166654, id) == 0) {
                    found = 1;
                    if (dynstring_append(text, s_081707f4) != 0) {
                        CDispatcher_SendError2Router(dsr->router, s_0817080c);
                        err = 3;
                    }
                } else {
                    if (SSDsr_SetErrorMsg(dsr, s_0817085c, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0817047c);
                    err = 3;
                }
                if (err == 0) {
                    if (GCFStruct_AppendStringListFV(list, text->text) != 0) {
                        if (SSDsr_SetErrorMsg(dsr, s_0817087c, text->text) != 1)
                            CDispatcher_SendError2Router(dsr->router, s_0817047c);
                        CDispatcher_SendError2Router(dsr->router, s_081708c4);
                        err = 3;
                    }
                }
            }
        }
        if (text != 0) {
            if (dynstring_deInit(&text) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0817092c);
                err = 3;
            }
        }
        if (!found || err != 0) {
            if (list != 0) {
                GCFStruct_FreeFV(list);
                list = 0;
            }
            if (GCFStruct_InitListFV(&list, s_08170434) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_08170970, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0817047c);
                CDispatcher_SendError2Router(dsr->router, s_081709b4);
                err = 3;
            } else {
                if ((dsr->eventValue != 0 && !found) || err != 0)
                    status = s_081688b8;
                err = 0;
            }
        }
        if (err == 0) {
            if (GCFStruct_AppendIdentFV(response, s_08170a30, status) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_08170a44, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0817047c);
                GCFStruct_FreeGCFStruct(response);
                GCFStruct_FreeFV(list);
                CDispatcher_SendError2Router(dsr->router, s_08170a7c);
                err = 3;
            } else if (GCFStruct_AppendFV(response, list) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_08170ad4, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0817047c);
                GCFStruct_FreeGCFStruct(response);
                GCFStruct_FreeFV(list);
                CDispatcher_SendError2Router(dsr->router, s_08170b0c);
                err = 3;
            }
        }
    }
    return err;
}

int DSR_GetRecogInfo(struct SSDsr *handle, struct DsrMessage *msg)
{
    struct SSDsr *dsr = 0;
    void *response = 0;
    const char *id = 0;
    int ret = 0;

    if (handle == 0) {
        ret = 1;
    } else {
        dsr = handle;
        if (dsr->router == 0) {
            ret = 1;
        } else if (msg == 0) {
            CDispatcher_SendError2Router(dsr->router, s_081702a0);
            ret = 1;
        } else if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
            CDispatcher_SendError2Router(dsr->router, s_081702d0);
            ret = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(dsr->router, s_08170300);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_08170328);
            ret = 1;
        } else if (GCFStruct_GetString(msg, s_0816f7a4, &id) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0817035c);
            ret = 1;
        } else if (SSDSR_GetRecogInfo(dsr, id, response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_08170b64);
            ret = 1;
        }
        if (ret == 0) {
            if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_08170b94);
                ret = 1;
            } else {
                response = 0;
            }
        }
        if (response != 0)
            GCFStruct_FreeGCFStruct(response);
    }
    return ret;
}
