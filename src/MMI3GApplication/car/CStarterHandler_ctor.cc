/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CStarterBaseC2Ev=0x088dd1ec _ZN9CIODeviceC1Ev=0x0807ff34 _ZN19CPackageListenerMapC1Ev=0x088dd7d0 _ZTV15CStarterHandler=0x096aa088 _ZN15CStarterHandlerC1Ev=0x088dd7e8 */
#include "CStarterHandler.h"

extern const CHBTraceInfo tiStarterHandler __asm__("d_09d01e68");
extern const char sStarterFile[] __asm__("s_096aa0b0");
extern const char sStarterWorkerThread[] __asm__("s_096aa0f4");
extern const char sStarterDevice[] __asm__("s_096aa108");
extern const char sSrvStarterVersion[] __asm__("s_096aa11c");
extern const char sSrvStarterClientVersion[] __asm__("s_096aa14c");
extern const char sCoreVersionMismatch[] __asm__("s_096aa184");
extern const char sConfigVersionMismatch[] __asm__("s_096aa1b0");

CStarterHandler::CStarterHandler() : m_thread(startThread(sStarterWorkerThread)), m_packageCount(27)
{
    CHBTrace t(&tiStarterHandler);
    if (channel.open(sStarterDevice, 2) == 0)
        hbAssertFailed(59, sStarterFile);
    SStarterVersion v;
    if (channel.devctl(0x40100501, &v, sizeof v, 0, 3000) == 0)
        hbAssertFailed(64, sStarterFile);
    t.info(sSrvStarterVersion, v.coreMajor, v.coreMinor, v.configMajor, v.configMinor);
    t.info(sSrvStarterClientVersion, 1, 2, 107, 0);
    if (v.coreMajor != 1 || v.coreMinor != 2)
        t.error(sCoreVersionMismatch);
    if (v.configMajor != 107 || v.configMinor != 0)
        t.error(sConfigVersionMismatch);
    setInstance();
}
