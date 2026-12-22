/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 */
#include "CPNavUpdateCtrl.h"

const char *workerJobName(int job) __asm__("FUN_0858886c");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

extern const CHBTraceInfo traceUpdate __asm__("d_09ce0e14");
extern const CHBTraceInfo traceWorker __asm__("d_09ce0e08");
extern const CHBString mapStyleCommand __asm__("d_09ce0c34");
extern const char sMount[] __asm__("s_0956f90c");
extern const char sD[] __asm__("d_0956fcac");
extern const char sCPNavUpdateCtrlCheckMapStylesLinkStartWorkerthreadToSetLinkForMapStyleDb[] __asm__("s_0956fcb0");
extern const char sCPNavUpdateCtrlCheckMapStylesLinkStartWorkerthreadToSetLinkForMapStyleDb2[] __asm__("s_0956fd0c");
extern const char sCPNavUpdateCtrlStartWorkerThreadFromQueueSParSFailed[] __asm__("s_09570278");
extern const char sCPNavUpdateCtrlStartWorkerThreadFromQueueSParSSucceeded[] __asm__("s_095702bc");
extern const char sCPNavUpdateCtrlStartWorkerThreadJobSIsQueuedParamS[] __asm__("s_09570ac8");
extern const char sCPNavUpdateCtrlStartWorkerThreadStrVectorParamDS[] __asm__("s_09570b08");
extern const char sCPNavUpdateCtrlStartWorkerThreadWorkerThreadRunningWaiting[] __asm__("s_09570b44");
extern const char sCfDontUseDynamicContent1[] __asm__("s_09571fa4");
extern const char sCfDontUseDynamicContent0[] __asm__("s_0957205c");
extern const char sCPNavUpdateCtrlSetWorkerThreadResultsSComplete[] __asm__("s_095720c8");
extern const char sCPNavUpdateCtrlSetWorkerThreadResultsCrcOfAciosDbIniS[] __asm__("s_09572100");
extern const char sCPNavUpdateCtrlSetWorkerThreadResultsWritingSisVersion[] __asm__("s_09572144");
extern const char sCPNavUpdateCtrlSetWorkerThreadResultsERewriteAciosFileResultD[] __asm__("s_09572180");
extern const char sCPNavUpdateCtrlSetWorkerThreadResultsERenameAciosFileResultD[] __asm__("s_095721c4");
extern const char sCPNavUpdateCtrlOnETCNavStateUpdateD[] __asm__("s_09572378");
extern const char sCPNavUpdateCtrlProcessEventBasicInitDelayTimerExpiredCallHandleMediaChange[] __asm__("s_095723a4");
extern const char sCPNavUpdateCtrlProcessEventHighInitDelayTimerExpired[] __asm__("s_095723fc");
extern const char sCPNavUpdateCtrlProcessEventTimerOnDISKErrorUpdateErrD[] __asm__("s_0957243c");
extern const char sCPNavUpdateCtrlProcessEventTimerOnHydraErrorUpdateErrD[] __asm__("s_0957247c");
extern const char sCPNavUpdateCtrlProcessEventTimerOnDISKInsertStateUpdateErrD[] __asm__("s_095724c0");
extern const char sCPNavUpdateCtrlProcessEventMDebounceDiskEjectTimerExpired[] __asm__("s_09572508");
extern const char sCPNavUpdateCtrlProcessEventLowVoltageTimerExpired[] __asm__("s_09572548");

void CPNavUpdateCtrl::startWorkerThread(int job, const CHBString &parameter, const CNavStringList &parameters)
{
    CHBTrace trace(&traceWorker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlStartWorkerThreadJobSIsQueuedParamS, workerJobName(job), parameter.c_str());
    for (int i = 0; i < parameters.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlStartWorkerThreadStrVectorParamDS, i, parameters.at(i).c_str());
    }
    m_jobs.append(job);
    m_jobParameters.append(parameter);
    m_jobPaths.append(parameters);
    if (m_isWorkerRunning) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlStartWorkerThreadWorkerThreadRunningWaiting);
        return;
    }
    startWorkerThreadFromQueue();
}

void CPNavUpdateCtrl::startWorkerThreadFromQueue()
{
    if (m_jobs.count() != 0) {
        CHBTrace trace(&traceWorker);
        const int &job = m_jobs.at(0);
        const CHBString &parameter = m_jobParameters.at(0);
        const CNavStringList &paths = m_jobPaths.at(0);
        if (!m_listener->addJob(job, parameter, paths)) {
            if (trace.isEnabled(64)) {
                const char *name = workerJobName(m_jobs.at(0));
                trace.debug(sCPNavUpdateCtrlStartWorkerThreadFromQueueSParSFailed, name, m_jobParameters.at(0).c_str());
            }
        } else {
            m_isWorkerRunning = 1;
            if (trace.isEnabled(64)) {
                const char *name = workerJobName(m_jobs.at(0));
                trace.debug(sCPNavUpdateCtrlStartWorkerThreadFromQueueSParSSucceeded, name, m_jobParameters.at(0).c_str());
            }
        }
        m_jobs.remove(0, 0);
        m_jobParameters.remove(0, 0);
        m_jobPaths.remove(0, 0);
    }
}

void CPNavUpdateCtrl::checkMapStylesLink()
{
    CHBTrace trace(&traceWorker);
    if (m_isMapStyleChanged && m_mapStyle.length() != 0 && m_model != 3) {
        m_isMapStyleChanged = 0;
        int variant = m_model == 0 ? 66 : 72;
        CHBString command;
        int style;
        scanText(m_mapStyle.c_str(), sD, &style);
        command.format(mapStyleCommand.c_str(), style, variant, 4, style);
        int isFailed = m_listener->addJob(0, command, CNavStringList()) ^ 1;
        if (isFailed) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlCheckMapStylesLinkStartWorkerthreadToSetLinkForMapStyleDb);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlCheckMapStylesLinkStartWorkerthreadToSetLinkForMapStyleDb2);
        }
    }
}

void CPNavUpdateCtrl::setWorkerThreadResults(const CWorkerThreadResult &result)
{
    CHBTrace trace(&traceWorker);
    m_isWorkerRunning = 0;
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlSetWorkerThreadResultsSComplete, workerJobName(result.m_job));
    startWorkerThreadFromQueue();
    if (result.m_job == 7) {
        m_checker.setSignatureDataReady(result.m_signature);
    } else if (result.m_job == 6) {
        m_aciosCrc = result.m_crc;
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSetWorkerThreadResultsCrcOfAciosDbIniS, m_aciosCrc.c_str());
        if (m_isCrcPending && result.m_isSuccessful) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlSetWorkerThreadResultsWritingSisVersion);
            m_isCrcPending = 0;
            m_checker.setSisVersion(result.m_crc);
            reportInstalledDB();
        }
    } else if (result.m_job == 4) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSetWorkerThreadResultsERewriteAciosFileResultD, result.m_isSuccessful);
        if (!result.m_isSuccessful)
            m_isCrcPending = 0;
    } else if (result.m_job == 5) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSetWorkerThreadResultsERenameAciosFileResultD, result.m_isSuccessful);
        if (!result.m_isSuccessful)
            m_isCrcPending = 0;
    } else if (result.m_job == 8) {
        m_foundPaths = result.m_paths;
        checkAccessResult(result.m_pathIndex);
    } else {
        checkMedia();
    }
}

void CPNavUpdateCtrl::updateNavState(const int &state, const int &status)
{
    CHBTrace trace(&traceUpdate);
    if (status == 2) {
        if (m_navState != state) {
            if (state == 2) {
                if (m_model == 0) {
                    setOption(CHBString(sCfDontUseDynamicContent1), 5);
                } else {
                    setOption(CHBString(sCfDontUseDynamicContent0), 5);
                    startWorkerThread(3, CHBString(sMount), CNavStringList());
                }
            }
            m_navState = state;
        }
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlOnETCNavStateUpdateD, m_navState);
        updateStateOfOperation();
    }
}

void CPNavUpdateCtrl::processEvent(const CNavTimerEvent &event)
{
    CHBTrace trace(&traceUpdate);
    if (*event.m_timer == m_delayTimer) {
        if (m_model == 0) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlProcessEventBasicInitDelayTimerExpiredCallHandleMediaChange);
            handleMediaChange();
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlProcessEventHighInitDelayTimerExpired);
            updateStateOfOperation();
        }
    } else if (*event.m_timer == m_diskErrorTimer) {
        int hadError = m_hasDiskError;
        m_hasDiskError = 1;
        if (hadError != 1) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlProcessEventTimerOnDISKErrorUpdateErrD, m_hasDiskError);
            updateStateOfOperation();
        }
    } else if (*event.m_timer == m_hydraErrorTimer) {
        int hadError = m_hasHydraError;
        m_hasHydraError = 1;
        if (hadError != 1) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlProcessEventTimerOnHydraErrorUpdateErrD, m_hasHydraError);
            updateStateOfOperation();
        }
    } else if (*event.m_timer == m_insertStateTimer) {
        int hadError = m_hasInsertError;
        m_hasInsertError = 1;
        if (hadError != 1) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlProcessEventTimerOnDISKInsertStateUpdateErrD, m_hasInsertError);
            updateStateOfOperation();
        }
    } else if (*event.m_timer == m_ejectTimer) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlProcessEventMDebounceDiskEjectTimerExpired);
        handleMediaChange();
    } else if (*event.m_timer == m_lowVoltageTimer) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlProcessEventLowVoltageTimerExpired);
        handleMediaChange();
    }
}
