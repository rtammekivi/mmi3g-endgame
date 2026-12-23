/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CStarterBaseD2Ev=0x088dd1cc _ZN9CIODeviceD1Ev=0x0807ff4c _ZN19CPackageListenerMapD1Ev=0x088dd5ac _ZN20CPackageListenerListD1Ev=0x088dd25c _ZdlPv=0x0807e414 _ZTV15CStarterHandler=0x096aa088 _ZN15CStarterHandlerD1Ev=0x088dd6ac _ZN15CStarterHandlerD0Ev=0x088dd5c4 */
#include "CStarterHandler.h"

extern const CHBTraceInfo tiStarterHandlerDtor __asm__("d_09d01e5c");
extern const char sStarterFile[] __asm__("s_096aa0b0");
int joinThread(unsigned short thread) __asm__("FUN_080836a4");
void hbAssert(int line, const char *file) __asm__("FUN_08084cfc");

CStarterHandler::~CStarterHandler()
{
    CHBTrace t(&tiStarterHandlerDtor);
    channel.close();
    if (joinThread(m_thread) == 0)
        hbAssert(100, sStarterFile);
    CPackageListenerMap &map = listeners;
    for (int i = 0; i <= listeners.m_last; i++) {
        if (*map.valueAt(i))
            delete *listeners.valueAt(i);
    }
}
