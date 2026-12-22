/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBLoggerD1Ev=0x08df18ac _ZN15CMoipDaemonStubC2Ev=0x08c5551c _ZN15CMoipDaemonStubD2Ev=0x08c55548 _ZN11CMoipObjectC2Ev=0x08075388 _ZN11CMoipObjectD2Ev=0x080753b4 _ZN15CMoipDeviceStubC2Ev=0x08c55ea4 _ZN15CMoipDeviceStubD2Ev=0x08c55ed0 _ZN20CHBMOSTOverIPManagerC1ER18IMoipConfiguration=0x08184a08 _ZTV34CHBMostOverIPDaemonInterfaceImplEx=0x094029cc _ZTV11CMoipDaemon=0x09402938 _ZN34CHBMostOverIPDaemonInterfaceImplExC2ER18IMoipConfiguration=0x08182780 _ZN34CHBMostOverIPDaemonInterfaceImplExD2Ev=0x0818287c _ZN34CHBMostOverIPDaemonInterfaceImplExD1Ev=0x0818290c _ZN34CHBMostOverIPDaemonInterfaceImplExD0Ev=0x0818299c _ZN11CMoipDaemonC1Ev=0x0818247c _ZN11CMoipDaemonD1Ev=0x081824d0 _ZN11CMoipDaemonD0Ev=0x08182518 */
#include "CHBMostOverIPDaemonInterfaceImplEx.h"

extern const char daemonFile[] __asm__("s_09402a1c");
extern const char s_moip[] __asm__("s_09402a44");
extern const char s_listening[] __asm__("s_09402a4c");

CHBMostOverIPDaemonInterfaceImplEx::CHBMostOverIPDaemonInterfaceImplEx(IMoipConfiguration &configuration)
    : m_manager(new CHBMOSTOverIPManager(configuration))
{
    if (!m_manager)
        hbAssertFailed(37, daemonFile);
    CHBLogger(CHBString(s_moip), 's').info(1, s_listening, configuration.port()->number());
}

CHBMostOverIPDaemonInterfaceImplEx::~CHBMostOverIPDaemonInterfaceImplEx()
{
    if (m_manager)
        delete m_manager;
    m_manager = 0;
}

CMoipDaemon::CMoipDaemon()
    : CHBMostOverIPDaemonInterfaceImplEx(moipConfiguration)
{
}

CMoipDaemon::~CMoipDaemon()
{
}
