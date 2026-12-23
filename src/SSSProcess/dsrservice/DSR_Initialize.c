/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int CDispatcher_SendInfo2Router(void *router, const char *msg);
int StarRec_PAL_strlen(const char *s);
int SSDsr_Initialize(const char *brd, const char *ard, struct SSDsr *dsr) __asm__("FUN_080e9d74");
int SSDsr_GetStarRecParam(struct SSDsr *dsr, const char *name, char **value) __asm__("FUN_080eb3fc");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int DSR_Initialize(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080eb79c");

extern char s_081683fc[], s_081688b8[], s_081688c4[], s_08169380[], s_0816a328[], s_0816a368[], s_0816a4d8[];
extern char s_0816a6e0[], s_0816a710[], s_0816a738[], s_0816a768[], s_0816a774[], s_0816a7a8[], s_0816a7b4[];
extern char s_0816a7e8[], s_0816a7f8[], s_0816a804[], s_0816a84c[], s_0816a868[], s_0816a8ac[];

static inline int SSDsr_SendVersionInfo2Router(struct SSDsr *dsr)
{
    struct DynString *text = 0;
    char *info = 0;

    if (SSDsr_GetStarRecParam(dsr, s_0816a7f8, &info) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816a4d8);
        return 0;
    }
    if (StarRec_PAL_strlen(info) <= 0)
        CDispatcher_SendError2Router(dsr->router, s_0816a804);
    if (dynstring_init(&text) != 0)
        return 0;
    if (dynstring_append(text, s_0816a84c, info) != 0)
        return 0;
    if (CDispatcher_SendInfo2Router(dsr->router, text->text) != 0)
        CDispatcher_SendError2Router(dsr->router, s_0816a868);
    if (info != 0)
        internStarRec_PAL_free(info);
    if (text != 0)
        dynstring_deInit(&text);
    return 1;
}

int DSR_Initialize(struct SSDsr *handle, struct DsrMessage *msg)
{
    const char *brd = 0;
    const char *ard = 0;
    void *response = 0;
    struct SSDsr *dsr = handle;
    int err;

    if (handle == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816a6e0);
        return 1;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(dsr->router, s_08169380);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816a710);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816a738);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0816a768, &brd) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816a774);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0816a7a8, &ard) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816a7b4);
        return 1;
    }
    if (SSDsr_Initialize(brd, ard, dsr) != 0) {
        err = GCFStruct_AppendIdentFV(response, s_0816a7e8, s_081688b8);
    } else {
        if (SSDsr_SendVersionInfo2Router(dsr) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816a8ac);
        err = GCFStruct_AppendIdentFV(response, s_0816a7e8, s_081688c4);
    }
    if (err != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816a328);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816a368);
        return 1;
    }
    return 0;
}
