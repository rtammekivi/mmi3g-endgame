#ifndef CCDMJOBMANAGER_H
#define CCDMJOBMANAGER_H

enum ECdmUser {
    CDM_USER_FIRST,
    CDM_USERS = 10
};

inline ECdmUser nextUser(ECdmUser user)
{
    int next = user;
    next++;
    return ECdmUser(next);
}

class ICdmJob {
public:
    enum State {
        STATE_FREE,
        STATE_PENDING,
        STATE_ACTIVE,
        STATE_CANCELING,
        STATE_DONE,
        STATE_FAILED
    };

    virtual void v0();
    virtual void v1();
    virtual int execute();
    virtual void cancel();
    virtual void finish();
    virtual void v5();
    virtual ECdmUser getUser();
    virtual int getState();
    virtual void v8();
    virtual void v9();
    virtual void setState(int state);
    virtual void setResult(int result);
};

typedef long long CdmSemaphore;

void initCdmSemaphore(CdmSemaphore *semaphore) __asm__("FUN_08e85a30");
void postCdmSemaphore(CdmSemaphore *semaphore) __asm__("FUN_08e85ad8");

struct SCdmLock;

int lockCdm(SCdmLock *lock, const char *user) __asm__("FUN_08e9a4c4");
void unlockCdm(SCdmLock *lock, const char *user) __asm__("FUN_08e9a55c");

class CCdmJobQueue {
public:
    CCdmJobQueue();
    ~CCdmJobQueue() {}
    ICdmJob *getJob(ECdmUser user) __asm__("FUN_08e9ac30");
    int removeJob() __asm__("FUN_08e9acf4");
    ICdmJob *findJob(ECdmUser *user) __asm__("FUN_08e9ad34");
    int isPending() __asm__("FUN_08e9adcc");
    int addRead(ECdmUser user, int file, int buffer, int start, int length, int callback, int context)
        __asm__("FUN_08e9ade8");
    int addScatterRead(ECdmUser user, int file, int buffer, int start, int length, int callback, int context)
        __asm__("FUN_08e9af28");
    int getResult(ECdmUser user, int *result) __asm__("FUN_08e9b040");
    SCdmLock *lock() { return reinterpret_cast<SCdmLock *>(m_lock); }

    int m_count;
    char m_jobs[0x2ab0];
    char m_lock[4];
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
    int addRead(ECdmUser user, int file, int buffer, int start, int length, int callback, int context)
        __asm__("FUN_08e90d9c");
    int addScatterRead(ECdmUser user, int file, int buffer, int start, int length, int callback, int context)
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
