/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "lwtTracing.h"

#pragma interface

class IRecoverable {
public:
    virtual void recover() = 0;
};

class CRecoveryProxy : public IRecoverable {
public:
    virtual void recover() __asm__("FUN_08f0dc6c");

private:
    IRecoverable *volatile m_delegate;
};

int sleepMilliseconds(int duration) __asm__("FUN_08e880d8");

extern const char s_waitingForDelegate[] __asm__("s_0991e9c8");

void CRecoveryProxy::recover()
{
    int count = 0;
    while (!m_delegate) {
        if (count++ % 10 == 0)
            lwtTrace(lwtTraceInfo, s_waitingForDelegate);
        sleepMilliseconds(10);
    }
    m_delegate->recover();
}
