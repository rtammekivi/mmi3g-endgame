/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN14CHBDmsSqlBatchD1Ev=0x0805f374 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBThreadC1EPKci=0x08c77d14 _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
/* asmtree-syms: */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tiExecuteBatch __asm__("d_09cd8b50");
extern const char workerName[] __asm__("s_09486e58");
extern const char jobNotExecuted[] __asm__("s_09486e74");
extern const CHBDmsJobId invalidJob __asm__("d_09d0ad54");

void CHBDmsSqlServiceImpl::startBatch()
{
    CHBTrace trace(&tiExecuteBatch);
    if (!m_worker)
        m_worker = new CHBThread(workerName, 1);
    if (m_batch && m_batch->count() > 0) {
        CHBSqlJob *job = m_batch->at(0);
        m_batch->remove(0, 0);
        do {
            m_job = m_worker->start(job);
            if (invalidJob == m_job)
                trace.info(jobNotExecuted);
            if (m_batch->count() <= 0)
                break;
            job = m_batch->at(0);
            m_batch->remove(0, 0);
        } while (job);
    }
    delete m_batch;
    m_batch = 0;
}
