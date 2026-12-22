/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlRequestGuardC1ERK9CHBString=0x0862383c _ZN17CSwdlRequestGuardD1Ev=0x08623850 _ZN11CSwdlStringC1Ev=0x08609ac0 */
#include "CSWDLDevCtrl.h"

extern const CHBString swdlDirectory __asm__("d_09ce31c4");
extern const CHBString updateFileName __asm__("d_09ce31c0");
int system(const char *command) __asm__("FUN_085d08d4");

extern const char sRequestRestartHU[] __asm__("s_095a8e60");
extern const char sRm[] __asm__("s_095a8e74");
extern const char sSlash[] __asm__("s_095a8e78");

void CSWDLDevCtrl::requestRestartHU()
{
    CSwdlRequestGuard guard(sRequestRestartHU);
    CSPHSWDownloadStubDebug::requestRestartHU();
    if (m_phase == 4) {
        m_retryTimer.stop();
        CSwdlString command;
        command.append(CSwdlString(sRm)).append(CSwdlString(swdlDirectory + CHBString(sSlash) + updateFileName));
        system(command.c_str());
    }
    CSPHOnOffClient::requestReboot(1);
}
