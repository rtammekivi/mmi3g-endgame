/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
#pragma interface
#include "CTmcRdsDriver.h"
#include "tmcTrace.h"

extern const char textSwitchOn[] __asm__("s_09431018");
extern const char textSwitchOff[] __asm__("s_09431034");

extern "C" void *memset(void *destination, int value, unsigned size);

enum { TMC_RDS_SWITCH = 5004 };

static inline int isSwitchedOn(int isOff)
{
    return isOff <= 0;
}

int CTmcRdsDriver::requestSwitch(int isOn)
{
    int isOff = !isOn;
    if (isOff != !m_isSwitchOn) {
        CTmcRdsQueue *queue = output();
        if (queue) {
            STmcRdsRequest request;
            memset(&request, 0, sizeof(request));
            request.m_0 = 1;
            request.m_id = TMC_RDS_SWITCH;
            if (isSwitchedOn(isOff)) {
                request.m_x = 1;
                navTrace(&tmcNotice, textSwitchOn);
            } else {
                request.m_x = isOn;
                navTrace(&tmcNotice, textSwitchOff);
            }
            return queue->send(&request, sizeof(request), 10);
        }
    }
    return 0;
}
