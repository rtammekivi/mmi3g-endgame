/* asmtree-syms: _ZTV7CThread=0x0808afc0 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZN7CThreadD0Ev=0x0804416c _ZTV12CThreadOwner=0x0808afdc _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN12CThreadOwnerD1Ev=0x080441f0 _ZN12CThreadOwnerD0Ev=0x08044208 */
#include <errno.h>
#include <string.h>
#include <time.h>
#include <sys/neutrino.h>
#include <sys/siginfo.h>
#include "CThread.h"
#include "CIOSObject.h"

extern CClassInfo threadOwnerClass __asm__("d_0809abe8");

CThread::CThread(int prio, int policy)
{
    mRunning = 0;
    mSuspended = 0;
    mPolicy = policy;
    mParam.sched_priority = prio;
    mRunnable = 0;
    mLoops = 0;
    memset(&mTid, 0, sizeof(mTid));
}

int CThread::start(IRunnable *r)
{
    int ok = 0;
    mRunnable = r;
    if (r != 0 && mRunning == 0 && pthread_create(&mTid, 0, entry, this) == 0) {
        mRunning = 1;
        if (mParam.sched_priority > 0) {
            pthread_setschedparam(mTid, mPolicy, &mParam);
            ok = 1;
        }
    }
    return ok;
}

void CThread::loop()
{
    if (mRunnable == 0)
        return;
    do {
        if (mSuspended == 0) {
            int old;
            pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &old);
            if (mRunnable->run() == 0)
                mRunning = 0;
            mLoops++;
            pthread_setcancelstate(old, &old);
            (pthread_testcancel)();
        }
    } while (mRunning != 0);
    mTid = 0;
}

void *CThread::entry(void *arg)
{
    if (arg)
        ((CThread *)arg)->loop();
    return 0;
}

void CThread::requestStop()
{
    mRunning = 0;
}

int CThread::detach()
{
    if (mTid == 0)
        return -1;
    return pthread_detach(mTid);
}

void CThread::stop(int timeoutMs)
{
    if (mTid == 0)
        return;
    requestStop();
    if (pthread_cancel(mTid) == ESRCH)
        return;
    if (timeoutMs != 0) {
        struct sigevent ev;
        unsigned long long ns = (long long)timeoutMs * 1000000;
        ev.sigev_notify = SIGEV_UNBLOCK;
        TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_JOIN, &ev, &ns, 0);
    }
    while (pthread_join(mTid, 0) == EINTR)
        ;
    mTid = 0;
    mRunnable = 0;
}

CThread::~CThread()
{
    stop(1000);
}

CThreadOwner::CThreadOwner()
{
}

CThreadOwner::~CThreadOwner()
{
}

int CThreadOwner::threadLoops()
{
    return thread()->mLoops;
}

pthread_t CThreadOwner::threadId()
{
    return thread()->mTid;
}

void staticInit(int init, int prio) __asm__("FUN_08044254");
void globalInit() __asm__("FUN_080442bc");
void globalExit() __asm__("FUN_080442d8");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&threadOwnerClass, "CIOSObject");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&threadOwnerClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
