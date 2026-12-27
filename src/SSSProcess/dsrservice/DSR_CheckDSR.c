/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetIdentifier(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int StarRec_PAL_strcmp(const char *a, const char *b);
int itostr(int value, char **text);
int DsrF_GetParam(int handle, int no, ...) __asm__("FUN_080aacb0");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int SSDsr_Initialize(const char *brd, const char *ard, struct SSDsr *dsr) __asm__("FUN_080e9d74");
int SSDsr_Finish(struct SSDsr *dsr) __asm__("FUN_080e9970");
int SSDsr_SetCheckDSRStrListsInRespGCFStruct(struct SSDsr *dsr, void *response, const char *spmClass)
    __asm__("FUN_080ee3b8");
int DSR_CheckDSR(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080ee68c");

extern char s_081683fc[], s_0816a768[], s_0816a7a8[], s_0816e648[], s_0816e7d0[], s_0816e828[], s_0816efe4[];
extern char s_0816f010[], s_0816f03c[], s_0816f060[], s_0816f090[], s_0816f0c0[], s_0816f0f0[], s_0816f100[];
extern char s_0816f138[], s_0816f164[], s_0816f1a0[], s_0816f1dc[], s_0816f208[], s_0816f244[], s_0816f274[];
extern char s_0816f2b8[], s_0816f2ec[], s_0816f330[], s_0816f370[], s_0816f3ac[], s_0816f3ec[], s_0816f418[];
extern char s_0816f460[], s_0816f498[], s_0816f4e8[], s_0816f520[], s_0816f530[], s_0816f548[], s_0816f55c[];
extern char s_0816f594[], s_0816f5a4[], s_0816f5f0[], s_0816f63c[];

static inline int SSDSR_CheckDSR(struct SSDsr *dsr, const char *ard, const char *brd, const char *coverage,
                                 char **version)
{
    int count = 0;
    int *ids = 0;
    int err = 0;

    if (dsr == 0) {
        err = 3;
    } else if (dsr->router == 0) {
        err = 3;
    } else if (ard == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816f138, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816f164);
        CDispatcher_SendError2Router(dsr->router, s_0816f1a0);
        err = 3;
    } else if (brd == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816f1dc, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816f164);
        CDispatcher_SendError2Router(dsr->router, s_0816f208);
        err = 3;
    } else if (coverage == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816f244, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816f164);
        CDispatcher_SendError2Router(dsr->router, s_0816f274);
        err = 3;
    } else if (version == 0) {
        err = 3;
    } else if (*version != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816f2b8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816f164);
        CDispatcher_SendError2Router(dsr->router, s_0816f2ec);
        err = 3;
    } else if (dsr->handle >= 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816e648, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816f164);
        CDispatcher_SendError2Router(dsr->router, s_0816f330);
        err = 3;
    } else {
        if (SSDsr_Initialize(brd, ard, dsr) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816f370);
            err = 3;
        } else if (DsrF_GetParam(dsr->handle, 0x20b, &count, &ids) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816f164);
            CDispatcher_SendError2Router(dsr->router, s_0816f3ac);
            err = 3;
        } else if (count != 1) {
            if (SSDsr_SetErrorMsg(dsr, s_0816f3ec, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816f164);
            CDispatcher_SendError2Router(dsr->router, s_0816f418);
            err = 3;
        } else if (itostr(*ids, version) != 1) {
            if (SSDsr_SetErrorMsg(dsr, s_0816f460, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816f164);
            CDispatcher_SendError2Router(dsr->router, s_0816f498);
            err = 3;
        }
        if (dsr->handle >= 0) {
            if (SSDsr_Finish(dsr) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816f164);
                CDispatcher_SendError2Router(dsr->router, s_0816f4e8);
                err = 3;
            }
            dsr->handle = -1;
        }
        if (err == 0) {
            if (StarRec_PAL_strcmp(coverage, s_0816f520) != 0 && StarRec_PAL_strcmp(coverage, s_0816f530) != 0
                && StarRec_PAL_strcmp(coverage, s_0816f548) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816f164);
                CDispatcher_SendError2Router(dsr->router, s_0816f55c);
                err = 3;
            }
        }
        if (err != 0) {
            if (*version != 0) {
                internStarRec_PAL_free(*version);
                *version = 0;
            }
            *version = 0;
        }
    }
    return err;
}

int DSR_CheckDSR(struct SSDsr *handle, struct DsrMessage *msg)
{
    struct SSDsr *dsr = 0;
    void *response = 0;
    char *version = 0;
    const char *ard = 0;
    const char *brd = 0;
    const char *coverage = 0;
    int ret = 0;

    if (handle == 0) {
        ret = 1;
    } else {
        dsr = handle;
        if (dsr->router == 0) {
            ret = 1;
        } else if (msg == 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816efe4);
            ret = 1;
        } else if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816f010);
            ret = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816f03c);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816f060);
            ret = 1;
        } else if (GCFStruct_GetString(msg, s_0816a7a8, &ard) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816f090);
            ret = 1;
        } else if (GCFStruct_GetString(msg, s_0816a768, &brd) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816f0c0);
            ret = 1;
        } else if (GCFStruct_GetIdentifier(msg, s_0816f0f0, &coverage) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816f100);
            ret = 1;
        } else if (SSDSR_CheckDSR(dsr, ard, brd, coverage, &version) != 0) {
            if (SSDsr_SetCheckDSRStrListsInRespGCFStruct(dsr, response, version) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816f5a4);
                ret = 1;
            } else if (GCFStruct_AppendIdentFV(response, s_0816f594, s_0816e7d0) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816f5f0);
                ret = 1;
            }
        } else {
            if (SSDsr_SetCheckDSRStrListsInRespGCFStruct(dsr, response, version) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816f5a4);
                ret = 1;
            } else if (GCFStruct_AppendIdentFV(response, s_0816f594, s_0816e828) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816f5f0);
                ret = 1;
            }
        }
        if (ret == 0) {
            if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816f63c);
                ret = 1;
            } else {
                response = 0;
            }
        }
        if (response != 0)
            GCFStruct_FreeGCFStruct(response);
        if (version != 0) {
            internStarRec_PAL_free(version);
            version = 0;
        }
    }
    return ret;
}
