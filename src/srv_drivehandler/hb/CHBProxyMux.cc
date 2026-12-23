/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CHBProxyBaseD2Ev=0x0804c1f8 _ZN20CHBComponentRegistryD1Ev=0x08049138 _ZN12CHBProxyListD1Ev=0x0804b204 _ZN17CHBProxyIndexListD1Ev=0x0804b1b0 _ZN13CHBProxyIndexC1ERK16CHBThreadAddressi=0x0804ae20 _ZN16CHBThreadAddressC1Eii=0x0804c364 _ZN16CHBThreadAddressC1ERKS_=0x0804c38e _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZTV11CHBProxyMux=0x080751c8 _ZN11CHBProxyMuxD1Ev=0x0804b2ac _ZN11CHBProxyMuxD0Ev=0x0804b22c */
#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

int hbThreadId() __asm__("FUN_08059818");
void **hbThreadSlot(int key) __asm__("FUN_080577b0");
int hbCurrentThreadSlots() __asm__("FUN_0805781c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
int hbLength(const char *text) __asm__("FUN_08043558");
int hbCompare(const char *a, const char *b, unsigned size) __asm__("FUN_08042e90");

extern const char proxyMuxFile[] __asm__("s_0807664c");
extern const char unknownComponent[] __asm__("s_080766a0");
extern const CHBTraceInfo proxyMuxTrace __asm__("d_080804e8");

struct CHBThreadAddress {
    CHBThreadAddress(int thread, int process);
    CHBThreadAddress(const CHBThreadAddress &other);
    CHBThreadAddress &operator=(const CHBThreadAddress &other) __asm__("FUN_0804c9e0");
    CHBThreadAddress &assign(const CHBThreadAddress &other) __asm__("FUN_0804c3a4");
    bool operator!=(const CHBThreadAddress &other) const __asm__("FUN_080490a0");

    int m_process;
    short m_thread;
};

extern const CHBThreadAddress noThread __asm__("d_08080504");
extern const CHBThreadAddress noProxyAddress __asm__("d_080804f8");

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
    const CHBThreadAddress &address(const char *name) const __asm__("FUN_08049160");
    const char *name(const CHBThreadAddress &address) const __asm__("FUN_08049268");
    int priority(const CHBThreadAddress &address) const __asm__("FUN_0804948c");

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
    CHBProxyIndex &at(int i) __asm__("FUN_0804b50c");
    const CHBProxyIndex &at(int i) const __asm__("FUN_0804b62c");
    int find(const CHBProxyIndex &index) const __asm__("FUN_0804af10");
    void insert(const CHBProxyIndex &index) __asm__("FUN_0804bc34");
    void remove(int first, int last) __asm__("FUN_0804b7ac");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[5];
};

class CHBProxyList {
public:
    ~CHBProxyList();
    CHBProxyBase *&at(int i) __asm__("FUN_0804b394");
    CHBProxyBase *const &at(int i) const __asm__("FUN_0804b664");
    void insert(CHBProxyBase *const &proxy) __asm__("FUN_0804ba38");
    void append(CHBProxyBase *proxy) { insert(proxy); }
    void set(int i, CHBProxyBase *proxy) __asm__("FUN_0804b448");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CHBProxyMux;

class CHBProxyMuxLocal {
public:
    CHBProxyMux *get() const { return (CHBProxyMux *)*hbThreadSlot(m_key); }
    void assign(CHBProxyMux *const &mux) __asm__("FUN_0804adf8");
    void set(CHBProxyMux *mux) { assign(mux); }

private:
    int m_0[3];
    int m_key;
};

extern CHBProxyMuxLocal proxyMux __asm__("d_080804d8");

class CHBProxyMux : public CHBProxyBase {
public:
    virtual ~CHBProxyMux();
    virtual void receive(CHBMessage &message) __asm__("FUN_0804b3c8");
    CHBProxyBase *at(int i) const { return m_proxies.at(i); }
    CHBProxyBase *proxy(const char *name, CHBThreadAddress &address) const __asm__("FUN_0804b698");
    void remove(CHBProxyBase *proxy) __asm__("FUN_0804b824");
    CHBThreadAddress add(CHBProxyBase *proxy, const char *name) __asm__("FUN_0804bc50");
    static void install(CHBProxyMux *mux) __asm__("FUN_0804aeb0");
    static int priority(const CHBThreadAddress &address) __asm__("FUN_0804af60");
    static void notifyAll(const char *interface, int event) __asm__("FUN_0804b544");
    static void unregister(CHBProxyBase *proxy) __asm__("FUN_0804b8ec");
    static CHBThreadAddress registerProxy(CHBProxyBase *proxy, const char *name) __asm__("FUN_0804bdd8");

private:
    CHBComponentRegistry m_registry;
    CHBProxyIndexList m_indices;
    CHBProxyList m_proxies;
};

void CHBProxyMux::install(CHBProxyMux *mux)
{
    if (!proxyMux.get())
        proxyMux.set(mux);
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
