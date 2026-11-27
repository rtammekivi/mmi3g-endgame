/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBProcessC1Ev=0x08073cdc _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBString.h"
#include "CHBTrace.h"

struct CHBProcess {
    CHBProcess();
    bool operator!=(const CHBProcess &other) const __asm__("FUN_0806d740");

    char m_0[8];
};

struct CHBProxy {
    char m_0[80];
    int m_refs;
    char m_84[12];
    int m_persistent;
};

typedef CHBProxy *(*CHBProxyCreate)(const char *key, const CHBProcess &process);

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatalError(int line, const char *file, const char *text) __asm__("FUN_0807eebc");
CHBString hbProxyKey(const char *interface, const char *name) __asm__("FUN_08092fd0");
CHBProxy *hbFindProxy(const char *key, CHBProcess &process) __asm__("FUN_08071a3c");
CHBProxy *hbGetProxy(const char *interface, const char *name, CHBProxyCreate create, int fatal, int persistent)
    __asm__("FUN_0809323c");

extern const CHBTraceInfo traceGetProxy __asm__("d_09a6b880");
extern const CHBProcess noProcess __asm__("d_09a6b3b0");
extern const char sourceFileProxy[] __asm__("s_093d78d0");
extern const char msgNoServer[] __asm__("s_093d7944");

CHBProxy *hbGetProxy(const char *interface, const char *name, CHBProxyCreate create, int fatal, int persistent)
{
    CHBTrace trace(&traceGetProxy);
    CHBString key = hbProxyKey(interface, name);
    CHBProcess process;
    CHBProxy *proxy = hbFindProxy(key.c_str(), process);
    if (!proxy) {
        if (process != noProcess) {
            proxy = create(key.c_str(), process);
            if (!proxy)
                hbAssertFailed(262, sourceFileProxy);
        } else if (fatal) {
            CHBFormatString msg(msgNoServer, key.c_str());
            hbFatalError(267, sourceFileProxy, msg.c_str());
        }
    }
    if (proxy) {
        if (persistent)
            proxy->m_persistent = 1;
        proxy->m_refs++;
    }
    return proxy;
}
