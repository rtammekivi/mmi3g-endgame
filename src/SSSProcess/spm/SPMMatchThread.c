/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

struct SPMMsg;
struct SPMMsgString;
struct GCFMessage;

int CDispatcher_SendInfo2Router(void *cdispatcher, const char *msg);
int MsgQueue_ReceiveMsg(void *queue, struct SPMMsg **msg);
int StarRec_PAL_SemaSignal(void *sema);
int FileExtension_Check(const char *name, const char *extension);
int SPMMsg_GetType(struct SPMMsg *msg) __asm__("FUN_080817a4");
int SPMMsg_Free(struct SPMMsg **msg) __asm__("FUN_080811d4");
int SPMMsgGetGCFParam(const char *name, struct SPMMsg *msg, struct GCFMessage **gcf) __asm__("FUN_08081698");
int SPMMsgGetIntParam(const char *name, struct SPMMsg *msg, int *value) __asm__("FUN_08081724");
int SPMMsgGetStringParam(const char *name, struct SPMMsg *msg, char **str) __asm__("FUN_08081384");
int SPMMsgGetStringListParam(const char *name, struct SPMMsg *msg, struct SPMMsgString **strings)
    __asm__("FUN_080814b8");
int SPMMsgString_Get(struct SPMMsgString *string, char **str) __asm__("FUN_0808187c");
int SPMMsgString_Next(struct SPMMsgString **string) __asm__("FUN_080818a0");
int SPMAddError(struct GCFMessage *msg, unsigned status) __asm__("FUN_0807d2a4");
int SPMMatchSendResponse(struct SPMMatcher *matcher, struct GCFMessage *resp) __asm__("FUN_0807f994");
int SPMMatch_SetMatrixVersionResp(struct SPMMatcher *matcher, int status, struct GCFMessage *msg)
    __asm__("FUN_0807f1f4");
int SPMMatch_GetState(struct SPMMatcher *matcher) __asm__("FUN_08078e68");
int SPMMatch_SetAbortFlag(struct SPMMatcher *matcher, int flag) __asm__("FUN_08078e50");
int SPMMatch_ResetAbort(struct SPMMatcher *matcher) __asm__("FUN_0807ba7c");
int SPMMatch_SetSortResult(struct SPMMatcher *matcher, int sort) __asm__("FUN_08078e7e");
int SPMMatch_SetEncoding(struct SPMMatcher *matcher, unsigned encoding) __asm__("FUN_08078e96");
int SPMMatch_HandleAbort(struct SPMMatcher *matcher) __asm__("FUN_08078ec4");
int SPMMatch_IsBuffered(struct SPMMatcher *matcher, const char *name) __asm__("FUN_0807933c");
int SPMMatch_ReadHeader(struct SPMMatcher *matcher, const char *name, const char *temp, int prepare)
    __asm__("FUN_080793c4");
int SPMMatch_ReadNames(struct SPMMatcher *matcher, const char *name, struct SPMMultiListConfig ***names)
    __asm__("FUN_080792e0");
int SPMMatch_FreeNames(struct SPMMultiListConfig **names) __asm__("FUN_08079358");
int MatcherMatchOneSCL(struct SPMMatcher *matcher, const char *name, int mode) __asm__("FUN_0807a834");
int MatcherPrepareOneSCL(struct SPMMatcher *matcher, const char *path, const char *name) __asm__("FUN_0807bb70");
int MatcherGetResult(struct SPMMatcher *matcher, struct SPMMsg *msg, struct GCFMessage *resp)
    __asm__("FUN_0807d9cc");
int MatcherVersionInfo(struct SPMMatcher *matcher, struct SPMMsg *msg, struct GCFMessage *resp)
    __asm__("FUN_0807f718");
int SPMResult_Create(void **result, int max) __asm__("FUN_080818e8");
int SPMResult_Reset(void *result) __asm__("FUN_0808196c");
int SPMResult_Destroy(void **result) __asm__("FUN_08081a90");
int SPMResult_GetF28(void *result, int *value) __asm__("FUN_08082190");
int Spellm_Init(void **spellm) __asm__("FUN_080d4994");
int Spellm_Deinit(void *spellm) __asm__("FUN_080d4924");
int Spellm_MatchReset(void *spellm) __asm__("FUN_080d35fc");
int Spellm_SetParam(void *spellm, int param, void *data, int value) __asm__("FUN_080d45d0");
int Spellm_GetParam(void *spellm, int param, void *value) __asm__("FUN_080d4cfc");
int Spellm_SetRecResult(void *spellm, const char *word, int value) __asm__("FUN_080d39a8");
int Spellm_TwoListMatch_Deinit(struct SpellmTLM *tlm) __asm__("FUN_080d97a8");
int SPMMatchThread(void *data) __asm__("FUN_0807fa18");

extern const int d_0817f658[17], d_0817f69c[1];
extern char s_08149c48[], s_08149ea8[], s_08149ebc[], s_08149f00[], s_08149f38[], s_08149f64[], s_08149f74[],
    s_08149f7c[], s_08149f88[], s_08149fc4[], s_08149ff4[], s_0814a030[], s_0814a060[], s_0814a088[], s_0814a0b0[],
    s_0814a0b8[], s_0814a0e0[], s_0814a110[], s_0814a140[], s_0814a178[], s_0814a1ac[], s_0814a1b8[], s_0814a1c4[],
    s_0814a1d0[], s_0814a1dc[], s_0814a1ec[], s_0814a1f8[], s_0814a20c[], s_0814a240[], s_0814a28c[], s_0814a2c4[],
    s_0814a300[], s_0814a314[];

static inline void GetListMode(struct SPMMatcher *matcher, const char *name, int *mode)
{
    int i;

    *mode = 0;
    if (matcher->multiList != 0) {
        for (i = 0; i < matcher->multiList->count; i++) {
            if (StarRec_PAL_strcmp(name, matcher->multiList->names[i]) == 0)
                *mode = i;
        }
        if (*mode > 1 && matcher->multiList->twoListMatch == 0)
            *mode = 0;
    }
}

static inline int CopySpellm(void *from, void **to)
{
    int ret = 1;
    int i;
    int value;
    void *data;

    if (Spellm_Init(to) != 0) {
        ret = 0;
    } else {
        for (i = 0; i < 17 && ret == 1; i++) {
            if (Spellm_GetParam(from, d_0817f658[i], &value) != 0)
                ret = 0;
            else if (Spellm_SetParam(*to, d_0817f658[i], 0, value) != 0)
                ret = 0;
        }
        for (i = 0; i < 1 && ret == 1; i++) {
            if (Spellm_GetParam(from, d_0817f69c[i], &data) != 0)
                ret = 0;
            else if (Spellm_SetParam(*to, d_0817f69c[i], data, 0) != 0)
                ret = 0;
        }
    }
    return ret;
}

static inline int SetRecogResults(struct SPMMatcher *matcher, void *spellm, struct SPMMsgString *strings)
{
    int ret = 1;
    struct SPMMsgString *string = 0;
    int value = 0;
    char *word = 0;
    int err;

    if (matcher == 0 || strings == 0) {
        ret = 0;
    } else {
        string = strings;
        while (ret == 1 && string != 0 && matcher->abort != 1) {
            if (SPMMsgString_Get(string, &word) == 1) {
                err = Spellm_SetRecResult(spellm, word, value);
                if (err == 8) {
                    CDispatcher_SendInfo2Router(matcher->cdispatcher, s_08149ff4);
                    if (string == strings) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    }
                    string = 0;
                } else if (err != 0) {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a030);
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                }
            } else {
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            }
            if (ret == 1 && string != 0) {
                if (SPMMsgString_Next(&string) != 1) {
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                } else {
                    if (value + 15 <= 100)
                        value += 15;
                }
            }
        }
        if (matcher->abort == 1 && ret == 1) {
            if (SPMMatch_HandleAbort(matcher) != 1)
                CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a060);
        }
    }
    return ret;
}

static inline int MatcherMatch(struct SPMMatcher *matcher, struct SPMMsg *msg)
{
    int ret = 1;
    struct SPMMsgString *strings = 0;
    char *list = 0;
    int nAltern = 0;
    int count = 0;
    int mode = 0;
    void *spellm = 0;
    struct SPMNameNode *node = 0;
    struct SPMMultiListConfig **names = 0;

    if (matcher == 0 || msg == 0) {
        ret = 0;
    } else if (matcher->handle == 0) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (matcher->confMatrix == 0) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149f38);
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (SPMMsgGetStringParam(s_08149f64, msg, &list) != 1) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (SPMMsgGetIntParam(s_08149f74, msg, &nAltern) != 1) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (SPMMsgGetStringListParam(s_08149f7c, msg, &strings) != 1) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else {
        GetListMode(matcher, list, &mode);
        if (mode == 1) {
            if (matcher->multiList->twoListMatch != 0) {
                if (Spellm_TwoListMatch_Deinit(matcher->multiList->twoListMatch) != 0) {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_08149f88);
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                } else {
                    matcher->multiList->twoListMatch = 0;
                }
            }
            if (Spellm_MatchReset(matcher->handle) != 0) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_08149fc4);
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            }
        }
        if (mode > 1) {
            if (CopySpellm(matcher->handle, &matcher->multiList->spellm) != 1) {
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            }
        }
        if (mode > 0) {
            if (SPMResult_Reset(matcher->result) != 1) {
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            }
        }
        if (mode == 2)
            spellm = matcher->multiList->spellm;
        else
            spellm = matcher->handle;
        if (nAltern > 0) {
            if (Spellm_SetParam(spellm, 3, 0, nAltern) != 0) {
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            }
        }
    }
    if (ret == 1 && matcher != 0) {
        if (SPMResult_GetF28(matcher->result, &count) != 1) {
            matcher->state = 4;
            matcher->error = 6;
            ret = 0;
        } else if (count == 0) {
            if (SetRecogResults(matcher, spellm, strings) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a088);
                ret = 0;
            }
        }
    }
    if (ret == 1 && matcher != 0) {
        if (FileExtension_Check(list, s_0814a0b0) != 0) {
            if (SPMMatch_IsBuffered(matcher, list) != 1) {
                if (SPMMatch_ReadHeader(matcher, list, list, 0) != 1) {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a0b8);
                    ret = 0;
                }
            }
            if (SPMMatch_ReadNames(matcher, list, &names) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a0e0);
                ret = 0;
            } else {
                for (node = (*names)->first; node != 0 && ret == 1; node = node->next) {
                    if (node->name != 0) {
                        if (MatcherMatchOneSCL(matcher, node->name, mode) != 1)
                            ret = 0;
                    }
                }
            }
            if ((*names)->temporary == 0) {
                if (SPMMatch_FreeNames(names) != 1) {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a110);
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                }
            }
        } else {
            if (MatcherMatchOneSCL(matcher, list, mode) != 1)
                ret = 0;
        }
    }
    if (mode > 1 && matcher != 0) {
        if (Spellm_Deinit(matcher->multiList->spellm) != 0) {
            matcher->state = 4;
            matcher->error = 6;
            ret = 0;
        }
        matcher->multiList->spellm = 0;
    }
    if (ret == 1) {
        if (matcher != 0 && matcher->state != 3)
            matcher->state = 1;
    }
    return ret;
}

static inline int MatcherConfig(struct SPMMatcher *matcher, struct SPMMsg *msg)
{
    int ret;
    int nAltern = 0;
    int priority = 0;
    int maxLength = 0;
    int partMatch = 0;
    int sortResult = 0;
    unsigned encoding;
    unsigned compareAlg;
    int maxResults = 0;
    int matrixNo = 0;

    matcher->error = 1;
    ret = 1;
    if (matcher == 0 || msg == 0) {
        ret = 0;
    } else if (matcher->handle == 0) {
        ret = 0;
    } else if (Spellm_SetParam(matcher->handle, 25, 0, 1) != 0) {
        ret = 0;
    } else if (SPMMsgGetIntParam(s_08149c48, msg, &matrixNo) != 1) {
        ret = 0;
    } else if (SPMMsgGetIntParam(s_0814a1ac, msg, &priority) != 1) {
        ret = 0;
    } else if (Spellm_SetParam(matcher->handle, 2, 0, priority) != 0) {
        ret = 0;
    } else if (SPMMsgGetIntParam(s_0814a1b8, msg, &maxLength) != 1) {
        ret = 0;
    } else if (Spellm_SetParam(matcher->handle, 8, 0, maxLength) != 0) {
        ret = 0;
    } else if (SPMMsgGetIntParam(s_0814a1c4, msg, &partMatch) != 1) {
        ret = 0;
    } else if (Spellm_SetParam(matcher->handle, 1, 0, partMatch) != 0) {
        ret = 0;
    } else if (SPMMsgGetIntParam(s_0814a1d0, msg, &sortResult) != 1) {
        ret = 0;
    } else if (SPMMatch_SetSortResult(matcher, sortResult) != 1) {
        ret = 0;
    } else if (SPMMsgGetIntParam(s_08149f74, msg, &nAltern) != 1) {
        ret = 0;
    } else if (Spellm_SetParam(matcher->handle, 3, 0, nAltern) != 0) {
        ret = 0;
    } else {
        matcher->f32[3] = nAltern;
        if (Spellm_SetParam(matcher->handle, 7, matcher->confMatrix, 0) != 0)
            ret = 0;
        if (matcher->confMatrix != 0) {
            if (Spellm_SetParam(matcher->handle, 22, 0, matrixNo) != 0)
                ret = 0;
        }
    }
    if (ret == 1) {
        if (SPMMsgGetIntParam(s_0814a1dc, msg, (int *)&encoding) != 1) {
            ret = 0;
        } else {
            if (encoding <= 3) {
                if (SPMMatch_SetEncoding(matcher, encoding) != 1)
                    ret = 0;
            } else {
                ret = 0;
            }
        }
    }
    if (ret == 1 && matcher != 0) {
        if (SPMMsgGetIntParam(s_0814a1ec, msg, (int *)&compareAlg) != 1) {
            ret = 0;
        } else {
            switch (compareAlg) {
            case 0:
                if (Spellm_SetParam(matcher->handle, 23, 0, 0) != 0)
                    ret = 0;
                break;
            case 1:
                if (Spellm_SetParam(matcher->handle, 23, 0, 1) != 0)
                    ret = 0;
                break;
            case 2:
                if (Spellm_SetParam(matcher->handle, 23, 0, 2) != 0)
                    ret = 0;
                break;
            case 3:
                if (Spellm_SetParam(matcher->handle, 23, 0, 3) != 0)
                    ret = 0;
                break;
            case 4:
                if (Spellm_SetParam(matcher->handle, 23, 0, 4) != 0)
                    ret = 0;
                break;
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                if (matcher->compare != 0) {
                    if (Spellm_SetParam(matcher->handle, 24, &matcher->compare, 0) != 0)
                        ret = 0;
                } else {
                    ret = 0;
                }
                break;
            default:
                ret = 0;
                break;
            }
        }
    }
    if (ret == 1 && matcher != 0) {
        if (SPMMsgGetIntParam(s_0814a1f8, msg, &maxResults) != 1) {
            ret = 0;
        } else if (maxResults != 0) {
            if (Spellm_SetParam(matcher->handle, 9, 0, maxLength * maxResults) != 0)
                ret = 0;
        }
    }
    if (matcher != 0 && matcher->result != 0) {
        if (SPMResult_Destroy(&matcher->result) != 1)
            ret = 0;
    }
    if (ret == 1 && matcher != 0) {
        if (SPMResult_Create(&matcher->result, nAltern) != 1)
            ret = 0;
    }
    if (ret == 1 && matcher != 0)
        matcher->state = 1;
    return ret;
}

static inline int MatcherVersionNumber(struct SPMMatcher *matcher, struct SPMMsg *msg, struct GCFMessage *resp)
{
    int ret = 1;

    if (matcher == 0 || msg == 0 || resp == 0) {
        ret = 0;
    } else {
        if (SPMMatch_SetMatrixVersionResp(matcher, 1, resp) != 1) {
            CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a240);
            ret = 0;
        }
        if (ret != 1) {
            ret = 1;
            if (SPMMatch_SetMatrixVersionResp(matcher, 6, resp) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a240);
                ret = 0;
            }
        }
    }
    return ret;
}

static inline int MatcherPrepareLists(struct SPMMatcher *matcher, struct SPMMsg *msg)
{
    int ret = 1;
    char *list = 0;
    char *temp = 0;
    struct SPMNameNode *node;

    if (matcher == 0 || msg == 0) {
        ret = 0;
    } else if (SPMMsgGetStringParam(s_08149f64, msg, &list) != 1) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (SPMMsgGetStringParam(s_0814a300, msg, &temp) != 1) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (FileExtension_Check(list, s_0814a0b0) != 0) {
        if (SPMMatch_ReadHeader(matcher, list, temp, 1) != 1) {
            ret = 0;
            CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a314);
        }
        for (node = matcher->config->first; node != 0 && ret == 1; node = node->next) {
            if (node->name != 0) {
                if (MatcherPrepareOneSCL(matcher, node->name, node->name) != 1)
                    ret = 0;
            }
        }
    } else {
        if (MatcherPrepareOneSCL(matcher, list, temp) != 1)
            ret = 0;
    }
    if (ret == 1 && matcher != 0) {
        if (matcher->state != 3) {
            matcher->state = 1;
            matcher->error = 1;
        }
    }
    return ret;
}

int SPMMatchThread(void *data)
{
    struct SPMMatcher *matcher = 0;
    struct SPMMsg *msg = 0;
    int done = 0;
    struct GCFMessage *resp = 0;
    int ok;
    int state;

    matcher = data;
    if (matcher != 0) {
        while (MsgQueue_ReceiveMsg((void *)matcher->f32[1], &msg) == 0) {
            if (msg == 0)
                continue;
            switch (SPMMsg_GetType(msg)) {
            case 0:
                ok = 1;
                resp = 0;
                matcher->state = 2;
                matcher->failed = 1;
                matcher->error = 1;
                SPMMatch_SetAbortFlag(matcher, 0);
                if (SPMMsgGetGCFParam(s_08149ea8, msg, &resp) == 1) {
                    ok = SPMAddError(resp, 1);
                    if (ok != 1)
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149ebc);
                    else if (SPMMatchSendResponse(matcher, resp) != 1)
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149f00);
                } else {
                    ok = 0;
                }
                if (StarRec_PAL_SemaSignal((void *)matcher->f16[0]) != 0) {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a2c4);
                } else if (ok == 1) {
                    if (MatcherMatch(matcher, msg) != 1) {
                        if (Spellm_MatchReset(matcher->handle) != 0)
                            CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a140);
                        if (matcher->result != 0) {
                            if (SPMResult_Reset(matcher->result) != 1)
                                CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a178);
                        }
                        matcher->f112[1] = 0;
                    }
                }
                break;
            case 4:
                resp = 0;
                ok = 0;
                state = SPMMatch_GetState(matcher);
                if (SPMMsgGetGCFParam(s_08149ea8, msg, &resp) == 1) {
                    if (state == 3) {
                        ok = SPMAddError(resp, 3);
                    } else if (state != 4) {
                        ok = SPMAddError(resp, 1);
                        if (ok == 1) {
                            matcher->state = 1;
                            matcher->error = 1;
                        }
                    } else {
                        ok = SPMAddError(resp, matcher->error);
                    }
                }
                SPMMatch_SetAbortFlag(matcher, 0);
                SPMMatch_ResetAbort(matcher);
                if (ok == 1) {
                    if (SPMMatchSendResponse(matcher, resp) != 1)
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149f00);
                } else {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_08149ebc);
                }
                break;
            case 7:
                resp = 0;
                ok = 0;
                state = SPMMatch_GetState(matcher);
                if (SPMMsgGetGCFParam(s_08149ea8, msg, &resp) == 1) {
                    if (state == 3) {
                        ok = SPMAddError(resp, 3);
                    } else if (state == 4) {
                        ok = SPMAddError(resp, matcher->error);
                    } else {
                        ok = SPMAddError(resp, 1);
                        if (ok != 1) {
                            matcher->state = 4;
                            matcher->error = 6;
                        } else {
                            matcher->state = 1;
                            matcher->error = 1;
                        }
                    }
                }
                SPMMatch_SetAbortFlag(matcher, 0);
                SPMMatch_ResetAbort(matcher);
                if (ok == 1) {
                    if (SPMMatchSendResponse(matcher, resp) != 1)
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149f00);
                } else {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_08149ebc);
                }
                if (StarRec_PAL_SemaSignal((void *)matcher->f16[0]) != 0)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a2c4);
                break;
            case 2:
                matcher->f112[1] = 0;
                matcher->failed = 1;
                matcher->state = 0;
                if (MatcherConfig(matcher, msg) != 1) {
                    matcher->state = 0;
                    matcher->error = 6;
                }
                if (StarRec_PAL_SemaSignal((void *)matcher->f16[0]) != 0)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a2c4);
                break;
            case 3:
                ok = 1;
                resp = 0;
                matcher->failed = 1;
                matcher->f112[1] = 0;
                matcher->state = 1;
                matcher->error = 1;
                if (Spellm_MatchReset(matcher->handle) != 0) {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a140);
                    matcher->state = 4;
                    matcher->error = 6;
                }
                if (matcher->result != 0) {
                    if (SPMResult_Reset(matcher->result) != 1) {
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a178);
                        matcher->state = 4;
                        matcher->error = 6;
                    }
                }
                if (SPMMsgGetGCFParam(s_08149ea8, msg, &resp) == 1) {
                    if (matcher->error == 1) {
                        ok = SPMAddError(resp, 1);
                        if (ok != 1)
                            CDispatcher_SendError2Router(matcher->cdispatcher, s_08149ebc);
                    } else {
                        ok = SPMAddError(resp, 6);
                    }
                } else {
                    ok = 0;
                }
                if (ok == 1) {
                    if (SPMMatchSendResponse(matcher, resp) != 1)
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149f00);
                } else {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_08149ebc);
                }
                if (StarRec_PAL_SemaSignal((void *)matcher->f16[0]) != 0)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a2c4);
                break;
            case 5:
                resp = 0;
                matcher->state = 1;
                matcher->error = 1;
                SPMMsgGetGCFParam(s_08149ea8, msg, &resp);
                if (MatcherGetResult(matcher, msg, resp) != 1)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a20c);
                if (SPMMatchSendResponse(matcher, resp) != 1)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_08149f00);
                if (StarRec_PAL_SemaSignal((void *)matcher->f16[0]) != 0)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a2c4);
                break;
            case 6:
                matcher->failed = 1;
                matcher->f112[1] = 0;
                if (matcher->result != 0) {
                    if (SPMResult_Reset(matcher->result) != 1)
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a178);
                }
                if (Spellm_MatchReset(matcher->handle) != 0)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a140);
                matcher->state = 0;
                matcher->error = 1;
                if (StarRec_PAL_SemaSignal((void *)matcher->f16[1]) != 0)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a2c4);
                break;
            case 9:
                resp = 0;
                SPMMsgGetGCFParam(s_08149ea8, msg, &resp);
                if (MatcherVersionNumber(matcher, msg, resp) == 1) {
                    if (SPMMatchSendResponse(matcher, resp) != 1)
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149f00);
                } else {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a28c);
                }
                if (StarRec_PAL_SemaSignal((void *)matcher->f16[0]) != 0)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a2c4);
                break;
            case 8:
                resp = 0;
                SPMMsgGetGCFParam(s_08149ea8, msg, &resp);
                if (MatcherVersionInfo(matcher, msg, resp) == 1) {
                    if (SPMMatchSendResponse(matcher, resp) != 1)
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149f00);
                }
                if (StarRec_PAL_SemaSignal((void *)matcher->f16[0]) != 0)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a2c4);
                break;
            case 1:
                done = 1;
                break;
            case 10:
                ok = 1;
                resp = 0;
                matcher->state = 2;
                matcher->error = 1;
                ok = 0;
                if (SPMMsgGetGCFParam(s_08149ea8, msg, &resp) == 1) {
                    ok = SPMAddError(resp, 1);
                    if (ok != 1)
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149ebc);
                    else if (SPMMatchSendResponse(matcher, resp) != 1)
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149f00);
                }
                if (StarRec_PAL_SemaSignal((void *)matcher->f16[0]) != 0)
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a2c4);
                else if (ok == 1)
                    MatcherPrepareLists(matcher, msg);
                break;
            }
            SPMMsg_Free(&msg);
            if (done == 1)
                break;
        }
    }
    return 0;
}
