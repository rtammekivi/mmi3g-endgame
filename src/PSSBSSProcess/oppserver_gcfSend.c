/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

extern const char msg_cdispatcher[] __asm__("s_0837a998");
extern const char msg_gcfStruct[] __asm__("s_0837a9dc");
extern const char msg_gcfStructVal[] __asm__("s_0837aa20");
extern const char msg_sendFailed[] __asm__("s_0837aa64");

void oppserver_gcfSend(void *cdispatcher, void **gcfStruct)
{
    do {
        OPPGCF_CHECK_PTR(cdispatcher, 1098, msg_cdispatcher, return)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(gcfStruct, 1099, msg_gcfStruct, return)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(*gcfStruct, 1100, msg_gcfStructVal, return)
    } while (oppgcf_busy);
    if (CDispatcher_SendGCFStruct2Router(cdispatcher, *gcfStruct) != 0) {
        CDispatcher_SendError2Router(cdispatcher, msg_sendFailed);
        GCFStruct_FreeGCFStruct(*gcfStruct);
        *gcfStruct = 0;
    } else
        *gcfStruct = 0;
}
