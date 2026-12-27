/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN12CHBProxyBaseD2Ev=0x080724fc _ZN20CHBComponentRegistryD1Ev=0x0806d81c _ZN12CHBProxyListD1Ev=0x0805f374 _ZN17CHBProxyIndexListD1Ev=0x080714fc _ZN13CHBProxyIndexC1ERK16CHBThreadAddressi=0x080710a8 _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN16CHBThreadAddressC1ERKS_=0x08072692 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZTV11CHBProxyMux=0x093cb008 _ZN11CHBProxyMuxD1Ev=0x080715b8 _ZN11CHBProxyMuxD0Ev=0x08071538 */
#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

int hbThreadId() __asm__("FUN_08083014");
void **hbThreadSlot(int key) __asm__("FUN_08080f34");
int hbCurrentThreadSlots() __asm__("FUN_08080fa0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
int hbLength(const char *text) __asm__("FUN_0804cc08");
int hbCompare(const char *a, const char *b, unsigned size) __asm__("FUN_0804b0cc");

extern const char proxyMuxFile[] __asm__("s_093d4d54");
extern const char unknownComponent[] __asm__("s_093d4da8");
extern const CHBTraceInfo proxyMuxTrace __asm__("d_09a6b36c");

struct CHBThreadAddress {
    CHBThreadAddress(int thread, int process);
    CHBThreadAddress(const CHBThreadAddress &other);
    CHBThreadAddress &operator=(const CHBThreadAddress &other) __asm__("FUN_08073d58");
    CHBThreadAddress &assign(const CHBThreadAddress &other) __asm__("FUN_080726a8");
    bool operator!=(const CHBThreadAddress &other) const __asm__("FUN_0806d740");

    int m_process;
    short m_thread;
};

int isSameThread(const CHBThreadAddress &a, const CHBThreadAddress &b) __asm__("FUN_08073cb0");

extern const CHBThreadAddress noThread __asm__("d_09a6b3b0");
extern const CHBThreadAddress noProxyAddress __asm__("d_09a6b37c");

class CHBMessage {
public:
    unsigned short targetThread() const { return m_thread; }

    int m_0[5];
    int m_process;
    unsigned short m_thread;
};

class CHBProxyBase {
public:
    virtual ~CHBProxyBase();
    virtual void receive(CHBMessage &message);
    virtual void notify(int event);

private:
    int m_4[3];
};

class CHBStringList;

class CHBComponentRegistry {
public:
    ~CHBComponentRegistry();
    const CHBThreadAddress &address(const char *name) const __asm__("FUN_0806d844");
    const char *name(const CHBThreadAddress &address) const __asm__("FUN_0806d94c");
    int priority(const CHBThreadAddress &address) const __asm__("FUN_0806dbfc");
    void interfaces(const CHBString &component, CHBStringList &names) const __asm__("FUN_0806e3e8");

private:
    int m_0[2];
};

struct CHBProxyIndex {
    CHBProxyIndex(const CHBThreadAddress &address, int index);

    CHBThreadAddress m_address;
    int m_index;
};

class CHBProxyIndexList {
public:
    ~CHBProxyIndexList();
    CHBProxyIndex &at(int i) __asm__("FUN_080717e4");
    const CHBProxyIndex &at(int i) const __asm__("FUN_08071904");
    int find(const CHBProxyIndex &index) const __asm__("FUN_08071198");
    void insert(const CHBProxyIndex &index) __asm__("FUN_08071f38");
    void remove(int first, int last) __asm__("FUN_08071bcc");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[5];
};

class CHBProxyList {
public:
    ~CHBProxyList();
    CHBProxyBase *&at(int i) __asm__("FUN_0805f3e4");
    CHBProxyBase *const &at(int i) const __asm__("FUN_0807193c");
    void insert(CHBProxyBase *const &proxy) __asm__("FUN_0805f580");
    void append(CHBProxyBase *proxy) { insert(proxy); }
    void set(int i, CHBProxyBase *proxy) __asm__("FUN_08071720");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CHBProxyMux;

class CHBProxyMuxLocal {
public:
    CHBProxyMux *get() const { return (CHBProxyMux *)*hbThreadSlot(m_key); }
    void assign(CHBProxyMux *const &mux) __asm__("FUN_08063b48");
    void set(CHBProxyMux *mux) { assign(mux); }

private:
    int m_0[3];
    int m_key;
};

extern CHBProxyMuxLocal proxyMux __asm__("d_09a6b35c");

class CHBProxyMux : public CHBProxyBase {
public:
    virtual ~CHBProxyMux();
    virtual void receive(CHBMessage &message) __asm__("FUN_080716a0");
    CHBProxyBase *at(int i) const { return m_proxies.at(i); }
    CHBProxyBase *proxy(const char *name, CHBThreadAddress &address) const __asm__("FUN_08071970");
    CHBProxyBase *proxy(const char *name, int &isKnown) const __asm__("FUN_08071a84");
    void remove(CHBProxyBase *proxy) __asm__("FUN_08071c44");
    CHBThreadAddress add(CHBProxyBase *proxy, const char *name) __asm__("FUN_08071f54");
    static void install(CHBProxyMux *mux) __asm__("FUN_08071138");
    static void interfaces(const CHBString &component, CHBStringList &names) __asm__("FUN_08071250");
    static int priority(const CHBThreadAddress &address) __asm__("FUN_080712ac");
    static void notifyAll(const char *interface, int event) __asm__("FUN_0807181c");
    static void unregister(CHBProxyBase *proxy) __asm__("FUN_08071d0c");
    static CHBThreadAddress registerProxy(CHBProxyBase *proxy, const char *name) __asm__("FUN_080720dc");

private:
    void find(const CHBThreadAddress &address, CHBProxyBase *&proxy) const
    {
        CHBProxyIndex index(address, -1);
        int i = m_indices.find(index);
        if (i >= 0)
            proxy = at(m_indices.at(i).m_index);
    }

    CHBComponentRegistry m_registry;
    CHBProxyIndexList m_indices;
    CHBProxyList m_proxies;
};

void CHBProxyMux::install(CHBProxyMux *mux)
{
    if (!proxyMux.get())
        proxyMux.set(mux);
}

void CHBProxyMux::interfaces(const CHBString &component, CHBStringList &names)
{
    CHBProxyMux *mux = proxyMux.get();
    if (!mux)
        hbAssertFailed(298, proxyMuxFile);
    else
        mux->m_registry.interfaces(component, names);
}

int CHBProxyMux::priority(const CHBThreadAddress &address)
{
    int result = 0;
    CHBProxyMux *mux = proxyMux.get();
    if (!mux)
        hbAssertFailed(320, proxyMuxFile);
    else
        result = mux->m_registry.priority(address);
    return result;
}

CHBProxyMux::~CHBProxyMux()
{
    if (proxyMux.get() == this)
        proxyMux.set(0);
}

void CHBProxyMux::receive(CHBMessage &message)
{
    int index = message.m_process;
    unsigned short thread = message.m_thread;
    if (thread != hbThreadId() || index < 0 || index >= m_proxies.count()) {
        hbAssertFailed(150, proxyMuxFile);
        return;
    }
    CHBProxyBase *proxy = m_proxies.at(index);
    if (proxy)
        proxy->receive(message);
}

void CHBProxyMux::notifyAll(const char *interface, int event)
{
    bool local = hbCurrentThreadSlots() != 0;
    if (local) {
        CHBProxyMux *mux = proxyMux.get();
        if (mux) {
            int i = mux->m_indices.count();
            while (i-- > 0) {
                const char *name = mux->m_registry.name(mux->m_indices.at(i).m_address);
                if (hbLength(name) > (unsigned)hbLength(interface)
                    && hbCompare(interface, name + (hbLength(name) - hbLength(interface)), hbLength(interface)) == 0)
                    mux->m_proxies.at(mux->m_indices.at(i).m_index)->notify(event);
            }
        }
    }
}

CHBProxyBase *CHBProxyMux::proxy(const char *name, CHBThreadAddress &address) const
{
    CHBProxyBase *result = 0;
    CHBTrace trace(&proxyMuxTrace);
    address = m_registry.address(name);
    if (address != noThread) {
        CHBProxyIndex index(address, -1);
        int i = m_indices.find(index);
        if (i >= 0)
            result = at(m_indices.at(i).m_index);
    } else {
        trace.warning(unknownComponent, name);
    }
    return result;
}

CHBProxyBase *CHBProxyMux::proxy(const char *name, int &isKnown) const
{
    CHBProxyBase *result = 0;
    const CHBThreadAddress &address = m_registry.address(name);
    isKnown = isSameThread(address, noThread) ^ 1;
    !isKnown ? hbCheckFailed(169, proxyMuxFile, CHBFormatString(unknownComponent, name).c_str()) : find(address, result);
    return result;
}

void CHBProxyMux::remove(CHBProxyBase *proxy)
{
    int i = m_proxies.count();
    while (i-- > 0) {
        if (m_proxies.at(i) == proxy) {
            m_proxies.set(i, 0);
            int j = m_indices.count();
            while (j-- > 0) {
                int entry = j;
                if (i == m_indices.at(entry).m_index)
                    m_indices.remove(entry, entry);
            }
        }
    }
    if (m_indices.count() > m_proxies.count())
        hbAssertFailed(272, proxyMuxFile);
}

void CHBProxyMux::unregister(CHBProxyBase *proxy)
{
    CHBProxyMux *mux = proxyMux.get();
    if (!mux)
        hbAssertFailed(89, proxyMuxFile);
    else
        mux->remove(proxy);
}

CHBThreadAddress CHBProxyMux::add(CHBProxyBase *proxy, const char *name)
{
    CHBThreadAddress result(noProxyAddress);
    const CHBThreadAddress &address = m_registry.address(name);
    if (address.m_thread == 0x7fff || address.m_process < 0) {
        hbAssertFailed(225, proxyMuxFile);
    } else {
        CHBProxyIndex index(address, -1);
        int i = m_indices.find(index);
        if (i < 0) {
            int last = m_proxies.count();
            m_proxies.append(proxy);
            if (last != m_proxies.count() - 1) {
                hbAssertFailed(233, proxyMuxFile);
            } else {
                m_indices.insert(CHBProxyIndex(address, last));
                result.assign(CHBThreadAddress(hbThreadId(), last));
            }
        } else {
            int free = m_indices.at(i).m_index;
            if (free < 0 || m_proxies.at(free) != 0) {
                hbAssertFailed(242, proxyMuxFile);
            } else {
                m_proxies.set(free, proxy);
                result.assign(CHBThreadAddress(hbThreadId(), free));
            }
        }
    }
    if (m_indices.count() > m_proxies.count())
        hbAssertFailed(249, proxyMuxFile);
    return result;
}

CHBThreadAddress CHBProxyMux::registerProxy(CHBProxyBase *proxy, const char *name)
{
    CHBProxyMux *mux = proxyMux.get();
    if (mux)
        return mux->add(proxy, name);
    hbAssertFailed(80, proxyMuxFile);
    return noProxyAddress;
}
