/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo traceDump __asm__("d_09d01f48");
extern const char sDumpBegin[] __asm__("s_096ac9b8");
extern const char sDumpEnd[] __asm__("s_096acc14");
extern const char sQCriticalIsPending[] __asm__("s_096ac9ec");
extern const char sCriticalVoltageStandbyIsPending[] __asm__("s_096aca04");
extern const char sCriticalVoltageOffIsPending[] __asm__("s_096aca28");
extern const char sCriticalTemperatureIsPending[] __asm__("s_096aca48");
extern const char sCriticalShutdownInProgress[] __asm__("s_096aca6c");
extern const char sShutdownRequestIsPending[] __asm__("s_096aca8c");
extern const char sShutdownInProgress[] __asm__("s_096acaac");
extern const char sRBDiagnosisIsActive[] __asm__("s_096acac4");
extern const char sDiagnosisIsActive[] __asm__("s_096acadc");
extern const char sDiagnoseFromTransport[] __asm__("s_096acaf4");
extern const char sTransportFromDiagnose[] __asm__("s_096acb10");
extern const char sSWDLIsActive[] __asm__("s_096acb2c");
extern const char sCDLIsActive[] __asm__("s_096acb40");
extern const char sCurrentPersistencyStatus[] __asm__("s_096acb50");
extern const char sStorePersistence[] __asm__("s_096acb70");
extern const char sMostLockIsStable[] __asm__("s_096acb88");
extern const char sPowerDownDelayIsEnabled[] __asm__("s_096acba0");
extern const char sStandbyNoMostIsEnabled[] __asm__("s_096acbbc");
extern const char sPhoneActivity[] __asm__("s_096acbd8");
extern const char sDisplayState[] __asm__("s_096acbec");
extern const char sVehicleModelD3[] __asm__("s_096acc00");

void COnOffFSMHandler::traceAttributes()
{
    CHBTrace trace(&traceDump);
    trace.info(sDumpBegin);
    if (trace.isEnabled(64))
        trace.debug(sQCriticalIsPending, m_data.m_qCriticalIsPending);
    if (trace.isEnabled(64))
        trace.debug(sCriticalVoltageStandbyIsPending, m_data.m_criticalVoltageStandbyIsPending);
    if (trace.isEnabled(64))
        trace.debug(sCriticalVoltageOffIsPending, m_data.m_criticalVoltageOffIsPending);
    if (trace.isEnabled(64))
        trace.debug(sCriticalTemperatureIsPending, m_data.m_criticalTemperatureIsPending);
    if (trace.isEnabled(64))
        trace.debug(sCriticalShutdownInProgress, m_data.m_criticalShutdownInProgress);
    if (trace.isEnabled(64))
        trace.debug(sShutdownRequestIsPending, m_data.m_shutdownRequestIsPending);
    if (trace.isEnabled(64))
        trace.debug(sShutdownInProgress, m_data.m_shutdownInProgress);
    if (trace.isEnabled(64))
        trace.debug(sRBDiagnosisIsActive, m_data.m_rbDiagnosisIsActive);
    if (trace.isEnabled(64))
        trace.debug(sDiagnosisIsActive, m_data.m_diagnosisIsActive);
    if (trace.isEnabled(64))
        trace.debug(sDiagnoseFromTransport, m_data.m_diagnoseFromTransport);
    if (trace.isEnabled(64))
        trace.debug(sTransportFromDiagnose, m_data.m_transportFromDiagnose);
    if (trace.isEnabled(64))
        trace.debug(sSWDLIsActive, m_data.m_swdlIsActive);
    if (trace.isEnabled(64))
        trace.debug(sCDLIsActive, m_data.m_cdlIsActive);
    if (trace.isEnabled(64))
        trace.debug(sCurrentPersistencyStatus, m_data.m_currentPersistencyStatus);
    if (trace.isEnabled(64))
        trace.debug(sStorePersistence, m_data.m_storePersistence);
    if (trace.isEnabled(64))
        trace.debug(sMostLockIsStable, m_data.m_mostLockIsStable);
    if (trace.isEnabled(64))
        trace.debug(sPowerDownDelayIsEnabled, m_data.m_powerDownDelayIsEnabled);
    if (trace.isEnabled(64))
        trace.debug(sStandbyNoMostIsEnabled, m_data.m_standbyNoMostIsEnabled);
    if (trace.isEnabled(64))
        trace.debug(sPhoneActivity, m_data.m_phoneActivity);
    if (trace.isEnabled(64))
        trace.debug(sDisplayState, m_displayState);
    if (trace.isEnabled(64))
        trace.debug(sVehicleModelD3, m_vehicleModelD3);
    trace.info(sDumpEnd);
}
