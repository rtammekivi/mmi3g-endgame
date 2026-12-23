/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN20SLwtPoiResultMessageC1EP13CNavDataQueuett=0x08f07178 */
#include "CLwtPoiSearchResultBase.h"
#include "CNavDataQueue.h"
#include "lwtTracing.h"

extern const char noResultMessage[] __asm__("s_099229d4");
extern const char sendFailed[] __asm__("s_09922a1c");

void *CLwtPoiSearchResultBase::getResultMsg(const SLwtPoiRequest &request, int size, int handle)
{
    SLwtPoiResultMessage *message = (SLwtPoiResultMessage *)request.getQueue()->reserve(size);
    if (message) {
        new (message) SLwtPoiResultMessage(m_replyQueue, handle < 0 ? request.getHandle() : handle, request.getJob());
    } else {
        lwtTrace(lwtTraceInfo, noResultMessage);
    }
    return message;
}

void CLwtPoiSearchResultBase::sendMessage(const SLwtPoiRequest &request, int size)
{
    if (request.getQueue()->commit(size))
        lwtTrace(lwtTraceInfo, sendFailed);
}
