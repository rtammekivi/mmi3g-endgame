/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14CCdmJobManagerC1Ev=0x08e90a48 _ZN12CCdmJobQueueC1Ev=0x08e9ab80 */
#include "CCdmJobManager.h"
#include "cdmTrace.h"

extern const char inactiveJobHasActiveStateText[] __asm__("s_09879ad4");
extern const char cdmRefusePendingCdmJobsText[] __asm__("s_09879b60");
extern const char foundPendingJobsInQueueText[] __asm__("s_09879b94");
extern const char refusePendingJobsText[] __asm__("s_09879bb4");
extern const char refusingJobForUserText[] __asm__("s_09879bc8");
extern const char cancelJobText[] __asm__("s_09879be4");
extern const char cdmJobForUserCannotText[] __asm__("s_09879bf0");
extern const char cancelJobImmediatelyText[] __asm__("s_09879c8c");
extern const char cancelJobLaterText[] __asm__("s_09879ca8");
extern const char jobStateIsInCancelText[] __asm__("s_09879cbc");

class CCdmMediaState;

CCdmMediaState *getMediaState() __asm__("FUN_08e8cce0");
int hasMediaChanged(CCdmMediaState *state) __asm__("FUN_08e8d428");
void updateMediaState(CCdmMediaState *state) __asm__("FUN_08e8d210");
int isRootHandleValid(const SCdmFileHandle *root) __asm__("FUN_08e99398");
unsigned int getInsertState() __asm__("FUN_08e8be80");

CCdmJobManager::CCdmJobManager()
    : m_activeUser(-1), m_state(STATE_STOPPED), m_8(0), m_lastAccess(-1), m_semaphore(0)
{
    initCdmSemaphore(&m_semaphore);
}

void CCdmJobManager::executeJobs()
{
    ECdmUser user = CDM_USER_FIRST;
    do {
        ICdmJob *job;
        do {
            if (hasMediaChanged(getMediaState()))
                updateMediaState(getMediaState());
            job = m_queue.findJob(&user);
            if (!job)
                break;
            switch (job->getState()) {
            case ICdmJob::STATE_ACTIVE:
            case ICdmJob::STATE_CANCELING:
                CDM_TRACE(cdmFileFatal, inactiveJobHasActiveStateText, -20, 216, user, job->getState());
                job->setResult(-20);
                job->setState(ICdmJob::STATE_FAILED);
                break;
            case ICdmJob::STATE_PENDING:
                job->setState(ICdmJob::STATE_ACTIVE);
                m_activeUser = job->getUser();
                int result = job->execute();
                m_activeUser = -1;
                if (result == 0) {
                    job->setState(ICdmJob::STATE_DONE);
                    job->finish();
                } else {
                    job->setState(ICdmJob::STATE_FAILED);
                    job->finish();
                    job = 0;
                }
                m_queue.removeJob();
                break;
            }
            user = ECdmUser(user + 1);
            if (user >= CDM_USERS)
                user = CDM_USER_FIRST;
        } while (job);
    } while (m_queue.m_count);
}

void CCdmJobManager::refusePendingJobs()
{
    int count = m_queue.m_count;
    if (m_state != STATE_WAITING) {
        if (m_state != STATE_STOPPED) {
            CDM_TRACE(cdmError, cdmRefusePendingCdmJobsText);
            return;
        }
    }
    if (count > 0) {
        CDM_TRACE(cdmInfo, foundPendingJobsInQueueText, count);
        lockCdm(m_queue.lock(), refusePendingJobsText);
        for (ECdmUser user = CDM_USER_FIRST; user < CDM_USERS; user = nextUser(user)) {
            ICdmJob *job = m_queue.getJob(user);
            if (job) {
                switch (job->getState()) {
                case ICdmJob::STATE_FREE:
                case ICdmJob::STATE_DONE:
                case ICdmJob::STATE_FAILED:
                    break;
                case ICdmJob::STATE_PENDING:
                    CDM_TRACE(cdmInfo, refusingJobForUserText, user);
                    job->setState(ICdmJob::STATE_FAILED);
                    job->setResult(-101);
                    m_queue.removeJob();
                    job->finish();
                    break;
                default:
                    CDM_TRACE(cdmFileFatal, inactiveJobHasActiveStateText, -20, 352, user, job->getState());
                    job->setState(ICdmJob::STATE_FAILED);
                    job->setResult(-20);
                    break;
                }
            }
        }
        unlockCdm(m_queue.lock(), refusePendingJobsText);
    }
}

int CCdmJobManager::addRead(ECdmUser user, const SCdmFileHandle *file, int start, void *buffer, int length, int callback,
    int context)
{
    int result = m_queue.addRead(user, file, start, buffer, length, callback, context);
    if (result == 0)
        postCdmSemaphore(&m_semaphore);
    return result;
}

int CCdmJobManager::addMount(ECdmUser user, int start, int buffer, int length, const SCdmFileHandle *file, int callback,
    int context)
{
    int result = m_queue.addMount(user, start, buffer, length, file, callback, context);
    if (result == 0)
        postCdmSemaphore(&m_semaphore);
    return result;
}

int CCdmJobManager::getJobResult(ECdmUser user, int *result)
{
    int value;
    int status = m_queue.getResult(user, &value);
    if (result)
        *result = status;
    return value;
}

void CCdmJobManager::cancelJob(ECdmUser user)
{
    ICdmJob *job = m_queue.getJob(user);
    if (!job)
        return;
    lockCdm(m_queue.lock(), cancelJobText);
    switch (job->getState()) {
    case ICdmJob::STATE_FREE:
    case ICdmJob::STATE_DONE:
    case ICdmJob::STATE_FAILED:
        CDM_TRACE(cdmFileError, cdmJobForUserCannotText, -1, 559, user, job->getState());
        break;
    case ICdmJob::STATE_PENDING:
        m_queue.removeJob();
        CDM_TRACE(cdmInfo, cancelJobImmediatelyText, user);
        job->setResult(-105);
        job->setState(ICdmJob::STATE_FAILED);
        break;
    case ICdmJob::STATE_ACTIVE:
        CDM_TRACE(cdmInfo, cancelJobLaterText, user);
        job->setResult(-105);
        job->setState(ICdmJob::STATE_CANCELING);
        job->cancel();
        break;
    case ICdmJob::STATE_CANCELING:
        CDM_TRACE(cdmInfo, jobStateIsInCancelText, user);
        job->cancel();
        break;
    }
    unlockCdm(m_queue.lock(), cancelJobText);
}

int CCdmJobManager::isWorkPossible(const SCdmFileHandle *root)
{
    if (m_queue.isPending())
        return 1;
    if (root && isRootHandleValid(root)) {
        switch (getInsertState()) {
        case 6:
        case 8:
        case 13:
            return 1;
        }
    }
    return 0;
}
