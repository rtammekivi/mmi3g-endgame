/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 memset=0x0804b7cc _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN23CDiagnoseSpeechListenerC2Ev=0x090859e8 _ZN23CSPHPersistenceListenerC2Ev=0x0871a370 _ZTV29CEngineeringAccessPresCtrlSds=0x096d9574 _ZN29CEngineeringAccessPresCtrlSdsC1EP26CEngineeringAccessListener=0x08937f90 */
#include "CEngineeringAccessPresCtrlSds.h"

extern const CHBTraceInfo traceCtor __asm__("d_09d04700");
extern const char sPersistencePresCtrl[] __asm__("s_096d9980");
extern const char sSSSDiagnose[] __asm__("s_096d9994");
extern const char sCpp[] __asm__("s_096d95dc");
extern const char sInitialMActiveAudioArrayForRecord[] __asm__("s_096da5ac");
extern const char sText[] __asm__("s_096da5d0");
extern const char sPointerToCDiagnoseSpeechProxyCreateProxySSSDiagnoseIs0[] __asm__("s_096d9c3c");

CEngineeringAccessPresCtrlSds::CEngineeringAccessPresCtrlSds(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPHPersistenceProxyPtr(CSPHPersistenceProxy::createProxy(sPersistencePresCtrl)),
      mDiagnoseSpeechProxyPtr(CDiagnoseSpeechProxy::createProxy(sSSSDiagnose)),
      mActiveAudioArrayForRecord()
{

    CHBTrace trace(&traceCtor);
    if (mSPHPersistenceProxyPtr == 0)
        hbAssertFailed(49, sCpp);
    if (mDiagnoseSpeechProxyPtr == 0)
        hbAssertFailed(50, sCpp);
    if (mDiagnoseSpeechProxyPtr && mSPHPersistenceProxyPtr) {
        registerNotifications();
        trace.info(sInitialMActiveAudioArrayForRecord);
        for (unsigned char i = 0; i < 12; i++)
            mActiveAudioArrayForRecord[i] = 0;
        for (int i = 0; i < 10; i++)
            m_recordNames.append(CHBString(sText));
    } else {
        trace.error(sPointerToCDiagnoseSpeechProxyCreateProxySSSDiagnoseIs0);
    }
}
