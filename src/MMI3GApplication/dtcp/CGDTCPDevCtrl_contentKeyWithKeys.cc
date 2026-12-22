/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CDTCPJobStatusC1Ev=0x0844f81c _ZN14CDTCPJobStatusD1Ev=0x0844f84c _ZN8CDTCPJobC1Eiiii=0x08436eb4 */
#include "CGDTCPDevCtrl.h"

extern const char msgRequest[] __asm__("s_095194a8");
extern const char msgDuplicatePending[] __asm__("s_09519534");
extern const char msgDuplicate[] __asm__("s_0951957c");
extern const char msgGranted[] __asm__("s_095195c0");
extern const char msgCreated[] __asm__("s_0951960c");

inline int lowByte(unsigned short key)
{
    return key & 0xff;
}

void CGDTCPDevCtrl::requestContentKeyWithKeys(const unsigned short &source, const unsigned char &sourcePlug, const unsigned short &sink,
    const unsigned char &sinkPlug, const int &packetFormat, const unsigned char &mediaType, const unsigned short &packetLength,
    const unsigned short &frameSize)
{
    CHBTrace trace(&traceDTCPDevCtrl);
    trace.info(msgRequest, source, sourcePlug, sink, sinkPlug, packetFormat, mediaType, packetLength, frameSize, m_nextHandle);
    int i;
    for (i = 0; i < m_jobs.count(); i++) {
        if (m_jobs[i]->m_sourceFBlock == source >> 8
            && m_jobs[i]->m_sourceInstance == lowByte(source)
            && m_jobs[i]->m_sourcePlug == sourcePlug
            && m_jobs[i]->m_sinkFBlock == sink >> 8
            && m_jobs[i]->m_sinkInstance == lowByte(sink)
            && m_jobs[i]->m_sinkPlug == sinkPlug) {
            trace.info(msgDuplicatePending, m_jobs[i]->m_handle);
            return;
        }
    }
    for (i = 0; i < m_contentKeys.count(); i++) {
        if (m_contentKeys.at(i).m_job->m_sourceFBlock == source >> 8
            && m_contentKeys.at(i).m_job->m_sourceInstance == lowByte(source)
            && m_contentKeys.at(i).m_job->m_sourcePlug == sourcePlug
            && m_contentKeys.at(i).m_job->m_sinkFBlock == sink >> 8
            && m_contentKeys.at(i).m_job->m_sinkInstance == lowByte(sink)
            && m_contentKeys.at(i).m_job->m_sinkPlug == sinkPlug) {
            trace.info(msgDuplicate, m_contentKeys.at(i).m_job->m_handle);
            if (m_contentKeys.at(i).m_job->m_state == CKE_GRANTED) {
                CDTCPJobStatus status;
                status.m_handle = m_contentKeys.at(i).m_job->m_handle;
                status.m_state = JOB_GRANTED;
                sendJobStatus(status);
                trace.info(msgGranted, m_contentKeys.at(i).m_job->m_handle);
            }
            return;
        }
    }
    m_jobs.append(new CDTCPJob(CKE_WAITING, m_nextHandle, 0, 0));
    CDTCPJob *job = m_jobs.last();
    job->m_packetFormat = packetFormat;
    job->m_mediaType = mediaType;
    job->m_packetLength = packetLength;
    job->m_frameSize = frameSize;
    trace.info(msgCreated, m_nextHandle);
    m_nextHandle++;
    m_jobs[m_jobs.count() - 1]->m_sinkFBlock = sink >> 8;
    m_jobs[m_jobs.count() - 1]->m_sinkInstance = sink;
    m_jobs[m_jobs.count() - 1]->m_sinkPlug = sinkPlug;
    m_jobs[m_jobs.count() - 1]->m_sourceFBlock = source >> 8;
    m_jobs[m_jobs.count() - 1]->m_sourceInstance = source;
    m_jobs[m_jobs.count() - 1]->m_sourcePlug = sourcePlug;
    m_jobs[m_jobs.count() - 1]->m_state = CKE_IDLE;
    if (!requestContentKey(m_jobs[m_jobs.count() - 1]))
        delete m_jobs[m_jobs.count() - 1];
    m_jobs.remove(m_jobs.count() - 1, m_jobs.count() - 1);
}
