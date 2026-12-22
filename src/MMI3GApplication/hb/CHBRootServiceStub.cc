/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
#include "CHBRootServiceStub.h"

void CHBRootService::dispatch(const CHBRootServiceEvent &event)
{
    switch (event.type) {
    case THREAD_TERMINATED:
        handleThread(event.thread);
        break;
    case COMPONENT_LOADED:
        handleComponent(event.component());
        break;
    case WATCHDOG_WARNING:
        handleWatchdog(event.component());
        break;
    }
}
