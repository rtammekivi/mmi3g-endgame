/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-skip-blocks -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN20CBrowserPresCtrlStubC2Ev=0x0913d300 _ZN13CHBDeviceBaseC2Ev=0x08075388 _ZN15CBrowserDevCtrlC2EPKc=0x08f67c70 _ZN19CBrowserDevListenerC2Ev=0x08f6313c _ZN26CDisplayManagementPresCtrlC2EPKc=0x09179cb4 _ZN26CSoftwareDownloadSelectionC2EPKc=0x08607ddc _ZN7CHddMgrC2EPKc=0x09032aec _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN21CBrowserStateListenerC2Ev=0x0881a3f8 _ZN20CBrowserStateMachineC1EP21CBrowserStateListener=0x0881aa1c _ZN16CBrowserMediaMgrC1EP21CBrowserMediaListener=0x08822f6c _ZN18CBrowserActivationC1Ev=0x0881f21c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN16CBrowserPresCtrlC1Ev=0x08818ae0 _ZTV16CBrowserPresCtrl=0x09651e1c */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CBrowserPresCtrl.h"

extern const CHBTraceInfo browserCtorTrace __asm__("d_09cfc710");
extern const char nameBrowserDevCtrl[] __asm__("s_09654818");
extern const char nameDisplayManagement[] __asm__("s_09654828");
extern const char nameDownloadSelection[] __asm__("s_09654844");
extern const char nameHddMgr[] __asm__("s_09654860");
extern const char emptyText[] __asm__("s_096527bc");
extern const char msgStartStopFix[] __asm__("s_0965486c");
extern const char msgInstanceName[] __asm__("s_09652f04");
extern const char *startUrl __asm__("d_09a3ba84");
extern const CHBString downloadInstance __asm__("d_09cfc264");
extern const SDownloadClient downloadClient __asm__("d_09cfc268");

CBrowserPresCtrl::CBrowserPresCtrl()
    : CBrowserDevCtrl(nameBrowserDevCtrl), CDisplayManagementPresCtrl(nameDisplayManagement),
      CSoftwareDownloadSelection(nameDownloadSelection), CHddMgr(nameHddMgr), m_stateMachine(this), m_session(0),
      m_state(18), m_startUrl(startUrl), m_688(0), m_692(0), m_696(0), m_700(emptyText), m_932(0), m_936(1),
      m_940(0), m_944(0), m_mediaMgr(this), m_1128(0), m_1132(0), m_1136(0), m_1140(0), m_1164(0), m_1212(this),
      m_1228(this), m_1244(0), m_1248(300), m_1252(0), m_1256(this), m_1272(1000), m_download(0)
{
    CHBTrace trace(&browserCtorTrace);
    int download = 0;
    if (trace.isEnabled(64))
        trace.debug(msgStartStopFix);
    m_mediaMgr.fillAvailableMediaList(m_availableMedia);
    CHBString instance(m_activation.name());
    if (trace.isEnabled(64))
        trace.debug(msgInstanceName, instance.c_str());
    if (instance == downloadInstance) {
        openDownloadSession();
        activate(downloadClient, 1, 0, 0);
        showDownload();
        download = 1;
    }
    m_stateMachine.start();
    m_stateMachine.trigger(download);
    publishState();
}
