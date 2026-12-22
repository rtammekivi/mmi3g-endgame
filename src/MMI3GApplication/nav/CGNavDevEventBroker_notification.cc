/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CGNavDevCtrl.h"
#include "CGNavDevEventBroker.h"

int CGNavDevEventBroker::enableNotification(unsigned short functionId)
{
    if (m_controller->isConnected() == 0)
        return 0;
    CGNavDevNotifiedFunction *function = m_controller->device().functions()->find(functionId);
    return function ? m_controller->notifications().enable(functionId) : 1;
}
