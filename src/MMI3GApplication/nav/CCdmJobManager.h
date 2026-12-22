#ifndef CCDMJOBMANAGER_H
#define CCDMJOBMANAGER_H

#include "CCdmJobs.h"
#include "cdmLock.h"

typedef long long CdmSemaphore;

void initCdmSemaphore(CdmSemaphore *semaphore) __asm__("FUN_08e85a30");
void postCdmSemaphore(CdmSemaphore *semaphore) __asm__("FUN_08e85ad8");

class CCdmJobQueue {
public:
    CCdmJobQueue();
    ~CCdmJobQueue();
    void init() __asm__("FUN_08e9aabc");
    ICdmJob *getJob(ECdmUser user) __asm__("FUN_08e9ac30");
    int addPending() __asm__("FUN_08e9acb8");
    int removeJob() __asm__("FUN_08e9acf4");
    ICdmJob *findJob(ECdmUser *user) __asm__("FUN_08e9ad34");
    int isPending() __asm__("FUN_08e9adcc");
    int addRead(ECdmUser user, const SCdmFileHandle *file, int start, void *buffer, int length, int callback, int context)
        __asm__("FUN_08e9ade8");
    int addMount(ECdmUser user, int start, int buffer, int length, const SCdmFileHandle *file, int callback, int context)
        __asm__("FUN_08e9af28");
    int getResult(ECdmUser user, int *result) __asm__("FUN_08e9b040");
    int addAttach(int callback, int context) __asm__("FUN_08e9b0c8");
    int hasPendingJob() __asm__("FUN_08e9b194");
    int addDetach(int callback, int context) __asm__("FUN_08e9b208");
    SCdmLock *lock() { return &m_lock; }

    int m_count;
    CCdmReadJob m_readJobs[CDM_USERS];
    CCdmMountJob m_mountJob;
    CCdmAttachJob m_attachJob;
    CCdmDetachJob m_detachJob;
    int m_isInitialized;
    int m_currentKind;
    SCdmLock m_lock;
};

class CCdmJobManager {
public:
    enum State {
        STATE_STOPPED,
        STATE_1,
        STATE_RUNNING,
        STATE_3,
        STATE_WAITING
    };

    CCdmJobManager();
    void executeJobs() __asm__("FUN_08e90acc");
    int isIdleTooLong() __asm__("FUN_08e90204");
    void waitForJob() __asm__("FUN_08e90c00");
    int hasActiveUser() __asm__("FUN_08e90c24");
    void refusePendingJobs() __asm__("FUN_08e90c3c");
    int addRead(ECdmUser user, const SCdmFileHandle *file, int start, void *buffer, int length, int callback, int context)
        __asm__("FUN_08e90d9c");
    int addMount(ECdmUser user, int start, int buffer, int length, const SCdmFileHandle *file, int callback, int context)
        __asm__("FUN_08e90e58");
    int getJobResult(ECdmUser user, int *result) __asm__("FUN_08e90ea4");
    void cancelJob(ECdmUser user) __asm__("FUN_08e90ed0");
    int isWorkPossible(const struct SCdmFileHandle *root) __asm__("FUN_08e91008");

    int m_activeUser;
    int m_state;
    int m_8;
    int m_lastAccess;
    CdmSemaphore m_semaphore;
    CCdmJobQueue m_queue;
};

CCdmJobManager *getCdmJobManager() __asm__("FUN_08e90a88");

#endif
