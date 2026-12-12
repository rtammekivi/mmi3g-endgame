/* asmtree-syms: _ZTV6CInGps=0x08090218 _ZN6CInGpsD1Ev=0x0806153c _ZN6CInGpsD0Ev=0x080615d0 _ZN6CSeActD2Ev=0x08088148 _ZN6CSeActD1Ev=0x08088168 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadD1Ev=0x0804419c _ZN6CValueD1Ev=0x08046a20 */
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "CInGps.h"
#include "CContainer.h"
#include "CTrace.h"

extern const char *gpsDevice __asm__("d_080997bc");
CContainer *rootObject() __asm__("FUN_08048abc");

extern CClassInfo inGpsClass __asm__("d_0809b524");
extern CClassInfo inGpsCastClass __asm__("d_0809abac");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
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


CIOSObject *CInGps::cast(const CClassInfo *info)
{
    if (info == &inGpsCastClass)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CSeAct::cast(info);
}

int CInGps::openDevice(int unused, int flags)
{
    int fd = open(gpsDevice, flags, 0666);
    int err = errno;
    if (fd == -1) {
        if (mCfg[2] <= 5) {
            mCfg[2]++;
            debugErr("can't open(2) (%s), (%s)\n", gpsDevice, strerror(err));
        }
    } else {
        mf4c = 1;
        debugErr("GPS Device opened: %s\n", gpsDevice);
        if (mCfg[5] != 0) {
            if (mCfg[6] != 0)
                debugErr("ERROR! GPS Timer for devctrl was previously %i times started\n", mCfg[6]);
            debugStd("start GPS Timer for devctrl\n");
            startTimer(&mCfg[4], mCfg[5]);
            rootObject()->member(0x20314)->invalidate();
            rootObject()->member(0x20315)->invalidate();
            rootObject()->member(0x20313)->invalidate();
            rootObject()->member(0xbd317)->invalidate();
        }
    }
    return fd;
}
