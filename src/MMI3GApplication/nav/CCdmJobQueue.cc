/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CCdmJobQueueC1Ev=0x08e9ab80 _ZN12CCdmJobQueueD1Ev=0x08e9aa58 _ZN11CCdmReadJobC1Ev=0x08e9c948 _ZN12CCdmMountJobC1Ev=0x08e8f744 _ZN12CCdmMountJobD1Ev=0x08e90170 _ZN13CCdmAttachJobC1Ev=0x08e9b35c _ZN13CCdmAttachJobD1Ev=0x08e9aa34 _ZN13CCdmDetachJobC1Ev=0x08e9c80c _ZN13CCdmDetachJobD1Ev=0x08e9aa14 memset=0x0804b7cc */
#include "CCdmJobManager.h"
#include "cdmTrace.h"

extern "C" void *memset(void *target, int value, unsigned int size);
int muxInitialize(SCdmLock *lock) __asm__("FUN_08e88ff4");
int getInsertState() __asm__("FUN_08e8be80");
const char *getInsertStateName(int state) __asm__("FUN_08e991c0");

extern const CNavTraceChannel cdmWarning __asm__("d_09a5bbf4");

extern const char cCdmJobQueueInitText[] __asm__("s_0987df18");
extern const char getUserJobText[] __asm__("s_0987df48");
extern const char incNoOfJobsIsText[] __asm__("s_0987df5c");
extern const char getNextJobText[] __asm__("s_0987dfa4");
extern const char startJobWrongInsertStateText[] __asm__("s_0987dfb4");
extern const char addJobReadAlignedCbText[] __asm__("s_0987dfd8");
extern const char anotherReadJobForUserText[] __asm__("s_0987dff0");
extern const char addJobMountCurrentMediaText[] __asm__("s_0987e020");
extern const char anotherMountJobForUserText[] __asm__("s_0987e038");
extern const char cCdmJobQueueGetJobStateWrongText[] __asm__("s_0987e068");
extern const char addJobAttachDatabaseText[] __asm__("s_0987e094");
extern const char anotherJobForAttachingTheText[] __asm__("s_0987e0ac");
extern const char addJobDetachDatabaseText[] __asm__("s_0987e0e8");
extern const char anotherJobForDetachingTheText[] __asm__("s_0987e100");

CCdmJobQueue::~CCdmJobQueue()
{
}

void CCdmJobQueue::init()
{
    if (m_isInitialized)
        return;
    int locked = lockCdm(&m_lock, cCdmJobQueueInitText);
    if (!m_isInitialized) {
        CDM_TRACE(cdmDebug, cCdmJobQueueInitText);
        int count = CDM_USERS;
        for (ECdmUser user = CDM_USER_FIRST; user < count; user = nextUser(user)) {
            m_readJobs[user].setResult(0);
            m_readJobs[user].setState(ICdmJob::STATE_FREE);
        }
        m_count = 0;
        m_isInitialized = 1;
    }
    if (locked >= 0)
        unlockCdm(&m_lock, cCdmJobQueueInitText);
}

CCdmJobQueue::CCdmJobQueue()
    : m_count(0)
{
    m_isInitialized = 0;
    m_currentKind = 0;
    memset(&m_lock, 0, sizeof(m_lock));
    m_attachJob.setDetachJob(&m_detachJob);
    muxInitialize(&m_lock);
    init();
}

ICdmJob *CCdmJobQueue::getJob(ECdmUser user)
{
    if ((unsigned int)user >= CDM_USERS) {
        CDM_TRACE(cdmError, getUserJobText, user);
        return 0;
    }
    if (user == 1 && m_currentKind == ICdmJob::KIND_MOUNT)
        return &m_mountJob;
    if (m_attachJob.getState() == ICdmJob::STATE_PENDING)
        return &m_attachJob;
    if (m_detachJob.getState() == ICdmJob::STATE_PENDING)
        return &m_detachJob;
    return &m_readJobs[user];
}

int CCdmJobQueue::addPending()
{
    if (m_count < 0) {
        CDM_TRACE(cdmError, incNoOfJobsIsText);
        m_count = 0;
    }
    return ++m_count;
}

ICdmJob *CCdmJobQueue::findJob(ECdmUser *user)
{
    int current = *user;
    ICdmJob *job;
    lockCdm(&m_lock, getNextJobText);
    for (;;) {
        job = getJob((ECdmUser)current);
        if (!job)
            break;
        if (job->getState() != ICdmJob::STATE_FREE && job->getState() != ICdmJob::STATE_DONE
            && job->getState() != ICdmJob::STATE_FAILED)
            break;
        current++;
        if (current >= CDM_USERS)
            current = 0;
        if (current == *user) {
            job = 0;
            break;
        }
    }
    unlockCdm(&m_lock, getNextJobText);
    *user = (ECdmUser)current;
    return job;
}

int CCdmJobQueue::addRead(ECdmUser user, const SCdmFileHandle *file, int start, void *buffer, int length, int callback,
    int context)
{
    CCdmReadJob *job = &m_readJobs[user];
    if (!job)
        return CDM_INVALID_PARAMETER;
    switch (getInsertState()) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
        CDM_TRACE(cdmError, startJobWrongInsertStateText, getInsertStateName(getInsertState()));
        return CDM_MEDIUM_CHANGED;
    }
    int result = CDM_INTERNAL_ERROR;
    lockCdm(&m_lock, addJobReadAlignedCbText);
    switch (job->getState()) {
    case ICdmJob::STATE_FREE:
    case ICdmJob::STATE_DONE:
    case ICdmJob::STATE_FAILED:
        result = job->init(user, file, start, buffer, length);
        if (result == 0) {
            job->setResult(0);
            job->setState(ICdmJob::STATE_PENDING);
            job->setCallback(callback, context);
            m_currentKind = ICdmJob::KIND_READ;
        }
        addPending();
        break;
    case ICdmJob::STATE_PENDING:
    case ICdmJob::STATE_ACTIVE:
    case ICdmJob::STATE_CANCELING:
        CDM_TRACE(cdmWarning, anotherReadJobForUserText, user);
        result = CDM_FAILED;
        break;
    }
    unlockCdm(&m_lock, addJobReadAlignedCbText);
    return result;
}

int CCdmJobQueue::addMount(ECdmUser user, int start, int buffer, int length, const SCdmFileHandle *file, int callback,
    int context)
{
    if (!file)
        return CDM_INVALID_PARAMETER;
    if (getInsertState() == 1 || getInsertState() == 0)
        return CDM_MEDIUM_CHANGED;
    int result = CDM_INTERNAL_ERROR;
    lockCdm(&m_lock, addJobMountCurrentMediaText);
    switch (m_mountJob.getState()) {
    case ICdmJob::STATE_FREE:
    case ICdmJob::STATE_DONE:
    case ICdmJob::STATE_FAILED:
        result = m_mountJob.init(user, file, start, buffer, length);
        if (result == 0) {
            m_mountJob.setResult(0);
            m_mountJob.setState(ICdmJob::STATE_PENDING);
            m_mountJob.setCallback(callback, context);
            m_currentKind = ICdmJob::KIND_MOUNT;
        }
        addPending();
        break;
    case ICdmJob::STATE_PENDING:
    case ICdmJob::STATE_ACTIVE:
    case ICdmJob::STATE_CANCELING:
        CDM_TRACE(cdmWarning, anotherMountJobForUserText, user);
        result = CDM_FAILED;
        break;
    }
    unlockCdm(&m_lock, addJobMountCurrentMediaText);
    return result;
}

int CCdmJobQueue::getResult(ECdmUser user, int *result)
{
    if ((unsigned int)user >= CDM_USERS) {
        CDM_TRACE(cdmError, cCdmJobQueueGetJobStateWrongText, user);
        *result = ICdmJob::STATE_FAILED;
        return CDM_INVALID_PARAMETER;
    }
    ICdmJob *job = &m_readJobs[user];
    if (user == 1) {
        if (m_currentKind == ICdmJob::KIND_MOUNT)
            job = &m_mountJob;
        else if (m_currentKind != ICdmJob::KIND_READ)
            job = 0;
    }
    if (job) {
        *result = job->getState();
        return job->getResult();
    }
    *result = ICdmJob::STATE_FREE;
    return CDM_OK;
}

int CCdmJobQueue::addAttach(int callback, int context)
{
    int result = CDM_INTERNAL_ERROR;
    lockCdm(&m_lock, addJobAttachDatabaseText);
    switch (m_attachJob.getState()) {
    case ICdmJob::STATE_FREE:
    case ICdmJob::STATE_DONE:
    case ICdmJob::STATE_FAILED:
        result = CDM_OK;
        m_attachJob.setResult(0);
        m_attachJob.setState(ICdmJob::STATE_PENDING);
        m_attachJob.setCallback(callback, context);
        addPending();
        break;
    case ICdmJob::STATE_PENDING:
    case ICdmJob::STATE_ACTIVE:
    case ICdmJob::STATE_CANCELING:
        CDM_TRACE(cdmWarning, anotherJobForAttachingTheText);
        result = CDM_FAILED;
        break;
    }
    unlockCdm(&m_lock, addJobMountCurrentMediaText);
    return result;
}

int CCdmJobQueue::hasPendingJob()
{
    for (int i = 0; i < CDM_USERS; i++) {
        CCdmReadJob &job = m_readJobs[i];
        if (job.getState() == ICdmJob::STATE_PENDING)
            return 1;
    }
    if (m_mountJob.getState() == ICdmJob::STATE_PENDING)
        return 1;
    if (m_attachJob.getState() == ICdmJob::STATE_PENDING)
        return 1;
    if (m_detachJob.getState() == ICdmJob::STATE_PENDING)
        return 1;
    return 0;
}

int CCdmJobQueue::addDetach(int callback, int context)
{
    int result = CDM_INTERNAL_ERROR;
    lockCdm(&m_lock, addJobDetachDatabaseText);
    switch (m_detachJob.getState()) {
    case ICdmJob::STATE_FREE:
    case ICdmJob::STATE_DONE:
    case ICdmJob::STATE_FAILED:
        result = CDM_OK;
        m_detachJob.setResult(0);
        m_detachJob.setState(ICdmJob::STATE_PENDING);
        m_detachJob.setCallback(callback, context);
        addPending();
        break;
    case ICdmJob::STATE_PENDING:
    case ICdmJob::STATE_ACTIVE:
    case ICdmJob::STATE_CANCELING:
        CDM_TRACE(cdmWarning, anotherJobForDetachingTheText);
        result = CDM_FAILED;
        break;
    }
    unlockCdm(&m_lock, addJobMountCurrentMediaText);
    return result;
}
