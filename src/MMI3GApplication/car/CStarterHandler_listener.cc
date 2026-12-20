/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN20CPackageListenerListC1Ev=0x088dd194 */
#include "CStarterHandler.h"

void *operator new(unsigned int size) throw();

extern const CHBTraceInfo tiAddListener __asm__("d_09d01e2c");
extern const char sStarterFile[] __asm__("s_096aa0b0");
extern const char sStarted[] __asm__("s_096aa1e0");
extern const char sShutdown[] __asm__("s_096aa1e8");
extern const char sPackageStateChanged[] __asm__("s_096aa248");

void CStarterHandler::addListener(CPackageListener *listener, int package)
{
    CHBTrace t(&tiAddListener);
    int started = 0;
    SPackageInfo info;
    info.package = package;
    if (channel.devctl(0xc3100507, &info, sizeof info, 0, 3000) == 0)
        hbAssertFailed(265, sStarterFile);
    if (info.state == 2)
        started = 1;
    if (listener) {
        t.info(sPackageStateChanged, package, info.state == 2 ? sStarted : sShutdown);
        listener->packageStateChanged(package, started);
    }
    CPackageListenerList *list = 0;
    if (listeners.find(package) == -1) {
        list = new CPackageListenerList;
        list->insert(0, 1, listener);
        listeners.insert(package, list);
    } else {
        list = *listeners.valueAt(listeners.find(package));
        list->append(listener);
    }
}
