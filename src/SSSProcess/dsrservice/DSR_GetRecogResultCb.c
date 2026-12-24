/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_AppendFV(void *msg, void *fv);
int GCFStruct_FreeFV(void *fv);
int DSR_GetRecogResultCb(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080ea360");

extern char s_08169688[], s_081696bc[], s_081680c4[], s_0816970c[], s_0816974c[], s_0816977c[];
extern char s_081697bc[], s_081697e8[], s_08169820[], s_08169854[], s_081698a0[], s_081698e4[];
extern char s_08169934[], s_08169978[], s_081688b8[], s_08169988[], s_081699cc[], s_081699d8[];
extern char s_08169a0c[], s_08169a3c[], s_08169a6c[];

int DSR_GetRecogResultCb(struct SSDsr *dsr, struct DsrMessage *msg)
{
    int active = 1;
    void *fv = 0;
    void *response = 0;

    if (dsr == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_08169688);
        return 1;
    }
    if (dsr->audioLock == 0) {
        CDispatcher_SendError2Router(dsr->router, s_081696bc);
        return 1;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(dsr->router, s_081680c4);
    if (msg->type == 3) {
        if (StarRec_PAL_MutexWait(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816970c);
        if (SSDsr_AbortRecog(dsr) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816974c);
            if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0)
                CDispatcher_SendError2Router(dsr->router, s_0816977c);
            return 1;
        }
        if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816977c);
        return 0;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_081697bc);
        return 1;
    }
    if (SSDsr_IsRecogResultActive(dsr, &active) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_081697e8);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_08169820);
        return 1;
    }
    if (active == 1) {
        if (GCFStruct_AppendIdentFV(response, s_08169978, s_081688b8) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_08169988);
            return 1;
        }
        if (GCFStruct_InitListFV(&fv, s_081699cc) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_081699d8);
            return 1;
        }
        if (GCFStruct_AppendFV(response, fv) != 0) {
            GCFStruct_FreeGCFStruct(response);
            GCFStruct_FreeFV(fv);
            CDispatcher_SendError2Router(dsr->router, s_08169a0c);
            return 1;
        }
        if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_08169a3c);
            return 1;
        }
    } else {
        if (StarRec_PAL_MutexWait(dsr->respLock) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_08169854, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_081680c4);
            CDispatcher_SendError2Router(dsr->router, s_081698a0);
            return 1;
        }
        if (DSR_GetRecogResult(dsr) != 0) {
            if (StarRec_PAL_MutexSignal(dsr->respLock) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081698e4, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_081680c4);
                CDispatcher_SendError2Router(dsr->router, s_08169934);
            }
            if (GCFStruct_AppendIdentFV(response, s_08169978, s_081688b8) != 0) {
                GCFStruct_FreeGCFStruct(response);
                CDispatcher_SendError2Router(dsr->router, s_08169988);
                return 1;
            }
            if (GCFStruct_InitListFV(&fv, s_081699cc) != 0) {
                GCFStruct_FreeGCFStruct(response);
                CDispatcher_SendError2Router(dsr->router, s_081699d8);
                return 1;
            }
            if (GCFStruct_AppendFV(response, fv) != 0) {
                GCFStruct_FreeGCFStruct(response);
                GCFStruct_FreeFV(fv);
                CDispatcher_SendError2Router(dsr->router, s_08169a0c);
                return 1;
            }
            if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
                GCFStruct_FreeGCFStruct(response);
                CDispatcher_SendError2Router(dsr->router, s_08169a3c);
                return 1;
            }
        } else {
            if (dsr->response != 0) {
                GCFStruct_FreeGCFStruct(dsr->response);
                dsr->response = 0;
                CDispatcher_SendError2Router(dsr->router, s_08169a6c);
                if (StarRec_PAL_MutexSignal(dsr->respLock) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_081698e4, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_081680c4);
                    CDispatcher_SendError2Router(dsr->router, s_08169934);
                }
                return 1;
            }
            if (GCFStruct_AppendIdentFV(response, s_08169978, s_081688b8) != 0) {
                GCFStruct_FreeGCFStruct(response);
                CDispatcher_SendError2Router(dsr->router, s_08169988);
                if (StarRec_PAL_MutexSignal(dsr->respLock) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_081698e4, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_081680c4);
                    CDispatcher_SendError2Router(dsr->router, s_08169934);
                }
                return 1;
            }
            dsr->response = response;
            response = 0;
            if (StarRec_PAL_MutexSignal(dsr->respLock) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081698e4, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_081680c4);
                CDispatcher_SendError2Router(dsr->router, s_08169934);
            }
        }
    }
    return 0;
}
