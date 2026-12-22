/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CGDTCPDevCtrl.h"

extern const char msgSourceMapping[] __asm__("s_09519678");
extern const char msgSourceIdle[] __asm__("s_095196b4");
extern const char msgSourceWait[] __asm__("s_0951970c");
extern const char msgSinkMapping[] __asm__("s_09519764");
extern const char msgSinkIdle[] __asm__("s_095197a0");
extern const char msgSinkWait[] __asm__("s_095197f8");

void CGDTCPDevCtrl::respondSourceMapping(const int &id, const unsigned char fblock, const unsigned char instance, const unsigned char plug)
{
    CHBTrace trace(&traceDTCPDevCtrl);
    trace.info(msgSourceMapping, id, fblock, instance, plug);
    for (int i = m_jobs.count() - 1; i >= 0; i--) {
        if (id == m_jobs[i]->m_sourceId && (m_jobs[i]->m_state == CKE_WAIT_SOURCE || m_jobs[i]->m_state == CKE_WAITING)) {
            m_jobs[i]->m_sourceFBlock = fblock;
            m_jobs[i]->m_sourceInstance = instance;
            m_jobs[i]->m_sourcePlug = plug;
            if (m_jobs[i]->m_state == CKE_WAIT_SOURCE) {
                m_jobs[i]->m_state = CKE_IDLE;
                trace.info(msgSourceIdle, id, fblock, instance, plug);
                CDTCPJob *job = m_jobs[i];
                if (isSourceMapped(job->source())) {
                    startMapping(job);
                } else {
                    if (!requestContentKey(m_jobs[i]))
                        delete m_jobs[i];
                    m_jobs.remove(i, i);
                }
            } else if (m_jobs[i]->m_state == CKE_WAITING) {
                trace.info(msgSourceWait, id, fblock, instance, plug);
                m_jobs[i]->m_state = CKE_WAIT_SINK;
            }
        }
    }
}

void CGDTCPDevCtrl::respondSinkMapping(const int &id, const unsigned char fblock, const unsigned char instance, const unsigned char plug)
{
    CHBTrace trace(&traceDTCPDevCtrl);
    trace.info(msgSinkMapping, id, fblock, instance, plug);
    for (int i = m_jobs.count() - 1; i >= 0; i--) {
        if (id == m_jobs[i]->m_sinkId && (m_jobs[i]->m_state == CKE_WAIT_SINK || m_jobs[i]->m_state == CKE_WAITING)) {
            m_jobs[i]->m_sinkFBlock = fblock;
            m_jobs[i]->m_sinkInstance = instance;
            m_jobs[i]->m_sinkPlug = plug;
            if (m_jobs[i]->m_state == CKE_WAIT_SINK) {
                m_jobs[i]->m_state = CKE_IDLE;
                trace.info(msgSinkIdle, id, fblock, instance, plug);
                CDTCPJob *job = m_jobs[i];
                if (isSourceMapped(job->source())) {
                    startMapping(job);
                } else {
                    if (!requestContentKey(m_jobs[i]))
                        delete m_jobs[i];
                    m_jobs.remove(i, i);
                }
            } else if (m_jobs[i]->m_state == CKE_WAITING) {
                trace.info(msgSinkWait, id, fblock, instance, plug);
                m_jobs[i]->m_state = CKE_WAIT_SOURCE;
            }
        }
    }
}
