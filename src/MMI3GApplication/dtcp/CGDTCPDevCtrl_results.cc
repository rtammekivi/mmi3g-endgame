/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN7CAKEKeyC1ERKtS1_=0x08436fb0 _ZN7CAKEKeyD1Ev=0x08436fc8 _ZN7CCKEKeyC1ERKjS1_=0x08436f8c _ZN7CCKEKeyD1Ev=0x08436fa2 _ZN14CDTCPJobStatusC1Ev=0x0844f81c _ZN14CDTCPJobStatusD1Ev=0x0844f84c */
#include "CGDTCPDevCtrl.h"

extern const char msgContentKeyResult[] __asm__("s_09518cc0");
extern const char msgGranted[] __asm__("s_09518d10");
extern const char msgStartResult[] __asm__("s_09518f7c");
extern const char msgAuthenticated[] __asm__("s_09518fc8");
extern const char msgSinkNotFound[] __asm__("s_09519050");
extern const char msgSinkInvalid[] __asm__("s_09519008");
extern const char msgCancel[] __asm__("s_09519088");
extern const char msgCancelled[] __asm__("s_095190d0");
extern const char msgDisconnected[] __asm__("s_09519118");
extern const char msgDropDone[] __asm__("s_09519178");
extern const char msgDrop[] __asm__("s_09519140");
extern const char msgDropContentKey[] __asm__("s_095191b0");
extern const char msgDropped[] __asm__("s_095191e8");

void CGDTCPDevCtrl::handleContentKeyResult(const unsigned sink, const unsigned source, int success)
{
    CHBTrace trace(&traceDTCPDevCtrl);
    trace.info(msgContentKeyResult, sink, source, success);
    CCKEKey key(source, sink);
    int i = m_contentKeys.find(key);
    if (i != -1) {
        if (success) {
            if (m_contentKeys.at(i).m_job->m_state == CKE_REQUESTED) {
                int index = m_logDevs.find(sink >> 16);
                if (index != -1) {
                    CGGeneralLogDevCtrl *logDev = m_logDevs.at(index).m_logDev;
                    if (logDev && logDev->isConnected()) {
                        m_contentKeys.at(i).m_job->m_state = CKE_GRANTED;
                        logDev->contentKeyGranted();
                        CDTCPJobStatus status;
                        status.m_handle = m_contentKeys.at(i).m_job->m_handle;
                        status.m_state = JOB_GRANTED;
                        sendJobStatus(status);
                        trace.info(msgGranted, status.m_handle);
                    }
                }
            }
        } else {
            for (int k = m_contentKeys.count() - 1; k >= 0; k--) {
                CCKEEntry &entry = m_contentKeys.at(k);
                if (entry.m_source == source && entry.m_sink == sink)
                    m_contentKeys.at(k).m_job->m_state = CKE_IDLE;
            }
            removeAuthentication(source >> 16, sink >> 16, 0);
            triggerAuthentication();
        }
    }
}

void CGDTCPDevCtrl::handleStartResult(unsigned short sink, unsigned sourceKey, int result)
{
    unsigned short source = sourceKey;
    CHBTrace trace(&traceDTCPDevCtrl);
    trace.info(msgStartResult, sink, sourceKey, result);
    CAKEKey key(source, sink);
    int index = m_authentications.find(key);
    if (index != -1 && m_authentications.at(index).m_job->m_state == AKE_PENDING) {
        if (result == DTCP_RESULT_SUCCESS) {
            trace.info(msgAuthenticated);
            m_authentications.at(index).m_job->m_state = AKE_DONE;
            for (int i = 0; i < m_contentKeys.count(); i++) {
                CCKEEntry &entry = m_contentKeys.at(i);
                if (entry.m_source >> 16 == source && entry.m_sink >> 16 == sink) {
                    CDTCPJob *job = m_contentKeys.at(i).m_job;
                    if (job->m_state == CKE_IDLE) {
                        int sinkIndex = m_logDevs.find(sink);
                        if (sinkIndex != -1) {
                            CGGeneralLogDevCtrl *logDev = m_logDevs.at(sinkIndex).m_logDev;
                            if (logDev && logDev->isConnected()) {
                                job->m_state = CKE_REQUESTED;
                                logDev->sendContentKeyProcedure(job->m_sourceFBlock, job->m_sourceInstance, job->m_sourcePlug, job->m_sinkPlug, job->m_packetFormat,
                                    job->m_mediaType, job->m_packetLength, job->m_frameSize);
                            } else {
                                trace.warning(msgSinkInvalid, logDev);
                            }
                        } else {
                            trace.warning(msgSinkNotFound, sink);
                        }
                    }
                }
            }
        } else if (result == DTCP_RESULT_FAILED) {
            m_authentications.at(index).m_job->m_state = AKE_FAILED;
            for (int i = m_contentKeys.count() - 1; i >= 0; i--) {
                if (source == m_contentKeys.at(i).m_source >> 16 && sink == m_contentKeys.at(i).m_sink >> 16) {
                    trace.info(msgCancel, m_contentKeys.at(i).m_source, m_contentKeys.at(i).m_sink);
                    CDTCPJobStatus status;
                    status.m_handle = m_contentKeys.at(i).m_job->m_handle;
                    status.m_state = JOB_DENIED_DELETED;
                    sendJobStatus(status);
                    trace.info(msgCancelled, status.m_handle);
                    delete m_contentKeys.at(i).m_job;
                    m_contentKeys.remove(i);
                }
            }
        } else if (result == DTCP_RESULT_BUSY) {
            removeAuthentication(source, sink, 1);
        }
    }
    triggerAuthentication();
}

void CGDTCPDevCtrl::handleDisconnected(unsigned fblockKey)
{
    CHBTrace trace(&traceDTCPDevCtrl);
    trace.info(msgDisconnected, fblockKey);
    for (int i = m_authentications.count() - 1; i >= 0; i--) {
        if (fblockKey == m_authentications.at(i).m_source || fblockKey == m_authentications.at(i).m_sink) {
            if (m_config && m_config->isAuthenticationKept()) {
                if ((m_authentications.at(i).m_job && m_authentications.at(i).m_job->m_state == AKE_FAILED) || m_authentications.at(i).m_job->m_state == AKE_PENDING) {
                    trace.info(msgDrop, m_authentications.at(i).m_source, m_authentications.at(i).m_sink);
                    delete m_authentications.at(i).m_job;
                    m_authentications.remove(i);
                }
            } else if (m_authentications.at(i).m_job) {
                trace.info(msgDropDone, m_authentications.at(i).m_source, m_authentications.at(i).m_sink);
                delete m_authentications.at(i).m_job;
                m_authentications.remove(i);
            }
        }
    }
    for (int i = m_contentKeys.count() - 1; i >= 0; i--) {
        if (fblockKey == m_contentKeys.at(i).m_source >> 16 || fblockKey == m_contentKeys.at(i).m_sink >> 16) {
            trace.info(msgDropContentKey, m_contentKeys.at(i).m_source, m_contentKeys.at(i).m_sink);
            CDTCPJobStatus status;
            status.m_handle = m_contentKeys.at(i).m_job->m_handle;
            status.m_state = JOB_DENIED_DELETED;
            sendJobStatus(status);
            trace.info(msgDropped, status.m_handle);
            delete m_contentKeys.at(i).m_job;
            m_contentKeys.remove(i);
        }
    }
}
