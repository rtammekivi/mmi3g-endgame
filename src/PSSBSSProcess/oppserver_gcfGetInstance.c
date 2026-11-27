/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

extern const char ident_handle[] __asm__("s_0837abe4");
extern const char msg_missing[] __asm__("s_0837ae50");
extern const char msg_instNull[] __asm__("s_0837ae6c");
extern const char msg_instFreed[] __asm__("s_0837aeb0");
extern const char msg_instBad[] __asm__("s_0837af28");
extern const char msg_message[] __asm__("s_0837afb0");
extern const char msg_invalid[] __asm__("s_0837aff0");



void *oppserver_gcfGetInstance(struct oppgcf_server *instance, void *message)
{
    void *inst = 0;
    int *handle = 0;

    do {
        OPPGCF_CHECK_SELF(instance, 1156, msg_instNull, msg_instFreed, msg_instBad, return 0)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(message, 1157, msg_message, return 0)
    } while (oppgcf_busy);
    if (GCFStruct_GetInteger(message, ident_handle, &handle) != 0)
        CDispatcher_SendError2Router(instance->cdispatcher, msg_missing);
    else if (StarRec_DynArray_Get(instance->instances, *handle - 1, &inst) != 0)
        CDispatcher_SendError2Router(instance->cdispatcher, msg_invalid);
    else if (inst == 0)
        CDispatcher_SendError2Router(instance->cdispatcher, msg_invalid);
    return inst;
}
