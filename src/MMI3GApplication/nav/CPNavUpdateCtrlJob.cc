/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CNavStringListC1ERKS_=0x0806c508 _ZN19CWorkerThreadResultC1Ev=0x085888f0 _ZN19CWorkerThreadResultD1Ev=0x085741c4 _ZN7CNavJobC2Ev=0x08c78038 _ZTV18CPNavUpdateCtrlJob=0x0956df68 _ZN18CPNavUpdateCtrlJobC1EiRK9CHBStringRK14CNavStringList=0x08588924 */
#include "CPNavUpdateCtrl.h"
#include "CNavFileName.h"

extern const CHBTraceInfo traceJob __asm__("d_09ce0be0");
extern const CHBTraceInfo traceExecute __asm__("d_09ce0bd4");
const char *workerJobName(int job) __asm__("FUN_0858886c");
extern const char sCPNavUpdateCtrlJobCPNavUpdateCtrlJobJobOfTypeDCreatedParamS[] __asm__("s_0956e0a8");
extern const char sCPNavUpdateCtrlJobCPNavUpdateCtrlJobStrVectorParamDS[] __asm__("s_0956e0f0");
extern const char sCPNavUpdateCtrlJobExecuteJobOfTypeSCalled[] __asm__("s_0956e130");

CPNavUpdateCtrlJob::CPNavUpdateCtrlJob(int type, const CHBString &parameter, const CNavStringList &parameters)
    : m_type(type), m_parameter(parameter), m_parameters(parameters)
{
    CHBTrace trace(&traceJob);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlJobCPNavUpdateCtrlJobJobOfTypeDCreatedParamS, type, m_parameter.c_str());
    for (int i = 0; i < m_parameters.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlJobCPNavUpdateCtrlJobStrVectorParamDS, i, m_parameters.at(i).c_str());
    }
}

int CPNavUpdateCtrlJob::execute()
{
    CHBTrace trace(&traceExecute);
    CWorkerThreadResult result;
    result.m_job = m_type;
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlJobExecuteJobOfTypeSCalled, workerJobName(m_type));
    if (m_type == 0) {
        CPNavUpdateCtrl::setLinkMapstylesDb(static_cast<const CNavFileName &>(m_parameter));
    } else if (m_type == 1) {
        CPNavUpdateCtrl::changeDatabaseLink();
    } else if (m_type == 2) {
        CPNavUpdateCtrl::linkLvmTempFile();
    } else if (m_type == 3) {
        CPNavUpdateCtrl::changeSDSImage(m_parameter);
    } else if (m_type == 7) {
        CPNavUpdateCtrl::readSignatureFile(m_parameter, result.m_signature);
    } else if (m_type == 4) {
        result.m_isSuccessful = CPNavUpdateCtrl::rewriteAciosFile(m_parameter);
    } else if (m_type == 5) {
        result.m_isSuccessful = CPNavUpdateCtrl::restoreAciosDbIni();
    } else if (m_type == 6) {
        result.m_isSuccessful = CPNavUpdateCtrl::calculateAciosDbIniCrc(result.m_crc);
    } else if (m_type == 8) {
        result.m_paths = m_parameters;
        CPNavUpdateCtrl::checkAccessToFile(m_parameter, m_parameters, result.m_pathIndex);
    }
    CPNavUpdateCtrl::reportResult(result);
    return 1;
}

bool CNavUpdateListener::addJob(int job, const CHBString &parameter, const CNavStringList &parameters)
{
    CNavJob *updateJob = new CPNavUpdateCtrlJob(job, parameter, parameters);
    CNavJobId id = m_jobs->add(updateJob);
    return !(id == CNavJobId());
}
