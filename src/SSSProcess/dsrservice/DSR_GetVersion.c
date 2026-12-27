/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -fno-rerun-cse-after-loop */
#include "dsrservice.h"

int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int DsrF_Initialize(void) __asm__("FUN_080ac104");
int DsrF_Abort(int handle) __asm__("FUN_080afa84");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int SSDsr_GetStarRecParam(struct SSDsr *dsr, const char *name, char **value) __asm__("FUN_080eb3fc");
int SSDsr_SetVersionListsInRespGCFStruct(struct SSDsr *dsr, void *response, const char *version, const char *info)
    __asm__("FUN_080edc90");
int DSR_GetVersion(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080ee0cc");

extern char s_081683fc[], s_0816a7f8[], s_0816e458[], s_0816e488[], s_0816e4b4[], s_0816e4dc[], s_0816e50c[];
extern char s_0816e540[], s_0816e580[], s_0816e5cc[], s_0816e600[], s_0816e648[], s_0816e670[], s_0816e6b4[];
extern char s_0816e6f4[], s_0816e734[], s_0816e778[], s_0816e780[], s_0816e7bc[], s_0816e7d0[], s_0816e7dc[];
extern char s_0816e828[], s_0816e830[], s_0816e87c[];

static inline int SSDsr_GetVersion(struct SSDsr *dsr, const char **version, char **info)
{
    char *value = 0;
    int ret = 0;

    if (dsr->router == 0) {
        ret = 3;
    } else if (*version != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816e50c, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816e540);
        CDispatcher_SendError2Router(dsr->router, s_0816e580);
        ret = 3;
    } else if (info == 0) {
        ret = 3;
    } else if (*info != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816e5cc, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816e540);
        CDispatcher_SendError2Router(dsr->router, s_0816e600);
        ret = 3;
    } else if (dsr->handle >= 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816e648, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816e540);
        CDispatcher_SendError2Router(dsr->router, s_0816e670);
        ret = 3;
    } else {
        dsr->handle = DsrF_Initialize();
        if (dsr->handle < 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816e6b4, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816e540);
            CDispatcher_SendError2Router(dsr->router, s_0816e6f4);
            ret = 3;
        } else {
            if (SSDsr_GetStarRecParam(dsr, s_0816a7f8, &value) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816e540);
                ret = 3;
                CDispatcher_SendError2Router(dsr->router, s_0816e734);
            } else {
                *info = value;
                value = 0;
                *version = s_0816e778;
            }
            if (value != 0) {
                internStarRec_PAL_free(value);
                value = 0;
            }
            if (DsrF_Abort(dsr->handle) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816e540);
                ret = 3;
                CDispatcher_SendError2Router(dsr->router, s_0816e780);
            }
            dsr->handle = -1;
            if (ret != 0) {
                if (*info != 0) {
                    internStarRec_PAL_free(*info);
                    *info = 0;
                }
                *version = 0;
            }
        }
    }
    return ret;
}

int DSR_GetVersion(struct SSDsr *handle, struct DsrMessage *msg)
{
    struct SSDsr *dsr = 0;
    void *response = 0;
    char *info = 0;
    const char *version = 0;
    int ret = 0;

    if (handle == 0) {
        ret = 1;
    } else {
        dsr = handle;
        if (dsr->router == 0) {
            ret = 1;
        } else if (msg == 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816e458);
            ret = 1;
        } else if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816e488);
            ret = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816e4b4);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816e4dc);
            ret = 1;
        } else if (SSDsr_GetVersion(dsr, &version, &info) != 0) {
            if (SSDsr_SetVersionListsInRespGCFStruct(dsr, response, version, info) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816e7dc);
                ret = 1;
            } else if (GCFStruct_AppendIdentFV(response, s_0816e7bc, s_0816e7d0) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816e830);
                ret = 1;
            }
        } else {
            if (SSDsr_SetVersionListsInRespGCFStruct(dsr, response, version, info) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816e7dc);
                ret = 1;
            } else if (GCFStruct_AppendIdentFV(response, s_0816e7bc, s_0816e828) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816e830);
                ret = 1;
            }
        }
        if (ret == 0) {
            if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(dsr->router, s_0816e87c);
            } else {
                response = 0;
            }
        }
        if (response != 0)
            GCFStruct_FreeGCFStruct(response);
        if (info != 0) {
            internStarRec_PAL_free(info);
            info = 0;
        }
    }
    return ret;
}
