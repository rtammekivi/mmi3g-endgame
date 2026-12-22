/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CGNavDevStateMachines.h"

void CGNavDevMachine::processEvent(const CGNavDevEvent &event)
{
    if (event.type() == 2) {
        if (!event.isActive())
            onDisconnected();
        else
            onConnected();
    }
}
