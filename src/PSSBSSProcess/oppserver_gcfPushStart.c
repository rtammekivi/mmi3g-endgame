/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

extern const char msg_name[] __asm__("s_0837ad1c");
extern const char msg_type[] __asm__("s_0837ad58");
extern const char evt_name[] __asm__("s_0837ad94");
extern const char ident_handle[] __asm__("s_0837abe4");
extern const char msg_handleFailed[] __asm__("s_0837abec");
extern const char ident_name[] __asm__("s_0837adb0");
extern const char msg_nameFailed[] __asm__("s_0837adb8");
extern const char ident_type[] __asm__("s_0837ade8");
extern const char msg_typeFailed[] __asm__("s_0837adf0");
extern const char ident_length[] __asm__("s_0837ace4");
extern const char msg_lengthFailed[] __asm__("s_0837ae20");

void oppserver_gcfPushStart(struct oppgcf_handle *handle, const char *name, const char *type, int length) __asm__("FUN_081c7b8c");

void oppserver_gcfPushStart(struct oppgcf_handle *handle, const char *name, const char *type, int length)
{
    void *evt = 0;

    do {
        OPPGCF_CHECK_SELF(handle, 508, oppgcf_msgHandleNull, oppgcf_msgHandleFreed, oppgcf_msgHandleBad, return)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(name, 509, msg_name, return)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(type, 510, msg_type, return)
    } while (oppgcf_busy);
    if (handle->server != 0 && handle->server->pSelf != 0 && handle->server == handle->server->pSelf
        && GCFStruct_CreateEvnt(handle->dest, evt_name, &evt) == 0) {
        if (GCFStruct_AppendIntFV(evt, ident_handle, handle->id + 1) != 0)
            CDispatcher_SendError2Router(handle->server->cdispatcher, msg_handleFailed);
        if (GCFStruct_AppendStringFV(evt, ident_name, name) != 0)
            CDispatcher_SendError2Router(handle->server->cdispatcher, msg_nameFailed);
        if (GCFStruct_AppendStringFV(evt, ident_type, type) != 0)
            CDispatcher_SendError2Router(handle->server->cdispatcher, msg_typeFailed);
        if (GCFStruct_AppendIntFV(evt, ident_length, length) != 0)
            CDispatcher_SendError2Router(handle->server->cdispatcher, msg_lengthFailed);
        oppserver_gcfSend(handle->server->cdispatcher, &evt);
    }
}
