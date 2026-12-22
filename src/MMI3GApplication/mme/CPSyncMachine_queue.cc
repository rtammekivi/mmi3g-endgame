/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CSyncJobC1ERKS_=0x0879ecf8 _ZN8CSyncJobD1Ev=0x0879ea1c _ZN7CHBListI8CSyncJobEixEi=0x0879ee64 _ZN7CHBListI8CSyncJobE6appendERKS0_=0x0879f1e4 _ZN7CHBListI8CSyncJobE6insertEiiPKS0_=0x0879f078 _ZN7CHBListI8CSyncJobE6removeEii=0x0879ef0c */
#include "CPSyncMachine.h"
#include "CHBTraceMacros.h"

extern const CHBTraceInfo traceEnqueue __asm__("d_09cf9434");
extern const CHBTraceInfo traceDoSync __asm__("d_09cf9458");
extern const char sResumable[] __asm__("s_09600790");
extern const char sNotResumable[] __asm__("s_0960079c");
extern const char msgRemovingFileSync[] __asm__("s_096008a4");
extern const char msgEnqueuedFileSync[] __asm__("s_09600904");
extern const char msgAlreadyQueued[] __asm__("s_0960095c");
extern const char msgEnqueuedOnTop[] __asm__("s_096009ac");
extern const char msgEnqueuedAfterFileSync[] __asm__("s_096009fc");
extern const char msgSyncWhenIdle[] __asm__("s_09600a58");
extern const char msgSyncWhenBusy[] __asm__("s_09600a94");
extern const char msgStarting[] __asm__("s_09600af4");
extern const char msgStartingFileSyncRunning[] __asm__("s_09600b34");
extern const char msgStartingResumable[] __asm__("s_09600b9c");
extern const char msgStartingFileSync[] __asm__("s_09600c64");
extern const char msgStartingOther[] __asm__("s_09600d28");
extern const char msgAlreadyStarted[] __asm__("s_09600de8");
extern const char msgStartingSameMsid[] __asm__("s_09600e2c");
extern const char msgWrongState[] __asm__("s_09600eb0");
extern const char msgSuspendingFileSync[] __asm__("s_09600f08");
extern const char msgResumeStarting[] __asm__("s_09600f60");
extern const char msgStartingOtherInstance[] __asm__("s_09600fe8");
extern const char msgOtherAlreadyStarting[] __asm__("s_09601050");
extern const char msgAborting[] __asm__("s_096010c0");
extern const char msgFileSyncRunning[] __asm__("s_09601128");
extern const char msgResumableRequested[] __asm__("s_09601180");
extern const char msgSuspendForFileSync[] __asm__("s_09601204");
extern const char msgAbortForNew[] __asm__("s_09601258");
extern const char msgSuspendForNew[] __asm__("s_096012c4");
extern const char msgIgnoringRunning[] __asm__("s_09601330");
extern const char msgRunningOtherInstance[] __asm__("s_0960138c");
extern const char msgInvalidState[] __asm__("s_096013e0");

void CPSyncMachine::enqueue(const CSyncJob &job)
{
    int i = 0;
    CHBTrace trace(&traceEnqueue);
    if (job.m_fileSync) {
        while (i < m_queue.count()) {
            if (m_queue[i].m_fileSync) {
                const CSyncJob &old = m_queue[i];
                TRACE_WARNING(trace, msgRemovingFileSync, old.m_msid, i, m_queue.count());
                m_queue.remove(i, i);
            } else {
                i++;
            }
        }
        m_queue.append(job);
        TRACE_INFO(trace, msgEnqueuedFileSync, job.m_msid, job.m_path.c_str(), m_queue.count());
    } else {
        bool found = false;
        for (; i < m_queue.count(); i++) {
            if (m_queue[i].m_msid == job.m_msid && !m_queue[i].m_fileSync) {
                if (m_queue[i].m_instance == job.m_instance) {
                    found = true;
                    break;
                }
                if (job.m_resumable || m_queue[i].m_resumable) {
                    found = true;
                    break;
                }
            }
        }
        CSyncJob queued(job);
        if (found == true) {
            if (m_queue[i].m_resumable || queued.m_resumable)
                queued.m_resumable = 1;
            const char *resumable = m_queue[i].m_resumable ? sResumable : sNotResumable;
            TRACE_INFO(trace, msgAlreadyQueued, resumable, queued.m_msid, m_queue.count());
            m_queue.remove(i, i);
        }
        for (i = m_queue.count() - 1; i >= 0; i--) {
            if (!m_queue[i].m_fileSync) {
                i++;
                break;
            }
        }
        if (i < 0)
            i = 0;
        if (m_queue.count() == 0 || i == m_queue.count()) {
            m_queue.append(queued);
            TRACE_INFO(trace, msgEnqueuedOnTop, queued.m_resumable ? sResumable : sNotResumable, i, queued.m_msid, m_queue.count());
        } else {
            m_queue.insert(i, 1, &queued);
            TRACE_INFO(trace, msgEnqueuedAfterFileSync, queued.m_resumable ? sResumable : sNotResumable, i, queued.m_msid, m_queue.count());
        }
    }
}

void CPSyncMachine::doSync(const CSyncJob &job)
{
    CHBTrace trace(&traceDoSync);
    if (m_state == IDLE) {
        int jobInstance = job.m_instance;
        int resumable = job.m_resumable;
        TRACE_INFO(trace, msgSyncWhenIdle, instanceName(jobInstance), resumable ? sResumable : sNotResumable, job.m_msid, job.m_options);
    } else {
        int jobInstance = job.m_instance;
        int resumable = job.m_resumable;
        TRACE_INFO(trace, msgSyncWhenBusy, stateName(), instanceName(jobInstance), resumable ? sResumable : sNotResumable, job.m_msid, job.m_options, m_current.m_msid, instanceName(m_current.m_instance));
    }
    switch (m_state) {
    case IDLE:
        TRACE_INFO(trace, msgStarting, job.m_resumable ? sResumable : sNotResumable, instanceName(job.m_instance), job.m_msid);
        startSync(job);
        break;
    case STARTING_SYNC:
        if (m_current.m_fileSync == 1) {
            TRACE_INFO(trace, msgStartingFileSyncRunning, instanceName(job.m_instance), job.m_msid, m_current.m_msid);
            enqueue(job);
        } else if (job.m_resumable == 1) {
            TRACE_INFO(trace, msgStartingResumable, instanceName(job.m_instance), job.m_msid, m_current.m_msid);
            m_state = STARTING_SYNC_NEED_TO_SUSPEND;
            enqueue(job);
        } else if (job.m_fileSync == 1) {
            int jobInstance = job.m_instance;
            long long msid = job.m_msid;
            long long currentMsid = m_current.m_msid;
            TRACE_INFO(trace, msgStartingFileSync, instanceName(jobInstance), msid, currentMsid);
            m_state = STARTING_SYNC_NEED_TO_SUSPEND;
            enqueue(job);
        } else if (m_current.m_msid != job.m_msid) {
            int jobInstance = job.m_instance;
            long long msid = job.m_msid;
            long long currentMsid = m_current.m_msid;
            TRACE_INFO(trace, msgStartingOther, instanceName(jobInstance), msid, currentMsid);
            m_state = STARTING_SYNC_NEED_TO_SUSPEND;
            enqueue(job);
        } else if (m_current.m_instance == job.m_instance) {
            TRACE_WARNING(trace, msgAlreadyStarted, m_current.m_msid, instanceName(job.m_instance));
        } else {
            int jobInstance = job.m_instance;
            long long currentMsid = m_current.m_msid;
            TRACE_INFO(trace, msgStartingSameMsid, instanceName(jobInstance), currentMsid);
            enqueue(job);
        }
        break;
    case STARTING_SYNC_NEED_TO_SUSPEND:
        if (m_current.m_fileSync == 1) {
            TRACE_ERROR(trace, msgWrongState);
            return;
        }
        if (job.m_fileSync == 1) {
            TRACE_INFO(trace, msgSuspendingFileSync, job.m_msid, m_current.m_msid);
            enqueue(job);
        } else if (job.m_msid == m_current.m_msid) {
            if (job.m_instance == m_current.m_instance) {
                TRACE_INFO(trace, msgResumeStarting, job.m_msid, instanceName(m_current.m_instance));
                if (job.m_resumable == 1)
                    m_current.m_resumable = 1;
                m_state = STARTING_SYNC;
            } else {
                TRACE_INFO(trace, msgStartingOtherInstance, job.m_msid, instanceName(m_current.m_instance));
                enqueue(job);
            }
        } else {
            TRACE_WARNING(trace, msgOtherAlreadyStarting, job.m_msid, instanceName(m_current.m_instance));
            enqueue(job);
        }
        break;
    case ABORTING:
        TRACE_INFO(trace, msgAborting, job.m_resumable ? sResumable : sNotResumable, job.m_msid, m_current.m_msid);
        enqueue(job);
        break;
    case SYNCING:
        if (m_current.m_fileSync == 1) {
            TRACE_INFO(trace, msgFileSyncRunning, job.m_msid, m_current.m_msid);
            enqueue(job);
        } else if (job.m_resumable == 1) {
            TRACE_INFO(trace, msgResumableRequested, job.m_msid, m_current.m_msid);
            if (job.m_msid != m_current.m_msid)
                enqueue(m_current);
            enqueue(job);
            abortSync();
        } else if (job.m_fileSync == 1) {
            TRACE_INFO(trace, msgSuspendForFileSync, m_current.m_msid, job.m_msid);
            enqueue(m_current);
            enqueue(job);
            abortSync();
        } else if (job.m_msid != m_current.m_msid) {
            int jobInstance = job.m_instance;
            int currentInstance = m_current.m_instance;
            long long msid = job.m_msid;
            long long currentMsid = m_current.m_msid;
            if (jobInstance == currentInstance) {
                TRACE_INFO(trace, msgAbortForNew, currentMsid, instanceName(currentInstance), msid, instanceName(jobInstance));
                enqueue(job);
                abortSync();
            } else {
                TRACE_INFO(trace, msgSuspendForNew, currentMsid, instanceName(currentInstance), msid, instanceName(jobInstance));
                enqueue(m_current);
                enqueue(job);
                abortSync();
            }
        } else if (job.m_instance == m_current.m_instance) {
            TRACE_WARNING(trace, msgIgnoringRunning, job.m_msid, instanceName(m_current.m_instance));
        } else {
            TRACE_INFO(trace, msgRunningOtherInstance, job.m_msid, instanceName(m_current.m_instance));
            enqueue(job);
        }
        break;
    default:
        TRACE_ERROR(trace, msgInvalidState, m_state);
        return;
    }
}
