/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -fno-rerun-cse-after-loop */
#include "dsrservice.h"

extern char s_08166660[], s_0816b454[], s_0816b484[], s_0816b4ac[], s_0816b4dc[], s_0816b4e8[], s_0816b52c[];

int DSR_GetErrorMsg(struct SSDsr *self, struct DsrMessage *msg)
{
    struct SSDsr *dsr = self;
    void *response = 0;
    const char *text;

    if (dsr == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816b454);
        return 1;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816b484);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816b4ac);
        return 1;
    }
    text = s_08166660;
    if (dsr->errorMsg->text != 0)
        text = dsr->errorMsg->text;
    if (GCFStruct_AppendStringFV(response, s_0816b4dc, text) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(self->router,
            s_0816b4e8);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816b52c);
        return 1;
    }
    return 0;
}

