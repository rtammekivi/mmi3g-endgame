/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CJobSchedulerC1Ev=0x08227990 _ZN9CJobMutexC1Ev=0x082014ac _ZN9CJobQueueC1Ev=0x0822780c _ZTV13CJobScheduler=0x0942330c */
#pragma interface

class IJob;

void initSemaphore(long long *semaphore) __asm__("FUN_08e85a30");

class CJobMutex {
public:
    CJobMutex();

private:
    int m_values[5];
};

class CJobQueue {
public:
    CJobQueue();
    ~CJobQueue();

private:
    int m_values[3];
};

class CJobScheduler {
public:
    CJobScheduler();
    virtual ~CJobScheduler();

private:
    long long m_semaphore;
    short m_timeout;
    CJobMutex m_mutex;
    CJobQueue m_jobs;
    IJob *m_current;
    int m_stopped;
};

CJobScheduler::CJobScheduler() : m_semaphore(0), m_timeout(1000)
{
    m_current = 0;
    m_stopped = 0;
    initSemaphore(&m_semaphore);
}
