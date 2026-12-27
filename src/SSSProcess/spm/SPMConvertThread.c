/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "convert.h"

struct SPMMsg;
struct SPMMsgString;

int MsgQueue_ReceiveMsg(void *queue, struct SPMMsg **msg);
int StarRec_PAL_SemaSignal(void *sema);
void *internStarRec_PAL_calloc(unsigned count, unsigned size);
int Spellm_SetParam(void *spellm, int param, int index, int value) __asm__("FUN_080d45d0");
int Spellm_GetParam(void *spellm, int param, int *value) __asm__("FUN_080d4cfc");
int Spellm_MatchReset(void *spellm) __asm__("FUN_080d35fc");
int Spellm_MatrixLanguageSupport(void *spellm, const char **list, int count, const char ***languages, int *supported)
    __asm__("FUN_080d4024");
int SPMMsg_GetType(struct SPMMsg *msg) __asm__("FUN_080817a4");
int SPMMsgGetGCFParam(const char *name, struct SPMMsg *msg, struct GCFStruct **gcf) __asm__("FUN_08081698");
int SPMMsgGetIntParam(const char *name, struct SPMMsg *msg, int *value) __asm__("FUN_08081724");
int SPMMsgGetStringListParam(const char *name, struct SPMMsg *msg, struct SPMMsgString **strings)
    __asm__("FUN_080814b8");
int SPMMsgString_GetValue(struct SPMMsgString *string, const char **value) __asm__("FUN_0808187c");
int SPMMsgString_Next(struct SPMMsgString **string) __asm__("FUN_080818a0");
int SPMMsg_Free(struct SPMMsg **msg) __asm__("FUN_080811d4");
int SPMConvert_SetAbortFlag(struct SPMConverter *conv, int flag) __asm__("FUN_080758a8");
int SPMConvert_ResetAbort(struct SPMConverter *conv) __asm__("FUN_08075bd0");
int SPMConvert_GetStatus(struct SPMConverter *conv) __asm__("FUN_080758c0");
int SPMConvert_ClearResponse(struct GCFStruct *resp) __asm__("FUN_08078048");
int SPMConvert_AppendError(struct GCFStruct *gcf, unsigned status) __asm__("FUN_0807806c");
int SPMConvert_AppendLanguages(struct GCFStruct *gcf, unsigned status, int count, const char **languages)
    __asm__("FUN_08078158");
int SPMConvert_SendResponse(struct SPMConverter *conv, struct GCFStruct *resp) __asm__("FUN_08078314");
int SPMConvert_ConvertList(struct SPMConverter *conv, struct SPMMsg *msg) __asm__("FUN_08076b94");
int SPMConvertThread(void *arg) __asm__("FUN_08078398");

static inline int spmConvert_reset(struct SPMConverter *conv, struct SPMMsg *msg)
{
    int err;
    int nAltern = 0;
    int maxLength = 0;
    int matrixNo = 0;
    int partMatch = 0;
    int ret = 1;

    if (conv == 0 || msg == 0) {
        ret = 0;
    } else if ((err = SPMMsgGetIntParam("confusion_matrix_no", msg, &matrixNo)) != 1) {
        ret = 0;
    } else if ((err = SPMMsgGetIntParam("nAltern", msg, &nAltern)) != 1) {
        ret = 0;
    } else if ((err = Spellm_SetParam(conv->spellm, 3, 0, nAltern)) != 0) {
        ret = 0;
    } else if ((err = SPMMsgGetIntParam("strlen_max", msg, &maxLength)) != 1) {
        ret = 0;
    } else if ((err = Spellm_SetParam(conv->spellm, 8, 0, maxLength)) != 0) {
        ret = 0;
    } else if ((err = SPMMsgGetIntParam("partmatch", msg, &partMatch)) != 1) {
        ret = 0;
    } else if ((err = Spellm_SetParam(conv->spellm, 1, 0, partMatch)) != 0) {
        ret = 0;
    } else if ((err = Spellm_SetParam(conv->spellm, 21, 0, 0)) != 0) {
        conv->p2p = 0;
    } else {
        if ((err = Spellm_SetParam(conv->spellm, 7, (int)conv->scl, 0)) != 0) {
            ret = 0;
        } else if (conv->scl != 0) {
            if ((err = Spellm_SetParam(conv->spellm, 22, 0, matrixNo)) != 0)
                ret = 0;
        }
        if (ret == 1) {
            conv->state = 1;
            conv->f60 = maxLength;
            conv->p2p = 0;
        }
    }
    return ret;
}

static inline int spmConvert_getLanguages(struct SPMConverter *conv, struct SPMMsg *msg, struct GCFStruct *resp)
{
    int err = 0;
    int ret = 1;
    struct SPMMsgString *strings = 0;
    struct SPMMsgString *current = 0;
    int value = 0;
    const char *str = 0;
    const char **list = 0;
    const char **languages = 0;
    int count = 0;
    int supported = 0;
    int i = 0;

    if (conv == 0 || msg == 0 || resp == 0) {
        ret = 0;
    } else if (SPMMsgGetIntParam("language_count", msg, &count) != 1) {
        conv->state = 4;
        conv->error = 6;
        ret = 0;
    } else if (SPMMsgGetStringListParam("languages", msg, &strings) != 1 || strings == 0) {
        conv->state = 4;
        conv->error = 6;
        ret = 0;
    } else if (conv->scl == 0) {
        CDispatcher_SendError2Router(conv->cdispatcher, "spmConvert_getLanguages(): no matrix set.");
        conv->state = 4;
        conv->error = 6;
        ret = 0;
    } else if (Spellm_GetParam(conv->spellm, 32, &value) != 0) {
        CDispatcher_SendError2Router(conv->cdispatcher, "spmConvert_getLanguages(): Spellm_GetParam(SPMPI_MULTI_MATRIX_HAS_FWI) failed.");
        conv->state = 4;
        conv->error = 6;
        ret = 0;
    } else if (value != 1) {
        supported = 0;
    } else {
        if (Spellm_GetParam(conv->spellm, 29, &value) != 0) {
            CDispatcher_SendError2Router(conv->cdispatcher, "spmConvert_getLanguages(): Spellm_GetParam(SPMPI_MATRIX_NR_IS_FWI) failed.");
            conv->state = 4;
            conv->error = 6;
            ret = 0;
        } else if (value != 1) {
            CDispatcher_SendError2Router(conv->cdispatcher, "spmConvert_getLanguages(): no fullWordInput matrix set.");
            conv->state = 4;
            conv->error = 6;
            ret = 0;
        } else if (count > 0) {
            list = internStarRec_PAL_calloc(count, sizeof(*list));
            if (list == 0) {
                CDispatcher_SendError2Router(conv->cdispatcher, "spmConvert_getLanguages(): StarRec_PAL_calloc() failed.");
                conv->state = 4;
                conv->error = 5;
                ret = 0;
            }
        }
        if (list != 0 && ret == 1) {
            current = strings;
            while (current != 0 && ret == 1 && i <= count) {
                if (SPMMsgString_GetValue(current, &str) == 1 && str != 0) {
                    list[i++] = str;
                    if (SPMMsgString_Next(&current) != 1) {
                        conv->state = 4;
                        conv->error = 6;
                        ret = 0;
                    }
                } else {
                    conv->state = 4;
                    conv->error = 6;
                    ret = 0;
                }
            }
        }
        if (ret == 1 && (err = Spellm_MatrixLanguageSupport(conv->spellm, list, i, &languages, &supported)) != 0) {
            CDispatcher_SendError2Router(conv->cdispatcher, "spmConvert_getLanguages(): Spellm_MatrixLanguageSupport() failed.");
            conv->state = 4;
            conv->error = 6;
            ret = 0;
        }
    }
    if (resp != 0 && conv != 0 && SPMConvert_AppendLanguages(resp, conv->error, supported, languages) != 1) {
        conv->state = 4;
        conv->error = 6;
        SPMConvert_ClearResponse(resp);
        if (SPMConvert_AppendLanguages(resp, conv->error, 0, 0) != 1)
            CDispatcher_SendError2Router(conv->cdispatcher, "spmConvert_getLanguages(): failed to create an error response.");
    }
    if (list != 0)
        internStarRec_PAL_free(list);
    return ret;
}

int SPMConvertThread(void *arg)
{
    struct SPMConverter *conv = 0;
    struct SPMMsg *msg = 0;
    int stop = 0;
    struct GCFStruct *resp = 0;
    int ok;
    int result;
    int ret;
    int state;

    conv = arg;
    if (conv != 0) {
        while (MsgQueue_ReceiveMsg(conv->queue, &msg) == 0) {
            if (msg == 0)
                continue;
            switch (SPMMsg_GetType(msg)) {
            case 0:
                resp = 0;
                conv->state = 2;
                conv->error = ok = 1;
                ok = 0;
                SPMConvert_SetAbortFlag(conv, 0);
                SPMConvert_ResetAbort(conv);
                if (SPMMsgGetGCFParam("result_GCFStruct", msg, &resp) == 1 && SPMConvert_AppendError(resp, 1) == 1)
                    ok = SPMConvert_SendResponse(conv, resp) == 1;
                if (StarRec_PAL_SemaSignal(conv->doneSema) != 0)
                    CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): StarRec_PAL_SemaSignal() failed");
                else if (ok == 1 && SPMConvert_ConvertList(conv, msg) != 1 && Spellm_MatchReset(conv->spellm) != 0)
                    CDispatcher_SendError2Router(conv->cdispatcher, "ERROR: SPMConvertThread(): Spellm_MatchReset() failed.");
                break;
            case 4:
                resp = 0;
                ret = 0;
                state = SPMConvert_GetStatus(conv);
                if (SPMMsgGetGCFParam("result_GCFStruct", msg, &resp) == 1) {
                    if (state == 3) {
                        ret = SPMConvert_AppendError(resp, 3);
                    } else if (state != 4) {
                        ret = SPMConvert_AppendError(resp, 1);
                        if (ret != 1) {
                            conv->state = 4;
                            conv->error = 6;
                        } else {
                            conv->state = 1;
                            conv->error = 1;
                        }
                    } else {
                        ret = SPMConvert_AppendError(resp, conv->error);
                    }
                }
                SPMConvert_SetAbortFlag(conv, 0);
                SPMConvert_ResetAbort(conv);
                if (ret == 1) {
                    if (SPMConvert_SendResponse(conv, resp) != 1)
                        CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): ConvertSendResponse() failed");
                } else {
                    CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): SPMConvertSetSimpleRespGCFStruct() failed");
                }
                break;
            case 7:
                resp = 0;
                state = SPMConvert_GetStatus(conv);
                SPMMsgGetGCFParam("result_GCFStruct", msg, &resp);
                if (state == 3) {
                    ret = SPMConvert_AppendError(resp, 3);
                } else if (state == 4) {
                    ret = SPMConvert_AppendError(resp, conv->error);
                } else {
                    ret = SPMConvert_AppendError(resp, 1);
                    if (ret != 1) {
                        conv->state = 4;
                        conv->error = 6;
                    } else {
                        conv->state = 1;
                        conv->error = 1;
                    }
                }
                SPMConvert_SetAbortFlag(conv, 0);
                SPMConvert_ResetAbort(conv);
                if (ret == 1) {
                    if (SPMConvert_SendResponse(conv, resp) != 1)
                        CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): ConvertSendResponse() failed");
                } else {
                    CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): SPMConvertSetSimpleRespGCFStruct() failed");
                }
                if (StarRec_PAL_SemaSignal(conv->doneSema) != 0)
                    CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): StarRec_PAL_SemaSignal() failed");
                break;
            case 2:
                conv->error = 1;
                conv->state = 0;
                SPMConvert_ResetAbort(conv);
                if (spmConvert_reset(conv, msg) != 1) {
                    conv->state = 0;
                    conv->error = 6;
                }
                if (StarRec_PAL_SemaSignal(conv->doneSema) != 0)
                    CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): StarRec_PAL_SemaSignal() failed");
                break;
            case 6:
                conv->error = 1;
                conv->state = 0;
                if (Spellm_SetParam(conv->spellm, 21, 0, 0) != 0)
                    CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): reset Spellm_SetParam(P2P) failed.");
                conv->p2p = 0;
                SPMConvert_ResetAbort(conv);
                if (StarRec_PAL_SemaSignal(conv->abortSema) != 0)
                    CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): StarRec_PAL_SemaSignal() failed");
                break;
            case 11:
                resp = 0;
                if (SPMMsgGetGCFParam("result_GCFStruct", msg, &resp) != 1) {
                    CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): SPMMsgGetGCFStructParam(GCFStruct) failed.");
                } else {
                    result = spmConvert_getLanguages(conv, msg, resp);
                    if (result != 1)
                        CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): spmConvert_getLanguages() failed.");
                    if (SPMConvert_SendResponse(conv, resp) != 1)
                        CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): SPMConvertSendResponse() failed.");
                }
                ret = StarRec_PAL_SemaSignal(conv->doneSema);
                if (ret != 0)
                    CDispatcher_SendError2Router(conv->cdispatcher, "SPMConvertThread(): StarRec_PAL_SemaSignal() failed.");
                break;
            case 1:
                stop = 1;
                break;
            case 3:
            case 5:
            case 8:
            case 9:
            case 10:
                break;
            }
            if (msg != 0)
                SPMMsg_Free(&msg);
            if (stop == 1)
                break;
        }
    }
    return 0;
}

