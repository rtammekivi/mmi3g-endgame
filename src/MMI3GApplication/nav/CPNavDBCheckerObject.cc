/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN9CHBStringD1Ev=0x08077774 _ZTV20CPNavDBCheckerObject=0x095690c8 _ZN20CPNavDBCheckerObjectC1EP17CNavCheckerParentPKc=0x08581e80 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN14CNavStringListC1Ev=0x080642b0 _ZN20CNavCheckerNdrClientC2EPKc=0x0853f8ec _ZN26CNavCheckerSelectionClientC2EPKc=0x087282a0 _ZN24CNavCheckerTimerListenerC2Ev=0x0808581c _ZN16CHBPeriodicTimerC1EP24CNavCheckerTimerListener=0x08094968 _ZN18CNavCheckerPacketsC1Ev=0x0857fbe8 _ZN15CNavCheckerFscsC1Ev=0x08099b5c _ZN20CNavCheckerSelectionC1Ev=0x08607c94 _ZN19CNavCheckerDatabaseC1Ev=0x0857e730 _ZN21CNavCheckerDescriptorC1Ev=0x0857fae0 */
#include "CPNavDBCheckerObject.h"

extern const CHBTraceInfo traceChecker __asm__("d_09ce0ab0");
extern const CHBString missingDatabaseText __asm__("d_09ce0a90");
extern const CHBString missingVersionText __asm__("d_09ce0aac");
extern CPNavDBCheckerObject *databaseChecker __asm__("d_09a37a68");
extern const char s_ndr[] __asm__("s_0956aa10");
extern const char s_softwareDownloadSelection[] __asm__("s_0956aa14");
extern const char s_noText[] __asm__("s_09569d54");

CPNavDBCheckerObject::CPNavDBCheckerObject(CNavCheckerParent *parent, const char *name)
    : CNavCheckerNdrClient(s_ndr),
      CNavCheckerSelectionClient(s_softwareDownloadSelection),
      m_mode(0),
      m_parent(parent),
      m_progressState(0),
      m_checkIndex(0),
      m_progressTimer(this),
      m_packagesTimer(this),
      m_lvmTimer(this),
      m_retryTimer(this),
      m_retryCount(0),
      m_hasError(0),
      m_isWaitingForPackages(0),
      m_packetIndex(-1),
      m_isRegionListValid(0),
      m_installationState(0),
      m_isLvmRunning(0)
{
    CHBTrace trace(&traceChecker);
    databaseChecker = this;
    registerClient(0x203b3, name);
    registerClient(0x203b5, name);
    registerClient(0x203b8, name);
    registerClient(0x20224, name);
    writePersistence(0x203b9, missingDatabaseText, 0);
    writePersistence(0x203ba, missingVersionText, 0);
    CNavStringList texts;
    texts.append(s_noText);
    setSisStringArray(0x203bb, texts);
}
