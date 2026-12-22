/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CStarterHandler.h"

extern const CHBTraceInfo tiStopPackage __asm__("d_09d01e38");
extern const char sStoppingPackage[] __asm__("s_096aa0dc");

void CStarterHandler::stopPackage(int package)
{
    CHBTrace t(&tiStopPackage);
    int cmd = 3;
    SStarterMsg m = { cmd, 0 };
    m.package = package;
    t.info(sStoppingPackage, package);
    channel.send(&m, 8, -1);
}
