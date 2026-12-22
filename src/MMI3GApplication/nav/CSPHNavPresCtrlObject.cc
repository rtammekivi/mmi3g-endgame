/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17CNavPresenterStubD2Ev=0x0870c714 _ZN19CNavPresenterObjectD2Ev=0x080753b4 _ZN24CNavPresenterAppListenerD2Ev=0x08178e4c _ZN27CNavPresenterDeviceListenerD2Ev=0x08108b10 _ZN24CNavPresenterPersistenceD2Ev=0x0853ef34 _ZN20CNavPresenterMapInfoD2Ev=0x09068c84 _ZN26CNavPresenterTimerListenerD2Ev=0x080857fc _ZN29CNavPresenterRecorderListenerD2Ev=0x085744f0 _ZN24CNavPresenterErrorMemoryD2Ev=0x09029bf0 _ZN22CNavPresenterDiagnosisD2Ev=0x0902da4c _ZN21CNavPresenterLanguageD1Ev=0x08575590 _ZN20CNavPresenterCatalogD1Ev=0x08569dd8 _ZN9CHBStringD1Ev=0x08077774 _ZN20CNavPresenterSDSCtrlD1Ev=0x08598ad0 _ZN22CNavPresenterTraceCtrlD1Ev=0x08597290 _ZN20CNavPresenterPoiCtrlD1Ev=0x0859419c _ZN19CNavPresenterSOCtrlD1Ev=0x085928ec _ZN26CNavPresenterRouteInfoCtrlD1Ev=0x08591658 _ZN24CNavPresenterMessageCtrlD1Ev=0x0859001c _ZN29CNavPresenterImportExportCtrlD1Ev=0x08587fb8 _ZN32CNavPresenterPersistentRouteCtrlD1Ev=0x085864c0 _ZN18CNavPresenterRouteD1Ev=0x080fe54c _ZN21CNavPresenterLocationD1Ev=0x0833edd4 _ZN20CNavPresenterDetailsD1Ev=0x0855e270 _ZN24CNavPresenterDestinationD1Ev=0x080ff20c _ZN16CHBPeriodicTimerD1Ev=0x08094ab4 _ZN21CNavPresenterPositionD1Ev=0x0834557e _ZN23CNavPresenterUpdateCtrlD1Ev=0x08574770 _ZN24CNavPresenterTrafficCtrlD1Ev=0x085744a0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZTV21CSPHNavPresCtrlObject=0x09563cc0 _ZN21CSPHNavPresCtrlObjectD1Ev=0x08575ae8 _ZN21CSPHNavPresCtrlObjectD0Ev=0x085756e8 _ZdlPv=0x0807e414 _ZN17CNavPresenterJobsD1Ev=0x08c779a4 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CSPHNavPresCtrlObject.h"

extern const char s_navPresCtrl[] __asm__("s_09565fb8");

CSPHNavPresCtrlObject::~CSPHNavPresCtrlObject()
{
    if (m_routeService != 0)
        m_routeService->destroy();
    if (m_mapService != 0)
        m_mapService->destroy();
    if (m_jobs != 0) {
        m_jobs->stop();
        m_jobs->join();
        delete m_jobs;
        m_jobs = 0;
    }
    unregisterTrigger(CHBString(s_navPresCtrl));
}
