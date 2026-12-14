/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN10CHBProcessC1Ev=0x08072630 _ZN13CHBStubClientC1EjiRK10CHBProcess=0x080604ec _ZN10CHBProcessC1ERKS_=0x08072692 _ZN7CHBDataD1Ev=0x08084da2 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */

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
    int find(const CHBStubClient &client) __asm__("FUN_08060c28");
    int insert(const CHBStubClient &client) __asm__("FUN_080615b8");
    void remove(const CHBStubClient &client) __asm__("FUN_080616a4");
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

struct V08c892b8_08c88e6c {
    V08c892b8_08c88e6c & operator=(const V08c892b8_08c88e6c &o) __asm__("FUN_08c88e6c");
    char m_0[340];
};

struct V08c892b8_m16 {
    char m_0[16];
};

struct V08c892b8_m40 {
    char m_0[40];
};

struct P08c892b8 {
    int m_0;
    int m_4;
};

struct N08c892b8_a {
    N08c892b8_a &operator=(const N08c892b8_a &o) { m_0 = o.m_0; m_4 = o.m_4; m_8 = o.m_8; m_12 = o.m_12; return *this; }
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};

struct V08c892b8_w21 {
    V08c892b8_w21 &operator=(const V08c892b8_w21 &o)
    {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_16 = o.m_16;
        m_24 = o.m_24;
        m_28 = o.m_28;
        m_36 = o.m_36;
        m_44 = o.m_44;
        m_60 = o.m_60;
        m_64 = o.m_64;
        m_68 = o.m_68;
        m_72 = o.m_72;
        m_76 = o.m_76;
        return *this;
    }
    short m_0;
    int m_4;
    P08c892b8 m_8;
    P08c892b8 m_16;
    int m_24;
    P08c892b8 m_28;
    P08c892b8 m_36;
    N08c892b8_a m_44;
    char m_60;
    int m_64;
    int m_68;
    int m_72;
    P08c892b8 m_76;
};

struct D08c892b8 {
    V08c892b8_08c88e6c m_f1;
    V08c892b8_w21 m_f2;
    V08c892b8_m40 m_f3;
    V08c892b8_m16 m_f4;
    int m_f5;
    void set1(const V08c892b8_08c88e6c &v) { m_f1 = v; }
    void set2(const V08c892b8_w21 &v) { m_f2 = v; }
    void set3(const V08c892b8_m40 &v) { m_f3 = v; }
    void set4(const V08c892b8_m16 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
};

struct M08c892b8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08c892b8 m_data;
};

M08c892b8 *create08c892b8_0(void *x, const CHBStubClient *c) __asm__("FUN_08c87acc");

class S08c892b8 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08c892b8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08c892b8_08c88e6c m_v1;
    V08c892b8_w21 m_v2;
    V08c892b8_m40 m_v3;
    V08c892b8_m16 m_v4;
    int m_v5;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
};

void S08c892b8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[31];
        int n = 31;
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
        M08c892b8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08c892b8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08c892b8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08c892b8_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08c892b8_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08c892b8_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08c892b8_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

