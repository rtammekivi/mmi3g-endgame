/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN16CSisNotificationC1Ev=0x08ea1d38 _ZZN11CSISAdaptor12notificationEjE13notifications=0x09d22258 _ZGVZN11CSISAdaptor12notificationEjE13notifications=0x09d22250 */
#include "CSISAdaptor.h"

CSisNotification *CSISAdaptor::notification(unsigned int index)
{
    static CSisNotification notifications[MAX_NOTIFICATIONS];
    if (index >= MAX_NOTIFICATIONS)
        return 0;
    return &notifications[index];
}
