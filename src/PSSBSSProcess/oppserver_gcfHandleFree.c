/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

extern const char msg_instances[] __asm__("s_0837b164");
extern const char msg_serverFreed[] __asm__("s_0837b254");
extern const char msg_serverBad[] __asm__("s_0837b1bc");
extern const char msg_serverNull[] __asm__("s_0837b2d4");

static inline void oppserver_gcfHandleRemove(struct oppgcf_handle *handle)
{
    do {
        OPPGCF_CHECK_SELF(handle, 1306, oppgcf_msgHandleNull, oppgcf_msgHandleFreed, oppgcf_msgHandleBad, return)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_SELF(handle->server, 1308, msg_serverNull, msg_serverFreed, msg_serverBad, return)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(handle->server->instances, 1309, msg_instances, return)
    } while (oppgcf_busy);
    if (StarRec_DynArray_Set(handle->server->instances, handle->id, 0) == 0)
        handle->id = -1;
}

void oppserver_gcfHandleFree(struct oppgcf_handle *handle)
{
    do {
        OPPGCF_CHECK_SELF(handle, 1229, oppgcf_msgHandleNull, oppgcf_msgHandleFreed, oppgcf_msgHandleBad, return)
    } while (oppgcf_busy);
    oppserver_gcfHandleRemove(handle);
    internStarRec_PAL_free(handle->dest);
    handle->dest = 0;
    StarRec_PAL_memset(handle, 0, 20);
    internStarRec_PAL_free(handle);
}
