#ifndef CHBLOGFUNCCONFIGMANAGER_H
#define CHBLOGFUNCCONFIGMANAGER_H

#pragma interface
#include "CHBLogFuncBase.h"

class CHBLogFuncConfigManager {
public:
    static CHBLogFuncConfigManager *instance() __asm__("FUN_08c59114");
    CHBLogFuncConfig *config(unsigned notificationTimeout, int maxNotifications, unsigned timeout,
        unsigned methodTimeout, unsigned timeout40, int retries40, unsigned timeout41, int retries41,
        unsigned timeout42, int retries42, unsigned timeout7, int retries7, unsigned timeout6, int retries6,
        unsigned busyTimeout, int maxBusyRetries, unsigned p68, unsigned p72, unsigned retryTimeout, int maxRetries)
        __asm__("FUN_08c59334");
    void release(CHBLogFuncConfig *config) __asm__("FUN_08c59a58");
};

#endif
