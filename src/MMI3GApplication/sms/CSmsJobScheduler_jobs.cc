/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CSmsDeviceController.h"

extern const CHBTraceInfo traceJobScheduler __asm__("d_09d05f58");
extern const CHBTraceInfo traceJobFinished __asm__("d_09d05ed4");
extern const char msgNoJob[] __asm__("s_096f083c");
extern const char msgWrongJob[] __asm__("s_096f0850");

CSmsJob *CSmsJobScheduler::sendJob()
{
    CHBTrace trace(&traceJobScheduler);
    CSmsJob *job = 0;
    if (!m_controller->fsm()->job()) {
        trace.error(msgNoJob);
    } else {
        CSmsJob *current = m_controller->fsm()->job();
        if (current->type() != 1) {
            trace.error(msgWrongJob);
            m_controller->fsm()->trigger(5);
        } else {
            job = current;
        }
    }
    return job;
}

void CSmsJobScheduler::jobFinished()
{
    CHBTrace trace(&traceJobFinished);
    CSmsJob *job = m_controller->fsm()->job();
    CSmsBatchJob *batch = m_controller->fsm()->batch();
    int notify;
    if (batch) {
        notify = 0;
        if (job)
            batch->addJob(job);
        if (!batch->jobCount()) {
            if (job) {
                notify = batch->priority();
                delete job;
            }
            job = batch;
            m_controller->fsm()->setBatch(0);
        } else if (job && !job->valid()) {
            notify = batch->priority();
            delete job;
            job = batch;
            m_controller->fsm()->setBatch(0);
        }
    } else if (job) {
        notify = job->priority();
    }
    if (job) {
        if (notify) {
            m_controller->setGuard(1);
            job->finish();
            m_controller->setGuard(0);
        }
        m_controller->access()->abortOperation();
        delete job;
        m_controller->fsm()->setJob(0);
    }
    m_controller->fsm()->trigger(2);
}
