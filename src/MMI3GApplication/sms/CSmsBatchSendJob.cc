/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CSmsJob.h"

extern const CHBTraceInfo traceBatchAddJob __asm__("d_09d05ab4");
extern const char msgNotSendJob[] __asm__("s_096ef178");
extern const char msgDifferentDevices[] __asm__("s_096ef198");

void CSmsBatchSendJob::addJob(CSmsJob *job)
{
    CHBTrace trace(&traceBatchAddJob);
    if (job->type() != SMS_JOB_SEND) {
        m_valid = 0;
        trace.error(msgNotSendJob);
    } else {
        CSmsSendJob *send = static_cast<CSmsSendJob *>(job);
        if (m_mode == 0) {
            m_mode = send->mode();
            m_store = send->store();
        } else if (m_mode != send->mode()) {
            trace.error(msgDifferentDevices);
            m_valid = 0;
        }
        objects().append(send->object());
    }
}
