#ifndef CGTELNOTIFICATIONSHANDLER_H
#define CGTELNOTIFICATIONSHANDLER_H

#pragma interface
#include "CGTelCallHandler.h"

class CGTelNotificationsHandler;
typedef void (*NotificationFunction)(char *handler);

struct NotificationAction {
    int m_function;
    int m_offset;
};

enum { NOTIFICATION_LEVELS = 6 };

class CGTelNotificationsHandler {
public:
    CGTelNotificationsHandler(CTelephonyStubAccess *stub, CTelephoneFblockAccess *phone);
    virtual ~CGTelNotificationsHandler();
    virtual void setLevel(int level) __asm__("FUN_0841574c");
    virtual void restoreLevel();
    CHBString levelName(int level) const __asm__("FUN_084156b0");

private:
    NotificationFunction virtualAction(int function, int offset)
    {
        return *(NotificationFunction *)(*(char **)((char *)this + offset) + function - 1);
    }

    NotificationAction m_set[NOTIFICATION_LEVELS];
    NotificationAction m_clear[NOTIFICATION_LEVELS];
    CTelephoneFblockAccess *m_phone;
    CTelephonyStubAccess *m_stub;
    int m_level;
};

#endif
