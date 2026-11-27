/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

extern const char msg_data[] __asm__("s_0837ac28");
extern const char evt_name[] __asm__("s_0837ac64");
extern const char ident_handle[] __asm__("s_0837abe4");
extern const char msg_handleFailed[] __asm__("s_0837ac7c");
extern const char ident_data[] __asm__("s_0837acac");
extern const char msg_dataFailed[] __asm__("s_0837acb4");
extern const char ident_length[] __asm__("s_0837ace4");
extern const char msg_lengthFailed[] __asm__("s_0837acec");

void oppserver_gcfPushData(struct oppgcf_handle *handle, const char *data, int length) __asm__("FUN_081c79f0");

void oppserver_gcfPushData(struct oppgcf_handle *handle, const char *data, int length)
{
    void *evt = 0;

    do {
        OPPGCF_CHECK_SELF(handle, 560, oppgcf_msgHandleNull, oppgcf_msgHandleFreed, oppgcf_msgHandleBad, return)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(data, 561, msg_data, return)
    } while (oppgcf_busy);
    if (handle->server != 0 && handle->server->pSelf != 0 && handle->server == handle->server->pSelf
        && GCFStruct_CreateEvnt(handle->dest, evt_name, &evt) == 0) {
        char *hex = 0;
        int hexLen = 0;

        if (StarRec_HexCodecEncode(data, length, 0, &hexLen) == 0) {
            hex = internStarRec_PAL_calloc(hexLen, 1);
            if (hex != 0 && StarRec_HexCodecEncode(data, length, hex, &hexLen) != 0) {
                internStarRec_PAL_free(hex);
                hex = 0;
            }
        }
        if (GCFStruct_AppendIntFV(evt, ident_handle, handle->id + 1) != 0)
            CDispatcher_SendError2Router(handle->server->cdispatcher, msg_handleFailed);
        if (GCFStruct_AppendStringFV(evt, ident_data, hex) != 0)
            CDispatcher_SendError2Router(handle->server->cdispatcher, msg_dataFailed);
        if (GCFStruct_AppendIntFV(evt, ident_length, length) != 0)
            CDispatcher_SendError2Router(handle->server->cdispatcher, msg_lengthFailed);
        oppserver_gcfSend(handle->server->cdispatcher, &evt);
        internStarRec_PAL_free(hex);
    }
}
