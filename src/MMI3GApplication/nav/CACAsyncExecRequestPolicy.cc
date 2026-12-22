/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CACAsyncJobList.h"

class CJobMutex {
public:
    int lock() __asm__("FUN_081fd0fc");
    int unlock() __asm__("FUN_081fd138");

private:
    int m_values[5];
};

class CJobSemaphore {
public:
    void post() __asm__("FUN_08e85ad8");

private:
    int m_values[2];
};

class CACAsyncExecRequestPolicy {
public:
    bool isBusy() __asm__("FUN_08227858");

private:
    void *m_vtable;
    CJobSemaphore m_semaphore;
    short m_timeout;
    CJobMutex m_mutex;
    CACAsyncJobList m_jobs;
    IJob *m_current;
    int m_stopped;
};

bool CACAsyncExecRequestPolicy::isBusy()
{
    bool busy = false;
    if (m_mutex.lock() == 1) {
        busy = m_current != 0;
        m_mutex.unlock();
    }
    return busy;
}
