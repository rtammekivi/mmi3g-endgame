/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetInteger(struct DsrMessage *msg, const char *name, int **value);
int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int StarRec_PAL_strcmp(const char *a, const char *b);
int DSR_SetInfoMessage(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080eeacc");

extern struct DsrGrammar d_0817fcd4[];

extern char s_081688b8[], s_081688c4[], s_0816f668[], s_0816f69c[], s_0816f6cc[], s_0816f6f8[], s_0816f72c[];
extern char s_0816f734[], s_0816f768[], s_0816f770[], s_0816f7a4[], s_0816f7b0[], s_0816f7e8[], s_0816f82c[];
extern char s_0816f874[], s_0816f8d8[], s_0816f904[], s_0816f94c[], s_0816f978[], s_0816f9c0[], s_0816fa20[];
extern char s_0816fa58[], s_0816fab4[], s_0816fb18[], s_0816fb30[], s_0816fb84[];

static inline int SSDSR_SetInfoMessage(struct SSDsr *dsr, int level, int detail, const char *id)
{
    int found = 0;
    int err = 0;
    struct DsrGrammar *infos;
    int i;

    if (dsr->router == 0) {
        err = 3;
    } else if (dsr->f96 == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816f7e8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816f82c);
        CDispatcher_SendError2Router(dsr->router, s_0816f874);
        err = 3;
    } else if (id == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816f8d8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816f82c);
        CDispatcher_SendError2Router(dsr->router, s_0816f904);
        err = 3;
    } else if (detail < 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816f94c, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816f82c);
        CDispatcher_SendError2Router(dsr->router, s_0816f978);
        err = 3;
    } else {
        if (StarRec_PAL_MutexWait((void *)dsr->f96) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816f9c0);
        infos = dsr->grammars;
        if (level < 0) {
            if (infos != 0) {
                for (i = 0; infos[i].name != 0 && found == 0; i++) {
                    if (StarRec_PAL_strcmp(id, infos[i].name) == 0) {
                        found = 1;
                        infos[i].loaded = 0;
                        infos[i].id = -1;
                    }
                }
                if (found == 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_0816fa20, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816f82c);
                    CDispatcher_SendError2Router(dsr->router, s_0816fa58);
                    err = 3;
                } else {
                    found = 0;
                    for (i = 0; infos[i].name != 0 && found == 0; i++) {
                        if (infos[i].id >= 0)
                            found = 1;
                    }
                    if (found == 0)
                        infos = 0;
                }
            }
        } else {
            if (infos == 0)
                infos = d_0817fcd4;
            for (i = 0; infos[i].name != 0 && found == 0; i++) {
                if (StarRec_PAL_strcmp(id, infos[i].name) == 0) {
                    found = 1;
                    infos[i].loaded = detail;
                    infos[i].id = level;
                }
            }
            if (found == 0) {
                if (dsr->grammars == 0)
                    infos = 0;
                if (SSDsr_SetErrorMsg(dsr, s_0816fa20, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816f82c);
                CDispatcher_SendError2Router(dsr->router, s_0816fa58);
                err = 3;
            }
        }
        dsr->grammars = infos;
        if (StarRec_PAL_MutexSignal((void *)dsr->f96) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816fab4);
    }
    return err;
}

int DSR_SetInfoMessage(struct SSDsr *handle, struct DsrMessage *msg)
{
    struct SSDsr *dsr = 0;
    void *response = 0;
    int *level = 0;
    int *detail = 0;
    const char *id = 0;
    int ret = 0;

    if (handle == 0) {
        ret = 1;
    } else {
        dsr = handle;
        if (dsr->router == 0) {
            ret = 1;
        } else if (msg == 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816f668);
            ret = 1;
        } else if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816f69c);
            ret = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816f6cc);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816f6f8);
            ret = 1;
        } else if (GCFStruct_GetInteger(msg, s_0816f72c, &level) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816f734);
            ret = 1;
        } else if (GCFStruct_GetInteger(msg, s_0816f768, &detail) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816f770);
            ret = 1;
        } else if (GCFStruct_GetString(msg, s_0816f7a4, &id) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816f7b0);
            ret = 1;
        } else {
            if (SSDSR_SetInfoMessage(dsr, *level, *detail, id) != 0) {
                if (GCFStruct_AppendIdentFV(response, s_0816fb18, s_081688b8) != 0) {
                    CDispatcher_SendError2Router(dsr->router, s_0816fb30);
                    ret = 1;
                }
            } else {
                if (GCFStruct_AppendIdentFV(response, s_0816fb18, s_081688c4) != 0) {
                    CDispatcher_SendError2Router(dsr->router, s_0816fb30);
                    ret = 1;
                }
            }
        }
        if (ret == 0) {
            if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816fb84);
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
