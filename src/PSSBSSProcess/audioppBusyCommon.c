/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

extern const char msg_resp_header_failed[] __asm__("s_08385400");
extern const char key_result[] __asm__("s_083853e8");
extern const char AUDIOPP_ERROR_BUSY[] __asm__("s_0838543c");
extern const char msg_append_ident[] __asm__("s_08385450");
extern const char msg_send_failed[] __asm__("s_083854ac");

void audioppBusyCommon(struct audiopp_module *m, void *req)
{
    void *resp = 0;

    if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        CDispatcher_SendError2Router(m->owner, msg_resp_header_failed);
    if (GCFStruct_AppendIdentFV(resp, key_result, AUDIOPP_ERROR_BUSY) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        resp = 0;
        CDispatcher_SendError2Router(m->owner, msg_append_ident);
    } else if (CDispatcher_SendGCFStruct2Router(m->owner, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        resp = 0;
        CDispatcher_SendError2Router(m->owner, msg_send_failed);
    } else {
        resp = 0;
    }
}
