/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znwj=0x08045c60 _ZdlPv=0x08045420 _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <string.h>
#include <stdlib.h>
#include <vector>

extern "C" void *_Znaj(unsigned int n);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) throw() __asm__("FUN_080acae0");
void nv_spy_trace_tcf(void) __asm__("FUN_0816cb40");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf((char *)_Znaj(0x2000)) {}
};

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nv_spy_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_connected[] __asm__("s_082b5b84");
extern const char s_lost[] __asm__("s_082b5ba8");

static inline bool IsFailed(int er)
{
    return er < 0;
}

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvSocket : virtual INvRefCount {
    virtual int Create(int domain, int type, int protocol) = 0;
    virtual int Close() = 0;
    virtual int s6() = 0;
    virtual int Bind(int port, unsigned addr, int n) = 0;
    virtual int s8() = 0;
    virtual int s9() = 0;
    virtual int s10() = 0;
    virtual int Listen(int backlog) = 0;
    virtual int s12() = 0;
    virtual int s13() = 0;
    virtual int s14() = 0;
    virtual int s15() = 0;
    virtual int SetBlocking(int on) = 0;
    virtual int s17() = 0;
    virtual int s18() = 0;
    virtual int s19() = 0;
    virtual int s20() = 0;
    virtual int s21() = 0;
    virtual int s22() = 0;
    virtual int s23() = 0;
    virtual int s24() = 0;
    virtual int s25() = 0;
    virtual int s26() = 0;
    virtual int s27() = 0;
    virtual int s28() = 0;
    virtual int SetNoDelay(int on) = 0;
    virtual int s30() = 0;
    virtual int s31() = 0;
    virtual int s32() = 0;
    virtual int s33() = 0;
    virtual int s34() = 0;
    virtual int s35() = 0;
    virtual int s36() = 0;
    virtual int s37() = 0;
    virtual int s38() = 0;
    virtual int s39() = 0;
    virtual int s40() = 0;
    virtual int s41() = 0;
    virtual int s42() = 0;
    virtual int s43() = 0;
    virtual int s44() = 0;
    virtual int s45() = 0;
    virtual int s46() = 0;
    virtual int s47() = 0;
    virtual int s48() = 0;
    virtual int s49() = 0;
    virtual int s50() = 0;
    virtual int s51() = 0;
    virtual int s52() = 0;
    virtual int s53() = 0;
    virtual int s54() = 0;
    virtual int s55() = 0;
    virtual int s56() = 0;
    virtual INvSocket *Accept(unsigned *addr) = 0;
};

struct CNvThread {
    virtual ~CNvThread();
    int d[15];
};

struct NvSpyRequestListenerPacket {
    enum Type { REMOVE } type;
    int x4;
    int thread;
    NvSpyRequestListenerPacket() : type(REMOVE), x4(0), thread(0) {}
};

template <class T> struct hc_Queue {
    T *buf;
    int d[11];
    int Get(T *v, int timeout);
};

__asm__(".set _ZN8hc_QueueI26NvSpyRequestListenerPacketE3GetEPS0_i, FUN_0816ce80");

struct hc_Mutex {
    int d[2];
};

struct CNvSpyRequestListenerThread : CNvThread {
    hc_Queue<NvSpyRequestListenerPacket> queue;
    int ThreadProc();
    int x112;
    int m_bQuit;
    INvSocket *m_pSocket;
    std::vector<void *> m_clients;
    hc_Mutex m_mutex;
};

struct CNvSpyServerThread : CNvThread {
    CNvSpyServerThread(CNvSpyRequestListenerThread *owner, INvSocket *s, unsigned addr);
    char pad[0x1148 - 64];
};

__asm__(".set _ZN18CNvSpyServerThreadC1EP27CNvSpyRequestListenerThreadP9INvSocketj, FUN_0816a420");



static inline void vec_erase(std::vector<void *> &v, unsigned j)
{
    v.erase(v.begin() + j);
}

__asm__(".global FUN_08169800\n.set FUN_08169800, _ZN27CNvSpyRequestListenerThread10ThreadProcEv");

int CNvSpyRequestListenerThread::ThreadProc()
{
    if (!m_pSocket)
        return 0;
    if (IsFailed(m_pSocket->Create(1, 2, 0)))
        return 0;
    if (IsFailed(m_pSocket->SetNoDelay(1)))
        return 0;
    if (IsFailed(m_pSocket->Bind(0x8110, 0, 2)))
        return 0;
    if (IsFailed(m_pSocket->Listen(5)))
        return 0;
    unsigned addr = 0;
    NvSpyRequestListenerPacket pkt;
    while (!m_bQuit) {
        INvSocket *client = m_pSocket->Accept(&addr);
        while (queue.Get(&pkt, 0)) {
            if (pkt.type == NvSpyRequestListenerPacket::REMOVE) {
                for (unsigned j = 0; j < m_clients.size(); j++) {
                    if ((void *)pkt.thread == m_clients[j]) {
                        vec_erase(m_clients, j);
                        delete (CNvThread *)pkt.thread;
                    }
                }
            }
        }
        if (client) {
            client->SetNoDelay(1);
            client->SetBlocking(1);
            nv_trace_nop(nv_trace_get(), 3, s_connected, addr);
            if (!m_bQuit) {
                void *t = new CNvSpyServerThread(this, client, addr);
                m_clients.push_back(t);
            } else
                client->Release();
        } else {
            nv_trace_print(nv_trace_get(), 3, s_lost);
            m_bQuit = 1;
        }
    }
    for (unsigned i = 0; i < m_clients.size(); i++)
        delete (CNvThread *)m_clients[i];
    m_clients.clear();
    m_pSocket->Close();
    return 0;
}
