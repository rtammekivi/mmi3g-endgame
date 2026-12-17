/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN9CHBStringD1Ev=0x0804fd4c _ZN10CHBProcessC1Ev=0x0804c964 _ZN15CHBFormatStringC1EPKcz=0x080494e8 _ZN15CHBFormatStringD1Ev=0x0804931c */
#include "CHBString.h"
#include "CHBTrace.h"

struct CHBProcess {
    CHBProcess();
    bool operator!=(const CHBProcess &other) const __asm__("FUN_080490a0");

    char m_0[8];
};

struct CHBProxy {
    char m_0[80];
    int m_refs;
    char m_84[12];
    int m_persistent;
};

typedef CHBProxy *(*CHBProxyCreate)(const char *key, const CHBProcess &process);

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbFatalError(int line, const char *file, const char *text) __asm__("FUN_08055824");
CHBString hbProxyKey(const char *interface, const char *name) __asm__("FUN_08071b10");
CHBProxy *hbFindProxy(const char *key, CHBProcess &process) __asm__("FUN_0804b764");
CHBProxy *hbGetProxy(const char *interface, const char *name, CHBProxyCreate create, int fatal, int persistent)
    __asm__("FUN_08071d68");

extern const CHBTraceInfo traceGetProxy __asm__("d_08080d24");
extern const CHBProcess noProcess __asm__("d_08080504");
extern const char sourceFileProxy[] __asm__("s_0807dc1c");
extern const char msgNoServer[] __asm__("s_0807dc90");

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
