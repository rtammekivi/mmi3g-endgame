/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CHBProcessC1Ev=0x0804c32c _ZN13CHBStubClientC1EjiRK10CHBProcess=0x0806291c _ZN10CHBProcessC1ERKS_=0x0804c38e _ZN7CHBDataD1Ev=0x0805b37e */


struct CHBProcess {
    CHBProcess();
    CHBProcess(const CHBProcess &p);
    char m_0[8];
};

struct CHBStubClient {
    CHBStubClient(unsigned id, int state, const CHBProcess &process);
    unsigned m_id;
    int m_state;
    CHBProcess m_process;
};

static inline CHBStubClient anyClient(const int *ids, int i)
{
    CHBProcess process;
    return CHBStubClient(ids[i], -1, process);
}

static inline CHBStubClient anyClient(unsigned id)
{
    CHBProcess process;
    return CHBStubClient(id, -1, process);
}

struct CHBStubClientList {
    int find(const CHBStubClient &client) __asm__("FUN_08062ca4");
    int insert(const CHBStubClient &client) __asm__("FUN_08063194");
    void remove(const CHBStubClient &client) __asm__("FUN_08063280");
    int m_count;
    char m_4[32];
};

struct CHBData {
    ~CHBData();
    char m_0[8];
};

struct CHBMessage {
};

template <class T> struct CHBField {
    T m_value;
    void set(const T &v) { m_value = v; }
};

struct CNotifyRequest {
    char m_0[20];
    CHBProcess m_sender;
    char m_28[16];
    int m_kind;
    unsigned m_attr;
    CHBProcess sender() const { return m_sender; }
};
struct D0806e7dc {
};

struct M0806e7dc : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_080711d8");
    char m_0[56];
    D0806e7dc m_data;
};

M0806e7dc *create0806e7dc_0(void *x, const CHBStubClient *c) __asm__("FUN_0806e79c");

class S0806e7dc {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_080714a4");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_08071958");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0806e7dc");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0806e7dc::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[3];
        int n = 3;
        attributesOf(msg.m_sender, ids, n);
        for (int i = 0; i < n; i++) {
            if (m_clients.find(anyClient(ids, i)) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(anyClient(msg.m_attr));
    if (kind == 0x102) {
        if (m_clients.find(client) >= 0) {
            m_clients.remove(client);
            if (m_clients.find(any) < 0) {
                unsigned id = msg.m_attr;
                last(id);
            }
        }
    }
    if (kind == 0x101) {
        if (m_clients.find(any) < 0) {
            unsigned id = msg.m_attr;
            first(id);
        }
        m_clients.insert(client);
        M0806e7dc *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0806e7dc_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}
