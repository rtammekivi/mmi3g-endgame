/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-regmove -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/lwt */
/* asmtree-syms: _ZN14SLwtPoiRequestC1Ev=0x08f1e0b4 */
#pragma interface

#include "CLwtPoiSearchManager.h"

void *peekQueue(CNavDataQueue *queue, unsigned *size) __asm__("FUN_081fb9b8");
int popQueue(CNavDataQueue *queue) __asm__("FUN_081fb910");
void *getHandlers() __asm__("FUN_08f1c4ec");
void clearHandlers(void *handlers) __asm__("FUN_08f1c310");

int CLwtPoiSearchManager::handleRequest(CNavDataQueue *queue)
{
    int isHandled = 0;
    unsigned size;
    const SLwtPoiMessage *message = (const SLwtPoiMessage *)peekQueue(queue, &size);
    if (message) {
        SLwtPoiRequest request;
        Handler handler = getHandler(message, request);
        clearHandlers(getHandlers());
        if (handler) {
            popQueue(queue);
            (this->*handler)(request);
            isHandled = 1;
        }
    } else {
        popQueue(queue);
    }
    return isHandled;
}
