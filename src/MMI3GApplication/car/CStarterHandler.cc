/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CStarterHandler.h"

extern const CHBTraceInfo tiStartPackage __asm__("d_09d01e44");
extern const char sStarterFile[] __asm__("s_096aa0b0");
extern const char sStartingPackage[] __asm__("s_096aa0c4");

void CStarterHandler::startPackage(int package)
{
    CHBTrace t(&tiStartPackage);
    SPackageInfo info;
    info.package = package;
    if (channel.devctl(0xc3100507, &info, sizeof info, 0, 3000) == 0)
        hbAssertFailed(147, sStarterFile);
    if (info.state != 2) {
        SStarterMsg m = { 2, package };
        t.info(sStartingPackage, package);
        channel.send(&m, 8, -1);
    }
}
