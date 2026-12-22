/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN7CAKEKeyC1ERKtS1_=0x08436fb0 _ZN7CAKEKeyD1Ev=0x08436fc8 _ZN7CCKEKeyC1ERKjS1_=0x08436f8c _ZN7CCKEKeyD1Ev=0x08436fa2 _ZN14CDTCPJobStatusC1Ev=0x0844f81c _ZN14CDTCPJobStatusD1Ev=0x0844f84c */
#include "CGDTCPDevCtrl.h"

extern const char msgRequest[] __asm__("s_095192a0");
extern const char msgSinkNotFound[] __asm__("s_09519438");
extern const char msgJobNotInserted[] __asm__("s_095192c4");
extern const char msgJobExists[] __asm__("s_095192fc");
extern const char msgPending[] __asm__("s_095193ac");
extern const char msgStillPending[] __asm__("s_0951933c");
extern const char msgNotRequested[] __asm__("s_09519378");
extern const char msgNotConnected[] __asm__("s_095193e8");
extern const char msgDenied[] __asm__("s_09519468");

int CGDTCPDevCtrl::requestContentKey(CDTCPJob *const job)
{
    CHBTrace trace(&traceDTCPDevCtrl);
    trace.info(msgRequest);
    int result = 0;
    unsigned short sink = job->m_sinkFBlock << 8 | job->m_sinkInstance;
    unsigned short source = job->m_sourceFBlock << 8 | job->m_sourceInstance;
    if (!m_isRestricted || isConnectionAllowed(source, sink)) {
        int index = m_logDevs.find(sink);
        if (index != -1) {
            CGGeneralLogDevCtrl *logDev = m_logDevs.at(index).m_logDev;
            if (logDev && logDev->isConnected()) {
                CCKEKey contentKey(source << 16 | job->m_sourcePlug, sink << 16 | job->m_sinkPlug);
                if (m_contentKeys.find(contentKey) == -1) {
                    if (!m_contentKeys.add(contentKey, job)) {
                        hbAssertFailed(208, sourceFileDTCPDevCtrl);
                        trace.error(msgJobNotInserted);
                    }
                } else {
                    trace.error(msgJobExists);
                }
                CAKEKey key(source, sink);
                int i = m_authentications.find(key);
                if (i != -1) {
                    switch (m_authentications.at(i).m_job->m_state) {
                    case AKE_DONE:
                        job->m_state = CKE_REQUESTED;
                        logDev->sendContentKeyProcedure(job->m_sourceFBlock, job->m_sourceInstance, job->m_sourcePlug, job->m_sinkPlug, job->m_packetFormat,
                            job->m_mediaType, job->m_packetLength, job->m_frameSize);
                        break;
                    case AKE_FAILED:
                        delete m_authentications.at(i).m_job;
                        m_authentications.remove(i);
                        initAuthentication(job->m_sinkFBlock, job->m_sinkInstance, job->m_sourceFBlock, job->m_sourceInstance);
                        break;
                    case AKE_PENDING:
                        trace.info(msgStillPending);
                        break;
                    default:
                        trace.warning(msgNotRequested);
                        break;
                    }
                } else {
                    for (int k = 0; k < m_authentications.count(); k++) {
                        if ((source == m_authentications.at(k).source() || sink == m_authentications.at(k).sink()) && m_authentications.at(k).m_job->m_state == AKE_PENDING) {
                            trace.info(msgPending, m_authentications.at(k).m_source, m_authentications.at(k).m_sink);
                            int sinkIndex = m_logDevs.find(sink);
                            if (sinkIndex != -1)
                                m_logDevs.at(sinkIndex).m_logDev->abortStartProcedure();
                        }
                    }
                    initAuthentication(job->m_sinkFBlock, job->m_sinkInstance, job->m_sourceFBlock, job->m_sourceInstance);
                }
                result = 1;
            } else {
                trace.warning(msgNotConnected, logDev, sink, logDev ? logDev->isConnected() : 0);
            }
        } else {
            trace.warning(msgSinkNotFound, sink);
        }
    }
    if (!result) {
        CDTCPJobStatus status;
        status.m_handle = job->m_handle;
        status.m_state = JOB_DENIED_DELETED;
        sendJobStatus(status);
        trace.info(msgDenied, status.m_handle);
    }
    return result;
}
