/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV12CSmsBatchJob=0x096ef268 _ZTV7CSmsJob=0x096efc10 _ZN7CSmsJobC2EiiiiP18CSmsDeviceListener=0x0896e960 _ZN7CSmsJobC1EiiiiP18CSmsDeviceListener=0x0896e9a4 _ZN12CSmsBatchJobC2EiP18CSmsDeviceListenerRK11CSmsJobList=0x0896cb24 _ZN11CSmsJobListC1ERKS_=0x0896cad8 */
#include "CSmsJob.h"

extern const CHBTraceInfo traceInvalidate __asm__("d_09d05c10");
extern const CHBTraceInfo traceBatchJob __asm__("d_09d05afc");
extern const CHBTraceInfo traceJob __asm__("d_09d05c58");
extern const CHBTraceInfo traceFinish __asm__("d_09d05b2c");
extern const CHBTraceInfo traceObjectMoved __asm__("d_09d05b50");
extern const char sStatusChange[] __asm__("s_096ef468");
extern const char sObjectIdChangeReplaceBy[] __asm__("s_096ef574");

void CSmsJobList::invalidate()
{
    CHBTrace trace(&traceInvalidate);
    for (int i = 0; i < count(); ++i) {
        if ((*this)[i])
            (*this)[i]->setValid(0);
    }
}

CSmsJob::CSmsJob(int request, int type, int priority, int valid, CSmsDeviceListener *const listener)
{
    m_priority = priority;
    m_request = request;
    m_listener = listener;
    m_type = type;
    m_valid = valid;
    CHBTrace trace(&traceJob);
}

CSmsBatchJob::CSmsBatchJob(int request, CSmsDeviceListener *listener, const CSmsJobList &jobs)
    : CSmsJob(request, SMS_JOB_BATCH, 1, 1, listener), m_jobs(jobs)
{
    CHBTrace trace(&traceBatchJob);
    m_jobs.reset();
}

void CSmsStatusJob::finish()
{
    CHBTrace trace(&traceFinish);
    trace.info(sStatusChange, m_valid);
    CSmsJobQueue *queue = CSmsJobQueue::instance();
    if (queue) {
        const CSmsJobList &jobs = queue->jobs();
        for (int i = 0; i < jobs.count(); ++i) {
            CSmsJob *job = jobs[i];
            job->objectMoved(m_newDevice, m_objectId, m_newDevice, m_object.m_objectId);
        }
    }
    m_listener->deviceStatusChanged(m_request, m_valid, m_oldDevice, m_objectId, m_newDevice, m_object);
}

void CSmsDeleteJob::objectMoved(int, int oldId, int, int newId)
{
    CHBTrace trace(&traceObjectMoved);
    for (int i = 0; i < m_objects.count(); ++i) {
        if (m_objects[i] == oldId) {
            trace.info(sObjectIdChangeReplaceBy, oldId, newId);
            m_objects[i] = newId;
        }
    }
}
