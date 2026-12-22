/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN21CGMostNavigationProxyC1EiiP25CGMostFileResourceLocator=0x081aebe8 _Znwj=0x0807e738 */
#include "CGMostFileResourceLocator.h"

class CGMostProxyMap {
public:
    CGMostNavigationProxy *find(int channel, void *key) __asm__("FUN_0808dd9c");
    CGMostNavigationProxy *find(int key) __asm__("FUN_0808e6f4");

    int m_0[8];
};

class CGMostProxyRegistry {
public:
    void add(int channel, CGMostNavigationProxy *proxy, void *key) __asm__("FUN_08066678");
    void add(int key, CGMostNavigationProxy *proxy) __asm__("FUN_08067824");

    int m_0;
    CGMostProxyMap m_proxies;
};

class CGMostProxyManager {
public:
    static CGMostProxyManager *instance() __asm__("FUN_08063e00");

    int m_0[39];
    CGMostProxyRegistry m_registry;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int currentThread() __asm__("FUN_0807543c");
const char *const &threadName(const int &thread) __asm__("FUN_08074a88");
int threadChannel(const char *const &thread, int device) __asm__("FUN_08074ca0");
int registerDevice(int device) __asm__("FUN_08074ad4");
int hasSeveralInstances() __asm__("FUN_08556770");
void defaultInstanceKey() __asm__("FUN_0808b008");

extern const char sourceFile[] __asm__("s_093ddea4");

CGMostNavigationProxy *CGMostNavigationProxy::find(void *key, CGMostFileResourceLocator *handler, int failed)
{
    if (failed)
        hbAssertFailed(650, sourceFile);
    int thread = currentThread();
    unsigned char channel = threadChannel(threadName(thread), device());
    registerDevice(device());
    CGMostProxyRegistry &registry = CGMostProxyManager::instance()->m_registry;
    CGMostNavigationProxy *proxy = registry.m_proxies.find(channel, key);
    if (!proxy) {
        proxy = new CGMostNavigationProxy(channel, 0, handler);
        registry.add(channel, proxy, key);
    } else {
        proxy->addHandler(handler);
    }
    return proxy;
}

CGMostNavigationProxy *CGMostNavigationProxy::create(int instance, CGMostFileResourceLocator *handler, int failed)
{
    if (failed)
        hbAssertFailed(673, sourceFile);
    int thread = currentThread();
    unsigned char channel = threadChannel(threadName(thread), device());
    CGMostNavigationProxy *proxy;
    if (!hasSeveralInstances() & !instance) {
        proxy = find((void *)defaultInstanceKey, handler, failed);
    } else {
        int key = (channel << 8) | instance;
        registerDevice(device());
        CGMostProxyRegistry &registry = CGMostProxyManager::instance()->m_registry;
        proxy = registry.m_proxies.find(key);
        if (!proxy) {
            proxy = new CGMostNavigationProxy(channel, instance, handler);
            registry.add(key, proxy);
        } else {
            proxy->addHandler(handler);
        }
    }
    return proxy;
}
