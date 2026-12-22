/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN23CGHydraInterfaceVersionC1Eii=0x08084d62 */

#include "CGHydraScope.h"

class CGWorkerSignal {
public:
    void post() __asm__("FUN_08080678");
};

class CGWorkerThread {
public:
    int wakeup() __asm__("FUN_08c87718");
    int wait(int timeout) __asm__("FUN_08c87730");
    int waitForever() __asm__("FUN_080b3da8");

private:
    void *m_vtable;
    int m_thread;
    CGWorkerSignal m_signal;
};

int CGWorkerThread::wakeup()
{
    CGHydraScope scope;
    m_signal.post();
    return 0;
}

int CGWorkerThread::waitForever()
{
    CGHydraScope scope;
    return wait(-1);
}

class CGHydraInterfaceVersion {
public:
    CGHydraInterfaceVersion(int major, int minor);
    CGHydraInterfaceVersion(const CGHydraInterfaceVersion &version);

private:
    short m_version[3];
};

class CGHydraInterfaceStub {
public:
    CGHydraInterfaceVersion version() __asm__("FUN_08c87774");
};

CGHydraInterfaceVersion CGHydraInterfaceStub::version()
{
    return CGHydraInterfaceVersion(0, 1);
}
