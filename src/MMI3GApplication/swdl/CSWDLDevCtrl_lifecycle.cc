/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZdlPv=0x0807e414 _ZN16CSWDLDevCtrlBaseD2Ev=0x080753b4 _ZN23CSwdlVersionEventClientD2Ev=0x0860cb80 _ZN10CSwdlTimerD1Ev=0x086ed054 _ZN18CSwdlTimerListenerD2Ev=0x080857fc _ZN27CSPHSwdlSelectionClientBaseD2Ev=0x0872830c _ZN22CASWDLMetaInfoListenerD2Ev=0x086ea5bc _ZN20CASWDLMetaInfoReaderD1Ev=0x086a64bc _ZTV12CSWDLDevCtrl=0x095a86fc _ZN12CSWDLDevCtrlD1Ev=0x08626b40 _ZN12CSWDLDevCtrlD0Ev=0x086266c8 _ZThn20_N12CSWDLDevCtrlD1Ev=0x08626b34 _ZThn20_N12CSWDLDevCtrlD0Ev=0x086266bc _ZThn324_N12CSWDLDevCtrlD1Ev=0x08626b24 _ZThn324_N12CSWDLDevCtrlD0Ev=0x086266ac _ZThn340_N12CSWDLDevCtrlD1Ev=0x08626b14 _ZThn340_N12CSWDLDevCtrlD0Ev=0x0862669c _ZThn352_N12CSWDLDevCtrlD1Ev=0x08626b04 _ZThn352_N12CSWDLDevCtrlD0Ev=0x0862668c _ZThn368_N12CSWDLDevCtrlD1Ev=0x08626af4 _ZThn368_N12CSWDLDevCtrlD0Ev=0x0862667c _ZThn384_N12CSWDLDevCtrlD1Ev=0x08626ae4 _ZThn384_N12CSWDLDevCtrlD0Ev=0x0862666c _ZThn388_N12CSWDLDevCtrlD1Ev=0x08626ad4 _ZThn388_N12CSWDLDevCtrlD0Ev=0x0862665c _ZThn496_N12CSWDLDevCtrlD1Ev=0x08626ac4 _ZThn496_N12CSWDLDevCtrlD0Ev=0x0862664c _ZThn716_N12CSWDLDevCtrlD1Ev=0x08626ab4 _ZThn716_N12CSWDLDevCtrlD0Ev=0x0862663c _ZThn732_N12CSWDLDevCtrlD1Ev=0x08626aa4 _ZThn732_N12CSWDLDevCtrlD0Ev=0x0862662c _ZThn748_N12CSWDLDevCtrlD1Ev=0x08626a94 _ZThn748_N12CSWDLDevCtrlD0Ev=0x0862661c _ZThn760_N12CSWDLDevCtrlD1Ev=0x08626a84 _ZThn760_N12CSWDLDevCtrlD0Ev=0x0862660c _ZThn776_N12CSWDLDevCtrlD1Ev=0x08626a74 _ZThn776_N12CSWDLDevCtrlD0Ev=0x086265fc _ZThn788_N12CSWDLDevCtrlD1Ev=0x08626a64 _ZThn788_N12CSWDLDevCtrlD0Ev=0x086265ec _ZThn804_N12CSWDLDevCtrlD1Ev=0x08626a54 _ZThn804_N12CSWDLDevCtrlD0Ev=0x086265dc _ZThn816_N12CSWDLDevCtrlD1Ev=0x08626a44 _ZThn816_N12CSWDLDevCtrlD0Ev=0x086265cc _ZThn832_N12CSWDLDevCtrlD1Ev=0x08626a34 _ZThn832_N12CSWDLDevCtrlD0Ev=0x086265bc _ZN23CSPHSWDownloadStubDebugD2Ev=0x08633b88 _ZN15CSPHOnOffClientD2Ev=0x08769b7c _ZN21CSwdlDiagnosisSessionD2Ev=0x08c55ed0 _ZN19CSPSwdlDevCtrlDebugD2Ev=0x0862d1f8 _ZN20CSwdlMostEventClientD2Ev=0x0862659c _ZN21CSPHPersistenceClientD2Ev=0x087189b4 _ZN14CSPHMostClientD2Ev=0x08dd34b0 _ZN23CSPHTelephonyClientBaseD2Ev=0x0873084c _ZN11CSwdlClientD1Ev=0x086550f4 */
#include "CSWDLDevCtrl.h"

extern char instanceCount __asm__("d_09a38430");
void stopDownloadControl() __asm__("FUN_086bcc38");

CSWDLDevCtrl::~CSWDLDevCtrl()
{
    if (m_selection) {
        delete m_selection;
        m_selection = 0;
    }
    if (m_progress) {
        delete m_progress;
        m_progress = 0;
    }
    if (m_deviceInfo) {
        delete m_deviceInfo;
        m_deviceInfo = 0;
    }
    if (m_logging) {
        delete m_logging;
        m_logging = 0;
    }
    if (m_presCtrl) {
        delete m_presCtrl;
        m_presCtrl = 0;
    }
    if (m_480) {
        delete m_480;
        m_480 = 0;
    }
    if (m_484) {
        delete m_484;
        m_484 = 0;
    }
    stopDownloadControl();
    unsubscribeVersionEvents();
    instanceCount--;
}
