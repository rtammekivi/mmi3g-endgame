/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN14CAudioListenerC1EPvRK9CHBString=0x0838978c _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"

void *operator new(unsigned n) throw();

extern const CHBTraceInfo traceSGClients __asm__("d_09cd9644");
extern const char msgRegisterClient[] __asm__("s_094e66a4");
extern const char msgRegisterNoProxy[] __asm__("s_094e66e4");
extern const char msgAllSources[] __asm__("s_094e6744");
extern const char msgAllSinks[] __asm__("s_094e6750");
extern const char msgClientAdded[] __asm__("s_094e675c");
extern const char msgConnectionUnknown[] __asm__("s_094e6774");
extern const char msgConnectionInvalid[] __asm__("s_094e67b4");
extern const char msgSourceSinkUnknown[] __asm__("s_094e680c");
extern const char msgClientAddedOnly[] __asm__("s_094e6848");
extern const char msgClientsOf[] __asm__("s_094e6864");
extern const char msgSlash[] __asm__("s_094e6898");
extern const char msgHasClients[] __asm__("s_094e689c");
extern const char msgSpace[] __asm__("s_094e68ac");
extern const char msgString[] __asm__("s_094e68b0");

const char *sourceName(int id) __asm__("FUN_083816d8");
const char *sinkName(int id) __asm__("FUN_08381cb0");
void *findClientProxy(const char *name) __asm__("FUN_0838db8c");

class CAudioListener {
public:
    CAudioListener(void *proxy, const CHBString &name);
    virtual ~CAudioListener();

    void *m_proxy;
    CHBString m_name;
};

struct CListenerNode {
    CAudioListener *m_listener;
    CListenerNode *m_next;
};

class CListenerRegistry {
public:
    void add(CAudioListener *l, int src, int sink) __asm__("FUN_08389630");
    CListenerNode *find(int src, int sink) __asm__("FUN_08389730");
};

class CClientList {
public:
    CAudioListener **at(int i) __asm__("FUN_0805f3e4");
    void append(void *const &l) __asm__("FUN_0805f580");

    int m_count;
};

class CConnectionIterator {
public:
    virtual void vf0();
    virtual void release();
    virtual int isDone();
    virtual int next();
    virtual const int &current();
};

class CConnectionConfig {
public:
    virtual int connection(int src, int sink);
    virtual int lookup(const int &id, int &src, int &sink);
    virtual CConnectionIterator *connections();
};

inline int validSource(const int &s) { int r = s == -1 || s == -3; return !(r || s == -2); }
inline int validSink(const int &s) { int r = s == -1 || s == -2; return !r; }

class CSGAudioManagement {
public:
    void RegisterClientInterface(const CHBString &name, const int &source, const int &sink) __asm__("FUN_0838c368");
    CConnectionConfig *config() __asm__("FUN_08389564");

    char m_0[0x104];
    CClientList m_clients;
    char m_108[0x0c];
    CListenerRegistry *m_registry;
};

void CSGAudioManagement::RegisterClientInterface(const CHBString &name, const int &source, const int &sink)
{
    CHBTrace t(&traceSGClients);
    t.info(msgRegisterClient, name.c_str(), sourceName(source), sinkName(sink));
    int src = source;
    int snk = sink;
    if (src == -2)
        src = -1;
    if (snk == -2)
        snk = -1;
    CAudioListener *l = 0;
    for (int i = m_clients.m_count - 1; i != -1; i--) {
        l = *m_clients.at(i);
        if (l && name == l->m_name)
            break;
        l = 0;
    }
    if (!l) {
        void *proxy = findClientProxy(name.c_str());
        if (!proxy) {
            t.error(msgRegisterNoProxy, name.c_str());
            return;
        }
        l = new CAudioListener(proxy, name);
        m_clients.append(l);
    }
    int all = src == -1 || snk == -1;
    if (all) {
        t.info(msgClientAdded, name.c_str(), src == -1 ? msgAllSources : sourceName(src),
               snk == -1 ? msgAllSinks : sinkName(snk));
        CConnectionIterator *it = config()->connections();
        while (!it->isDone()) {
            CConnectionConfig *cfg = config();
            int s, k;
            if (!cfg->lookup(it->current(), s, k)) {
                t.error(msgConnectionUnknown, it->current());
            } else if (!validSource(s) || !validSink(k)) {
                t.error(msgConnectionInvalid, it->current(), sourceName(s), sinkName(k));
            } else if ((src == -1 && snk == -1) || (src == -1 && snk == k) || (snk == -1 && src == s)) {
                m_registry->add(l, s, k);
            }
            it->next();
        }
        it->release();
    } else if (!validSource(src) || !validSink(snk)) {
        t.error(msgSourceSinkUnknown, sourceName(src), sinkName(snk));
    } else {
        t.info(msgClientAddedOnly, name.c_str(), sourceName(src), sinkName(snk));
        m_registry->add(l, src, snk);
    }
    if (validSource(src) && validSink(snk)) {
        CHBString s;
        s = msgClientsOf;
        s.append(sourceName(src));
        s.append(msgSlash);
        s.append(sinkName(snk));
        s.append(msgHasClients);
        for (CListenerNode *n = m_registry->find(src, snk); n; n = n->m_next) {
            s.append(msgSpace);
            s.append(n->m_listener->m_name);
        }
        t.info(msgString, s.c_str());
    }
}
