/* asmtree-syms: _ZTV6CInGps=0x08090218 _ZN6CInGpsD1Ev=0x0806153c _ZN6CInGpsD0Ev=0x080615d0 _ZN6CSeActD2Ev=0x08088148 _ZN6CSeActD1Ev=0x08088168 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadD1Ev=0x0804419c _ZN6CValueD1Ev=0x08046a20 */
#include <unistd.h>
#include "CInGps.h"

extern CClassInfo inGpsClass __asm__("d_0809b524");
extern int inGpsType __asm__("d_0809b528");

const char *CInGps::className()
{
    const char *n = inGpsClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CThread *CInGps::thread()
{
    return &mThread;
}

CInGps::~CInGps()
{
    close(mFd);
}

int CInGps::threadInit()
{
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

void CInGps::threadExit(int timeout)
{
    mThread.stop(timeout);
}

int CInGps::isA(const void *type)
{
    if (type == &inGpsType)
        return 1;
    return CSeAct::isA(type);
}

