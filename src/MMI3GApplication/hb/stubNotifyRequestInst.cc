/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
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

struct V080616dc_08062fb0 {
    V080616dc_08062fb0 & operator=(const V080616dc_08062fb0 &o) __asm__("FUN_08062fb0");
    char m_0[24];
};

struct V080616dc_08063558 {
    V080616dc_08063558 & operator=(const V080616dc_08063558 &o) __asm__("FUN_08063558");
    char m_0[32];
};

struct V080616dc_08063a78 {
    V080616dc_08063a78 & operator=(const V080616dc_08063a78 &o) __asm__("FUN_08063a78");
    char m_0[24];
};

struct V080616dc_08089618 {
    V080616dc_08089618 & operator=(const V080616dc_08089618 &o) __asm__("FUN_08089618");
    char m_0[92];
};

struct V080616dc_080896a0 {
    V080616dc_080896a0 & operator=(const V080616dc_080896a0 &o) __asm__("FUN_080896a0");
    char m_0[16];
};

struct D080616dc {
    V080616dc_08063558 m_f1;
    V080616dc_080896a0 m_f2;
    V080616dc_08089618 m_f3;
    V080616dc_08089618 m_f4;
    V080616dc_08063558 m_f5;
    V080616dc_08063558 m_f6;
    V080616dc_08063a78 m_f7;
    V080616dc_08062fb0 m_f8;
    void set1(const V080616dc_08063558 &v) { m_f1 = v; }
    void set2(const V080616dc_080896a0 &v) { m_f2 = v; }
    void set3(const V080616dc_08089618 &v) { m_f3 = v; }
    void set4(const V080616dc_08089618 &v) { m_f4 = v; }
    void set5(const V080616dc_08063558 &v) { m_f5 = v; }
    void set6(const V080616dc_08063558 &v) { m_f6 = v; }
    void set7(const V080616dc_08063a78 &v) { m_f7 = v; }
    void set8(const V080616dc_08062fb0 &v) { m_f8 = v; }
};

struct M080616dc : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D080616dc m_data;
};

M080616dc *create080616dc_0(void *x, const CHBStubClient *c) __asm__("FUN_08060abc");

class S080616dc {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_080616dc");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V080616dc_08063558 m_v1;
    V080616dc_080896a0 m_v2;
    V080616dc_08089618 m_v3;
    V080616dc_08089618 m_v4;
    V080616dc_08063558 m_v5;
    V080616dc_08063558 m_v6;
    V080616dc_08063a78 m_v7;
    V080616dc_08062fb0 m_v8;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
};

void S080616dc::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[28];
        int n = 28;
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
        M080616dc *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create080616dc_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create080616dc_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create080616dc_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create080616dc_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create080616dc_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create080616dc_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create080616dc_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create080616dc_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create080616dc_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V080ee060_080641d0 {
    V080ee060_080641d0 & operator=(const V080ee060_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V080ee060_080eda8c {
    V080ee060_080eda8c & operator=(const V080ee060_080eda8c &o) __asm__("FUN_080eda8c");
    char m_0[20];
};

struct D080ee060 {
    int m_f1;
    short m_f2;
    char m_pad0[2];
    V080ee060_080641d0 m_f3;
    int m_f4;
    V080ee060_080eda8c m_f5;
    int m_f6;
    int m_f7;
    char m_f8;
    void set1(const int &v) { m_f1 = v; }
    void set2(const short &v) { m_f2 = v; }
    void set3(const V080ee060_080641d0 &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const V080ee060_080eda8c &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const char &v) { m_f8 = v; }
};

struct M080ee060 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D080ee060 m_data;
};

M080ee060 *create080ee060_0(void *x, const CHBStubClient *c) __asm__("FUN_080ed594");

class S080ee060 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_080ee060");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    short m_v2;
    char m_pad1[2];
    V080ee060_080641d0 m_v3;
    int m_v4;
    V080ee060_080eda8c m_v5;
    int m_v6;
    int m_v7;
    char m_v8;
    char m_pad2[3];
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
};

void S080ee060::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[18];
        int n = 18;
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
        M080ee060 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create080ee060_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create080ee060_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create080ee060_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create080ee060_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create080ee060_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create080ee060_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create080ee060_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create080ee060_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create080ee060_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D080efbb8 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M080efbb8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D080efbb8 m_data;
};

M080efbb8 *create080efbb8_0(void *x, const CHBStubClient *c) __asm__("FUN_080ef9a4");

class S080efbb8 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_080efbb8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S080efbb8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[10];
        int n = 10;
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
        M080efbb8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create080efbb8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create080efbb8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V080f2610_080eda8c {
    V080f2610_080eda8c & operator=(const V080f2610_080eda8c &o) __asm__("FUN_080eda8c");
    char m_0[20];
};

struct V080f2610_080f1678 {
    V080f2610_080f1678 & operator=(const V080f2610_080f1678 &o) __asm__("FUN_080f1678");
    char m_0[8];
};

struct D080f2610 {
    char m_f1;
    char m_pad0[3];
    V080f2610_080f1678 m_f2;
    int m_f3;
    V080f2610_080eda8c m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    char m_f9;
    void set1(const char &v) { m_f1 = v; }
    void set2(const V080f2610_080f1678 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V080f2610_080eda8c &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const char &v) { m_f9 = v; }
};

struct M080f2610 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D080f2610 m_data;
};

M080f2610 *create080f2610_0(void *x, const CHBStubClient *c) __asm__("FUN_080f1e54");

class S080f2610 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_080f2610");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    char m_v1;
    char m_pad1[3];
    V080f2610_080f1678 m_v2;
    int m_v3;
    V080f2610_080eda8c m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    char m_v9;
    char m_pad2[3];
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
};

void S080f2610::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[16];
        int n = 16;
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
        M080f2610 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create080f2610_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create080f2610_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create080f2610_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create080f2610_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create080f2610_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create080f2610_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create080f2610_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create080f2610_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create080f2610_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create080f2610_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08101e90_080641d0 {
    V08101e90_080641d0 & operator=(const V08101e90_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V08101e90_0807d6b4 {
    V08101e90_0807d6b4 & operator=(const V08101e90_0807d6b4 &o) __asm__("FUN_0807d6b4");
    char m_0[24];
};

struct V08101e90_08100aec {
    V08101e90_08100aec & operator=(const V08101e90_08100aec &o) __asm__("FUN_08100aec");
    char m_0[380];
};

struct V08101e90_08101824 {
    V08101e90_08101824 & operator=(const V08101e90_08101824 &o) __asm__("FUN_08101824");
    char m_0[64];
};

struct V08101e90_08101e50 {
    V08101e90_08101e50 & operator=(const V08101e90_08101e50 &o) __asm__("FUN_08101e50");
    char m_0[44];
};

struct V08101e90_083353c8 {
    V08101e90_083353c8 & operator=(const V08101e90_083353c8 &o) __asm__("FUN_083353c8");
    char m_0[32];
};

struct V08101e90_0833574c {
    V08101e90_0833574c & operator=(const V08101e90_0833574c &o) __asm__("FUN_0833574c");
    char m_0[16];
};

struct V08101e90_08335c3c {
    V08101e90_08335c3c & operator=(const V08101e90_08335c3c &o) __asm__("FUN_08335c3c");
    char m_0[16];
};

struct V08101e90_083368cc {
    V08101e90_083368cc & operator=(const V08101e90_083368cc &o) __asm__("FUN_083368cc");
    char m_0[64];
};

struct V08101e90_08339140 {
    V08101e90_08339140 & operator=(const V08101e90_08339140 &o) __asm__("FUN_08339140");
    char m_0[28];
};

struct V08101e90_083391e0 {
    V08101e90_083391e0 & operator=(const V08101e90_083391e0 &o) __asm__("FUN_083391e0");
    char m_0[4];
};

struct V08101e90_083392cc {
    V08101e90_083392cc & operator=(const V08101e90_083392cc &o) __asm__("FUN_083392cc");
    char m_0[12];
};

struct V08101e90_08339528 {
    V08101e90_08339528 & operator=(const V08101e90_08339528 &o) __asm__("FUN_08339528");
    char m_0[16];
};

struct V08101e90_08339f92 {
    V08101e90_08339f92 & operator=(const V08101e90_08339f92 &o) __asm__("FUN_08339f92");
    char m_0[36];
};

struct V08101e90_0833a168 {
    V08101e90_0833a168 & operator=(const V08101e90_0833a168 &o) __asm__("FUN_0833a168");
    char m_0[20];
};

struct V08101e90_0833be90 {
    V08101e90_0833be90 & operator=(const V08101e90_0833be90 &o) __asm__("FUN_0833be90");
    char m_0[368];
};

struct V08101e90_0833c806 {
    V08101e90_0833c806 & operator=(const V08101e90_0833c806 &o) __asm__("FUN_0833c806");
    char m_0[28];
};

struct V08101e90_0833c9e0 {
    V08101e90_0833c9e0 & operator=(const V08101e90_0833c9e0 &o) __asm__("FUN_0833c9e0");
    char m_0[20];
};

struct V08101e90_0833e998 {
    V08101e90_0833e998 & operator=(const V08101e90_0833e998 &o) __asm__("FUN_0833e998");
    char m_0[12];
};

struct V08101e90_0833f170 {
    V08101e90_0833f170 & operator=(const V08101e90_0833f170 &o) __asm__("FUN_0833f170");
    char m_0[136];
};

struct V08101e90_08340234 {
    V08101e90_08340234 & operator=(const V08101e90_08340234 &o) __asm__("FUN_08340234");
    char m_0[24];
};

struct V08101e90_08341458 {
    V08101e90_08341458 & operator=(const V08101e90_08341458 &o) __asm__("FUN_08341458");
    char m_0[24];
};

struct V08101e90_0834498c {
    V08101e90_0834498c & operator=(const V08101e90_0834498c &o) __asm__("FUN_0834498c");
    char m_0[32];
};

struct V08101e90_08345608 {
    V08101e90_08345608 & operator=(const V08101e90_08345608 &o) __asm__("FUN_08345608");
    char m_0[16];
};

struct D08101e90 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    V08101e90_0833f170 m_f12;
    V08101e90_0834498c m_f13;
    V08101e90_08101e50 m_f14;
    int m_f15;
    char m_f16;
    char m_pad0[3];
    int m_f17;
    int m_f18;
    int m_f19;
    V08101e90_083353c8 m_f20;
    int m_f21;
    int m_f22;
    V08101e90_080641d0 m_f23;
    char m_f24;
    char m_pad1[3];
    int m_f25;
    V08101e90_08345608 m_f26;
    V08101e90_0833574c m_f27;
    V08101e90_0833a168 m_f28;
    V08101e90_08101824 m_f29;
    V08101e90_0807d6b4 m_f30;
    V08101e90_0807d6b4 m_f31;
    V08101e90_08340234 m_f32;
    V08101e90_08340234 m_f33;
    V08101e90_0807d6b4 m_f34;
    V08101e90_08339140 m_f35;
    int m_f36;
    int m_f37;
    int m_f38;
    V08101e90_08341458 m_f39;
    int m_f40;
    int m_f41;
    V08101e90_080641d0 m_f42;
    V08101e90_0833e998 m_f43;
    int m_f44;
    V08101e90_08339f92 m_f45;
    int m_f46;
    int m_f47;
    int m_f48;
    int m_f49;
    int m_f50;
    V08101e90_08100aec m_f51;
    int m_f52;
    V08101e90_08100aec m_f53;
    V08101e90_08100aec m_f54;
    V08101e90_0833be90 m_f55;
    V08101e90_08100aec m_f56;
    V08101e90_08100aec m_f57;
    V08101e90_08100aec m_f58;
    V08101e90_08100aec m_f59;
    V08101e90_08100aec m_f60;
    V08101e90_0833c9e0 m_f61;
    V08101e90_0833c806 m_f62;
    V08101e90_0834498c m_f63;
    V08101e90_083391e0 m_f64;
    V08101e90_083392cc m_f65;
    V08101e90_08335c3c m_f66;
    V08101e90_08339528 m_f67;
    int m_f68;
    V08101e90_08100aec m_f69;
    V08101e90_083368cc m_f70;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const V08101e90_0833f170 &v) { m_f12 = v; }
    void set13(const V08101e90_0834498c &v) { m_f13 = v; }
    void set14(const V08101e90_08101e50 &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const char &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
    void set19(const int &v) { m_f19 = v; }
    void set20(const V08101e90_083353c8 &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
    void set22(const int &v) { m_f22 = v; }
    void set23(const V08101e90_080641d0 &v) { m_f23 = v; }
    void set24(const char &v) { m_f24 = v; }
    void set25(const int &v) { m_f25 = v; }
    void set26(const V08101e90_08345608 &v) { m_f26 = v; }
    void set27(const V08101e90_0833574c &v) { m_f27 = v; }
    void set28(const V08101e90_0833a168 &v) { m_f28 = v; }
    void set29(const V08101e90_08101824 &v) { m_f29 = v; }
    void set30(const V08101e90_0807d6b4 &v) { m_f30 = v; }
    void set31(const V08101e90_0807d6b4 &v) { m_f31 = v; }
    void set32(const V08101e90_08340234 &v) { m_f32 = v; }
    void set33(const V08101e90_08340234 &v) { m_f33 = v; }
    void set34(const V08101e90_0807d6b4 &v) { m_f34 = v; }
    void set35(const V08101e90_08339140 &v) { m_f35 = v; }
    void set36(const int &v) { m_f36 = v; }
    void set37(const int &v) { m_f37 = v; }
    void set38(const int &v) { m_f38 = v; }
    void set39(const V08101e90_08341458 &v) { m_f39 = v; }
    void set40(const int &v) { m_f40 = v; }
    void set41(const int &v) { m_f41 = v; }
    void set42(const V08101e90_080641d0 &v) { m_f42 = v; }
    void set43(const V08101e90_0833e998 &v) { m_f43 = v; }
    void set44(const int &v) { m_f44 = v; }
    void set45(const V08101e90_08339f92 &v) { m_f45 = v; }
    void set46(const int &v) { m_f46 = v; }
    void set47(const int &v) { m_f47 = v; }
    void set48(const int &v) { m_f48 = v; }
    void set49(const int &v) { m_f49 = v; }
    void set50(const int &v) { m_f50 = v; }
    void set51(const V08101e90_08100aec &v) { m_f51 = v; }
    void set52(const int &v) { m_f52 = v; }
    void set53(const V08101e90_08100aec &v) { m_f53 = v; }
    void set54(const V08101e90_08100aec &v) { m_f54 = v; }
    void set55(const V08101e90_0833be90 &v) { m_f55 = v; }
    void set56(const V08101e90_08100aec &v) { m_f56 = v; }
    void set57(const V08101e90_08100aec &v) { m_f57 = v; }
    void set58(const V08101e90_08100aec &v) { m_f58 = v; }
    void set59(const V08101e90_08100aec &v) { m_f59 = v; }
    void set60(const V08101e90_08100aec &v) { m_f60 = v; }
    void set61(const V08101e90_0833c9e0 &v) { m_f61 = v; }
    void set62(const V08101e90_0833c806 &v) { m_f62 = v; }
    void set63(const V08101e90_0834498c &v) { m_f63 = v; }
    void set64(const V08101e90_083391e0 &v) { m_f64 = v; }
    void set65(const V08101e90_083392cc &v) { m_f65 = v; }
    void set66(const V08101e90_08335c3c &v) { m_f66 = v; }
    void set67(const V08101e90_08339528 &v) { m_f67 = v; }
    void set68(const int &v) { m_f68 = v; }
    void set69(const V08101e90_08100aec &v) { m_f69 = v; }
    void set70(const V08101e90_083368cc &v) { m_f70 = v; }
};

struct M08101e90 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08101e90 m_data;
};

M08101e90 *create08101e90_0(void *x, const CHBStubClient *c) __asm__("FUN_080ff1cc");

class S08101e90 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08101e90");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    V08101e90_0833f170 m_v12;
    V08101e90_0834498c m_v13;
    V08101e90_08101e50 m_v14;
    int m_v15;
    char m_v16;
    char m_pad1[3];
    int m_v17;
    int m_v18;
    int m_v19;
    V08101e90_083353c8 m_v20;
    int m_v21;
    int m_v22;
    V08101e90_080641d0 m_v23;
    char m_v24;
    char m_pad2[3];
    int m_v25;
    V08101e90_08345608 m_v26;
    V08101e90_0833574c m_v27;
    V08101e90_0833a168 m_v28;
    V08101e90_08101824 m_v29;
    V08101e90_0807d6b4 m_v30;
    V08101e90_0807d6b4 m_v31;
    V08101e90_08340234 m_v32;
    V08101e90_08340234 m_v33;
    V08101e90_0807d6b4 m_v34;
    V08101e90_08339140 m_v35;
    int m_v36;
    int m_v37;
    int m_v38;
    V08101e90_08341458 m_v39;
    int m_v40;
    int m_v41;
    V08101e90_080641d0 m_v42;
    V08101e90_0833e998 m_v43;
    int m_v44;
    V08101e90_08339f92 m_v45;
    int m_v46;
    int m_v47;
    int m_v48;
    int m_v49;
    int m_v50;
    V08101e90_08100aec m_v51;
    int m_v52;
    V08101e90_08100aec m_v53;
    V08101e90_08100aec m_v54;
    V08101e90_0833be90 m_v55;
    V08101e90_08100aec m_v56;
    V08101e90_08100aec m_v57;
    V08101e90_08100aec m_v58;
    V08101e90_08100aec m_v59;
    V08101e90_08100aec m_v60;
    V08101e90_0833c9e0 m_v61;
    V08101e90_0833c806 m_v62;
    V08101e90_0834498c m_v63;
    V08101e90_083391e0 m_v64;
    V08101e90_083392cc m_v65;
    V08101e90_08335c3c m_v66;
    V08101e90_08339528 m_v67;
    int m_v68;
    V08101e90_08100aec m_v69;
    V08101e90_083368cc m_v70;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
    int m_s27;
    int m_s28;
    int m_s29;
    int m_s30;
    int m_s31;
    int m_s32;
    int m_s33;
    int m_s34;
    int m_s35;
    int m_s36;
    int m_s37;
    int m_s38;
    int m_s39;
    int m_s40;
    int m_s41;
    int m_s42;
    int m_s43;
    int m_s44;
    int m_s45;
    int m_s46;
    int m_s47;
    int m_s48;
    int m_s49;
    int m_s50;
    int m_s51;
    int m_s52;
    int m_s53;
    int m_s54;
    int m_s55;
    int m_s56;
    int m_s57;
    int m_s58;
    int m_s59;
    int m_s60;
    int m_s61;
    int m_s62;
    int m_s63;
    int m_s64;
    int m_s65;
    int m_s66;
    int m_s67;
    int m_s68;
    int m_s69;
    int m_s70;
};

void S08101e90::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[171];
        int n = 171;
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
        M08101e90 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08101e90_0(this, &client);
            m->set(value());
            break;
        case 0xc0000007:
            if (m_s1 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000009:
            if (m_s2 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000008:
            if (m_s3 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc000000f:
            if (m_s4 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc000003d:
            if (m_s5 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000013:
            if (m_s6 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000044:
            if (m_s7 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000012:
            if (m_s8 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000011:
            if (m_s9 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000006:
            if (m_s10 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000027:
            if (m_s11 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000029:
            if (m_s12 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000028:
            if (m_s13 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000003a:
            if (m_s14 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000001d:
            if (m_s15 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000002a:
            if (m_s16 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000001f:
            if (m_s17 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc000001e:
            if (m_s18 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000041:
            if (m_s19 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000040:
            if (m_s20 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000020:
            if (m_s21 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc000000e:
            if (m_s22 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000001:
            if (m_s23 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc000000d:
            if (m_s24 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000005:
            if (m_s25 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc0000003:
            if (m_s26 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        case 0xc000003f:
            if (m_s27 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set27(m_v27);
            }
            break;
        case 0xc0000025:
            if (m_s28 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set28(m_v28);
            }
            break;
        case 0xc0000014:
            if (m_s29 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set29(m_v29);
            }
            break;
        case 0xc0000024:
            if (m_s30 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set30(m_v30);
            }
            break;
        case 0xc0000045:
            if (m_s31 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set31(m_v31);
            }
            break;
        case 0xc0000004:
            if (m_s32 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set32(m_v32);
            }
            break;
        case 0xc0000039:
            if (m_s33 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set33(m_v33);
            }
            break;
        case 0xc0000031:
            if (m_s34 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set34(m_v34);
            }
            break;
        case 0xc0000030:
            if (m_s35 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set35(m_v35);
            }
            break;
        case 0xc0000038:
            if (m_s36 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set36(m_v36);
            }
            break;
        case 0xc0000000:
            if (m_s37 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set37(m_v37);
            }
            break;
        case 0xc0000037:
            if (m_s38 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set38(m_v38);
            }
            break;
        case 0xc0000026:
            if (m_s39 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set39(m_v39);
            }
            break;
        case 0xc000000c:
            if (m_s40 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set40(m_v40);
            }
            break;
        case 0xc0000043:
            if (m_s41 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set41(m_v41);
            }
            break;
        case 0xc0000002:
            if (m_s42 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set42(m_v42);
            }
            break;
        case 0xc0000010:
            if (m_s43 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set43(m_v43);
            }
            break;
        case 0xc0000022:
            if (m_s44 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set44(m_v44);
            }
            break;
        case 0xc0000023:
            if (m_s45 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set45(m_v45);
            }
            break;
        case 0xc0000021:
            if (m_s46 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set46(m_v46);
            }
            break;
        case 0xc0000018:
            if (m_s47 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set47(m_v47);
            }
            break;
        case 0xc000001b:
            if (m_s48 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set48(m_v48);
            }
            break;
        case 0xc000001c:
            if (m_s49 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set49(m_v49);
            }
            break;
        case 0xc0000019:
            if (m_s50 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set50(m_v50);
            }
            break;
        case 0xc0000016:
            if (m_s51 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set51(m_v51);
            }
            break;
        case 0xc000001a:
            if (m_s52 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set52(m_v52);
            }
            break;
        case 0xc0000015:
            if (m_s53 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set53(m_v53);
            }
            break;
        case 0xc0000017:
            if (m_s54 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set54(m_v54);
            }
            break;
        case 0xc000002c:
            if (m_s55 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set55(m_v55);
            }
            break;
        case 0xc0000036:
            if (m_s56 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set56(m_v56);
            }
            break;
        case 0xc0000042:
            if (m_s57 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set57(m_v57);
            }
            break;
        case 0xc000003c:
            if (m_s58 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set58(m_v58);
            }
            break;
        case 0xc0000034:
            if (m_s59 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set59(m_v59);
            }
            break;
        case 0xc0000035:
            if (m_s60 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set60(m_v60);
            }
            break;
        case 0xc000000a:
            if (m_s61 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set61(m_v61);
            }
            break;
        case 0xc000002b:
            if (m_s62 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set62(m_v62);
            }
            break;
        case 0xc000000b:
            if (m_s63 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set63(m_v63);
            }
            break;
        case 0xc0000033:
            if (m_s64 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set64(m_v64);
            }
            break;
        case 0xc0000032:
            if (m_s65 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set65(m_v65);
            }
            break;
        case 0xc000003e:
            if (m_s66 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set66(m_v66);
            }
            break;
        case 0xc000002e:
            if (m_s67 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set67(m_v67);
            }
            break;
        case 0xc000002f:
            if (m_s68 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set68(m_v68);
            }
            break;
        case 0xc000002d:
            if (m_s69 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set69(m_v69);
            }
            break;
        case 0xc000003b:
            if (m_s70 == 2) {
                m = create08101e90_0(this, &client);
                m->m_data.set70(m_v70);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0810e17c_080641d0 {
    V0810e17c_080641d0 & operator=(const V0810e17c_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V0810e17c_080eda8c {
    V0810e17c_080eda8c & operator=(const V0810e17c_080eda8c &o) __asm__("FUN_080eda8c");
    char m_0[20];
};

struct V0810e17c_0810d90c {
    V0810e17c_0810d90c & operator=(const V0810e17c_0810d90c &o) __asm__("FUN_0810d90c");
    char m_0[28];
};

struct D0810e17c {
    int m_f1;
    V0810e17c_0810d90c m_f2;
    short m_f3;
    char m_pad0[2];
    V0810e17c_080641d0 m_f4;
    int m_f5;
    V0810e17c_080eda8c m_f6;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V0810e17c_0810d90c &v) { m_f2 = v; }
    void set3(const short &v) { m_f3 = v; }
    void set4(const V0810e17c_080641d0 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V0810e17c_080eda8c &v) { m_f6 = v; }
};

struct M0810e17c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0810e17c m_data;
};

M0810e17c *create0810e17c_0(void *x, const CHBStubClient *c) __asm__("FUN_0810d6d0");

class S0810e17c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0810e17c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V0810e17c_0810d90c m_v2;
    short m_v3;
    char m_pad1[2];
    V0810e17c_080641d0 m_v4;
    int m_v5;
    V0810e17c_080eda8c m_v6;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
};

void S0810e17c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[13];
        int n = 13;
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
        M0810e17c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0810e17c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0810e17c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0810e17c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0810e17c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000004:
            if (m_s4 == 2) {
                m = create0810e17c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create0810e17c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0810e17c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0817038c_080641d0 {
    V0817038c_080641d0 & operator=(const V0817038c_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V0817038c_080d6bd4 {
    V0817038c_080d6bd4 & operator=(const V0817038c_080d6bd4 &o) __asm__("FUN_080d6bd4");
    char m_0[16];
};

struct V0817038c_08100aec {
    V0817038c_08100aec & operator=(const V0817038c_08100aec &o) __asm__("FUN_08100aec");
    char m_0[380];
};

struct V0817038c_08101824 {
    V0817038c_08101824 & operator=(const V0817038c_08101824 &o) __asm__("FUN_08101824");
    char m_0[64];
};

struct V0817038c_08140ab4 {
    V0817038c_08140ab4 & operator=(const V0817038c_08140ab4 &o) __asm__("FUN_08140ab4");
    char m_0[88];
};

struct V0817038c_08147918 {
    V0817038c_08147918 & operator=(const V0817038c_08147918 &o) __asm__("FUN_08147918");
    char m_0[8];
};

struct V0817038c_08170154 {
    V0817038c_08170154 & operator=(const V0817038c_08170154 &o) __asm__("FUN_08170154");
    char m_0[24];
};

struct V0817038c_08170308 {
    V0817038c_08170308 & operator=(const V0817038c_08170308 &o) __asm__("FUN_08170308");
    char m_0[84];
};

struct V0817038c_08170348 {
    V0817038c_08170348 & operator=(const V0817038c_08170348 &o) __asm__("FUN_08170348");
    char m_0[548];
};

struct V0817038c_0833574c {
    V0817038c_0833574c & operator=(const V0817038c_0833574c &o) __asm__("FUN_0833574c");
    char m_0[16];
};

struct V0817038c_083391e0 {
    V0817038c_083391e0 & operator=(const V0817038c_083391e0 &o) __asm__("FUN_083391e0");
    char m_0[4];
};

struct V0817038c_083392cc {
    V0817038c_083392cc & operator=(const V0817038c_083392cc &o) __asm__("FUN_083392cc");
    char m_0[12];
};

struct V0817038c_08339cbc {
    V0817038c_08339cbc & operator=(const V0817038c_08339cbc &o) __asm__("FUN_08339cbc");
    char m_0[172];
};

struct V0817038c_0833c806 {
    V0817038c_0833c806 & operator=(const V0817038c_0833c806 &o) __asm__("FUN_0833c806");
    char m_0[28];
};

struct V0817038c_0833c9e0 {
    V0817038c_0833c9e0 & operator=(const V0817038c_0833c9e0 &o) __asm__("FUN_0833c9e0");
    char m_0[20];
};

struct V0817038c_0833e998 {
    V0817038c_0833e998 & operator=(const V0817038c_0833e998 &o) __asm__("FUN_0833e998");
    char m_0[12];
};

struct V0817038c_0833f170 {
    V0817038c_0833f170 & operator=(const V0817038c_0833f170 &o) __asm__("FUN_0833f170");
    char m_0[136];
};

struct V0817038c_08340234 {
    V0817038c_08340234 & operator=(const V0817038c_08340234 &o) __asm__("FUN_08340234");
    char m_0[24];
};

struct V0817038c_08341458 {
    V0817038c_08341458 & operator=(const V0817038c_08341458 &o) __asm__("FUN_08341458");
    char m_0[24];
};

struct V0817038c_0834498c {
    V0817038c_0834498c & operator=(const V0817038c_0834498c &o) __asm__("FUN_0834498c");
    char m_0[32];
};

struct V0817038c_08344ee0 {
    V0817038c_08344ee0 & operator=(const V0817038c_08344ee0 &o) __asm__("FUN_08344ee0");
    char m_0[100];
};

struct V0817038c_08345608 {
    V0817038c_08345608 & operator=(const V0817038c_08345608 &o) __asm__("FUN_08345608");
    char m_0[16];
};

struct D0817038c {
    int m_f1;
    int m_f2;
    int m_f3;
    V0817038c_08170154 m_f4;
    V0817038c_08170154 m_f5;
    V0817038c_0833e998 m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    char m_f13;
    char m_pad0[3];
    V0817038c_080d6bd4 m_f14;
    V0817038c_0834498c m_f15;
    int m_f16;
    int m_f17;
    int m_f18;
    int m_f19;
    int m_f20;
    int m_f21;
    int m_f22;
    V0817038c_080641d0 m_f23;
    int m_f24;
    V0817038c_08147918 m_f25;
    int m_f26;
    int m_f27;
    int m_f28;
    int m_f29;
    int m_f30;
    int m_f31;
    int m_f32;
    V0817038c_080641d0 m_f33;
    V0817038c_08140ab4 m_f34;
    int m_f35;
    int m_f36;
    int m_f37;
    int m_f38;
    V0817038c_0833f170 m_f39;
    V0817038c_080641d0 m_f40;
    V0817038c_0834498c m_f41;
    int m_f42;
    V0817038c_0834498c m_f43;
    int m_f44;
    int m_f45;
    int m_f46;
    int m_f47;
    int m_f48;
    int m_f49;
    V0817038c_08344ee0 m_f50;
    int m_f51;
    int m_f52;
    V0817038c_080641d0 m_f53;
    V0817038c_08140ab4 m_f54;
    int m_f55;
    V0817038c_0833f170 m_f56;
    V0817038c_080641d0 m_f57;
    V0817038c_08341458 m_f58;
    V0817038c_08100aec m_f59;
    int m_f60;
    int m_f61;
    V0817038c_0833574c m_f62;
    V0817038c_08101824 m_f63;
    V0817038c_08100aec m_f64;
    V0817038c_08170308 m_f65;
    V0817038c_08100aec m_f66;
    int m_f67;
    char m_f68;
    char m_pad1[3];
    int m_f69;
    int m_f70;
    int m_f71;
    V0817038c_08345608 m_f72;
    V0817038c_08340234 m_f73;
    V0817038c_08340234 m_f74;
    int m_f75;
    V0817038c_08100aec m_f76;
    V0817038c_0833f170 m_f77;
    V0817038c_08100aec m_f78;
    V0817038c_08341458 m_f79;
    V0817038c_080641d0 m_f80;
    V0817038c_0833e998 m_f81;
    V0817038c_083391e0 m_f82;
    V0817038c_083392cc m_f83;
    int m_f84;
    V0817038c_08344ee0 m_f85;
    V0817038c_0833e998 m_f86;
    int m_f87;
    int m_f88;
    int m_f89;
    V0817038c_08170348 m_f90;
    V0817038c_0833c9e0 m_f91;
    V0817038c_0833c806 m_f92;
    V0817038c_0834498c m_f93;
    V0817038c_08339cbc m_f94;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V0817038c_08170154 &v) { m_f4 = v; }
    void set5(const V0817038c_08170154 &v) { m_f5 = v; }
    void set6(const V0817038c_0833e998 &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const char &v) { m_f13 = v; }
    void set14(const V0817038c_080d6bd4 &v) { m_f14 = v; }
    void set15(const V0817038c_0834498c &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
    void set19(const int &v) { m_f19 = v; }
    void set20(const int &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
    void set22(const int &v) { m_f22 = v; }
    void set23(const V0817038c_080641d0 &v) { m_f23 = v; }
    void set24(const int &v) { m_f24 = v; }
    void set25(const V0817038c_08147918 &v) { m_f25 = v; }
    void set26(const int &v) { m_f26 = v; }
    void set27(const int &v) { m_f27 = v; }
    void set28(const int &v) { m_f28 = v; }
    void set29(const int &v) { m_f29 = v; }
    void set30(const int &v) { m_f30 = v; }
    void set31(const int &v) { m_f31 = v; }
    void set32(const int &v) { m_f32 = v; }
    void set33(const V0817038c_080641d0 &v) { m_f33 = v; }
    void set34(const V0817038c_08140ab4 &v) { m_f34 = v; }
    void set35(const int &v) { m_f35 = v; }
    void set36(const int &v) { m_f36 = v; }
    void set37(const int &v) { m_f37 = v; }
    void set38(const int &v) { m_f38 = v; }
    void set39(const V0817038c_0833f170 &v) { m_f39 = v; }
    void set40(const V0817038c_080641d0 &v) { m_f40 = v; }
    void set41(const V0817038c_0834498c &v) { m_f41 = v; }
    void set42(const int &v) { m_f42 = v; }
    void set43(const V0817038c_0834498c &v) { m_f43 = v; }
    void set44(const int &v) { m_f44 = v; }
    void set45(const int &v) { m_f45 = v; }
    void set46(const int &v) { m_f46 = v; }
    void set47(const int &v) { m_f47 = v; }
    void set48(const int &v) { m_f48 = v; }
    void set49(const int &v) { m_f49 = v; }
    void set50(const V0817038c_08344ee0 &v) { m_f50 = v; }
    void set51(const int &v) { m_f51 = v; }
    void set52(const int &v) { m_f52 = v; }
    void set53(const V0817038c_080641d0 &v) { m_f53 = v; }
    void set54(const V0817038c_08140ab4 &v) { m_f54 = v; }
    void set55(const int &v) { m_f55 = v; }
    void set56(const V0817038c_0833f170 &v) { m_f56 = v; }
    void set57(const V0817038c_080641d0 &v) { m_f57 = v; }
    void set58(const V0817038c_08341458 &v) { m_f58 = v; }
    void set59(const V0817038c_08100aec &v) { m_f59 = v; }
    void set60(const int &v) { m_f60 = v; }
    void set61(const int &v) { m_f61 = v; }
    void set62(const V0817038c_0833574c &v) { m_f62 = v; }
    void set63(const V0817038c_08101824 &v) { m_f63 = v; }
    void set64(const V0817038c_08100aec &v) { m_f64 = v; }
    void set65(const V0817038c_08170308 &v) { m_f65 = v; }
    void set66(const V0817038c_08100aec &v) { m_f66 = v; }
    void set67(const int &v) { m_f67 = v; }
    void set68(const char &v) { m_f68 = v; }
    void set69(const int &v) { m_f69 = v; }
    void set70(const int &v) { m_f70 = v; }
    void set71(const int &v) { m_f71 = v; }
    void set72(const V0817038c_08345608 &v) { m_f72 = v; }
    void set73(const V0817038c_08340234 &v) { m_f73 = v; }
    void set74(const V0817038c_08340234 &v) { m_f74 = v; }
    void set75(const int &v) { m_f75 = v; }
    void set76(const V0817038c_08100aec &v) { m_f76 = v; }
    void set77(const V0817038c_0833f170 &v) { m_f77 = v; }
    void set78(const V0817038c_08100aec &v) { m_f78 = v; }
    void set79(const V0817038c_08341458 &v) { m_f79 = v; }
    void set80(const V0817038c_080641d0 &v) { m_f80 = v; }
    void set81(const V0817038c_0833e998 &v) { m_f81 = v; }
    void set82(const V0817038c_083391e0 &v) { m_f82 = v; }
    void set83(const V0817038c_083392cc &v) { m_f83 = v; }
    void set84(const int &v) { m_f84 = v; }
    void set85(const V0817038c_08344ee0 &v) { m_f85 = v; }
    void set86(const V0817038c_0833e998 &v) { m_f86 = v; }
    void set87(const int &v) { m_f87 = v; }
    void set88(const int &v) { m_f88 = v; }
    void set89(const int &v) { m_f89 = v; }
    void set90(const V0817038c_08170348 &v) { m_f90 = v; }
    void set91(const V0817038c_0833c9e0 &v) { m_f91 = v; }
    void set92(const V0817038c_0833c806 &v) { m_f92 = v; }
    void set93(const V0817038c_0834498c &v) { m_f93 = v; }
    void set94(const V0817038c_08339cbc &v) { m_f94 = v; }
};

struct M0817038c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0817038c m_data;
};

M0817038c *create0817038c_0(void *x, const CHBStubClient *c) __asm__("FUN_0816d808");

class S0817038c {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0817038c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    V0817038c_08170154 m_v4;
    V0817038c_08170154 m_v5;
    V0817038c_0833e998 m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    char m_v13;
    char m_pad1[3];
    V0817038c_080d6bd4 m_v14;
    V0817038c_0834498c m_v15;
    int m_v16;
    int m_v17;
    int m_v18;
    int m_v19;
    int m_v20;
    int m_v21;
    int m_v22;
    V0817038c_080641d0 m_v23;
    int m_v24;
    V0817038c_08147918 m_v25;
    int m_v26;
    int m_v27;
    int m_v28;
    int m_v29;
    int m_v30;
    int m_v31;
    int m_v32;
    V0817038c_080641d0 m_v33;
    V0817038c_08140ab4 m_v34;
    int m_v35;
    int m_v36;
    int m_v37;
    int m_v38;
    V0817038c_0833f170 m_v39;
    V0817038c_080641d0 m_v40;
    V0817038c_0834498c m_v41;
    int m_v42;
    V0817038c_0834498c m_v43;
    int m_v44;
    int m_v45;
    int m_v46;
    int m_v47;
    int m_v48;
    int m_v49;
    V0817038c_08344ee0 m_v50;
    int m_v51;
    int m_v52;
    V0817038c_080641d0 m_v53;
    V0817038c_08140ab4 m_v54;
    int m_v55;
    V0817038c_0833f170 m_v56;
    V0817038c_080641d0 m_v57;
    V0817038c_08341458 m_v58;
    V0817038c_08100aec m_v59;
    int m_v60;
    int m_v61;
    V0817038c_0833574c m_v62;
    V0817038c_08101824 m_v63;
    V0817038c_08100aec m_v64;
    V0817038c_08170308 m_v65;
    V0817038c_08100aec m_v66;
    int m_v67;
    char m_v68;
    char m_pad2[3];
    int m_v69;
    int m_v70;
    int m_v71;
    V0817038c_08345608 m_v72;
    V0817038c_08340234 m_v73;
    V0817038c_08340234 m_v74;
    int m_v75;
    V0817038c_08100aec m_v76;
    V0817038c_0833f170 m_v77;
    V0817038c_08100aec m_v78;
    V0817038c_08341458 m_v79;
    V0817038c_080641d0 m_v80;
    V0817038c_0833e998 m_v81;
    V0817038c_083391e0 m_v82;
    V0817038c_083392cc m_v83;
    int m_v84;
    V0817038c_08344ee0 m_v85;
    V0817038c_0833e998 m_v86;
    int m_v87;
    int m_v88;
    int m_v89;
    V0817038c_08170348 m_v90;
    V0817038c_0833c9e0 m_v91;
    V0817038c_0833c806 m_v92;
    V0817038c_0834498c m_v93;
    V0817038c_08339cbc m_v94;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
    int m_s27;
    int m_s28;
    int m_s29;
    int m_s30;
    int m_s31;
    int m_s32;
    int m_s33;
    int m_s34;
    int m_s35;
    int m_s36;
    int m_s37;
    int m_s38;
    int m_s39;
    int m_s40;
    int m_s41;
    int m_s42;
    int m_s43;
    int m_s44;
    int m_s45;
    int m_s46;
    int m_s47;
    int m_s48;
    int m_s49;
    int m_s50;
    int m_s51;
    int m_s52;
    int m_s53;
    int m_s54;
    int m_s55;
    int m_s56;
    int m_s57;
    int m_s58;
    int m_s59;
    int m_s60;
    int m_s61;
    int m_s62;
    int m_s63;
    int m_s64;
    int m_s65;
    int m_s66;
    int m_s67;
    int m_s68;
    int m_s69;
    int m_s70;
    int m_s71;
    int m_s72;
    int m_s73;
    int m_s74;
    int m_s75;
    int m_s76;
    int m_s77;
    int m_s78;
    int m_s79;
    int m_s80;
    int m_s81;
    int m_s82;
    int m_s83;
    int m_s84;
    int m_s85;
    int m_s86;
    int m_s87;
    int m_s88;
    int m_s89;
    int m_s90;
    int m_s91;
    int m_s92;
    int m_s93;
    int m_s94;
};

void S0817038c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[194];
        int n = 194;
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
        M0817038c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0817038c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000023:
            if (m_s1 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000024:
            if (m_s2 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000022:
            if (m_s3 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc000002e:
            if (m_s4 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000007:
            if (m_s5 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000008:
            if (m_s6 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc000001f:
            if (m_s7 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000000:
            if (m_s8 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc000002b:
            if (m_s9 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc000002d:
            if (m_s10 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000002c:
            if (m_s11 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000002a:
            if (m_s12 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000046:
            if (m_s13 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000013:
            if (m_s14 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc0000010:
            if (m_s15 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc0000018:
            if (m_s16 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000019:
            if (m_s17 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000050:
            if (m_s18 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000051:
            if (m_s19 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000012:
            if (m_s20 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000021:
            if (m_s21 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000020:
            if (m_s22 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000017:
            if (m_s23 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000016:
            if (m_s24 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000052:
            if (m_s25 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc0000014:
            if (m_s26 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        case 0xc000001b:
            if (m_s27 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set27(m_v27);
            }
            break;
        case 0xc000001e:
            if (m_s28 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set28(m_v28);
            }
            break;
        case 0xc0000026:
            if (m_s29 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set29(m_v29);
            }
            break;
        case 0xc0000027:
            if (m_s30 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set30(m_v30);
            }
            break;
        case 0xc0000025:
            if (m_s31 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set31(m_v31);
            }
            break;
        case 0xc0000028:
            if (m_s32 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set32(m_v32);
            }
            break;
        case 0xc0000011:
            if (m_s33 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set33(m_v33);
            }
            break;
        case 0xc0000015:
            if (m_s34 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set34(m_v34);
            }
            break;
        case 0xc000001a:
            if (m_s35 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set35(m_v35);
            }
            break;
        case 0xc0000044:
            if (m_s36 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set36(m_v36);
            }
            break;
        case 0xc0000043:
            if (m_s37 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set37(m_v37);
            }
            break;
        case 0xc0000042:
            if (m_s38 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set38(m_v38);
            }
            break;
        case 0xc0000047:
            if (m_s39 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set39(m_v39);
            }
            break;
        case 0xc0000031:
            if (m_s40 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set40(m_v40);
            }
            break;
        case 0xc0000033:
            if (m_s41 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set41(m_v41);
            }
            break;
        case 0xc000003c:
            if (m_s42 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set42(m_v42);
            }
            break;
        case 0xc000003d:
            if (m_s43 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set43(m_v43);
            }
            break;
        case 0xc000002f:
            if (m_s44 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set44(m_v44);
            }
            break;
        case 0xc0000032:
            if (m_s45 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set45(m_v45);
            }
            break;
        case 0xc0000035:
            if (m_s46 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set46(m_v46);
            }
            break;
        case 0xc000003b:
            if (m_s47 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set47(m_v47);
            }
            break;
        case 0xc0000030:
            if (m_s48 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set48(m_v48);
            }
            break;
        case 0xc0000034:
            if (m_s49 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set49(m_v49);
            }
            break;
        case 0xc0000045:
            if (m_s50 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set50(m_v50);
            }
            break;
        case 0xc000003a:
            if (m_s51 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set51(m_v51);
            }
            break;
        case 0xc0000039:
            if (m_s52 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set52(m_v52);
            }
            break;
        case 0xc0000036:
            if (m_s53 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set53(m_v53);
            }
            break;
        case 0xc0000038:
            if (m_s54 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set54(m_v54);
            }
            break;
        case 0xc0000037:
            if (m_s55 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set55(m_v55);
            }
            break;
        case 0xc0000009:
            if (m_s56 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set56(m_v56);
            }
            break;
        case 0xc0000004:
            if (m_s57 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set57(m_v57);
            }
            break;
        case 0xc0000049:
            if (m_s58 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set58(m_v58);
            }
            break;
        case 0xc000005c:
            if (m_s59 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set59(m_v59);
            }
            break;
        case 0xc0000001:
            if (m_s60 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set60(m_v60);
            }
            break;
        case 0xc0000002:
            if (m_s61 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set61(m_v61);
            }
            break;
        case 0xc0000056:
            if (m_s62 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set62(m_v62);
            }
            break;
        case 0xc000000c:
            if (m_s63 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set63(m_v63);
            }
            break;
        case 0xc000005b:
            if (m_s64 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set64(m_v64);
            }
            break;
        case 0xc0000048:
            if (m_s65 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set65(m_v65);
            }
            break;
        case 0xc000005d:
            if (m_s66 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set66(m_v66);
            }
            break;
        case 0xc000000b:
            if (m_s67 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set67(m_v67);
            }
            break;
        case 0xc000000a:
            if (m_s68 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set68(m_v68);
            }
            break;
        case 0xc000000f:
            if (m_s69 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set69(m_v69);
            }
            break;
        case 0xc000000e:
            if (m_s70 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set70(m_v70);
            }
            break;
        case 0xc0000058:
            if (m_s71 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set71(m_v71);
            }
            break;
        case 0xc0000005:
            if (m_s72 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set72(m_v72);
            }
            break;
        case 0xc0000006:
            if (m_s73 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set73(m_v73);
            }
            break;
        case 0xc000004b:
            if (m_s74 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set74(m_v74);
            }
            break;
        case 0xc0000041:
            if (m_s75 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set75(m_v75);
            }
            break;
        case 0xc0000057:
            if (m_s76 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set76(m_v76);
            }
            break;
        case 0xc0000040:
            if (m_s77 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set77(m_v77);
            }
            break;
        case 0xc000005a:
            if (m_s78 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set78(m_v78);
            }
            break;
        case 0xc000004a:
            if (m_s79 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set79(m_v79);
            }
            break;
        case 0xc0000003:
            if (m_s80 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set80(m_v80);
            }
            break;
        case 0xc000000d:
            if (m_s81 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set81(m_v81);
            }
            break;
        case 0xc0000054:
            if (m_s82 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set82(m_v82);
            }
            break;
        case 0xc0000055:
            if (m_s83 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set83(m_v83);
            }
            break;
        case 0xc0000053:
            if (m_s84 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set84(m_v84);
            }
            break;
        case 0xc000003e:
            if (m_s85 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set85(m_v85);
            }
            break;
        case 0xc000003f:
            if (m_s86 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set86(m_v86);
            }
            break;
        case 0xc000004f:
            if (m_s87 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set87(m_v87);
            }
            break;
        case 0xc000004d:
            if (m_s88 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set88(m_v88);
            }
            break;
        case 0xc000004c:
            if (m_s89 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set89(m_v89);
            }
            break;
        case 0xc000004e:
            if (m_s90 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set90(m_v90);
            }
            break;
        case 0xc000001c:
            if (m_s91 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set91(m_v91);
            }
            break;
        case 0xc0000059:
            if (m_s92 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set92(m_v92);
            }
            break;
        case 0xc000001d:
            if (m_s93 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set93(m_v93);
            }
            break;
        case 0xc0000029:
            if (m_s94 == 2) {
                m = create0817038c_0(this, &client);
                m->m_data.set94(m_v94);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0817d808_0817d378 {
    V0817d808_0817d378 & operator=(const V0817d808_0817d378 &o) __asm__("FUN_0817d378");
    char m_0[60];
};

struct D0817d808 {
    int m_f1;
    int m_f2;
    int m_f3;
    V0817d808_0817d378 m_f4;
    int m_f5;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V0817d808_0817d378 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
};

struct M0817d808 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0817d808 m_data;
};

M0817d808 *create0817d808_0(void *x, const CHBStubClient *c) __asm__("FUN_0817ca7c");

class S0817d808 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0817d808");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    V0817d808_0817d378 m_v4;
    int m_v5;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
};

void S0817d808::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[34];
        int n = 34;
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
        M0817d808 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0817d808_0(this, &client);
            m->set(value());
            break;
        case 0xc0000002:
            if (m_s1 == 2) {
                m = create0817d808_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000004:
            if (m_s2 == 2) {
                m = create0817d808_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000003:
            if (m_s3 == 2) {
                m = create0817d808_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000000:
            if (m_s4 == 2) {
                m = create0817d808_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000001:
            if (m_s5 == 2) {
                m = create0817d808_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0817fd0c_08164038 {
    V0817fd0c_08164038 & operator=(const V0817fd0c_08164038 &o) __asm__("FUN_08164038");
    char m_0[92];
};

struct V0817fd0c_08d66e9c {
    V0817fd0c_08d66e9c & operator=(const V0817fd0c_08d66e9c &o) __asm__("FUN_08d66e9c");
    char m_0[736];
};

struct D0817fd0c {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    V0817fd0c_08d66e9c m_f6;
    int m_f7;
    V0817fd0c_08164038 m_f8;
    int m_f9;
    int m_f10;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V0817fd0c_08d66e9c &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const V0817fd0c_08164038 &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
};

struct M0817fd0c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0817fd0c m_data;
};

M0817fd0c *create0817fd0c_0(void *x, const CHBStubClient *c) __asm__("FUN_0817f3fc");

class S0817fd0c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0817fd0c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    V0817fd0c_08d66e9c m_v6;
    int m_v7;
    V0817fd0c_08164038 m_v8;
    int m_v9;
    int m_v10;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
};

void S0817fd0c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[27];
        int n = 27;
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
        M0817fd0c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0817fd0c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000006:
            if (m_s1 == 2) {
                m = create0817fd0c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000007:
            if (m_s2 == 2) {
                m = create0817fd0c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000004:
            if (m_s3 == 2) {
                m = create0817fd0c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000008:
            if (m_s4 == 2) {
                m = create0817fd0c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create0817fd0c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000000:
            if (m_s6 == 2) {
                m = create0817fd0c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000009:
            if (m_s7 == 2) {
                m = create0817fd0c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000001:
            if (m_s8 == 2) {
                m = create0817fd0c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000005:
            if (m_s9 == 2) {
                m = create0817fd0c_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000002:
            if (m_s10 == 2) {
                m = create0817fd0c_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V081b2e30_0807d6b4 {
    V081b2e30_0807d6b4 & operator=(const V081b2e30_0807d6b4 &o) __asm__("FUN_0807d6b4");
    char m_0[24];
};

struct V081b2e30_081b29ec {
    V081b2e30_081b29ec & operator=(const V081b2e30_081b29ec &o) __asm__("FUN_081b29ec");
    char m_0[40];
};

struct V081b2e30_081b2aec {
    V081b2e30_081b2aec & operator=(const V081b2e30_081b2aec &o) __asm__("FUN_081b2aec");
    char m_0[60];
};

struct D081b2e30 {
    int m_f1;
    V081b2e30_081b29ec m_f2;
    V081b2e30_081b2aec m_f3;
    V081b2e30_0807d6b4 m_f4;
    int m_f5;
    short m_f6;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V081b2e30_081b29ec &v) { m_f2 = v; }
    void set3(const V081b2e30_081b2aec &v) { m_f3 = v; }
    void set4(const V081b2e30_0807d6b4 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const short &v) { m_f6 = v; }
};

struct M081b2e30 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D081b2e30 m_data;
};

M081b2e30 *create081b2e30_0(void *x, const CHBStubClient *c) __asm__("FUN_081b2730");

class S081b2e30 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_081b2e30");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V081b2e30_081b29ec m_v2;
    V081b2e30_081b2aec m_v3;
    V081b2e30_0807d6b4 m_v4;
    int m_v5;
    short m_v6;
    char m_pad1[2];
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
};

void S081b2e30::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[13];
        int n = 13;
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
        M081b2e30 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create081b2e30_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create081b2e30_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create081b2e30_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create081b2e30_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create081b2e30_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create081b2e30_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create081b2e30_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0832d9bc_0832cfd4 {
    V0832d9bc_0832cfd4 & operator=(const V0832d9bc_0832cfd4 &o) __asm__("FUN_0832cfd4");
    char m_0[8];
};

struct D0832d9bc {
    V0832d9bc_0832cfd4 m_f1;
    void set1(const V0832d9bc_0832cfd4 &v) { m_f1 = v; }
};

struct M0832d9bc : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0832d9bc m_data;
};

M0832d9bc *create0832d9bc_0(void *x, const CHBStubClient *c) __asm__("FUN_0832d58c");

class S0832d9bc {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0832d9bc");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0832d9bc_0832cfd4 m_v1;
    int m_s1;
};

void S0832d9bc::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[27];
        int n = 27;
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
        M0832d9bc *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0832d9bc_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0832d9bc_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0832f2f0 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M0832f2f0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0832f2f0 m_data;
};

M0832f2f0 *create0832f2f0_0(void *x, const CHBStubClient *c) __asm__("FUN_0832ec04");

class S0832f2f0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0832f2f0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S0832f2f0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[28];
        int n = 28;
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
        M0832f2f0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0832f2f0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0832f2f0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0833099c_08330018 {
    V0833099c_08330018 & operator=(const V0833099c_08330018 &o) __asm__("FUN_08330018");
    char m_0[8];
};

struct D0833099c {
    V0833099c_08330018 m_f1;
    void set1(const V0833099c_08330018 &v) { m_f1 = v; }
};

struct M0833099c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0833099c m_data;
};

M0833099c *create0833099c_0(void *x, const CHBStubClient *c) __asm__("FUN_08330534");

class S0833099c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0833099c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0833099c_08330018 m_v1;
    int m_s1;
};

void S0833099c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[20];
        int n = 20;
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
        M0833099c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0833099c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0833099c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0839024c_0838e8b2 {
    V0839024c_0838e8b2 & operator=(const V0839024c_0838e8b2 &o) __asm__("FUN_0838e8b2");
    char m_0[12];
};

struct V0839024c_0838e902 {
    V0839024c_0838e902 & operator=(const V0839024c_0838e902 &o) __asm__("FUN_0838e902");
    char m_0[12];
};

struct V0839024c_0838e952 {
    V0839024c_0838e952 & operator=(const V0839024c_0838e952 &o) __asm__("FUN_0838e952");
    char m_0[12];
};

struct V0839024c_0838e9a2 {
    V0839024c_0838e9a2 & operator=(const V0839024c_0838e9a2 &o) __asm__("FUN_0838e9a2");
    char m_0[12];
};

struct V0839024c_0838e9f2 {
    V0839024c_0838e9f2 & operator=(const V0839024c_0838e9f2 &o) __asm__("FUN_0838e9f2");
    char m_0[12];
};

struct V0839024c_0838ea42 {
    V0839024c_0838ea42 & operator=(const V0839024c_0838ea42 &o) __asm__("FUN_0838ea42");
    char m_0[12];
};

struct V0839024c_0838ea88 {
    V0839024c_0838ea88 & operator=(const V0839024c_0838ea88 &o) __asm__("FUN_0838ea88");
    char m_0[12];
};

struct V0839024c_0838f674 {
    V0839024c_0838f674 & operator=(const V0839024c_0838f674 &o) __asm__("FUN_0838f674");
    char m_0[28];
};

struct D0839024c {
    int m_f1;
    V0839024c_0838ea88 m_f2;
    V0839024c_0838e8b2 m_f3;
    V0839024c_0838e902 m_f4;
    V0839024c_0838e952 m_f5;
    V0839024c_0838e9a2 m_f6;
    V0839024c_0838e9f2 m_f7;
    V0839024c_0838ea42 m_f8;
    V0839024c_0838f674 m_f9;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V0839024c_0838ea88 &v) { m_f2 = v; }
    void set3(const V0839024c_0838e8b2 &v) { m_f3 = v; }
    void set4(const V0839024c_0838e902 &v) { m_f4 = v; }
    void set5(const V0839024c_0838e952 &v) { m_f5 = v; }
    void set6(const V0839024c_0838e9a2 &v) { m_f6 = v; }
    void set7(const V0839024c_0838e9f2 &v) { m_f7 = v; }
    void set8(const V0839024c_0838ea42 &v) { m_f8 = v; }
    void set9(const V0839024c_0838f674 &v) { m_f9 = v; }
};

struct M0839024c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0839024c m_data;
};

M0839024c *create0839024c_0(void *x, const CHBStubClient *c) __asm__("FUN_0838f338");

class S0839024c {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0839024c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V0839024c_0838ea88 m_v2;
    V0839024c_0838e8b2 m_v3;
    V0839024c_0838e902 m_v4;
    V0839024c_0838e952 m_v5;
    V0839024c_0838e9a2 m_v6;
    V0839024c_0838e9f2 m_v7;
    V0839024c_0838ea42 m_v8;
    V0839024c_0838f674 m_v9;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
};

void S0839024c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[51];
        int n = 51;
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
        M0839024c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0839024c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000005:
            if (m_s1 == 2) {
                m = create0839024c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000007:
            if (m_s2 == 2) {
                m = create0839024c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000000:
            if (m_s3 == 2) {
                m = create0839024c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000001:
            if (m_s4 == 2) {
                m = create0839024c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000002:
            if (m_s5 == 2) {
                m = create0839024c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000003:
            if (m_s6 == 2) {
                m = create0839024c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000004:
            if (m_s7 == 2) {
                m = create0839024c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000006:
            if (m_s8 == 2) {
                m = create0839024c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create0839024c_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08394b24_08392b3a {
    V08394b24_08392b3a & operator=(const V08394b24_08392b3a &o) __asm__("FUN_08392b3a");
    char m_0[4];
};

struct V08394b24_08392b7c {
    V08394b24_08392b7c & operator=(const V08394b24_08392b7c &o) __asm__("FUN_08392b7c");
    char m_0[16];
};

struct V08394b24_08392bce {
    V08394b24_08392bce & operator=(const V08394b24_08392bce &o) __asm__("FUN_08392bce");
    char m_0[12];
};

struct V08394b24_08392c1a {
    V08394b24_08392c1a & operator=(const V08394b24_08392c1a &o) __asm__("FUN_08392c1a");
    char m_0[12];
};

struct V08394b24_08392c5e {
    V08394b24_08392c5e & operator=(const V08394b24_08392c5e &o) __asm__("FUN_08392c5e");
    char m_0[12];
};

struct V08394b24_08392c9e {
    V08394b24_08392c9e & operator=(const V08394b24_08392c9e &o) __asm__("FUN_08392c9e");
    char m_0[4];
};

struct V08394b24_08392cda {
    V08394b24_08392cda & operator=(const V08394b24_08392cda &o) __asm__("FUN_08392cda");
    char m_0[4];
};

struct V08394b24_08392d30 {
    V08394b24_08392d30 & operator=(const V08394b24_08392d30 &o) __asm__("FUN_08392d30");
    char m_0[48];
};

struct D08394b24 {
    V08394b24_08392b7c m_f1;
    V08394b24_08392b3a m_f2;
    V08394b24_08392c9e m_f3;
    V08394b24_08392cda m_f4;
    V08394b24_08392cda m_f5;
    V08394b24_08392cda m_f6;
    V08394b24_08392cda m_f7;
    V08394b24_08392cda m_f8;
    V08394b24_08392cda m_f9;
    V08394b24_08392cda m_f10;
    V08394b24_08392cda m_f11;
    V08394b24_08392cda m_f12;
    V08394b24_08392d30 m_f13;
    int m_f14;
    V08394b24_08392bce m_f15;
    V08394b24_08392c1a m_f16;
    V08394b24_08392c5e m_f17;
    V08394b24_08392bce m_f18;
    V08394b24_08392c1a m_f19;
    V08394b24_08392bce m_f20;
    V08394b24_08392bce m_f21;
    V08394b24_08392c1a m_f22;
    void set1(const V08394b24_08392b7c &v) { m_f1 = v; }
    void set2(const V08394b24_08392b3a &v) { m_f2 = v; }
    void set3(const V08394b24_08392c9e &v) { m_f3 = v; }
    void set4(const V08394b24_08392cda &v) { m_f4 = v; }
    void set5(const V08394b24_08392cda &v) { m_f5 = v; }
    void set6(const V08394b24_08392cda &v) { m_f6 = v; }
    void set7(const V08394b24_08392cda &v) { m_f7 = v; }
    void set8(const V08394b24_08392cda &v) { m_f8 = v; }
    void set9(const V08394b24_08392cda &v) { m_f9 = v; }
    void set10(const V08394b24_08392cda &v) { m_f10 = v; }
    void set11(const V08394b24_08392cda &v) { m_f11 = v; }
    void set12(const V08394b24_08392cda &v) { m_f12 = v; }
    void set13(const V08394b24_08392d30 &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const V08394b24_08392bce &v) { m_f15 = v; }
    void set16(const V08394b24_08392c1a &v) { m_f16 = v; }
    void set17(const V08394b24_08392c5e &v) { m_f17 = v; }
    void set18(const V08394b24_08392bce &v) { m_f18 = v; }
    void set19(const V08394b24_08392c1a &v) { m_f19 = v; }
    void set20(const V08394b24_08392bce &v) { m_f20 = v; }
    void set21(const V08394b24_08392bce &v) { m_f21 = v; }
    void set22(const V08394b24_08392c1a &v) { m_f22 = v; }
};

struct M08394b24 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08394b24 m_data;
};

M08394b24 *create08394b24_0(void *x, const CHBStubClient *c) __asm__("FUN_08393ad0");

class S08394b24 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08394b24");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08394b24_08392b7c m_v1;
    V08394b24_08392b3a m_v2;
    V08394b24_08392c9e m_v3;
    V08394b24_08392cda m_v4;
    V08394b24_08392cda m_v5;
    V08394b24_08392cda m_v6;
    V08394b24_08392cda m_v7;
    V08394b24_08392cda m_v8;
    V08394b24_08392cda m_v9;
    V08394b24_08392cda m_v10;
    V08394b24_08392cda m_v11;
    V08394b24_08392cda m_v12;
    V08394b24_08392d30 m_v13;
    int m_v14;
    V08394b24_08392bce m_v15;
    V08394b24_08392c1a m_v16;
    V08394b24_08392c5e m_v17;
    V08394b24_08392bce m_v18;
    V08394b24_08392c1a m_v19;
    V08394b24_08392bce m_v20;
    V08394b24_08392bce m_v21;
    V08394b24_08392c1a m_v22;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
};

void S08394b24::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[56];
        int n = 56;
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
        M08394b24 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08394b24_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000003:
            if (m_s3 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000004:
            if (m_s4 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000005:
            if (m_s5 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000006:
            if (m_s6 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000007:
            if (m_s7 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000008:
            if (m_s8 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000009:
            if (m_s9 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc000000a:
            if (m_s10 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000014:
            if (m_s11 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000d:
            if (m_s14 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc0000002:
            if (m_s15 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000e:
            if (m_s16 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000000f:
            if (m_s17 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000010:
            if (m_s18 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000011:
            if (m_s19 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000012:
            if (m_s20 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000013:
            if (m_s21 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000015:
            if (m_s22 == 2) {
                m = create08394b24_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08442504_08f6c4fe {
    V08442504_08f6c4fe & operator=(const V08442504_08f6c4fe &o) __asm__("FUN_08f6c4fe");
    char m_0[32];
};

struct D08442504 {
    V08442504_08f6c4fe m_f1;
    void set1(const V08442504_08f6c4fe &v) { m_f1 = v; }
};

struct M08442504 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08442504 m_data;
};

M08442504 *create08442504_0(void *x, const CHBStubClient *c) __asm__("FUN_08442348");

class S08442504 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08442504");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08442504_08f6c4fe m_v1;
    int m_s1;
};

void S08442504::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[7];
        int n = 7;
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
        M08442504 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08442504_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08442504_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V084432ac_08f6c77c {
    V084432ac_08f6c77c & operator=(const V084432ac_08f6c77c &o) __asm__("FUN_08f6c77c");
    char m_0[28];
};

struct D084432ac {
    int m_f1;
    V084432ac_08f6c77c m_f2;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V084432ac_08f6c77c &v) { m_f2 = v; }
};

struct M084432ac : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D084432ac m_data;
};

M084432ac *create084432ac_0(void *x, const CHBStubClient *c) __asm__("FUN_08443100");

class S084432ac {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_084432ac");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V084432ac_08f6c77c m_v2;
    int m_s1;
    int m_s2;
};

void S084432ac::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M084432ac *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create084432ac_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create084432ac_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create084432ac_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08444c7c_08f6c884 {
    V08444c7c_08f6c884 & operator=(const V08444c7c_08f6c884 &o) __asm__("FUN_08f6c884");
    char m_0[32];
};

struct D08444c7c {
    V08444c7c_08f6c884 m_f1;
    int m_f2;
    void set1(const V08444c7c_08f6c884 &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
};

struct M08444c7c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08444c7c m_data;
};

M08444c7c *create08444c7c_0(void *x, const CHBStubClient *c) __asm__("FUN_084442a8");

class S08444c7c {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08444c7c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08444c7c_08f6c884 m_v1;
    int m_v2;
    int m_s1;
    int m_s2;
};

void S08444c7c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[39];
        int n = 39;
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
        M08444c7c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08444c7c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08444c7c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08444c7c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08447730_080641d0 {
    V08447730_080641d0 & operator=(const V08447730_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V08447730_08445dd0 {
    V08447730_08445dd0 & operator=(const V08447730_08445dd0 &o) __asm__("FUN_08445dd0");
    char m_0[80];
};

struct V08447730_08445f48 {
    V08447730_08445f48 & operator=(const V08447730_08445f48 &o) __asm__("FUN_08445f48");
    char m_0[52];
};

struct V08447730_08446024 {
    V08447730_08446024 & operator=(const V08447730_08446024 &o) __asm__("FUN_08446024");
    char m_0[20];
};

struct V08447730_08446a04 {
    V08447730_08446a04 & operator=(const V08447730_08446a04 &o) __asm__("FUN_08446a04");
    char m_0[60];
};

struct V08447730_08446a44 {
    V08447730_08446a44 & operator=(const V08447730_08446a44 &o) __asm__("FUN_08446a44");
    char m_0[64];
};

struct V08447730_08f6cbc8 {
    V08447730_08f6cbc8 & operator=(const V08447730_08f6cbc8 &o) __asm__("FUN_08f6cbc8");
    char m_0[8];
};

struct V08447730_08f6cf30 {
    V08447730_08f6cf30 & operator=(const V08447730_08f6cf30 &o) __asm__("FUN_08f6cf30");
    char m_0[48];
};

struct V08447730_m5 {
    char m_0[5];
};

struct D08447730 {
    V08447730_08445f48 m_f1;
    int m_f2;
    int m_f3;
    V08447730_08446a04 m_f4;
    int m_f5;
    char m_f6;
    char m_f7;
    char m_pad0[2];
    V08447730_080641d0 m_f8;
    V08447730_08446a04 m_f9;
    V08447730_08446a44 m_f10;
    V08447730_08446024 m_f11;
    int m_f12;
    short m_f13;
    char m_pad1[2];
    V08447730_08445dd0 m_f14;
    int m_f15;
    V08447730_08f6cbc8 m_f16;
    V08447730_m5 m_f17;
    char m_pad2[3];
    short m_f18;
    char m_pad3[2];
    int m_f19;
    V08447730_08f6cf30 m_f20;
    int m_f21;
    void set1(const V08447730_08445f48 &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V08447730_08446a04 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const char &v) { m_f6 = v; }
    void set7(const char &v) { m_f7 = v; }
    void set8(const V08447730_080641d0 &v) { m_f8 = v; }
    void set9(const V08447730_08446a04 &v) { m_f9 = v; }
    void set10(const V08447730_08446a44 &v) { m_f10 = v; }
    void set11(const V08447730_08446024 &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const short &v) { m_f13 = v; }
    void set14(const V08447730_08445dd0 &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const V08447730_08f6cbc8 &v) { m_f16 = v; }
    void set17(const V08447730_m5 &v) { m_f17 = v; }
    void set18(const short &v) { m_f18 = v; }
    void set19(const int &v) { m_f19 = v; }
    void set20(const V08447730_08f6cf30 &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
};

struct M08447730 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08447730 m_data;
};

M08447730 *create08447730_0(void *x, const CHBStubClient *c) __asm__("FUN_08446578");

class S08447730 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08447730");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08447730_08445f48 m_v1;
    int m_v2;
    int m_v3;
    V08447730_08446a04 m_v4;
    int m_v5;
    char m_v6;
    char m_v7;
    char m_pad1[2];
    V08447730_080641d0 m_v8;
    V08447730_08446a04 m_v9;
    V08447730_08446a44 m_v10;
    V08447730_08446024 m_v11;
    int m_v12;
    short m_v13;
    char m_pad2[2];
    V08447730_08445dd0 m_v14;
    int m_v15;
    V08447730_08f6cbc8 m_v16;
    V08447730_m5 m_v17;
    char m_pad3[3];
    short m_v18;
    char m_pad4[2];
    int m_v19;
    V08447730_08f6cf30 m_v20;
    int m_v21;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
};

void S08447730::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[43];
        int n = 43;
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
        M08447730 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08447730_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc000000e:
            if (m_s6 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000005:
            if (m_s7 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000006:
            if (m_s8 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000007:
            if (m_s9 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000013:
            if (m_s10 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000008:
            if (m_s11 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000009:
            if (m_s12 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000014:
            if (m_s13 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000a:
            if (m_s14 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000c:
            if (m_s15 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000d:
            if (m_s16 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000000f:
            if (m_s17 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000010:
            if (m_s18 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000011:
            if (m_s19 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc000000b:
            if (m_s20 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000012:
            if (m_s21 == 2) {
                m = create08447730_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08449d98 {
};

struct M08449d98 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08449d98 m_data;
};

M08449d98 *create08449d98_0(void *x, const CHBStubClient *c) __asm__("FUN_08449990");

class S08449d98 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08449d98");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08449d98::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[21];
        int n = 21;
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
        M08449d98 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08449d98_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0844c76c_0844bb40 {
    V0844c76c_0844bb40 & operator=(const V0844c76c_0844bb40 &o) __asm__("FUN_0844bb40");
    char m_0[16];
};

struct V0844c76c_0844c22c {
    V0844c76c_0844c22c & operator=(const V0844c76c_0844c22c &o) __asm__("FUN_0844c22c");
    char m_0[16];
};

struct V0844c76c_08f6f92c {
    V0844c76c_08f6f92c & operator=(const V0844c76c_08f6f92c &o) __asm__("FUN_08f6f92c");
    char m_0[12];
};

struct V0844c76c_08f6fce8 {
    V0844c76c_08f6fce8 & operator=(const V0844c76c_08f6fce8 &o) __asm__("FUN_08f6fce8");
    char m_0[44];
};

struct V0844c76c_08f6ff7c {
    V0844c76c_08f6ff7c & operator=(const V0844c76c_08f6ff7c &o) __asm__("FUN_08f6ff7c");
    char m_0[12];
};

struct V0844c76c_08f700b8 {
    V0844c76c_08f700b8 & operator=(const V0844c76c_08f700b8 &o) __asm__("FUN_08f700b8");
    char m_0[12];
};

struct D0844c76c {
    V0844c76c_08f6fce8 m_f1;
    V0844c76c_08f6ff7c m_f2;
    V0844c76c_0844bb40 m_f3;
    V0844c76c_08f6f92c m_f4;
    V0844c76c_08f700b8 m_f5;
    V0844c76c_0844c22c m_f6;
    int m_f7;
    void set1(const V0844c76c_08f6fce8 &v) { m_f1 = v; }
    void set2(const V0844c76c_08f6ff7c &v) { m_f2 = v; }
    void set3(const V0844c76c_0844bb40 &v) { m_f3 = v; }
    void set4(const V0844c76c_08f6f92c &v) { m_f4 = v; }
    void set5(const V0844c76c_08f700b8 &v) { m_f5 = v; }
    void set6(const V0844c76c_0844c22c &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
};

struct M0844c76c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0844c76c m_data;
};

M0844c76c *create0844c76c_0(void *x, const CHBStubClient *c) __asm__("FUN_0844b724");

class S0844c76c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0844c76c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0844c76c_08f6fce8 m_v1;
    V0844c76c_08f6ff7c m_v2;
    V0844c76c_0844bb40 m_v3;
    V0844c76c_08f6f92c m_v4;
    V0844c76c_08f700b8 m_v5;
    V0844c76c_0844c22c m_v6;
    int m_v7;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
};

void S0844c76c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[21];
        int n = 21;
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
        M0844c76c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0844c76c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000003:
            if (m_s1 == 2) {
                m = create0844c76c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000002:
            if (m_s2 == 2) {
                m = create0844c76c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000004:
            if (m_s3 == 2) {
                m = create0844c76c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000001:
            if (m_s4 == 2) {
                m = create0844c76c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000000:
            if (m_s5 == 2) {
                m = create0844c76c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0844c76c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create0844c76c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0844e6a0 {
};

struct M0844e6a0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0844e6a0 m_data;
};

M0844e6a0 *create0844e6a0_0(void *x, const CHBStubClient *c) __asm__("FUN_0844e660");

class S0844e6a0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0844e6a0");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0844e6a0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[10];
        int n = 10;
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
        M0844e6a0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0844e6a0_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08450e58_0844f830 {
    V08450e58_0844f830 & operator=(const V08450e58_0844f830 &o) __asm__("FUN_0844f830");
    char m_0[8];
};

struct D08450e58 {
    V08450e58_0844f830 m_f1;
    void set1(const V08450e58_0844f830 &v) { m_f1 = v; }
};

struct M08450e58 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08450e58 m_data;
};

M08450e58 *create08450e58_0(void *x, const CHBStubClient *c) __asm__("FUN_0845055c");

class S08450e58 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08450e58");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08450e58_0844f830 m_v1;
    int m_s1;
};

void S08450e58::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[16];
        int n = 16;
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
        M08450e58 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08450e58_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08450e58_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0845298c {
};

struct M0845298c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0845298c m_data;
};

M0845298c *create0845298c_0(void *x, const CHBStubClient *c) __asm__("FUN_0845294c");

class S0845298c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0845298c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0845298c::notify(const CNotifyRequest &msg)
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
        M0845298c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0845298c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08453e8c {
};

struct M08453e8c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08453e8c m_data;
};

M08453e8c *create08453e8c_0(void *x, const CHBStubClient *c) __asm__("FUN_08453aa8");

class S08453e8c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08453e8c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08453e8c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[12];
        int n = 12;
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
        M08453e8c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08453e8c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08455c48 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M08455c48 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08455c48 m_data;
};

M08455c48 *create08455c48_0(void *x, const CHBStubClient *c) __asm__("FUN_08455908");

class S08455c48 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08455c48");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S08455c48::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[13];
        int n = 13;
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
        M08455c48 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08455c48_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08455c48_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0845890c_084572c4 {
    V0845890c_084572c4 & operator=(const V0845890c_084572c4 &o) __asm__("FUN_084572c4");
    char m_0[24];
};

struct V0845890c_08457a74 {
    V0845890c_08457a74 & operator=(const V0845890c_08457a74 &o) __asm__("FUN_08457a74");
    char m_0[36];
};

struct V0845890c_08457b7c {
    V0845890c_08457b7c & operator=(const V0845890c_08457b7c &o) __asm__("FUN_08457b7c");
    char m_0[24];
};

struct V0845890c_m12 {
    int m_0[3];
};

struct V0845890c_m24 {
    char m_0[24];
};

struct V0845890c_m6 {
    char m_0[6];
};

struct D0845890c {
    int m_f1;
    V0845890c_084572c4 m_f2;
    V0845890c_m24 m_f3;
    V0845890c_08457a74 m_f4;
    V0845890c_m12 m_f5;
    V0845890c_08457b7c m_f6;
    short m_f7;
    char m_pad0[2];
    int m_f8;
    int m_f9;
    short m_f10;
    char m_pad1[2];
    V0845890c_m6 m_f11;
    char m_pad2[2];
    int m_f12;
    int m_f13;
    int m_f14;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V0845890c_084572c4 &v) { m_f2 = v; }
    void set3(const V0845890c_m24 &v) { m_f3 = v; }
    void set4(const V0845890c_08457a74 &v) { m_f4 = v; }
    void set5(const V0845890c_m12 &v) { m_f5 = v; }
    void set6(const V0845890c_08457b7c &v) { m_f6 = v; }
    void set7(const short &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const short &v) { m_f10 = v; }
    void set11(const V0845890c_m6 &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
};

struct M0845890c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0845890c m_data;
};

M0845890c *create0845890c_0(void *x, const CHBStubClient *c) __asm__("FUN_0845764c");

class S0845890c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0845890c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V0845890c_084572c4 m_v2;
    V0845890c_m24 m_v3;
    V0845890c_08457a74 m_v4;
    V0845890c_m12 m_v5;
    V0845890c_08457b7c m_v6;
    short m_v7;
    char m_pad1[2];
    int m_v8;
    int m_v9;
    short m_v10;
    char m_pad2[2];
    V0845890c_m6 m_v11;
    char m_pad3[2];
    int m_v12;
    int m_v13;
    int m_v14;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
};

void S0845890c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[27];
        int n = 27;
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
        M0845890c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0845890c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000003:
            if (m_s1 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc000000d:
            if (m_s2 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000004:
            if (m_s4 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000000:
            if (m_s5 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000009:
            if (m_s7 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000001:
            if (m_s8 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000006:
            if (m_s9 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc000000b:
            if (m_s10 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000008:
            if (m_s11 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000007:
            if (m_s12 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000a:
            if (m_s13 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000c:
            if (m_s14 == 2) {
                m = create0845890c_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0845b978_0845ac78 {
    V0845b978_0845ac78 & operator=(const V0845b978_0845ac78 &o) __asm__("FUN_0845ac78");
    char m_0[24];
};

struct V0845b978_0845acb4 {
    V0845b978_0845acb4 & operator=(const V0845b978_0845acb4 &o) __asm__("FUN_0845acb4");
    char m_0[8];
};

struct V0845b978_m52 {
    char m_0[52];
};

struct V0845b978_w2 {
    int m_0[2];
};

struct D0845b978 {
    V0845b978_m52 m_f1;
    V0845b978_0845ac78 m_f2;
    V0845b978_w2 m_f3;
    int m_f4;
    int m_f5;
    V0845b978_0845acb4 m_f6;
    void set1(const V0845b978_m52 &v) { m_f1 = v; }
    void set2(const V0845b978_0845ac78 &v) { m_f2 = v; }
    void set3(const V0845b978_w2 &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V0845b978_0845acb4 &v) { m_f6 = v; }
};

struct M0845b978 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0845b978 m_data;
};

M0845b978 *create0845b978_0(void *x, const CHBStubClient *c) __asm__("FUN_0845b1b4");

class S0845b978 {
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
    virtual void vf33();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0845b978");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0845b978_m52 m_v1;
    V0845b978_0845ac78 m_v2;
    V0845b978_w2 m_v3;
    int m_v4;
    int m_v5;
    V0845b978_0845acb4 m_v6;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
};

void S0845b978::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[32];
        int n = 32;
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
        M0845b978 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0845b978_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0845b978_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0845b978_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0845b978_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0845b978_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0845b978_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0845b978_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0845e7a0_w2 {
    int m_0[2];
};

struct D0845e7a0 {
    V0845e7a0_w2 m_f1;
    V0845e7a0_w2 m_f2;
    int m_f3;
    void set1(const V0845e7a0_w2 &v) { m_f1 = v; }
    void set2(const V0845e7a0_w2 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
};

struct M0845e7a0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0845e7a0 m_data;
};

M0845e7a0 *create0845e7a0_0(void *x, const CHBStubClient *c) __asm__("FUN_0845e2bc");

class S0845e7a0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0845e7a0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0845e7a0_w2 m_v1;
    V0845e7a0_w2 m_v2;
    int m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S0845e7a0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[12];
        int n = 12;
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
        M0845e7a0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0845e7a0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0845e7a0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0845e7a0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0845e7a0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08461974_0845fb82 {
    V08461974_0845fb82 & operator=(const V08461974_0845fb82 &o) __asm__("FUN_0845fb82");
    char m_0[8];
};

struct V08461974_0845fc0c {
    V08461974_0845fc0c & operator=(const V08461974_0845fc0c &o) __asm__("FUN_0845fc0c");
    char m_0[32];
};

struct V08461974_0845fcd0 {
    V08461974_0845fcd0 & operator=(const V08461974_0845fcd0 &o) __asm__("FUN_0845fcd0");
    char m_0[24];
};

struct V08461974_0845fd72 {
    V08461974_0845fd72 & operator=(const V08461974_0845fd72 &o) __asm__("FUN_0845fd72");
    char m_0[16];
};

struct V08461974_08f75db8 {
    V08461974_08f75db8 & operator=(const V08461974_08f75db8 &o) __asm__("FUN_08f75db8");
    char m_0[24];
};

struct V08461974_08f75f20 {
    V08461974_08f75f20 & operator=(const V08461974_08f75f20 &o) __asm__("FUN_08f75f20");
    char m_0[20];
};

struct V08461974_m20 {
    char m_0[20];
};

struct V08461974_w2 {
    int m_0[2];
};

struct D08461974 {
    int m_f1;
    V08461974_0845fb82 m_f2;
    int m_f3;
    V08461974_0845fc0c m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    V08461974_0845fcd0 m_f8;
    V08461974_w2 m_f9;
    V08461974_w2 m_f10;
    V08461974_08f75f20 m_f11;
    V08461974_08f75db8 m_f12;
    V08461974_0845fd72 m_f13;
    V08461974_m20 m_f14;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V08461974_0845fb82 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V08461974_0845fc0c &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const V08461974_0845fcd0 &v) { m_f8 = v; }
    void set9(const V08461974_w2 &v) { m_f9 = v; }
    void set10(const V08461974_w2 &v) { m_f10 = v; }
    void set11(const V08461974_08f75f20 &v) { m_f11 = v; }
    void set12(const V08461974_08f75db8 &v) { m_f12 = v; }
    void set13(const V08461974_0845fd72 &v) { m_f13 = v; }
    void set14(const V08461974_m20 &v) { m_f14 = v; }
};

struct M08461974 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08461974 m_data;
};

M08461974 *create08461974_0(void *x, const CHBStubClient *c) __asm__("FUN_08460730");

class S08461974 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08461974");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V08461974_0845fb82 m_v2;
    int m_v3;
    V08461974_0845fc0c m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    V08461974_0845fcd0 m_v8;
    V08461974_w2 m_v9;
    V08461974_w2 m_v10;
    V08461974_08f75f20 m_v11;
    V08461974_08f75db8 m_v12;
    V08461974_0845fd72 m_v13;
    V08461974_m20 m_v14;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
};

void S08461974::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[59];
        int n = 59;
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
        M08461974 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08461974_0(this, &client);
            m->set(value());
            break;
        case 0xc0000007:
            if (m_s1 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000003:
            if (m_s2 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000009:
            if (m_s3 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000000:
            if (m_s4 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000001:
            if (m_s5 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000002:
            if (m_s6 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000004:
            if (m_s7 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000006:
            if (m_s8 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000005:
            if (m_s9 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000008:
            if (m_s10 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000d:
            if (m_s12 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000b:
            if (m_s13 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000c:
            if (m_s14 == 2) {
                m = create08461974_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V084656b0_080641d0 {
    V084656b0_080641d0 & operator=(const V084656b0_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V084656b0_08464d0c {
    V084656b0_08464d0c & operator=(const V084656b0_08464d0c &o) __asm__("FUN_08464d0c");
    char m_0[36];
};

struct D084656b0 {
    int m_f1;
    V084656b0_08464d0c m_f2;
    int m_f3;
    V084656b0_080641d0 m_f4;
    int m_f5;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V084656b0_08464d0c &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V084656b0_080641d0 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
};

struct M084656b0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D084656b0 m_data;
};

M084656b0 *create084656b0_0(void *x, const CHBStubClient *c) __asm__("FUN_08464b24");

class S084656b0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_084656b0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V084656b0_08464d0c m_v2;
    int m_v3;
    V084656b0_080641d0 m_v4;
    int m_v5;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
};

void S084656b0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[28];
        int n = 28;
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
        M084656b0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create084656b0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000001:
            if (m_s1 == 2) {
                m = create084656b0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000000:
            if (m_s2 == 2) {
                m = create084656b0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000004:
            if (m_s3 == 2) {
                m = create084656b0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create084656b0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create084656b0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08468464_084681bc {
    V08468464_084681bc & operator=(const V08468464_084681bc &o) __asm__("FUN_084681bc");
    char m_0[32];
};

struct V08468464_08468290 {
    V08468464_08468290 & operator=(const V08468464_08468290 &o) __asm__("FUN_08468290");
    char m_0[24];
};

struct D08468464 {
    V08468464_084681bc m_f1;
    V08468464_08468290 m_f2;
    void set1(const V08468464_084681bc &v) { m_f1 = v; }
    void set2(const V08468464_08468290 &v) { m_f2 = v; }
};

struct M08468464 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08468464 m_data;
};

M08468464 *create08468464_0(void *x, const CHBStubClient *c) __asm__("FUN_08467d38");

class S08468464 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08468464");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08468464_084681bc m_v1;
    V08468464_08468290 m_v2;
    int m_s1;
    int m_s2;
};

void S08468464::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[5];
        int n = 5;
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
        M08468464 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08468464_0(this, &client);
            m->set(value());
            break;
        case 0xc0000001:
            if (m_s1 == 2) {
                m = create08468464_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000000:
            if (m_s2 == 2) {
                m = create08468464_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0846a044_08469dd8 {
    V0846a044_08469dd8 & operator=(const V0846a044_08469dd8 &o) __asm__("FUN_08469dd8");
    char m_0[24];
};

struct D0846a044 {
    V0846a044_08469dd8 m_f1;
    void set1(const V0846a044_08469dd8 &v) { m_f1 = v; }
};

struct M0846a044 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0846a044 m_data;
};

M0846a044 *create0846a044_0(void *x, const CHBStubClient *c) __asm__("FUN_08469c10");

class S0846a044 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0846a044");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0846a044_08469dd8 m_v1;
    int m_s1;
};

void S0846a044::notify(const CNotifyRequest &msg)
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
        M0846a044 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0846a044_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0846a044_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0846af08_080b1208 {
    V0846af08_080b1208 & operator=(const V0846af08_080b1208 &o) __asm__("FUN_080b1208");
    char m_0[16];
};

struct D0846af08 {
    int m_f1;
    int m_f2;
    int m_f3;
    V0846af08_080b1208 m_f4;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V0846af08_080b1208 &v) { m_f4 = v; }
};

struct M0846af08 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0846af08 m_data;
};

M0846af08 *create0846af08_0(void *x, const CHBStubClient *c) __asm__("FUN_0846aab8");

class S0846af08 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0846af08");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    V0846af08_080b1208 m_v4;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
};

void S0846af08::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M0846af08 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0846af08_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0846af08_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0846af08_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000003:
            if (m_s3 == 2) {
                m = create0846af08_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create0846af08_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0846ee30_080641d0 {
    V0846ee30_080641d0 & operator=(const V0846ee30_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V0846ee30_08086194 {
    V0846ee30_08086194 & operator=(const V0846ee30_08086194 &o) __asm__("FUN_08086194");
    char m_0[16];
};

struct V0846ee30_080d6bd4 {
    V0846ee30_080d6bd4 & operator=(const V0846ee30_080d6bd4 &o) __asm__("FUN_080d6bd4");
    char m_0[16];
};

struct V0846ee30_0846b940 {
    V0846ee30_0846b940 & operator=(const V0846ee30_0846b940 &o) __asm__("FUN_0846b940");
    char m_0[8];
};

struct V0846ee30_0846b9d6 {
    V0846ee30_0846b9d6 & operator=(const V0846ee30_0846b9d6 &o) __asm__("FUN_0846b9d6");
    char m_0[12];
};

struct V0846ee30_0846bb0c {
    V0846ee30_0846bb0c & operator=(const V0846ee30_0846bb0c &o) __asm__("FUN_0846bb0c");
    char m_0[24];
};

struct V0846ee30_0846d860 {
    V0846ee30_0846d860 & operator=(const V0846ee30_0846d860 &o) __asm__("FUN_0846d860");
    char m_0[16];
};

struct V0846ee30_08f7e658 {
    V0846ee30_08f7e658 & operator=(const V0846ee30_08f7e658 &o) __asm__("FUN_08f7e658");
    char m_0[44];
};

struct V0846ee30_m16 {
    char m_0[16];
};

struct V0846ee30_w2 {
    int m_0[2];
};

struct D0846ee30 {
    V0846ee30_08086194 m_f1;
    char m_f2;
    char m_pad0[3];
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    short m_f9;
    char m_pad1[2];
    V0846ee30_080641d0 m_f10;
    int m_f11;
    int m_f12;
    int m_f13;
    V0846ee30_08f7e658 m_f14;
    V0846ee30_08f7e658 m_f15;
    V0846ee30_08f7e658 m_f16;
    V0846ee30_08f7e658 m_f17;
    V0846ee30_08f7e658 m_f18;
    V0846ee30_08f7e658 m_f19;
    V0846ee30_080d6bd4 m_f20;
    V0846ee30_080d6bd4 m_f21;
    V0846ee30_0846b940 m_f22;
    V0846ee30_0846d860 m_f23;
    V0846ee30_0846b9d6 m_f24;
    int m_f25;
    V0846ee30_w2 m_f26;
    int m_f27;
    V0846ee30_080641d0 m_f28;
    V0846ee30_0846bb0c m_f29;
    V0846ee30_m16 m_f30;
    char m_f31;
    char m_pad2[3];
    V0846ee30_080641d0 m_f32;
    V0846ee30_080641d0 m_f33;
    V0846ee30_080641d0 m_f34;
    void set1(const V0846ee30_08086194 &v) { m_f1 = v; }
    void set2(const char &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const short &v) { m_f9 = v; }
    void set10(const V0846ee30_080641d0 &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const V0846ee30_08f7e658 &v) { m_f14 = v; }
    void set15(const V0846ee30_08f7e658 &v) { m_f15 = v; }
    void set16(const V0846ee30_08f7e658 &v) { m_f16 = v; }
    void set17(const V0846ee30_08f7e658 &v) { m_f17 = v; }
    void set18(const V0846ee30_08f7e658 &v) { m_f18 = v; }
    void set19(const V0846ee30_08f7e658 &v) { m_f19 = v; }
    void set20(const V0846ee30_080d6bd4 &v) { m_f20 = v; }
    void set21(const V0846ee30_080d6bd4 &v) { m_f21 = v; }
    void set22(const V0846ee30_0846b940 &v) { m_f22 = v; }
    void set23(const V0846ee30_0846d860 &v) { m_f23 = v; }
    void set24(const V0846ee30_0846b9d6 &v) { m_f24 = v; }
    void set25(const int &v) { m_f25 = v; }
    void set26(const V0846ee30_w2 &v) { m_f26 = v; }
    void set27(const int &v) { m_f27 = v; }
    void set28(const V0846ee30_080641d0 &v) { m_f28 = v; }
    void set29(const V0846ee30_0846bb0c &v) { m_f29 = v; }
    void set30(const V0846ee30_m16 &v) { m_f30 = v; }
    void set31(const char &v) { m_f31 = v; }
    void set32(const V0846ee30_080641d0 &v) { m_f32 = v; }
    void set33(const V0846ee30_080641d0 &v) { m_f33 = v; }
    void set34(const V0846ee30_080641d0 &v) { m_f34 = v; }
};

struct M0846ee30 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0846ee30 m_data;
};

M0846ee30 *create0846ee30_0(void *x, const CHBStubClient *c) __asm__("FUN_0846c11c");

class S0846ee30 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0846ee30");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0846ee30_08086194 m_v1;
    char m_v2;
    char m_pad1[3];
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    short m_v9;
    char m_pad2[2];
    V0846ee30_080641d0 m_v10;
    int m_v11;
    int m_v12;
    int m_v13;
    V0846ee30_08f7e658 m_v14;
    V0846ee30_08f7e658 m_v15;
    V0846ee30_08f7e658 m_v16;
    V0846ee30_08f7e658 m_v17;
    V0846ee30_08f7e658 m_v18;
    V0846ee30_08f7e658 m_v19;
    V0846ee30_080d6bd4 m_v20;
    V0846ee30_080d6bd4 m_v21;
    V0846ee30_0846b940 m_v22;
    V0846ee30_0846d860 m_v23;
    V0846ee30_0846b9d6 m_v24;
    int m_v25;
    V0846ee30_w2 m_v26;
    int m_v27;
    V0846ee30_080641d0 m_v28;
    V0846ee30_0846bb0c m_v29;
    V0846ee30_m16 m_v30;
    char m_v31;
    char m_pad3[3];
    V0846ee30_080641d0 m_v32;
    V0846ee30_080641d0 m_v33;
    V0846ee30_080641d0 m_v34;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
    int m_s27;
    int m_s28;
    int m_s29;
    int m_s30;
    int m_s31;
    int m_s32;
    int m_s33;
    int m_s34;
};

void S0846ee30::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[86];
        int n = 86;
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
        M0846ee30 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0846ee30_0(this, &client);
            m->set(value());
            break;
        case 0xc0000013:
            if (m_s1 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000011:
            if (m_s2 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000000:
            if (m_s3 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000012:
            if (m_s4 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000001:
            if (m_s5 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000002:
            if (m_s6 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000003:
            if (m_s7 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000005:
            if (m_s8 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000006:
            if (m_s9 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000007:
            if (m_s10 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000008:
            if (m_s11 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000009:
            if (m_s12 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000004:
            if (m_s13 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000a:
            if (m_s14 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc0000016:
            if (m_s15 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000b:
            if (m_s16 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000000c:
            if (m_s17 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc000000d:
            if (m_s18 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc000000e:
            if (m_s19 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc000000f:
            if (m_s20 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000010:
            if (m_s21 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000014:
            if (m_s22 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000015:
            if (m_s23 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000017:
            if (m_s24 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc000001d:
            if (m_s25 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc0000018:
            if (m_s26 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        case 0xc0000019:
            if (m_s27 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set27(m_v27);
            }
            break;
        case 0xc000001a:
            if (m_s28 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set28(m_v28);
            }
            break;
        case 0xc000001b:
            if (m_s29 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set29(m_v29);
            }
            break;
        case 0xc000001c:
            if (m_s30 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set30(m_v30);
            }
            break;
        case 0xc000001e:
            if (m_s31 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set31(m_v31);
            }
            break;
        case 0xc000001f:
            if (m_s32 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set32(m_v32);
            }
            break;
        case 0xc0000020:
            if (m_s33 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set33(m_v33);
            }
            break;
        case 0xc0000021:
            if (m_s34 == 2) {
                m = create0846ee30_0(this, &client);
                m->m_data.set34(m_v34);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08477758_0807d6b4 {
    V08477758_0807d6b4 & operator=(const V08477758_0807d6b4 &o) __asm__("FUN_0807d6b4");
    char m_0[24];
};

struct V08477758_08474bb8 {
    V08477758_08474bb8 & operator=(const V08477758_08474bb8 &o) __asm__("FUN_08474bb8");
    char m_0[76];
};

struct V08477758_08474cdc {
    V08477758_08474cdc & operator=(const V08477758_08474cdc &o) __asm__("FUN_08474cdc");
    char m_0[72];
};

struct V08477758_08474d1c {
    V08477758_08474d1c & operator=(const V08477758_08474d1c &o) __asm__("FUN_08474d1c");
    char m_0[16];
};

struct V08477758_084765ec {
    V08477758_084765ec & operator=(const V08477758_084765ec &o) __asm__("FUN_084765ec");
    char m_0[28];
};

struct V08477758_084767d4 {
    V08477758_084767d4 & operator=(const V08477758_084767d4 &o) __asm__("FUN_084767d4");
    char m_0[48];
};

struct V08477758_08476968 {
    V08477758_08476968 & operator=(const V08477758_08476968 &o) __asm__("FUN_08476968");
    char m_0[44];
};

struct V08477758_m12 {
    int m_0[3];
};

struct V08477758_m6 {
    char m_0[6];
};

struct V08477758_w2 {
    int m_0[2];
};

struct D08477758 {
    V08477758_08474bb8 m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    V08477758_084765ec m_f6;
    char m_f7;
    char m_pad0[3];
    V08477758_0807d6b4 m_f8;
    char m_f9;
    char m_pad1[3];
    V08477758_0807d6b4 m_f10;
    char m_f11;
    char m_pad2[3];
    int m_f12;
    V08477758_w2 m_f13;
    int m_f14;
    int m_f15;
    int m_f16;
    char m_f17;
    char m_pad3[3];
    V08477758_084767d4 m_f18;
    V08477758_08474cdc m_f19;
    V08477758_m12 m_f20;
    int m_f21;
    V08477758_m6 m_f22;
    char m_pad4[2];
    V08477758_08474d1c m_f23;
    V08477758_08476968 m_f24;
    void set1(const V08477758_08474bb8 &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V08477758_084765ec &v) { m_f6 = v; }
    void set7(const char &v) { m_f7 = v; }
    void set8(const V08477758_0807d6b4 &v) { m_f8 = v; }
    void set9(const char &v) { m_f9 = v; }
    void set10(const V08477758_0807d6b4 &v) { m_f10 = v; }
    void set11(const char &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const V08477758_w2 &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const char &v) { m_f17 = v; }
    void set18(const V08477758_084767d4 &v) { m_f18 = v; }
    void set19(const V08477758_08474cdc &v) { m_f19 = v; }
    void set20(const V08477758_m12 &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
    void set22(const V08477758_m6 &v) { m_f22 = v; }
    void set23(const V08477758_08474d1c &v) { m_f23 = v; }
    void set24(const V08477758_08476968 &v) { m_f24 = v; }
};

struct M08477758 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08477758 m_data;
};

M08477758 *create08477758_0(void *x, const CHBStubClient *c) __asm__("FUN_08474ff8");

class S08477758 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08477758");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08477758_08474bb8 m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    V08477758_084765ec m_v6;
    char m_v7;
    char m_pad1[3];
    V08477758_0807d6b4 m_v8;
    char m_v9;
    char m_pad2[3];
    V08477758_0807d6b4 m_v10;
    char m_v11;
    char m_pad3[3];
    int m_v12;
    V08477758_w2 m_v13;
    int m_v14;
    int m_v15;
    int m_v16;
    char m_v17;
    char m_pad4[3];
    V08477758_084767d4 m_v18;
    V08477758_08474cdc m_v19;
    V08477758_m12 m_v20;
    int m_v21;
    V08477758_m6 m_v22;
    char m_pad5[2];
    V08477758_08474d1c m_v23;
    V08477758_08476968 m_v24;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
};

void S08477758::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[68];
        int n = 68;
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
        M08477758 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08477758_0(this, &client);
            m->set(value());
            break;
        case 0xc0000005:
            if (m_s1 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000000:
            if (m_s2 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000001:
            if (m_s3 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000004:
            if (m_s6 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc000000d:
            if (m_s8 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000007:
            if (m_s9 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000008:
            if (m_s10 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000009:
            if (m_s11 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000a:
            if (m_s12 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000b:
            if (m_s13 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000c:
            if (m_s14 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000e:
            if (m_s15 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000f:
            if (m_s16 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000010:
            if (m_s17 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000011:
            if (m_s18 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000012:
            if (m_s19 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000013:
            if (m_s20 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000014:
            if (m_s21 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000015:
            if (m_s22 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000016:
            if (m_s23 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000017:
            if (m_s24 == 2) {
                m = create08477758_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0847ae3c_0847acac {
    V0847ae3c_0847acac & operator=(const V0847ae3c_0847acac &o) __asm__("FUN_0847acac");
    char m_0[16];
};

struct D0847ae3c {
    V0847ae3c_0847acac m_f1;
    void set1(const V0847ae3c_0847acac &v) { m_f1 = v; }
};

struct M0847ae3c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0847ae3c m_data;
};

M0847ae3c *create0847ae3c_0(void *x, const CHBStubClient *c) __asm__("FUN_0847aad4");

class S0847ae3c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0847ae3c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0847ae3c_0847acac m_v1;
    int m_s1;
};

void S0847ae3c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[5];
        int n = 5;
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
        M0847ae3c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0847ae3c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0847ae3c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0847d8a4_0847d2a0 {
    V0847d8a4_0847d2a0 & operator=(const V0847d8a4_0847d2a0 &o) __asm__("FUN_0847d2a0");
    char m_0[16];
};

struct D0847d8a4 {
    int m_f1;
    V0847d8a4_0847d2a0 m_f2;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V0847d8a4_0847d2a0 &v) { m_f2 = v; }
};

struct M0847d8a4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0847d8a4 m_data;
};

M0847d8a4 *create0847d8a4_0(void *x, const CHBStubClient *c) __asm__("FUN_0847d100");

class S0847d8a4 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0847d8a4");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V0847d8a4_0847d2a0 m_v2;
    int m_s1;
    int m_s2;
};

void S0847d8a4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[33];
        int n = 33;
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
        M0847d8a4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0847d8a4_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0847d8a4_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0847d8a4_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0848a250 {
};

struct M0848a250 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0848a250 m_data;
};

M0848a250 *create0848a250_0(void *x, const CHBStubClient *c) __asm__("FUN_08489650");

class S0848a250 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0848a250");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0848a250::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[26];
        int n = 26;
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
        M0848a250 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0848a250_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0848e5a0 {
    int m_f1;
    int m_f2;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
};

struct M0848e5a0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0848e5a0 m_data;
};

M0848e5a0 *create0848e5a0_0(void *x, const CHBStubClient *c) __asm__("FUN_0848de48");

class S0848e5a0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0848e5a0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_s1;
    int m_s2;
};

void S0848e5a0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[24];
        int n = 24;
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
        M0848e5a0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0848e5a0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0848e5a0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0848e5a0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D084c843c {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M084c843c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D084c843c m_data;
};

M084c843c *create084c843c_0(void *x, const CHBStubClient *c) __asm__("FUN_084c5eb0");

class S084c843c {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_084c843c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S084c843c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[113];
        int n = 113;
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
        M084c843c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create084c843c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create084c843c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V084cb490_08f7bb24 {
    V084cb490_08f7bb24 & operator=(const V084cb490_08f7bb24 &o) __asm__("FUN_08f7bb24");
    char m_0[8];
};

struct D084cb490 {
    V084cb490_08f7bb24 m_f1;
    void set1(const V084cb490_08f7bb24 &v) { m_f1 = v; }
};

struct M084cb490 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D084cb490 m_data;
};

M084cb490 *create084cb490_0(void *x, const CHBStubClient *c) __asm__("FUN_084caf84");

class S084cb490 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_084cb490");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V084cb490_08f7bb24 m_v1;
    int m_s1;
};

void S084cb490::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[12];
        int n = 12;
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
        M084cb490 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create084cb490_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create084cb490_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D084cc82c {
};

struct M084cc82c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D084cc82c m_data;
};

M084cc82c *create084cc82c_0(void *x, const CHBStubClient *c) __asm__("FUN_084cc458");

class S084cc82c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_084cc82c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S084cc82c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[11];
        int n = 11;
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
        M084cc82c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create084cc82c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D084ce760 {
    int m_f1;
    int m_f2;
    int m_f3;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
};

struct M084ce760 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D084ce760 m_data;
};

M084ce760 *create084ce760_0(void *x, const CHBStubClient *c) __asm__("FUN_084cd648");

class S084ce760 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_084ce760");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S084ce760::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[29];
        int n = 29;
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
        M084ce760 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create084ce760_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create084ce760_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000002:
            if (m_s2 == 2) {
                m = create084ce760_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000001:
            if (m_s3 == 2) {
                m = create084ce760_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D084d1f58 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
};

struct M084d1f58 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D084d1f58 m_data;
};

M084d1f58 *create084d1f58_0(void *x, const CHBStubClient *c) __asm__("FUN_084d10cc");

class S084d1f58 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_084d1f58");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
};

void S084d1f58::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[34];
        int n = 34;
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
        M084d1f58 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create084d1f58_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create084d1f58_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000004:
            if (m_s2 == 2) {
                m = create084d1f58_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000001:
            if (m_s3 == 2) {
                m = create084d1f58_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create084d1f58_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create084d1f58_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V084d72a0_084d3ea0 {
    V084d72a0_084d3ea0 & operator=(const V084d72a0_084d3ea0 &o) __asm__("FUN_084d3ea0");
    char m_0[16];
};

struct V084d72a0_08f7bf68 {
    V084d72a0_08f7bf68 & operator=(const V084d72a0_08f7bf68 &o) __asm__("FUN_08f7bf68");
    char m_0[20];
};

struct V084d72a0_08f7c098 {
    V084d72a0_08f7c098 & operator=(const V084d72a0_08f7c098 &o) __asm__("FUN_08f7c098");
    char m_0[8];
};

struct V084d72a0_08f7c156 {
    V084d72a0_08f7c156 & operator=(const V084d72a0_08f7c156 &o) __asm__("FUN_08f7c156");
    char m_0[36];
};

struct V084d72a0_08f7cb00 {
    V084d72a0_08f7cb00 & operator=(const V084d72a0_08f7cb00 &o) __asm__("FUN_08f7cb00");
    char m_0[160];
};

struct D084d72a0 {
    int m_f1;
    V084d72a0_084d3ea0 m_f2;
    V084d72a0_08f7bf68 m_f3;
    int m_f4;
    V084d72a0_08f7c098 m_f5;
    int m_f6;
    V084d72a0_08f7cb00 m_f7;
    int m_f8;
    V084d72a0_08f7c156 m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    int m_f13;
    int m_f14;
    int m_f15;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V084d72a0_084d3ea0 &v) { m_f2 = v; }
    void set3(const V084d72a0_08f7bf68 &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const V084d72a0_08f7c098 &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const V084d72a0_08f7cb00 &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const V084d72a0_08f7c156 &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
};

struct M084d72a0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D084d72a0 m_data;
};

M084d72a0 *create084d72a0_0(void *x, const CHBStubClient *c) __asm__("FUN_084d3b20");

class S084d72a0 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_084d72a0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V084d72a0_084d3ea0 m_v2;
    V084d72a0_08f7bf68 m_v3;
    int m_v4;
    V084d72a0_08f7c098 m_v5;
    int m_v6;
    V084d72a0_08f7cb00 m_v7;
    int m_v8;
    V084d72a0_08f7c156 m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    int m_v13;
    int m_v14;
    int m_v15;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
};

void S084d72a0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[110];
        int n = 110;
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
        M084d72a0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create084d72a0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000003:
            if (m_s3 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000d:
            if (m_s14 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000e:
            if (m_s15 == 2) {
                m = create084d72a0_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D084db5cc {
    char m_f1;
    void set1(const char &v) { m_f1 = v; }
};

struct M084db5cc : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D084db5cc m_data;
};

M084db5cc *create084db5cc_0(void *x, const CHBStubClient *c) __asm__("FUN_084db27c");

class S084db5cc {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_084db5cc");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    char m_v1;
    char m_pad1[3];
    int m_s1;
};

void S084db5cc::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[11];
        int n = 11;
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
        M084db5cc *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create084db5cc_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create084db5cc_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08524558 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M08524558 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08524558 m_data;
};

M08524558 *create08524558_0(void *x, const CHBStubClient *c) __asm__("FUN_0852446c");

class S08524558 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08524558");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S08524558::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[5];
        int n = 5;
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
        M08524558 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08524558_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08524558_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0852639c {
    int m_f1;
    char m_f2;
    char m_pad0[3];
    int m_f3;
    void set1(const int &v) { m_f1 = v; }
    void set2(const char &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
};

struct M0852639c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0852639c m_data;
};

M0852639c *create0852639c_0(void *x, const CHBStubClient *c) __asm__("FUN_08525ae8");

class S0852639c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0852639c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    char m_v2;
    char m_pad1[3];
    int m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S0852639c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[25];
        int n = 25;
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
        M0852639c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0852639c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000001:
            if (m_s1 == 2) {
                m = create0852639c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000000:
            if (m_s2 == 2) {
                m = create0852639c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0852639c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D085274f4 {
};

struct M085274f4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D085274f4 m_data;
};

M085274f4 *create085274f4_0(void *x, const CHBStubClient *c) __asm__("FUN_0852737c");

class S085274f4 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_085274f4");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S085274f4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[8];
        int n = 8;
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
        M085274f4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create085274f4_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08529224 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M08529224 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08529224 m_data;
};

M08529224 *create08529224_0(void *x, const CHBStubClient *c) __asm__("FUN_08528fc4");

class S08529224 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08529224");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S08529224::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[11];
        int n = 11;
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
        M08529224 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08529224_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08529224_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08537cb0 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M08537cb0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08537cb0 m_data;
};

M08537cb0 *create08537cb0_0(void *x, const CHBStubClient *c) __asm__("FUN_08537710");

class S08537cb0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08537cb0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S08537cb0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[13];
        int n = 13;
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
        M08537cb0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08537cb0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08537cb0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0853c018_085393c0 {
    V0853c018_085393c0 & operator=(const V0853c018_085393c0 &o) __asm__("FUN_085393c0");
    char m_0[8];
};

struct V0853c018_08539438 {
    V0853c018_08539438 & operator=(const V0853c018_08539438 &o) __asm__("FUN_08539438");
    char m_0[8];
};

struct V0853c018_085395a8 {
    V0853c018_085395a8 & operator=(const V0853c018_085395a8 &o) __asm__("FUN_085395a8");
    char m_0[292];
};

struct V0853c018_08539a3a {
    V0853c018_08539a3a & operator=(const V0853c018_08539a3a &o) __asm__("FUN_08539a3a");
    char m_0[20];
};

struct D0853c018 {
    int m_f1;
    int m_f2;
    V0853c018_08539438 m_f3;
    V0853c018_085393c0 m_f4;
    V0853c018_085395a8 m_f5;
    int m_f6;
    int m_f7;
    V0853c018_08539a3a m_f8;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const V0853c018_08539438 &v) { m_f3 = v; }
    void set4(const V0853c018_085393c0 &v) { m_f4 = v; }
    void set5(const V0853c018_085395a8 &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const V0853c018_08539a3a &v) { m_f8 = v; }
};

struct M0853c018 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0853c018 m_data;
};

M0853c018 *create0853c018_0(void *x, const CHBStubClient *c) __asm__("FUN_0853a984");

class S0853c018 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0853c018");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    V0853c018_08539438 m_v3;
    V0853c018_085393c0 m_v4;
    V0853c018_085395a8 m_v5;
    int m_v6;
    int m_v7;
    V0853c018_08539a3a m_v8;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
};

void S0853c018::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[48];
        int n = 48;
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
        M0853c018 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0853c018_0(this, &client);
            m->set(value());
            break;
        case 0xc0000002:
            if (m_s1 == 2) {
                m = create0853c018_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000000:
            if (m_s2 == 2) {
                m = create0853c018_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000003:
            if (m_s3 == 2) {
                m = create0853c018_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000001:
            if (m_s4 == 2) {
                m = create0853c018_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0853c018_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0853c018_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create0853c018_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create0853c018_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0853f07c {
};

struct M0853f07c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0853f07c m_data;
};

M0853f07c *create0853f07c_0(void *x, const CHBStubClient *c) __asm__("FUN_0853f03c");

class S0853f07c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0853f07c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0853f07c::notify(const CNotifyRequest &msg)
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
        M0853f07c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0853f07c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D085429b4 {
};

struct M085429b4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D085429b4 m_data;
};

M085429b4 *create085429b4_0(void *x, const CHBStubClient *c) __asm__("FUN_085428d8");

class S085429b4 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_085429b4");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S085429b4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M085429b4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create085429b4_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08554a88_080641d0 {
    V08554a88_080641d0 & operator=(const V08554a88_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V08554a88_m44 {
    char m_0[44];
};

struct D08554a88 {
    int m_f1;
    short m_f2;
    char m_pad0[2];
    V08554a88_080641d0 m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    short m_f8;
    char m_pad1[2];
    V08554a88_m44 m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    void set1(const int &v) { m_f1 = v; }
    void set2(const short &v) { m_f2 = v; }
    void set3(const V08554a88_080641d0 &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const short &v) { m_f8 = v; }
    void set9(const V08554a88_m44 &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
};

struct M08554a88 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08554a88 m_data;
};

M08554a88 *create08554a88_0(void *x, const CHBStubClient *c) __asm__("FUN_085543dc");

class S08554a88 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08554a88");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    short m_v2;
    char m_pad1[2];
    V08554a88_080641d0 m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    short m_v8;
    char m_pad2[2];
    V08554a88_m44 m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
};

void S08554a88::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[23];
        int n = 23;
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
        M08554a88 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08554a88_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000004:
            if (m_s4 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create08554a88_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D085f1b44 {
    short m_f1;
    char m_pad0[2];
    int m_f2;
    int m_f3;
    int m_f4;
    short m_f5;
    short m_f6;
    int m_f7;
    short m_f8;
    void set1(const short &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const short &v) { m_f5 = v; }
    void set6(const short &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const short &v) { m_f8 = v; }
};

struct M085f1b44 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D085f1b44 m_data;
};

M085f1b44 *create085f1b44_0(void *x, const CHBStubClient *c) __asm__("FUN_085f15b0");

class S085f1b44 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_085f1b44");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    short m_v1;
    char m_pad1[2];
    int m_v2;
    int m_v3;
    int m_v4;
    short m_v5;
    short m_v6;
    int m_v7;
    short m_v8;
    char m_pad2[2];
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
};

void S085f1b44::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[14];
        int n = 14;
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
        M085f1b44 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create085f1b44_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create085f1b44_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create085f1b44_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create085f1b44_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create085f1b44_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create085f1b44_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create085f1b44_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create085f1b44_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create085f1b44_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D085f275c {
};

struct M085f275c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D085f275c m_data;
};

M085f275c *create085f275c_0(void *x, const CHBStubClient *c) __asm__("FUN_085f271c");

class S085f275c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_085f275c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S085f275c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[2];
        int n = 2;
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
        M085f275c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create085f275c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D085f3260 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M085f3260 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D085f3260 m_data;
};

M085f3260 *create085f3260_0(void *x, const CHBStubClient *c) __asm__("FUN_085f30d4");

class S085f3260 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_085f3260");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S085f3260::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[10];
        int n = 10;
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
        M085f3260 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create085f3260_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create085f3260_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D085f50f8 {
};

struct M085f50f8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D085f50f8 m_data;
};

M085f50f8 *create085f50f8_0(void *x, const CHBStubClient *c) __asm__("FUN_085f4928");

class S085f50f8 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_085f50f8");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S085f50f8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[33];
        int n = 33;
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
        M085f50f8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create085f50f8_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V085f8804_085f8558 {
    V085f8804_085f8558 & operator=(const V085f8804_085f8558 &o) __asm__("FUN_085f8558");
    char m_0[20];
};

struct V085f8804_085f862c {
    V085f8804_085f862c & operator=(const V085f8804_085f862c &o) __asm__("FUN_085f862c");
    char m_0[20];
};

struct D085f8804 {
    V085f8804_085f8558 m_f1;
    V085f8804_085f862c m_f2;
    void set1(const V085f8804_085f8558 &v) { m_f1 = v; }
    void set2(const V085f8804_085f862c &v) { m_f2 = v; }
};

struct M085f8804 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D085f8804 m_data;
};

M085f8804 *create085f8804_0(void *x, const CHBStubClient *c) __asm__("FUN_085f7d10");

class S085f8804 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_085f8804");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V085f8804_085f8558 m_v1;
    V085f8804_085f862c m_v2;
    int m_s1;
    int m_s2;
};

void S085f8804::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[12];
        int n = 12;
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
        M085f8804 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create085f8804_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create085f8804_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create085f8804_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D085f9f60 {
};

struct M085f9f60 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D085f9f60 m_data;
};

M085f9f60 *create085f9f60_0(void *x, const CHBStubClient *c) __asm__("FUN_085f9ccc");

class S085f9f60 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_085f9f60");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S085f9f60::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M085f9f60 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create085f9f60_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V086bf154_080641d0 {
    V086bf154_080641d0 & operator=(const V086bf154_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V086bf154_08607d54 {
    V086bf154_08607d54 & operator=(const V086bf154_08607d54 &o) __asm__("FUN_08607d54");
    char m_0[36];
};

struct D086bf154 {
    V086bf154_08607d54 m_f1;
    V086bf154_080641d0 m_f2;
    V086bf154_08607d54 m_f3;
    void set1(const V086bf154_08607d54 &v) { m_f1 = v; }
    void set2(const V086bf154_080641d0 &v) { m_f2 = v; }
    void set3(const V086bf154_08607d54 &v) { m_f3 = v; }
};

struct M086bf154 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D086bf154 m_data;
};

M086bf154 *create086bf154_0(void *x, const CHBStubClient *c) __asm__("FUN_086bede4");

class S086bf154 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_086bf154");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V086bf154_08607d54 m_v1;
    V086bf154_080641d0 m_v2;
    V086bf154_08607d54 m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S086bf154::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[11];
        int n = 11;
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
        M086bf154 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create086bf154_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create086bf154_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create086bf154_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create086bf154_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D086bf88c {
};

struct M086bf88c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D086bf88c m_data;
};

M086bf88c *create086bf88c_0(void *x, const CHBStubClient *c) __asm__("FUN_086bf84c");

class S086bf88c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_086bf88c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S086bf88c::notify(const CNotifyRequest &msg)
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
        M086bf88c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create086bf88c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V086c2730_080b1208 {
    V086c2730_080b1208 & operator=(const V086c2730_080b1208 &o) __asm__("FUN_080b1208");
    char m_0[16];
};

struct D086c2730 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    V086c2730_080b1208 m_f5;
    V086c2730_080b1208 m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const V086c2730_080b1208 &v) { m_f5 = v; }
    void set6(const V086c2730_080b1208 &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
};

struct M086c2730 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D086c2730 m_data;
};

M086c2730 *create086c2730_0(void *x, const CHBStubClient *c) __asm__("FUN_086c175c");

class S086c2730 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_086c2730");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    V086c2730_080b1208 m_v5;
    V086c2730_080b1208 m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
};

void S086c2730::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[47];
        int n = 47;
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
        M086c2730 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create086c2730_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000003:
            if (m_s2 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000004:
            if (m_s3 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000001:
            if (m_s5 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000007:
            if (m_s7 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000006:
            if (m_s8 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create086c2730_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D087035c8 {
};

struct M087035c8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D087035c8 m_data;
};

M087035c8 *create087035c8_0(void *x, const CHBStubClient *c) __asm__("FUN_08703588");

class S087035c8 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_087035c8");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S087035c8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M087035c8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create087035c8_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08705668 {
};

struct M08705668 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08705668 m_data;
};

M08705668 *create08705668_0(void *x, const CHBStubClient *c) __asm__("FUN_0870557c");

class S08705668 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08705668");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08705668::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[5];
        int n = 5;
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
        M08705668 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08705668_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08707dc0_0870790a {
    V08707dc0_0870790a & operator=(const V08707dc0_0870790a &o) __asm__("FUN_0870790a");
    char m_0[12];
};

struct V08707dc0_08707966 {
    V08707dc0_08707966 & operator=(const V08707dc0_08707966 &o) __asm__("FUN_08707966");
    char m_0[12];
};

struct D08707dc0 {
    V08707dc0_0870790a m_f1;
    V08707dc0_08707966 m_f2;
    void set1(const V08707dc0_0870790a &v) { m_f1 = v; }
    void set2(const V08707dc0_08707966 &v) { m_f2 = v; }
};

struct M08707dc0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08707dc0 m_data;
};

M08707dc0 *create08707dc0_0(void *x, const CHBStubClient *c) __asm__("FUN_08707c50");

class S08707dc0 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08707dc0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08707dc0_0870790a m_v1;
    V08707dc0_08707966 m_v2;
    int m_s1;
    int m_s2;
};

void S08707dc0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[5];
        int n = 5;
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
        M08707dc0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08707dc0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08707dc0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08707dc0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0870dbc0_080641d0 {
    V0870dbc0_080641d0 & operator=(const V0870dbc0_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V0870dbc0_08086194 {
    V0870dbc0_08086194 & operator=(const V0870dbc0_08086194 &o) __asm__("FUN_08086194");
    char m_0[16];
};

struct V0870dbc0_080b1208 {
    V0870dbc0_080b1208 & operator=(const V0870dbc0_080b1208 &o) __asm__("FUN_080b1208");
    char m_0[16];
};

struct V0870dbc0_08170154 {
    V0870dbc0_08170154 & operator=(const V0870dbc0_08170154 &o) __asm__("FUN_08170154");
    char m_0[24];
};

struct V0870dbc0_0832d5f8 {
    V0870dbc0_0832d5f8 & operator=(const V0870dbc0_0832d5f8 &o) __asm__("FUN_0832d5f8");
    char m_0[16];
};

struct V0870dbc0_085655c4 {
    V0870dbc0_085655c4 & operator=(const V0870dbc0_085655c4 &o) __asm__("FUN_085655c4");
    char m_0[104];
};

struct V0870dbc0_0856acd0 {
    V0870dbc0_0856acd0 & operator=(const V0870dbc0_0856acd0 &o) __asm__("FUN_0856acd0");
    char m_0[140];
};

struct V0870dbc0_0856bac4 {
    V0870dbc0_0856bac4 & operator=(const V0870dbc0_0856bac4 &o) __asm__("FUN_0856bac4");
    char m_0[28];
};

struct V0870dbc0_08579178 {
    V0870dbc0_08579178 & operator=(const V0870dbc0_08579178 &o) __asm__("FUN_08579178");
    char m_0[20];
};

struct V0870dbc0_085cc43c {
    V0870dbc0_085cc43c & operator=(const V0870dbc0_085cc43c &o) __asm__("FUN_085cc43c");
    char m_0[16];
};

struct V0870dbc0_08709158 {
    V0870dbc0_08709158 & operator=(const V0870dbc0_08709158 &o) __asm__("FUN_08709158");
    char m_0[4];
};

struct V0870dbc0_0870c2e0 {
    V0870dbc0_0870c2e0 & operator=(const V0870dbc0_0870c2e0 &o) __asm__("FUN_0870c2e0");
    char m_0[84];
};

struct V0870dbc0_0870c320 {
    V0870dbc0_0870c320 & operator=(const V0870dbc0_0870c320 &o) __asm__("FUN_0870c320");
    char m_0[164];
};

struct V0870dbc0_0870d73c {
    V0870dbc0_0870d73c & operator=(const V0870dbc0_0870d73c &o) __asm__("FUN_0870d73c");
    char m_0[64];
};

struct V0870dbc0_0870d810 {
    V0870dbc0_0870d810 & operator=(const V0870dbc0_0870d810 &o) __asm__("FUN_0870d810");
    char m_0[32];
};

struct V0870dbc0_0870d8e4 {
    V0870dbc0_0870d8e4 & operator=(const V0870dbc0_0870d8e4 &o) __asm__("FUN_0870d8e4");
    char m_0[20];
};

struct V0870dbc0_0870d9b8 {
    V0870dbc0_0870d9b8 & operator=(const V0870dbc0_0870d9b8 &o) __asm__("FUN_0870d9b8");
    char m_0[56];
};

struct V0870dbc0_0870daa8 {
    V0870dbc0_0870daa8 & operator=(const V0870dbc0_0870daa8 &o) __asm__("FUN_0870daa8");
    char m_0[136];
};

struct V0870dbc0_0870db80 {
    V0870dbc0_0870db80 & operator=(const V0870dbc0_0870db80 &o) __asm__("FUN_0870db80");
    char m_0[36];
};

struct V0870dbc0_m16 {
    char m_0[16];
};

struct V0870dbc0_m20 {
    char m_0[20];
};

struct V0870dbc0_w2 {
    int m_0[2];
};

struct D0870dbc0 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    V0870dbc0_08170154 m_f8;
    V0870dbc0_08170154 m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    V0870dbc0_0856acd0 m_f13;
    V0870dbc0_w2 m_f14;
    V0870dbc0_080641d0 m_f15;
    char m_f16;
    char m_pad0[3];
    int m_f17;
    V0870dbc0_0870d73c m_f18;
    int m_f19;
    int m_f20;
    V0870dbc0_080641d0 m_f21;
    V0870dbc0_w2 m_f22;
    V0870dbc0_0870d810 m_f23;
    V0870dbc0_0870d810 m_f24;
    V0870dbc0_0870daa8 m_f25;
    V0870dbc0_08579178 m_f26;
    int m_f27;
    V0870dbc0_m20 m_f28;
    V0870dbc0_085655c4 m_f29;
    int m_f30;
    int m_f31;
    V0870dbc0_0832d5f8 m_f32;
    int m_f33;
    V0870dbc0_08709158 m_f34;
    V0870dbc0_08086194 m_f35;
    int m_f36;
    V0870dbc0_0870d810 m_f37;
    V0870dbc0_0856acd0 m_f38;
    int m_f39;
    V0870dbc0_0856acd0 m_f40;
    int m_f41;
    V0870dbc0_0870c2e0 m_f42;
    V0870dbc0_0870c320 m_f43;
    V0870dbc0_080641d0 m_f44;
    V0870dbc0_085cc43c m_f45;
    int m_f46;
    V0870dbc0_0870d8e4 m_f47;
    V0870dbc0_0870db80 m_f48;
    int m_f49;
    int m_f50;
    int m_f51;
    V0870dbc0_080b1208 m_f52;
    V0870dbc0_080b1208 m_f53;
    V0870dbc0_080641d0 m_f54;
    int m_f55;
    V0870dbc0_0870d9b8 m_f56;
    V0870dbc0_m16 m_f57;
    V0870dbc0_080641d0 m_f58;
    V0870dbc0_0856bac4 m_f59;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const V0870dbc0_08170154 &v) { m_f8 = v; }
    void set9(const V0870dbc0_08170154 &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const V0870dbc0_0856acd0 &v) { m_f13 = v; }
    void set14(const V0870dbc0_w2 &v) { m_f14 = v; }
    void set15(const V0870dbc0_080641d0 &v) { m_f15 = v; }
    void set16(const char &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const V0870dbc0_0870d73c &v) { m_f18 = v; }
    void set19(const int &v) { m_f19 = v; }
    void set20(const int &v) { m_f20 = v; }
    void set21(const V0870dbc0_080641d0 &v) { m_f21 = v; }
    void set22(const V0870dbc0_w2 &v) { m_f22 = v; }
    void set23(const V0870dbc0_0870d810 &v) { m_f23 = v; }
    void set24(const V0870dbc0_0870d810 &v) { m_f24 = v; }
    void set25(const V0870dbc0_0870daa8 &v) { m_f25 = v; }
    void set26(const V0870dbc0_08579178 &v) { m_f26 = v; }
    void set27(const int &v) { m_f27 = v; }
    void set28(const V0870dbc0_m20 &v) { m_f28 = v; }
    void set29(const V0870dbc0_085655c4 &v) { m_f29 = v; }
    void set30(const int &v) { m_f30 = v; }
    void set31(const int &v) { m_f31 = v; }
    void set32(const V0870dbc0_0832d5f8 &v) { m_f32 = v; }
    void set33(const int &v) { m_f33 = v; }
    void set34(const V0870dbc0_08709158 &v) { m_f34 = v; }
    void set35(const V0870dbc0_08086194 &v) { m_f35 = v; }
    void set36(const int &v) { m_f36 = v; }
    void set37(const V0870dbc0_0870d810 &v) { m_f37 = v; }
    void set38(const V0870dbc0_0856acd0 &v) { m_f38 = v; }
    void set39(const int &v) { m_f39 = v; }
    void set40(const V0870dbc0_0856acd0 &v) { m_f40 = v; }
    void set41(const int &v) { m_f41 = v; }
    void set42(const V0870dbc0_0870c2e0 &v) { m_f42 = v; }
    void set43(const V0870dbc0_0870c320 &v) { m_f43 = v; }
    void set44(const V0870dbc0_080641d0 &v) { m_f44 = v; }
    void set45(const V0870dbc0_085cc43c &v) { m_f45 = v; }
    void set46(const int &v) { m_f46 = v; }
    void set47(const V0870dbc0_0870d8e4 &v) { m_f47 = v; }
    void set48(const V0870dbc0_0870db80 &v) { m_f48 = v; }
    void set49(const int &v) { m_f49 = v; }
    void set50(const int &v) { m_f50 = v; }
    void set51(const int &v) { m_f51 = v; }
    void set52(const V0870dbc0_080b1208 &v) { m_f52 = v; }
    void set53(const V0870dbc0_080b1208 &v) { m_f53 = v; }
    void set54(const V0870dbc0_080641d0 &v) { m_f54 = v; }
    void set55(const int &v) { m_f55 = v; }
    void set56(const V0870dbc0_0870d9b8 &v) { m_f56 = v; }
    void set57(const V0870dbc0_m16 &v) { m_f57 = v; }
    void set58(const V0870dbc0_080641d0 &v) { m_f58 = v; }
    void set59(const V0870dbc0_0856bac4 &v) { m_f59 = v; }
};

struct M0870dbc0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0870dbc0 m_data;
};

M0870dbc0 *create0870dbc0_0(void *x, const CHBStubClient *c) __asm__("FUN_0870a05c");

class S0870dbc0 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0870dbc0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    V0870dbc0_08170154 m_v8;
    V0870dbc0_08170154 m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    V0870dbc0_0856acd0 m_v13;
    V0870dbc0_w2 m_v14;
    V0870dbc0_080641d0 m_v15;
    char m_v16;
    char m_pad1[3];
    int m_v17;
    V0870dbc0_0870d73c m_v18;
    int m_v19;
    int m_v20;
    V0870dbc0_080641d0 m_v21;
    V0870dbc0_w2 m_v22;
    V0870dbc0_0870d810 m_v23;
    V0870dbc0_0870d810 m_v24;
    V0870dbc0_0870daa8 m_v25;
    V0870dbc0_08579178 m_v26;
    int m_v27;
    V0870dbc0_m20 m_v28;
    V0870dbc0_085655c4 m_v29;
    int m_v30;
    int m_v31;
    V0870dbc0_0832d5f8 m_v32;
    int m_v33;
    V0870dbc0_08709158 m_v34;
    V0870dbc0_08086194 m_v35;
    int m_v36;
    V0870dbc0_0870d810 m_v37;
    V0870dbc0_0856acd0 m_v38;
    int m_v39;
    V0870dbc0_0856acd0 m_v40;
    int m_v41;
    V0870dbc0_0870c2e0 m_v42;
    V0870dbc0_0870c320 m_v43;
    V0870dbc0_080641d0 m_v44;
    V0870dbc0_085cc43c m_v45;
    int m_v46;
    V0870dbc0_0870d8e4 m_v47;
    V0870dbc0_0870db80 m_v48;
    int m_v49;
    int m_v50;
    int m_v51;
    V0870dbc0_080b1208 m_v52;
    V0870dbc0_080b1208 m_v53;
    V0870dbc0_080641d0 m_v54;
    int m_v55;
    V0870dbc0_0870d9b8 m_v56;
    V0870dbc0_m16 m_v57;
    V0870dbc0_080641d0 m_v58;
    V0870dbc0_0856bac4 m_v59;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
    int m_s27;
    int m_s28;
    int m_s29;
    int m_s30;
    int m_s31;
    int m_s32;
    int m_s33;
    int m_s34;
    int m_s35;
    int m_s36;
    int m_s37;
    int m_s38;
    int m_s39;
    int m_s40;
    int m_s41;
    int m_s42;
    int m_s43;
    int m_s44;
    int m_s45;
    int m_s46;
    int m_s47;
    int m_s48;
    int m_s49;
    int m_s50;
    int m_s51;
    int m_s52;
    int m_s53;
    int m_s54;
    int m_s55;
    int m_s56;
    int m_s57;
    int m_s58;
    int m_s59;
};

void S0870dbc0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[194];
        int n = 194;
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
        M0870dbc0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0870dbc0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000011:
            if (m_s1 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000010:
            if (m_s2 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc000000f:
            if (m_s3 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc000000e:
            if (m_s4 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000014:
            if (m_s5 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000013:
            if (m_s6 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000012:
            if (m_s7 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000016:
            if (m_s8 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000004:
            if (m_s9 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc000000c:
            if (m_s10 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000000:
            if (m_s11 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000007:
            if (m_s12 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000005:
            if (m_s13 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000015:
            if (m_s14 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc0000003:
            if (m_s15 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc0000006:
            if (m_s16 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000000b:
            if (m_s17 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000008:
            if (m_s18 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000001:
            if (m_s19 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc000000a:
            if (m_s20 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000002:
            if (m_s21 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000009:
            if (m_s22 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc000001f:
            if (m_s23 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000020:
            if (m_s24 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000021:
            if (m_s25 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc0000018:
            if (m_s26 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        case 0xc000001d:
            if (m_s27 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set27(m_v27);
            }
            break;
        case 0xc0000017:
            if (m_s28 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set28(m_v28);
            }
            break;
        case 0xc000000d:
            if (m_s29 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set29(m_v29);
            }
            break;
        case 0xc0000019:
            if (m_s30 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set30(m_v30);
            }
            break;
        case 0xc000001a:
            if (m_s31 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set31(m_v31);
            }
            break;
        case 0xc000001b:
            if (m_s32 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set32(m_v32);
            }
            break;
        case 0xc000001c:
            if (m_s33 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set33(m_v33);
            }
            break;
        case 0xc000001e:
            if (m_s34 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set34(m_v34);
            }
            break;
        case 0xc0000022:
            if (m_s35 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set35(m_v35);
            }
            break;
        case 0xc0000023:
            if (m_s36 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set36(m_v36);
            }
            break;
        case 0xc0000024:
            if (m_s37 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set37(m_v37);
            }
            break;
        case 0xc0000025:
            if (m_s38 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set38(m_v38);
            }
            break;
        case 0xc0000026:
            if (m_s39 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set39(m_v39);
            }
            break;
        case 0xc0000027:
            if (m_s40 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set40(m_v40);
            }
            break;
        case 0xc0000028:
            if (m_s41 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set41(m_v41);
            }
            break;
        case 0xc0000029:
            if (m_s42 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set42(m_v42);
            }
            break;
        case 0xc000002a:
            if (m_s43 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set43(m_v43);
            }
            break;
        case 0xc000002b:
            if (m_s44 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set44(m_v44);
            }
            break;
        case 0xc000002c:
            if (m_s45 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set45(m_v45);
            }
            break;
        case 0xc000002d:
            if (m_s46 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set46(m_v46);
            }
            break;
        case 0xc000002e:
            if (m_s47 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set47(m_v47);
            }
            break;
        case 0xc000002f:
            if (m_s48 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set48(m_v48);
            }
            break;
        case 0xc0000030:
            if (m_s49 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set49(m_v49);
            }
            break;
        case 0xc0000031:
            if (m_s50 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set50(m_v50);
            }
            break;
        case 0xc0000032:
            if (m_s51 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set51(m_v51);
            }
            break;
        case 0xc0000033:
            if (m_s52 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set52(m_v52);
            }
            break;
        case 0xc0000034:
            if (m_s53 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set53(m_v53);
            }
            break;
        case 0xc0000035:
            if (m_s54 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set54(m_v54);
            }
            break;
        case 0xc0000036:
            if (m_s55 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set55(m_v55);
            }
            break;
        case 0xc0000037:
            if (m_s56 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set56(m_v56);
            }
            break;
        case 0xc0000038:
            if (m_s57 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set57(m_v57);
            }
            break;
        case 0xc0000039:
            if (m_s58 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set58(m_v58);
            }
            break;
        case 0xc000003a:
            if (m_s59 == 2) {
                m = create0870dbc0_0(this, &client);
                m->m_data.set59(m_v59);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V087208c0_080641d0 {
    V087208c0_080641d0 & operator=(const V087208c0_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct D087208c0 {
    V087208c0_080641d0 m_f1;
    void set1(const V087208c0_080641d0 &v) { m_f1 = v; }
};

struct M087208c0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D087208c0 m_data;
};

M087208c0 *create087208c0_0(void *x, const CHBStubClient *c) __asm__("FUN_0871fcec");

class S087208c0 {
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
    void notify(const CNotifyRequest &msg) __asm__("FUN_087208c0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V087208c0_080641d0 m_v1;
    int m_s1;
};

void S087208c0::notify(const CNotifyRequest &msg)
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
        M087208c0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create087208c0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create087208c0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0872384c {
};

struct M0872384c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0872384c m_data;
};

M0872384c *create0872384c_0(void *x, const CHBStubClient *c) __asm__("FUN_087232b8");

class S0872384c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0872384c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0872384c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[13];
        int n = 13;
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
        M0872384c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0872384c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08726544_080b1208 {
    V08726544_080b1208 & operator=(const V08726544_080b1208 &o) __asm__("FUN_080b1208");
    char m_0[16];
};

struct V08726544_0861f1d8 {
    V08726544_0861f1d8 & operator=(const V08726544_0861f1d8 &o) __asm__("FUN_0861f1d8");
    char m_0[20];
};

struct V08726544_087253cc {
    V08726544_087253cc & operator=(const V08726544_087253cc &o) __asm__("FUN_087253cc");
    char m_0[8];
};

struct D08726544 {
    V08726544_087253cc m_f1;
    V08726544_0861f1d8 m_f2;
    int m_f3;
    V08726544_080b1208 m_f4;
    int m_f5;
    V08726544_080b1208 m_f6;
    void set1(const V08726544_087253cc &v) { m_f1 = v; }
    void set2(const V08726544_0861f1d8 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V08726544_080b1208 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V08726544_080b1208 &v) { m_f6 = v; }
};

struct M08726544 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08726544 m_data;
};

M08726544 *create08726544_0(void *x, const CHBStubClient *c) __asm__("FUN_08725cc4");

class S08726544 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08726544");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08726544_087253cc m_v1;
    V08726544_0861f1d8 m_v2;
    int m_v3;
    V08726544_080b1208 m_v4;
    int m_v5;
    V08726544_080b1208 m_v6;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
};

void S08726544::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[14];
        int n = 14;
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
        M08726544 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08726544_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08726544_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08726544_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08726544_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08726544_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08726544_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create08726544_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0872b4c8_080641d0 {
    V0872b4c8_080641d0 & operator=(const V0872b4c8_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V0872b4c8_0832d5f8 {
    V0872b4c8_0832d5f8 & operator=(const V0872b4c8_0832d5f8 &o) __asm__("FUN_0832d5f8");
    char m_0[16];
};

struct V0872b4c8_08728218 {
    V0872b4c8_08728218 & operator=(const V0872b4c8_08728218 &o) __asm__("FUN_08728218");
    char m_0[36];
};

struct V0872b4c8_0872ac54 {
    V0872b4c8_0872ac54 & operator=(const V0872b4c8_0872ac54 &o) __asm__("FUN_0872ac54");
    char m_0[20];
};

struct D0872b4c8 {
    V0872b4c8_0872ac54 m_f1;
    V0872b4c8_0832d5f8 m_f2;
    V0872b4c8_0832d5f8 m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    V0872b4c8_08728218 m_f10;
    V0872b4c8_080641d0 m_f11;
    V0872b4c8_08728218 m_f12;
    char m_f13;
    void set1(const V0872b4c8_0872ac54 &v) { m_f1 = v; }
    void set2(const V0872b4c8_0832d5f8 &v) { m_f2 = v; }
    void set3(const V0872b4c8_0832d5f8 &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const V0872b4c8_08728218 &v) { m_f10 = v; }
    void set11(const V0872b4c8_080641d0 &v) { m_f11 = v; }
    void set12(const V0872b4c8_08728218 &v) { m_f12 = v; }
    void set13(const char &v) { m_f13 = v; }
};

struct M0872b4c8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0872b4c8 m_data;
};

M0872b4c8 *create0872b4c8_0(void *x, const CHBStubClient *c) __asm__("FUN_087297f4");

class S0872b4c8 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0872b4c8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0872b4c8_0872ac54 m_v1;
    V0872b4c8_0832d5f8 m_v2;
    V0872b4c8_0832d5f8 m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    V0872b4c8_08728218 m_v10;
    V0872b4c8_080641d0 m_v11;
    V0872b4c8_08728218 m_v12;
    char m_v13;
    char m_pad1[3];
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
};

void S0872b4c8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[66];
        int n = 66;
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
        M0872b4c8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0872b4c8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000005:
            if (m_s4 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000004:
            if (m_s6 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc000000b:
            if (m_s10 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000009:
            if (m_s11 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000a:
            if (m_s12 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create0872b4c8_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0872f044_080b1208 {
    V0872f044_080b1208 & operator=(const V0872f044_080b1208 &o) __asm__("FUN_080b1208");
    char m_0[16];
};

struct V0872f044_0872e990 {
    V0872f044_0872e990 & operator=(const V0872f044_0872e990 &o) __asm__("FUN_0872e990");
    char m_0[16];
};

struct V0872f044_0872eb58 {
    V0872f044_0872eb58 & operator=(const V0872f044_0872eb58 &o) __asm__("FUN_0872eb58");
    char m_0[56];
};

struct V0872f044_0872ec68 {
    V0872f044_0872ec68 & operator=(const V0872f044_0872ec68 &o) __asm__("FUN_0872ec68");
    char m_0[68];
};

struct D0872f044 {
    V0872f044_0872ec68 m_f1;
    V0872f044_0872eb58 m_f2;
    int m_f3;
    V0872f044_0872e990 m_f4;
    int m_f5;
    V0872f044_080b1208 m_f6;
    int m_f7;
    void set1(const V0872f044_0872ec68 &v) { m_f1 = v; }
    void set2(const V0872f044_0872eb58 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V0872f044_0872e990 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V0872f044_080b1208 &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
};

struct M0872f044 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0872f044 m_data;
};

M0872f044 *create0872f044_0(void *x, const CHBStubClient *c) __asm__("FUN_0872e69c");

class S0872f044 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0872f044");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0872f044_0872ec68 m_v1;
    V0872f044_0872eb58 m_v2;
    int m_v3;
    V0872f044_0872e990 m_v4;
    int m_v5;
    V0872f044_080b1208 m_v6;
    int m_v7;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
};

void S0872f044::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[18];
        int n = 18;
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
        M0872f044 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0872f044_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0872f044_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0872f044_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0872f044_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0872f044_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0872f044_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0872f044_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create0872f044_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0876b074 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    char m_f7;
    char m_f8;
    char m_pad0[2];
    int m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    int m_f13;
    int m_f14;
    char m_f15;
    char m_f16;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const char &v) { m_f7 = v; }
    void set8(const char &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const char &v) { m_f15 = v; }
    void set16(const char &v) { m_f16 = v; }
};

struct M0876b074 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0876b074 m_data;
};

M0876b074 *create0876b074_0(void *x, const CHBStubClient *c) __asm__("FUN_0876a798");

class S0876b074 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0876b074");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    char m_v7;
    char m_v8;
    char m_pad1[2];
    int m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    int m_v13;
    int m_v14;
    char m_v15;
    char m_v16;
    char m_pad2[2];
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
};

void S0876b074::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[45];
        int n = 45;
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
        M0876b074 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0876b074_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000d:
            if (m_s14 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000e:
            if (m_s15 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000f:
            if (m_s16 == 2) {
                m = create0876b074_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D088d280c {
};

struct M088d280c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D088d280c m_data;
};

M088d280c *create088d280c_0(void *x, const CHBStubClient *c) __asm__("FUN_088d27cc");

class S088d280c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_088d280c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S088d280c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M088d280c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create088d280c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D088d3988 {
};

struct M088d3988 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D088d3988 m_data;
};

M088d3988 *create088d3988_0(void *x, const CHBStubClient *c) __asm__("FUN_088d3824");

class S088d3988 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_088d3988");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S088d3988::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M088d3988 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create088d3988_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0896938c {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M0896938c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0896938c m_data;
};

M0896938c *create0896938c_0(void *x, const CHBStubClient *c) __asm__("FUN_08968f5c");

class S0896938c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0896938c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S0896938c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[12];
        int n = 12;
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
        M0896938c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0896938c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0896938c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V089c2ba0_089be2c0 {
    V089c2ba0_089be2c0 & operator=(const V089c2ba0_089be2c0 &o) __asm__("FUN_089be2c0");
    char m_0[20];
};

struct V089c2ba0_089be410 {
    V089c2ba0_089be410 & operator=(const V089c2ba0_089be410 &o) __asm__("FUN_089be410");
    char m_0[72];
};

struct D089c2ba0 {
    V089c2ba0_089be2c0 m_f1;
    int m_f2;
    V089c2ba0_089be410 m_f3;
    int m_f4;
    void set1(const V089c2ba0_089be2c0 &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const V089c2ba0_089be410 &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
};

struct M089c2ba0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D089c2ba0 m_data;
};

M089c2ba0 *create089c2ba0_0(void *x, const CHBStubClient *c) __asm__("FUN_089c21fc");

class S089c2ba0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_089c2ba0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V089c2ba0_089be2c0 m_v1;
    int m_v2;
    V089c2ba0_089be410 m_v3;
    int m_v4;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
};

void S089c2ba0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[13];
        int n = 13;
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
        M089c2ba0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create089c2ba0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create089c2ba0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create089c2ba0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create089c2ba0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create089c2ba0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D089c7fc4 {
};

struct M089c7fc4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D089c7fc4 m_data;
};

M089c7fc4 *create089c7fc4_0(void *x, const CHBStubClient *c) __asm__("FUN_089c7f84");

class S089c7fc4 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_089c7fc4");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S089c7fc4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[2];
        int n = 2;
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
        M089c7fc4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create089c7fc4_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D089c9430 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M089c9430 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D089c9430 m_data;
};

M089c9430 *create089c9430_0(void *x, const CHBStubClient *c) __asm__("FUN_089c92a8");

class S089c9430 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_089c9430");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S089c9430::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[5];
        int n = 5;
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
        M089c9430 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create089c9430_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create089c9430_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V089cb400_080641d0 {
    V089cb400_080641d0 & operator=(const V089cb400_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct D089cb400 {
    V089cb400_080641d0 m_f1;
    void set1(const V089cb400_080641d0 &v) { m_f1 = v; }
};

struct M089cb400 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D089cb400 m_data;
};

M089cb400 *create089cb400_0(void *x, const CHBStubClient *c) __asm__("FUN_089cb0dc");

class S089cb400 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_089cb400");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V089cb400_080641d0 m_v1;
    int m_s1;
};

void S089cb400::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[9];
        int n = 9;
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
        M089cb400 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create089cb400_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create089cb400_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D089d6c90 {
};

struct M089d6c90 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D089d6c90 m_data;
};

M089d6c90 *create089d6c90_0(void *x, const CHBStubClient *c) __asm__("FUN_089d6c50");

class S089d6c90 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_089d6c90");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S089d6c90::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[2];
        int n = 2;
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
        M089d6c90 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create089d6c90_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D089da24c {
};

struct M089da24c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D089da24c m_data;
};

M089da24c *create089da24c_0(void *x, const CHBStubClient *c) __asm__("FUN_089da20c");

class S089da24c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_089da24c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S089da24c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[2];
        int n = 2;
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
        M089da24c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create089da24c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D089dd35c {
};

struct M089dd35c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D089dd35c m_data;
};

M089dd35c *create089dd35c_0(void *x, const CHBStubClient *c) __asm__("FUN_089dd31c");

class S089dd35c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_089dd35c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S089dd35c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[2];
        int n = 2;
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
        M089dd35c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create089dd35c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D089ea3f0 {
};

struct M089ea3f0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D089ea3f0 m_data;
};

M089ea3f0 *create089ea3f0_0(void *x, const CHBStubClient *c) __asm__("FUN_089ea3b0");

class S089ea3f0 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_089ea3f0");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S089ea3f0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[2];
        int n = 2;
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
        M089ea3f0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create089ea3f0_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V089ee144_080641d0 {
    V089ee144_080641d0 & operator=(const V089ee144_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct D089ee144 {
    V089ee144_080641d0 m_f1;
    void set1(const V089ee144_080641d0 &v) { m_f1 = v; }
};

struct M089ee144 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D089ee144 m_data;
};

M089ee144 *create089ee144_0(void *x, const CHBStubClient *c) __asm__("FUN_089ede7c");

class S089ee144 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_089ee144");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V089ee144_080641d0 m_v1;
    int m_s1;
};

void S089ee144::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[9];
        int n = 9;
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
        M089ee144 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create089ee144_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create089ee144_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08c55618 {
};

struct M08c55618 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08c55618 m_data;
};

M08c55618 *create08c55618_0(void *x, const CHBStubClient *c) __asm__("FUN_08c555d8");

class S08c55618 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08c55618");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08c55618::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[2];
        int n = 2;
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
        M08c55618 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08c55618_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08c55fa0 {
};

struct M08c55fa0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08c55fa0 m_data;
};

M08c55fa0 *create08c55fa0_0(void *x, const CHBStubClient *c) __asm__("FUN_08c55f60");

class S08c55fa0 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08c55fa0");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08c55fa0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[2];
        int n = 2;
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
        M08c55fa0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08c55fa0_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08c56c28 {
    char m_f1;
    char m_pad0[3];
    int m_f2;
    void set1(const char &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
};

struct M08c56c28 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08c56c28 m_data;
};

M08c56c28 *create08c56c28_0(void *x, const CHBStubClient *c) __asm__("FUN_08c56928");

class S08c56c28 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08c56c28");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    char m_v1;
    char m_pad1[3];
    int m_v2;
    int m_s1;
    int m_s2;
};

void S08c56c28::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[10];
        int n = 10;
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
        M08c56c28 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08c56c28_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08c56c28_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08c56c28_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08c74714 {
};

struct M08c74714 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08c74714 m_data;
};

M08c74714 *create08c74714_0(void *x, const CHBStubClient *c) __asm__("FUN_08c746d4");

class S08c74714 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08c74714");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08c74714::notify(const CNotifyRequest &msg)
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
        M08c74714 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08c74714_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08d24264_08125720 {
    V08d24264_08125720 & operator=(const V08d24264_08125720 &o) __asm__("FUN_08125720");
    char m_0[60];
};

struct D08d24264 {
    int m_f1;
    short m_f2;
    char m_pad0[2];
    V08d24264_08125720 m_f3;
    void set1(const int &v) { m_f1 = v; }
    void set2(const short &v) { m_f2 = v; }
    void set3(const V08d24264_08125720 &v) { m_f3 = v; }
};

struct M08d24264 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08d24264 m_data;
};

M08d24264 *create08d24264_0(void *x, const CHBStubClient *c) __asm__("FUN_08d23e24");

class S08d24264 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08d24264");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    short m_v2;
    char m_pad1[2];
    V08d24264_08125720 m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S08d24264::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[22];
        int n = 22;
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
        M08d24264 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08d24264_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08d24264_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08d24264_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08d24264_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08d5ad24 {
};

struct M08d5ad24 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08d5ad24 m_data;
};

M08d5ad24 *create08d5ad24_0(void *x, const CHBStubClient *c) __asm__("FUN_08d5aa14");

class S08d5ad24 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08d5ad24");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08d5ad24::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[15];
        int n = 15;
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
        M08d5ad24 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08d5ad24_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08d5e7f4 {
};

struct M08d5e7f4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08d5e7f4 m_data;
};

M08d5e7f4 *create08d5e7f4_0(void *x, const CHBStubClient *c) __asm__("FUN_08d5e5f8");

class S08d5e7f4 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08d5e7f4");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08d5e7f4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[10];
        int n = 10;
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
        M08d5e7f4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08d5e7f4_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08dcda64 {
};

struct M08dcda64 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08dcda64 m_data;
};

M08dcda64 *create08dcda64_0(void *x, const CHBStubClient *c) __asm__("FUN_08dcd6e8");

class S08dcda64 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08dcda64");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08dcda64::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[10];
        int n = 10;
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
        M08dcda64 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08dcda64_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08dcf718_0834498c {
    V08dcf718_0834498c & operator=(const V08dcf718_0834498c &o) __asm__("FUN_0834498c");
    char m_0[32];
};

struct V08dcf718_w2 {
    int m_0[2];
};

struct D08dcf718 {
    int m_f1;
    int m_f2;
    int m_f3;
    V08dcf718_w2 m_f4;
    int m_f5;
    V08dcf718_0834498c m_f6;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V08dcf718_w2 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V08dcf718_0834498c &v) { m_f6 = v; }
};

struct M08dcf718 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08dcf718 m_data;
};

M08dcf718 *create08dcf718_0(void *x, const CHBStubClient *c) __asm__("FUN_08dceb88");

class S08dcf718 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08dcf718");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    V08dcf718_w2 m_v4;
    int m_v5;
    V08dcf718_0834498c m_v6;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
};

void S08dcf718::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[47];
        int n = 47;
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
        M08dcf718 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08dcf718_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08dcf718_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08dcf718_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08dcf718_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08dcf718_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08dcf718_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create08dcf718_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08dd38cc {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M08dd38cc : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08dd38cc m_data;
};

M08dd38cc *create08dd38cc_0(void *x, const CHBStubClient *c) __asm__("FUN_08dd37f4");

class S08dd38cc {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08dd38cc");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S08dd38cc::notify(const CNotifyRequest &msg)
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
        M08dd38cc *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08dd38cc_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08dd38cc_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08de77e4 {
    char m_f1;
    char m_f2;
    void set1(const char &v) { m_f1 = v; }
    void set2(const char &v) { m_f2 = v; }
};

struct M08de77e4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08de77e4 m_data;
};

M08de77e4 *create08de77e4_0(void *x, const CHBStubClient *c) __asm__("FUN_08de73a0");

class S08de77e4 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08de77e4");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    char m_v1;
    char m_v2;
    char m_pad1[2];
    int m_s1;
    int m_s2;
};

void S08de77e4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[12];
        int n = 12;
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
        M08de77e4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08de77e4_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08de77e4_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08de77e4_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08de9d94_08de90d8 {
    V08de9d94_08de90d8 & operator=(const V08de9d94_08de90d8 &o) __asm__("FUN_08de90d8");
    char m_0[4];
};

struct V08de9d94_08de9128 {
    V08de9d94_08de9128 & operator=(const V08de9d94_08de9128 &o) __asm__("FUN_08de9128");
    char m_0[8];
};

struct D08de9d94 {
    char m_f1;
    char m_pad0[3];
    int m_f2;
    V08de9d94_08de90d8 m_f3;
    V08de9d94_08de9128 m_f4;
    int m_f5;
    void set1(const char &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const V08de9d94_08de90d8 &v) { m_f3 = v; }
    void set4(const V08de9d94_08de9128 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
};

struct M08de9d94 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08de9d94 m_data;
};

M08de9d94 *create08de9d94_0(void *x, const CHBStubClient *c) __asm__("FUN_08de99d0");

class S08de9d94 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08de9d94");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    char m_v1;
    char m_pad1[3];
    int m_v2;
    V08de9d94_08de90d8 m_v3;
    V08de9d94_08de9128 m_v4;
    int m_v5;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
};

void S08de9d94::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[11];
        int n = 11;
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
        M08de9d94 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08de9d94_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08de9d94_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08de9d94_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08de9d94_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08de9d94_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08de9d94_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08dec3e0_08deb624 {
    V08dec3e0_08deb624 & operator=(const V08dec3e0_08deb624 &o) __asm__("FUN_08deb624");
    char m_0[20];
};

struct V08dec3e0_08deb700 {
    V08dec3e0_08deb700 & operator=(const V08dec3e0_08deb700 &o) __asm__("FUN_08deb700");
    char m_0[12];
};

struct D08dec3e0 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    V08dec3e0_08deb624 m_f6;
    char m_f7;
    char m_pad0[3];
    int m_f8;
    int m_f9;
    V08dec3e0_08deb700 m_f10;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V08dec3e0_08deb624 &v) { m_f6 = v; }
    void set7(const char &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const V08dec3e0_08deb700 &v) { m_f10 = v; }
};

struct M08dec3e0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08dec3e0 m_data;
};

M08dec3e0 *create08dec3e0_0(void *x, const CHBStubClient *c) __asm__("FUN_08debd3c");

class S08dec3e0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08dec3e0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    V08dec3e0_08deb624 m_v6;
    char m_v7;
    char m_pad1[3];
    int m_v8;
    int m_v9;
    V08dec3e0_08deb700 m_v10;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
};

void S08dec3e0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[18];
        int n = 18;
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
        M08dec3e0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08dec3e0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08dec3e0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08dec3e0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08dec3e0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08dec3e0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08dec3e0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create08dec3e0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000008:
            if (m_s7 == 2) {
                m = create08dec3e0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000006:
            if (m_s8 == 2) {
                m = create08dec3e0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000007:
            if (m_s9 == 2) {
                m = create08dec3e0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create08dec3e0_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08dee164 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    char m_f6;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const char &v) { m_f6 = v; }
};

struct M08dee164 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08dee164 m_data;
};

M08dee164 *create08dee164_0(void *x, const CHBStubClient *c) __asm__("FUN_08dedd50");

class S08dee164 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08dee164");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    char m_v6;
    char m_pad1[3];
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
};

void S08dee164::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[11];
        int n = 11;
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
        M08dee164 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08dee164_0(this, &client);
            m->set(value());
            break;
        case 0xc0000003:
            if (m_s1 == 2) {
                m = create08dee164_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000002:
            if (m_s2 == 2) {
                m = create08dee164_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000001:
            if (m_s3 == 2) {
                m = create08dee164_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000004:
            if (m_s4 == 2) {
                m = create08dee164_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000005:
            if (m_s5 == 2) {
                m = create08dee164_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000000:
            if (m_s6 == 2) {
                m = create08dee164_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08df23f8 {
};

struct M08df23f8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08df23f8 m_data;
};

M08df23f8 *create08df23f8_0(void *x, const CHBStubClient *c) __asm__("FUN_08df2208");

class S08df23f8 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08df23f8");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08df23f8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[8];
        int n = 8;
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
        M08df23f8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08df23f8_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08e44e20 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M08e44e20 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e44e20 m_data;
};

M08e44e20 *create08e44e20_0(void *x, const CHBStubClient *c) __asm__("FUN_08e44d34");

class S08e44e20 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e44e20");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S08e44e20::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M08e44e20 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e44e20_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e44e20_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08e4b7d4_08e4af84 {
    V08e4b7d4_08e4af84 & operator=(const V08e4b7d4_08e4af84 &o) __asm__("FUN_08e4af84");
    char m_0[8];
};

struct V08e4b7d4_08e4afe8 {
    V08e4b7d4_08e4afe8 & operator=(const V08e4b7d4_08e4afe8 &o) __asm__("FUN_08e4afe8");
    char m_0[28];
};

struct D08e4b7d4 {
    int m_f1;
    V08e4b7d4_08e4af84 m_f2;
    V08e4b7d4_08e4afe8 m_f3;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V08e4b7d4_08e4af84 &v) { m_f2 = v; }
    void set3(const V08e4b7d4_08e4afe8 &v) { m_f3 = v; }
};

struct M08e4b7d4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e4b7d4 m_data;
};

M08e4b7d4 *create08e4b7d4_0(void *x, const CHBStubClient *c) __asm__("FUN_08e4b2f0");

class S08e4b7d4 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e4b7d4");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V08e4b7d4_08e4af84 m_v2;
    V08e4b7d4_08e4afe8 m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S08e4b7d4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[15];
        int n = 15;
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
        M08e4b7d4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e4b7d4_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e4b7d4_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08e4b7d4_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08e4b7d4_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08e4d26c {
    int m_f1;
    int m_f2;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
};

struct M08e4d26c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e4d26c m_data;
};

M08e4d26c *create08e4d26c_0(void *x, const CHBStubClient *c) __asm__("FUN_08e4d0a8");

class S08e4d26c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e4d26c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_s1;
    int m_s2;
};

void S08e4d26c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[10];
        int n = 10;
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
        M08e4d26c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e4d26c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e4d26c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08e4d26c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08e4f600_081cbe30 {
    V08e4f600_081cbe30 & operator=(const V08e4f600_081cbe30 &o) __asm__("FUN_081cbe30");
    char m_0[28];
};

struct V08e4f600_081cbea4 {
    V08e4f600_081cbea4 & operator=(const V08e4f600_081cbea4 &o) __asm__("FUN_081cbea4");
    char m_0[4];
};

struct V08e4f600_081cbf18 {
    V08e4f600_081cbf18 & operator=(const V08e4f600_081cbf18 &o) __asm__("FUN_081cbf18");
    char m_0[12];
};

struct V08e4f600_081cc100 {
    V08e4f600_081cc100 & operator=(const V08e4f600_081cc100 &o) __asm__("FUN_081cc100");
    char m_0[20];
};

struct V08e4f600_081ccc2c {
    V08e4f600_081ccc2c & operator=(const V08e4f600_081ccc2c &o) __asm__("FUN_081ccc2c");
    char m_0[48];
};

struct V08e4f600_081ccc64 {
    V08e4f600_081ccc64 & operator=(const V08e4f600_081ccc64 &o) __asm__("FUN_081ccc64");
    char m_0[24];
};

struct V08e4f600_081ccc8c {
    V08e4f600_081ccc8c & operator=(const V08e4f600_081ccc8c &o) __asm__("FUN_081ccc8c");
    char m_0[24];
};

struct D08e4f600 {
    char m_f1;
    char m_pad0[3];
    V08e4f600_081cbe30 m_f2;
    V08e4f600_081ccc2c m_f3;
    V08e4f600_081ccc2c m_f4;
    V08e4f600_081ccc64 m_f5;
    V08e4f600_081ccc8c m_f6;
    V08e4f600_081cbea4 m_f7;
    char m_f8;
    char m_f9;
    char m_pad1[2];
    V08e4f600_081cc100 m_f10;
    V08e4f600_081cbf18 m_f11;
    void set1(const char &v) { m_f1 = v; }
    void set2(const V08e4f600_081cbe30 &v) { m_f2 = v; }
    void set3(const V08e4f600_081ccc2c &v) { m_f3 = v; }
    void set4(const V08e4f600_081ccc2c &v) { m_f4 = v; }
    void set5(const V08e4f600_081ccc64 &v) { m_f5 = v; }
    void set6(const V08e4f600_081ccc8c &v) { m_f6 = v; }
    void set7(const V08e4f600_081cbea4 &v) { m_f7 = v; }
    void set8(const char &v) { m_f8 = v; }
    void set9(const char &v) { m_f9 = v; }
    void set10(const V08e4f600_081cc100 &v) { m_f10 = v; }
    void set11(const V08e4f600_081cbf18 &v) { m_f11 = v; }
};

struct M08e4f600 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e4f600 m_data;
};

M08e4f600 *create08e4f600_0(void *x, const CHBStubClient *c) __asm__("FUN_08e4e8b0");

class S08e4f600 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e4f600");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    char m_v1;
    char m_pad1[3];
    V08e4f600_081cbe30 m_v2;
    V08e4f600_081ccc2c m_v3;
    V08e4f600_081ccc2c m_v4;
    V08e4f600_081ccc64 m_v5;
    V08e4f600_081ccc8c m_v6;
    V08e4f600_081cbea4 m_v7;
    char m_v8;
    char m_v9;
    char m_pad2[2];
    V08e4f600_081cc100 m_v10;
    V08e4f600_081cbf18 m_v11;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
};

void S08e4f600::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[33];
        int n = 33;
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
        M08e4f600 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e4f600_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create08e4f600_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08e50590_081ccc2c {
    V08e50590_081ccc2c & operator=(const V08e50590_081ccc2c &o) __asm__("FUN_081ccc2c");
    char m_0[48];
};

struct V08e50590_081da580 {
    V08e50590_081da580 & operator=(const V08e50590_081da580 &o) __asm__("FUN_081da580");
    char m_0[12];
};

struct D08e50590 {
    V08e50590_081ccc2c m_f1;
    char m_f2;
    char m_pad0[3];
    V08e50590_081da580 m_f3;
    void set1(const V08e50590_081ccc2c &v) { m_f1 = v; }
    void set2(const char &v) { m_f2 = v; }
    void set3(const V08e50590_081da580 &v) { m_f3 = v; }
};

struct M08e50590 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e50590 m_data;
};

M08e50590 *create08e50590_0(void *x, const CHBStubClient *c) __asm__("FUN_08e4fd64");

class S08e50590 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e50590");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08e50590_081ccc2c m_v1;
    char m_v2;
    char m_pad1[3];
    V08e50590_081da580 m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S08e50590::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[18];
        int n = 18;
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
        M08e50590 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e50590_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e50590_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08e50590_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08e50590_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08e51de8_080641d0 {
    V08e51de8_080641d0 & operator=(const V08e51de8_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V08e51de8_0807d6b4 {
    V08e51de8_0807d6b4 & operator=(const V08e51de8_0807d6b4 &o) __asm__("FUN_0807d6b4");
    char m_0[24];
};

struct V08e51de8_081cfbb4 {
    V08e51de8_081cfbb4 & operator=(const V08e51de8_081cfbb4 &o) __asm__("FUN_081cfbb4");
    char m_0[12];
};

struct V08e51de8_081cfc14 {
    V08e51de8_081cfc14 & operator=(const V08e51de8_081cfc14 &o) __asm__("FUN_081cfc14");
    char m_0[4];
};

struct V08e51de8_081cfd64 {
    V08e51de8_081cfd64 & operator=(const V08e51de8_081cfd64 &o) __asm__("FUN_081cfd64");
    char m_0[6];
};

struct V08e51de8_081cfdd0 {
    V08e51de8_081cfdd0 & operator=(const V08e51de8_081cfdd0 &o) __asm__("FUN_081cfdd0");
    char m_0[12];
};

struct V08e51de8_081cfe5c {
    V08e51de8_081cfe5c & operator=(const V08e51de8_081cfe5c &o) __asm__("FUN_081cfe5c");
    char m_0[28];
};

struct V08e51de8_081cfed4 {
    V08e51de8_081cfed4 & operator=(const V08e51de8_081cfed4 &o) __asm__("FUN_081cfed4");
    char m_0[28];
};

struct V08e51de8_081cff30 {
    V08e51de8_081cff30 & operator=(const V08e51de8_081cff30 &o) __asm__("FUN_081cff30");
    char m_0[16];
};

struct V08e51de8_081d0774 {
    V08e51de8_081d0774 & operator=(const V08e51de8_081d0774 &o) __asm__("FUN_081d0774");
    char m_0[52];
};

struct V08e51de8_081d115c {
    V08e51de8_081d115c & operator=(const V08e51de8_081d115c &o) __asm__("FUN_081d115c");
    char m_0[88];
};

struct D08e51de8 {
    V08e51de8_081cfbb4 m_f1;
    V08e51de8_080641d0 m_f2;
    V08e51de8_080641d0 m_f3;
    V08e51de8_080641d0 m_f4;
    V08e51de8_080641d0 m_f5;
    V08e51de8_0807d6b4 m_f6;
    V08e51de8_0807d6b4 m_f7;
    V08e51de8_081cfed4 m_f8;
    V08e51de8_081cfc14 m_f9;
    V08e51de8_081d115c m_f10;
    V08e51de8_081d0774 m_f11;
    short m_f12;
    char m_f13;
    char m_pad0[1];
    int m_f14;
    char m_f15;
    char m_pad1[1];
    V08e51de8_081cfd64 m_f16;
    V08e51de8_081cfdd0 m_f17;
    V08e51de8_081cfe5c m_f18;
    V08e51de8_080641d0 m_f19;
    V08e51de8_081cff30 m_f20;
    V08e51de8_0807d6b4 m_f21;
    void set1(const V08e51de8_081cfbb4 &v) { m_f1 = v; }
    void set2(const V08e51de8_080641d0 &v) { m_f2 = v; }
    void set3(const V08e51de8_080641d0 &v) { m_f3 = v; }
    void set4(const V08e51de8_080641d0 &v) { m_f4 = v; }
    void set5(const V08e51de8_080641d0 &v) { m_f5 = v; }
    void set6(const V08e51de8_0807d6b4 &v) { m_f6 = v; }
    void set7(const V08e51de8_0807d6b4 &v) { m_f7 = v; }
    void set8(const V08e51de8_081cfed4 &v) { m_f8 = v; }
    void set9(const V08e51de8_081cfc14 &v) { m_f9 = v; }
    void set10(const V08e51de8_081d115c &v) { m_f10 = v; }
    void set11(const V08e51de8_081d0774 &v) { m_f11 = v; }
    void set12(const short &v) { m_f12 = v; }
    void set13(const char &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const char &v) { m_f15 = v; }
    void set16(const V08e51de8_081cfd64 &v) { m_f16 = v; }
    void set17(const V08e51de8_081cfdd0 &v) { m_f17 = v; }
    void set18(const V08e51de8_081cfe5c &v) { m_f18 = v; }
    void set19(const V08e51de8_080641d0 &v) { m_f19 = v; }
    void set20(const V08e51de8_081cff30 &v) { m_f20 = v; }
    void set21(const V08e51de8_0807d6b4 &v) { m_f21 = v; }
};

struct M08e51de8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e51de8 m_data;
};

M08e51de8 *create08e51de8_0(void *x, const CHBStubClient *c) __asm__("FUN_08e50e7c");

class S08e51de8 {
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
    virtual void vf33();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e51de8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08e51de8_081cfbb4 m_v1;
    V08e51de8_080641d0 m_v2;
    V08e51de8_080641d0 m_v3;
    V08e51de8_080641d0 m_v4;
    V08e51de8_080641d0 m_v5;
    V08e51de8_0807d6b4 m_v6;
    V08e51de8_0807d6b4 m_v7;
    V08e51de8_081cfed4 m_v8;
    V08e51de8_081cfc14 m_v9;
    V08e51de8_081d115c m_v10;
    V08e51de8_081d0774 m_v11;
    short m_v12;
    char m_v13;
    char m_pad1[1];
    int m_v14;
    char m_v15;
    char m_pad2[1];
    V08e51de8_081cfd64 m_v16;
    V08e51de8_081cfdd0 m_v17;
    V08e51de8_081cfe5c m_v18;
    V08e51de8_080641d0 m_v19;
    V08e51de8_081cff30 m_v20;
    V08e51de8_0807d6b4 m_v21;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
};

void S08e51de8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[32];
        int n = 32;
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
        M08e51de8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e51de8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000012:
            if (m_s8 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000007:
            if (m_s9 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000008:
            if (m_s10 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000009:
            if (m_s11 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000a:
            if (m_s12 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000b:
            if (m_s13 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000c:
            if (m_s14 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000d:
            if (m_s15 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000e:
            if (m_s16 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000000f:
            if (m_s17 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000010:
            if (m_s18 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000011:
            if (m_s19 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000013:
            if (m_s20 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000014:
            if (m_s21 == 2) {
                m = create08e51de8_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08e539ec_081d2a8a {
    V08e539ec_081d2a8a & operator=(const V08e539ec_081d2a8a &o) __asm__("FUN_081d2a8a");
    char m_0[16];
};

struct V08e539ec_081d2c00 {
    V08e539ec_081d2c00 & operator=(const V08e539ec_081d2c00 &o) __asm__("FUN_081d2c00");
    char m_0[32];
};

struct D08e539ec {
    V08e539ec_081d2a8a m_f1;
    char m_f2;
    char m_pad0[3];
    V08e539ec_081d2c00 m_f3;
    void set1(const V08e539ec_081d2a8a &v) { m_f1 = v; }
    void set2(const char &v) { m_f2 = v; }
    void set3(const V08e539ec_081d2c00 &v) { m_f3 = v; }
};

struct M08e539ec : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e539ec m_data;
};

M08e539ec *create08e539ec_0(void *x, const CHBStubClient *c) __asm__("FUN_08e52a54");

class S08e539ec {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e539ec");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08e539ec_081d2a8a m_v1;
    char m_v2;
    char m_pad1[3];
    V08e539ec_081d2c00 m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S08e539ec::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[41];
        int n = 41;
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
        M08e539ec *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e539ec_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e539ec_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08e539ec_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08e539ec_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08e54950_081d59f6 {
    V08e54950_081d59f6 & operator=(const V08e54950_081d59f6 &o) __asm__("FUN_081d59f6");
    char m_0[6];
};

struct V08e54950_081d5acc {
    V08e54950_081d5acc & operator=(const V08e54950_081d5acc &o) __asm__("FUN_081d5acc");
    char m_0[40];
};

struct V08e54950_081d5c80 {
    V08e54950_081d5c80 & operator=(const V08e54950_081d5c80 &o) __asm__("FUN_081d5c80");
    char m_0[44];
};

struct V08e54950_081d5d24 {
    V08e54950_081d5d24 & operator=(const V08e54950_081d5d24 &o) __asm__("FUN_081d5d24");
    char m_0[56];
};

struct V08e54950_081d6264 {
    V08e54950_081d6264 & operator=(const V08e54950_081d6264 &o) __asm__("FUN_081d6264");
    char m_0[48];
};

struct V08e54950_08df096c {
    V08e54950_08df096c & operator=(const V08e54950_08df096c &o) __asm__("FUN_08df096c");
    char m_0[36];
};

struct D08e54950 {
    V08e54950_081d6264 m_f1;
    V08e54950_08df096c m_f2;
    V08e54950_081d59f6 m_f3;
    char m_f4;
    char m_pad0[1];
    V08e54950_081d5acc m_f5;
    int m_f6;
    V08e54950_081d5c80 m_f7;
    int m_f8;
    V08e54950_081d5d24 m_f9;
    void set1(const V08e54950_081d6264 &v) { m_f1 = v; }
    void set2(const V08e54950_08df096c &v) { m_f2 = v; }
    void set3(const V08e54950_081d59f6 &v) { m_f3 = v; }
    void set4(const char &v) { m_f4 = v; }
    void set5(const V08e54950_081d5acc &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const V08e54950_081d5c80 &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const V08e54950_081d5d24 &v) { m_f9 = v; }
};

struct M08e54950 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e54950 m_data;
};

M08e54950 *create08e54950_0(void *x, const CHBStubClient *c) __asm__("FUN_08e5409c");

class S08e54950 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e54950");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08e54950_081d6264 m_v1;
    V08e54950_08df096c m_v2;
    V08e54950_081d59f6 m_v3;
    char m_v4;
    char m_pad1[1];
    V08e54950_081d5acc m_v5;
    int m_v6;
    V08e54950_081d5c80 m_v7;
    int m_v8;
    V08e54950_081d5d24 m_v9;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
};

void S08e54950::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[19];
        int n = 19;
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
        M08e54950 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e54950_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e54950_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08e54950_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08e54950_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08e54950_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08e54950_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create08e54950_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create08e54950_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create08e54950_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create08e54950_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08e55d34_081d7d30 {
    V08e55d34_081d7d30 & operator=(const V08e55d34_081d7d30 &o) __asm__("FUN_081d7d30");
    char m_0[32];
};

struct D08e55d34 {
    int m_f1;
    V08e55d34_081d7d30 m_f2;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V08e55d34_081d7d30 &v) { m_f2 = v; }
};

struct M08e55d34 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e55d34 m_data;
};

M08e55d34 *create08e55d34_0(void *x, const CHBStubClient *c) __asm__("FUN_08e5510c");

class S08e55d34 {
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
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e55d34");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V08e55d34_081d7d30 m_v2;
    int m_s1;
    int m_s2;
};

void S08e55d34::notify(const CNotifyRequest &msg)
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
        M08e55d34 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e55d34_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e55d34_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08e55d34_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08e56478_08df096c {
    V08e56478_08df096c & operator=(const V08e56478_08df096c &o) __asm__("FUN_08df096c");
    char m_0[36];
};

struct D08e56478 {
    V08e56478_08df096c m_f1;
    void set1(const V08e56478_08df096c &v) { m_f1 = v; }
};

struct M08e56478 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e56478 m_data;
};

M08e56478 *create08e56478_0(void *x, const CHBStubClient *c) __asm__("FUN_08e56214");

class S08e56478 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e56478");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08e56478_08df096c m_v1;
    int m_s1;
};

void S08e56478::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M08e56478 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e56478_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e56478_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08e56d58_0807d6b4 {
    V08e56d58_0807d6b4 & operator=(const V08e56d58_0807d6b4 &o) __asm__("FUN_0807d6b4");
    char m_0[24];
};

struct V08e56d58_081db978 {
    V08e56d58_081db978 & operator=(const V08e56d58_081db978 &o) __asm__("FUN_081db978");
    char m_0[20];
};

struct D08e56d58 {
    V08e56d58_0807d6b4 m_f1;
    V08e56d58_081db978 m_f2;
    void set1(const V08e56d58_0807d6b4 &v) { m_f1 = v; }
    void set2(const V08e56d58_081db978 &v) { m_f2 = v; }
};

struct M08e56d58 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e56d58 m_data;
};

M08e56d58 *create08e56d58_0(void *x, const CHBStubClient *c) __asm__("FUN_08e5698c");

class S08e56d58 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e56d58");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08e56d58_0807d6b4 m_v1;
    V08e56d58_081db978 m_v2;
    int m_s1;
    int m_s2;
};

void S08e56d58::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[10];
        int n = 10;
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
        M08e56d58 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e56d58_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e56d58_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08e56d58_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08e576bc {
};

struct M08e576bc : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e576bc m_data;
};

M08e576bc *create08e576bc_0(void *x, const CHBStubClient *c) __asm__("FUN_08e57254");

class S08e576bc {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e576bc");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08e576bc::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[13];
        int n = 13;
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
        M08e576bc *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e576bc_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08e58f5c_081de532 {
    V08e58f5c_081de532 & operator=(const V08e58f5c_081de532 &o) __asm__("FUN_081de532");
    char m_0[12];
};

struct V08e58f5c_081de58a {
    V08e58f5c_081de58a & operator=(const V08e58f5c_081de58a &o) __asm__("FUN_081de58a");
    char m_0[8];
};

struct V08e58f5c_081de5e4 {
    V08e58f5c_081de5e4 & operator=(const V08e58f5c_081de5e4 &o) __asm__("FUN_081de5e4");
    char m_0[16];
};

struct V08e58f5c_081de642 {
    V08e58f5c_081de642 & operator=(const V08e58f5c_081de642 &o) __asm__("FUN_081de642");
    char m_0[16];
};

struct V08e58f5c_081de6a2 {
    V08e58f5c_081de6a2 & operator=(const V08e58f5c_081de6a2 &o) __asm__("FUN_081de6a2");
    char m_0[12];
};

struct V08e58f5c_081de704 {
    V08e58f5c_081de704 & operator=(const V08e58f5c_081de704 &o) __asm__("FUN_081de704");
    char m_0[4];
};

struct V08e58f5c_081de790 {
    V08e58f5c_081de790 & operator=(const V08e58f5c_081de790 &o) __asm__("FUN_081de790");
    char m_0[36];
};

struct V08e58f5c_081de844 {
    V08e58f5c_081de844 & operator=(const V08e58f5c_081de844 &o) __asm__("FUN_081de844");
    char m_0[10];
};

struct V08e58f5c_08e3abb0 {
    V08e58f5c_08e3abb0 & operator=(const V08e58f5c_08e3abb0 &o) __asm__("FUN_08e3abb0");
    char m_0[56];
};

struct D08e58f5c {
    V08e58f5c_081de532 m_f1;
    V08e58f5c_081de58a m_f2;
    V08e58f5c_08e3abb0 m_f3;
    V08e58f5c_081de5e4 m_f4;
    V08e58f5c_081de642 m_f5;
    V08e58f5c_081de6a2 m_f6;
    V08e58f5c_081de6a2 m_f7;
    V08e58f5c_081de704 m_f8;
    V08e58f5c_081de790 m_f9;
    V08e58f5c_081de790 m_f10;
    V08e58f5c_081de844 m_f11;
    V08e58f5c_081de844 m_f12;
    void set1(const V08e58f5c_081de532 &v) { m_f1 = v; }
    void set2(const V08e58f5c_081de58a &v) { m_f2 = v; }
    void set3(const V08e58f5c_08e3abb0 &v) { m_f3 = v; }
    void set4(const V08e58f5c_081de5e4 &v) { m_f4 = v; }
    void set5(const V08e58f5c_081de642 &v) { m_f5 = v; }
    void set6(const V08e58f5c_081de6a2 &v) { m_f6 = v; }
    void set7(const V08e58f5c_081de6a2 &v) { m_f7 = v; }
    void set8(const V08e58f5c_081de704 &v) { m_f8 = v; }
    void set9(const V08e58f5c_081de790 &v) { m_f9 = v; }
    void set10(const V08e58f5c_081de790 &v) { m_f10 = v; }
    void set11(const V08e58f5c_081de844 &v) { m_f11 = v; }
    void set12(const V08e58f5c_081de844 &v) { m_f12 = v; }
};

struct M08e58f5c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08e58f5c m_data;
};

M08e58f5c *create08e58f5c_0(void *x, const CHBStubClient *c) __asm__("FUN_08e57f38");

class S08e58f5c {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08e58f5c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08e58f5c_081de532 m_v1;
    V08e58f5c_081de58a m_v2;
    V08e58f5c_08e3abb0 m_v3;
    V08e58f5c_081de5e4 m_v4;
    V08e58f5c_081de642 m_v5;
    V08e58f5c_081de6a2 m_v6;
    V08e58f5c_081de6a2 m_v7;
    V08e58f5c_081de704 m_v8;
    V08e58f5c_081de790 m_v9;
    V08e58f5c_081de790 m_v10;
    V08e58f5c_081de844 m_v11;
    V08e58f5c_081de844 m_v12;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
};

void S08e58f5c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[39];
        int n = 39;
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
        M08e58f5c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08e58f5c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create08e58f5c_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08f63c9c {
};

struct M08f63c9c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08f63c9c m_data;
};

M08f63c9c *create08f63c9c_0(void *x, const CHBStubClient *c) __asm__("FUN_08f636d4");

class S08f63c9c {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08f63c9c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08f63c9c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[38];
        int n = 38;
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
        M08f63c9c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08f63c9c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08f69e18_08f66b9c {
    V08f69e18_08f66b9c & operator=(const V08f69e18_08f66b9c &o) __asm__("FUN_08f66b9c");
    char m_0[8];
};

struct V08f69e18_08f66bee {
    V08f69e18_08f66bee & operator=(const V08f69e18_08f66bee &o) __asm__("FUN_08f66bee");
    char m_0[8];
};

struct D08f69e18 {
    V08f69e18_08f66b9c m_f1;
    V08f69e18_08f66bee m_f2;
    void set1(const V08f69e18_08f66b9c &v) { m_f1 = v; }
    void set2(const V08f69e18_08f66bee &v) { m_f2 = v; }
};

struct M08f69e18 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08f69e18 m_data;
};

M08f69e18 *create08f69e18_0(void *x, const CHBStubClient *c) __asm__("FUN_08f690d8");

class S08f69e18 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08f69e18");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V08f69e18_08f66b9c m_v1;
    V08f69e18_08f66bee m_v2;
    int m_s1;
    int m_s2;
};

void S08f69e18::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[60];
        int n = 60;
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
        M08f69e18 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08f69e18_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08f69e18_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08f69e18_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08f808c8 {
};

struct M08f808c8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08f808c8 m_data;
};

M08f808c8 *create08f808c8_0(void *x, const CHBStubClient *c) __asm__("FUN_08f80888");

class S08f808c8 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08f808c8");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08f808c8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[7];
        int n = 7;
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
        M08f808c8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08f808c8_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08fb2304_080641d0 {
    V08fb2304_080641d0 & operator=(const V08fb2304_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V08fb2304_08f6e78c {
    V08fb2304_08f6e78c & operator=(const V08fb2304_08f6e78c &o) __asm__("FUN_08f6e78c");
    char m_0[20];
};

struct V08fb2304_08f6edea {
    V08fb2304_08f6edea & operator=(const V08fb2304_08f6edea &o) __asm__("FUN_08f6edea");
    char m_0[4];
};

struct V08fb2304_08fafddc {
    V08fb2304_08fafddc & operator=(const V08fb2304_08fafddc &o) __asm__("FUN_08fafddc");
    char m_0[16];
};

struct V08fb2304_08fafe78 {
    V08fb2304_08fafe78 & operator=(const V08fb2304_08fafe78 &o) __asm__("FUN_08fafe78");
    char m_0[12];
};

struct V08fb2304_08faff8c {
    V08fb2304_08faff8c & operator=(const V08fb2304_08faff8c &o) __asm__("FUN_08faff8c");
    char m_0[28];
};

struct V08fb2304_08fb19bc {
    V08fb2304_08fb19bc & operator=(const V08fb2304_08fb19bc &o) __asm__("FUN_08fb19bc");
    char m_0[40];
};

struct D08fb2304 {
    int m_f1;
    V08fb2304_08f6e78c m_f2;
    int m_f3;
    V08fb2304_080641d0 m_f4;
    V08fb2304_08f6edea m_f5;
    int m_f6;
    int m_f7;
    V08fb2304_08fafddc m_f8;
    V08fb2304_08fafddc m_f9;
    int m_f10;
    V08fb2304_08fafe78 m_f11;
    V08fb2304_08fb19bc m_f12;
    V08fb2304_08faff8c m_f13;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V08fb2304_08f6e78c &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V08fb2304_080641d0 &v) { m_f4 = v; }
    void set5(const V08fb2304_08f6edea &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const V08fb2304_08fafddc &v) { m_f8 = v; }
    void set9(const V08fb2304_08fafddc &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const V08fb2304_08fafe78 &v) { m_f11 = v; }
    void set12(const V08fb2304_08fb19bc &v) { m_f12 = v; }
    void set13(const V08fb2304_08faff8c &v) { m_f13 = v; }
};

struct M08fb2304 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08fb2304 m_data;
};

M08fb2304 *create08fb2304_0(void *x, const CHBStubClient *c) __asm__("FUN_08fb0690");

class S08fb2304 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08fb2304");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V08fb2304_08f6e78c m_v2;
    int m_v3;
    V08fb2304_080641d0 m_v4;
    V08fb2304_08f6edea m_v5;
    int m_v6;
    int m_v7;
    V08fb2304_08fafddc m_v8;
    V08fb2304_08fafddc m_v9;
    int m_v10;
    V08fb2304_08fafe78 m_v11;
    V08fb2304_08fb19bc m_v12;
    V08fb2304_08faff8c m_v13;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
};

void S08fb2304::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[59];
        int n = 59;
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
        M08fb2304 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08fb2304_0(this, &client);
            m->set(value());
            break;
        case 0xc0000008:
            if (m_s1 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000000:
            if (m_s3 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000009:
            if (m_s5 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000003:
            if (m_s6 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000004:
            if (m_s7 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000006:
            if (m_s8 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000005:
            if (m_s9 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000007:
            if (m_s10 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create08fb2304_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08fb5aa4_08f73c12 {
    V08fb5aa4_08f73c12 & operator=(const V08fb5aa4_08f73c12 &o) __asm__("FUN_08f73c12");
    char m_0[16];
};

struct D08fb5aa4 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    V08fb5aa4_08f73c12 m_f5;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const V08fb5aa4_08f73c12 &v) { m_f5 = v; }
};

struct M08fb5aa4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08fb5aa4 m_data;
};

M08fb5aa4 *create08fb5aa4_0(void *x, const CHBStubClient *c) __asm__("FUN_08fb5760");

class S08fb5aa4 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08fb5aa4");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    V08fb5aa4_08f73c12 m_v5;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
};

void S08fb5aa4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[10];
        int n = 10;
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
        M08fb5aa4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08fb5aa4_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08fb5aa4_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08fb5aa4_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000003:
            if (m_s3 == 2) {
                m = create08fb5aa4_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create08fb5aa4_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08fb5aa4_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08fb9af0 {
};

struct M08fb9af0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08fb9af0 m_data;
};

M08fb9af0 *create08fb9af0_0(void *x, const CHBStubClient *c) __asm__("FUN_08fb98dc");

class S08fb9af0 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08fb9af0");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08fb9af0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M08fb9af0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08fb9af0_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08fbb1f4 {
};

struct M08fbb1f4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08fbb1f4 m_data;
};

M08fbb1f4 *create08fbb1f4_0(void *x, const CHBStubClient *c) __asm__("FUN_08fbb1b4");

class S08fbb1f4 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08fbb1f4");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08fbb1f4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[21];
        int n = 21;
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
        M08fbb1f4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08fbb1f4_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D08fd23ec {
};

struct M08fd23ec : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08fd23ec m_data;
};

M08fd23ec *create08fd23ec_0(void *x, const CHBStubClient *c) __asm__("FUN_08fd2064");

class S08fd23ec {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08fd23ec");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S08fd23ec::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[12];
        int n = 12;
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
        M08fd23ec *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08fd23ec_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0902a0ec {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M0902a0ec : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0902a0ec m_data;
};

M0902a0ec *create0902a0ec_0(void *x, const CHBStubClient *c) __asm__("FUN_0902a000");

class S0902a0ec {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0902a0ec");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S0902a0ec::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[7];
        int n = 7;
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
        M0902a0ec *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0902a0ec_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0902a0ec_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0902c288 {
};

struct M0902c288 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0902c288 m_data;
};

M0902c288 *create0902c288_0(void *x, const CHBStubClient *c) __asm__("FUN_0902bdb0");

class S0902c288 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0902c288");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0902c288::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[20];
        int n = 20;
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
        M0902c288 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0902c288_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0902db88 {
};

struct M0902db88 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0902db88 m_data;
};

M0902db88 *create0902db88_0(void *x, const CHBStubClient *c) __asm__("FUN_0902db48");

class S0902db88 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0902db88");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0902db88::notify(const CNotifyRequest &msg)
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
        M0902db88 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0902db88_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0902ec54 {
};

struct M0902ec54 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0902ec54 m_data;
};

M0902ec54 *create0902ec54_0(void *x, const CHBStubClient *c) __asm__("FUN_0902ec14");

class S0902ec54 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0902ec54");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0902ec54::notify(const CNotifyRequest &msg)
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
        M0902ec54 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0902ec54_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0903134c {
};

struct M0903134c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0903134c m_data;
};

M0903134c *create0903134c_0(void *x, const CHBStubClient *c) __asm__("FUN_09031270");

class S0903134c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0903134c");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0903134c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M0903134c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0903134c_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09032810 {
};

struct M09032810 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09032810 m_data;
};

M09032810 *create09032810_0(void *x, const CHBStubClient *c) __asm__("FUN_09032680");

class S09032810 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09032810");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S09032810::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[7];
        int n = 7;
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
        M09032810 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09032810_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0905ea04 {
};

struct M0905ea04 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0905ea04 m_data;
};

M0905ea04 *create0905ea04_0(void *x, const CHBStubClient *c) __asm__("FUN_0905e7fc");

class S0905ea04 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0905ea04");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0905ea04::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[8];
        int n = 8;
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
        M0905ea04 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0905ea04_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D090602e8 {
    short m_f1;
    short m_f2;
    short m_f3;
    short m_f4;
    short m_f5;
    char m_pad0[2];
    int m_f6;
    void set1(const short &v) { m_f1 = v; }
    void set2(const short &v) { m_f2 = v; }
    void set3(const short &v) { m_f3 = v; }
    void set4(const short &v) { m_f4 = v; }
    void set5(const short &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
};

struct M090602e8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D090602e8 m_data;
};

M090602e8 *create090602e8_0(void *x, const CHBStubClient *c) __asm__("FUN_0905ff5c");

class S090602e8 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_090602e8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    short m_v1;
    short m_v2;
    short m_v3;
    short m_v4;
    short m_v5;
    char m_pad1[2];
    int m_v6;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
};

void S090602e8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[14];
        int n = 14;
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
        M090602e8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create090602e8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create090602e8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create090602e8_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create090602e8_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create090602e8_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create090602e8_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create090602e8_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09064700_08086194 {
    V09064700_08086194 & operator=(const V09064700_08086194 &o) __asm__("FUN_08086194");
    char m_0[16];
};

struct V09064700_081152c8 {
    V09064700_081152c8 & operator=(const V09064700_081152c8 &o) __asm__("FUN_081152c8");
    char m_0[16];
};

struct V09064700_081153c4 {
    V09064700_081153c4 & operator=(const V09064700_081153c4 &o) __asm__("FUN_081153c4");
    char m_0[16];
};

struct V09064700_090583bc {
    V09064700_090583bc & operator=(const V09064700_090583bc &o) __asm__("FUN_090583bc");
    char m_0[20];
};

struct V09064700_090617c8 {
    V09064700_090617c8 & operator=(const V09064700_090617c8 &o) __asm__("FUN_090617c8");
    char m_0[8];
};

struct V09064700_09061834 {
    V09064700_09061834 & operator=(const V09064700_09061834 &o) __asm__("FUN_09061834");
    char m_0[8];
};

struct V09064700_09061ae4 {
    V09064700_09061ae4 & operator=(const V09064700_09061ae4 &o) __asm__("FUN_09061ae4");
    char m_0[136];
};

struct V09064700_09061b94 {
    V09064700_09061b94 & operator=(const V09064700_09061b94 &o) __asm__("FUN_09061b94");
    char m_0[8];
};

struct V09064700_09061c0c {
    V09064700_09061c0c & operator=(const V09064700_09061c0c &o) __asm__("FUN_09061c0c");
    char m_0[16];
};

struct V09064700_09062fd8 {
    V09064700_09062fd8 & operator=(const V09064700_09062fd8 &o) __asm__("FUN_09062fd8");
    char m_0[28];
};

struct V09064700_09063490 {
    V09064700_09063490 & operator=(const V09064700_09063490 &o) __asm__("FUN_09063490");
    char m_0[36];
};

struct D09064700 {
    int m_f1;
    char m_f2;
    char m_pad0[3];
    int m_f3;
    int m_f4;
    V09064700_08086194 m_f5;
    V09064700_09062fd8 m_f6;
    V09064700_081153c4 m_f7;
    V09064700_081153c4 m_f8;
    float m_f9;
    V09064700_081152c8 m_f10;
    int m_f11;
    short m_f12;
    char m_pad1[2];
    V09064700_09061834 m_f13;
    int m_f14;
    V09064700_090617c8 m_f15;
    int m_f16;
    V09064700_090583bc m_f17;
    int m_f18;
    int m_f19;
    int m_f20;
    float m_f21;
    V09064700_08086194 m_f22;
    int m_f23;
    int m_f24;
    V09064700_09061b94 m_f25;
    int m_f26;
    V09064700_09061ae4 m_f27;
    int m_f28;
    V09064700_09063490 m_f29;
    V09064700_09061c0c m_f30;
    void set1(const int &v) { m_f1 = v; }
    void set2(const char &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const V09064700_08086194 &v) { m_f5 = v; }
    void set6(const V09064700_09062fd8 &v) { m_f6 = v; }
    void set7(const V09064700_081153c4 &v) { m_f7 = v; }
    void set8(const V09064700_081153c4 &v) { m_f8 = v; }
    void set9(const float &v) { m_f9 = v; }
    void set10(const V09064700_081152c8 &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const short &v) { m_f12 = v; }
    void set13(const V09064700_09061834 &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const V09064700_090617c8 &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const V09064700_090583bc &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
    void set19(const int &v) { m_f19 = v; }
    void set20(const int &v) { m_f20 = v; }
    void set21(const float &v) { m_f21 = v; }
    void set22(const V09064700_08086194 &v) { m_f22 = v; }
    void set23(const int &v) { m_f23 = v; }
    void set24(const int &v) { m_f24 = v; }
    void set25(const V09064700_09061b94 &v) { m_f25 = v; }
    void set26(const int &v) { m_f26 = v; }
    void set27(const V09064700_09061ae4 &v) { m_f27 = v; }
    void set28(const int &v) { m_f28 = v; }
    void set29(const V09064700_09063490 &v) { m_f29 = v; }
    void set30(const V09064700_09061c0c &v) { m_f30 = v; }
};

struct M09064700 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09064700 m_data;
};

M09064700 *create09064700_0(void *x, const CHBStubClient *c) __asm__("FUN_09062458");

class S09064700 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09064700");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    char m_v2;
    char m_pad1[3];
    int m_v3;
    int m_v4;
    V09064700_08086194 m_v5;
    V09064700_09062fd8 m_v6;
    V09064700_081153c4 m_v7;
    V09064700_081153c4 m_v8;
    float m_v9;
    V09064700_081152c8 m_v10;
    int m_v11;
    short m_v12;
    char m_pad2[2];
    V09064700_09061834 m_v13;
    int m_v14;
    V09064700_090617c8 m_v15;
    int m_v16;
    V09064700_090583bc m_v17;
    int m_v18;
    int m_v19;
    int m_v20;
    float m_v21;
    V09064700_08086194 m_v22;
    int m_v23;
    int m_v24;
    V09064700_09061b94 m_v25;
    int m_v26;
    V09064700_09061ae4 m_v27;
    int m_v28;
    V09064700_09063490 m_v29;
    V09064700_09061c0c m_v30;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
    int m_s27;
    int m_s28;
    int m_s29;
    int m_s30;
};

void S09064700::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[91];
        int n = 91;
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
        M09064700 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09064700_0(this, &client);
            m->set(value());
            break;
        case 0xc0000002:
            if (m_s1 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000006:
            if (m_s2 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000012:
            if (m_s3 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000014:
            if (m_s4 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000017:
            if (m_s5 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000008:
            if (m_s6 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000007:
            if (m_s7 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000005:
            if (m_s8 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000000:
            if (m_s9 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000001:
            if (m_s12 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000004:
            if (m_s13 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000003:
            if (m_s14 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000b:
            if (m_s15 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000c:
            if (m_s16 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000000d:
            if (m_s17 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc000000e:
            if (m_s18 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc000000f:
            if (m_s19 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000016:
            if (m_s20 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000015:
            if (m_s21 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000010:
            if (m_s22 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000011:
            if (m_s23 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000013:
            if (m_s24 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000018:
            if (m_s25 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc0000019:
            if (m_s26 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        case 0xc000001a:
            if (m_s27 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set27(m_v27);
            }
            break;
        case 0xc000001b:
            if (m_s28 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set28(m_v28);
            }
            break;
        case 0xc000001c:
            if (m_s29 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set29(m_v29);
            }
            break;
        case 0xc000001d:
            if (m_s30 == 2) {
                m = create09064700_0(this, &client);
                m->m_data.set30(m_v30);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09068fb8 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M09068fb8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09068fb8 m_data;
};

M09068fb8 *create09068fb8_0(void *x, const CHBStubClient *c) __asm__("FUN_09068d90");

class S09068fb8 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09068fb8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S09068fb8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[7];
        int n = 7;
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
        M09068fb8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09068fb8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create09068fb8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0906ad1c_080641d0 {
    V0906ad1c_080641d0 & operator=(const V0906ad1c_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct D0906ad1c {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    V0906ad1c_080641d0 m_f7;
    int m_f8;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const V0906ad1c_080641d0 &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
};

struct M0906ad1c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0906ad1c m_data;
};

M0906ad1c *create0906ad1c_0(void *x, const CHBStubClient *c) __asm__("FUN_0906a594");

class S0906ad1c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0906ad1c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    V0906ad1c_080641d0 m_v7;
    int m_v8;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
};

void S0906ad1c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[19];
        int n = 19;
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
        M0906ad1c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0906ad1c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0906ad1c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0906ad1c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0906ad1c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0906ad1c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0906ad1c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0906ad1c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create0906ad1c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create0906ad1c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0906d324 {
};

struct M0906d324 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0906d324 m_data;
};

M0906d324 *create0906d324_0(void *x, const CHBStubClient *c) __asm__("FUN_0906d1c4");

class S0906d324 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0906d324");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0906d324::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[7];
        int n = 7;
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
        M0906d324 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0906d324_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0906eaa8_0906b168 {
    V0906eaa8_0906b168 & operator=(const V0906eaa8_0906b168 &o) __asm__("FUN_0906b168");
    char m_0[196];
};

struct D0906eaa8 {
    V0906eaa8_0906b168 m_f1;
    V0906eaa8_0906b168 m_f2;
    void set1(const V0906eaa8_0906b168 &v) { m_f1 = v; }
    void set2(const V0906eaa8_0906b168 &v) { m_f2 = v; }
};

struct M0906eaa8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0906eaa8 m_data;
};

M0906eaa8 *create0906eaa8_0(void *x, const CHBStubClient *c) __asm__("FUN_0906e670");

class S0906eaa8 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0906eaa8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0906eaa8_0906b168 m_v1;
    V0906eaa8_0906b168 m_v2;
    int m_s1;
    int m_s2;
};

void S0906eaa8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M0906eaa8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0906eaa8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0906eaa8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0906eaa8_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D090702ac {
};

struct M090702ac : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D090702ac m_data;
};

M090702ac *create090702ac_0(void *x, const CHBStubClient *c) __asm__("FUN_0907010c");

class S090702ac {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_090702ac");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S090702ac::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M090702ac *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create090702ac_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09071c30 {
};

struct M09071c30 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09071c30 m_data;
};

M09071c30 *create09071c30_0(void *x, const CHBStubClient *c) __asm__("FUN_090719ec");

class S09071c30 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09071c30");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S09071c30::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M09071c30 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09071c30_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0907fa08 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M0907fa08 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0907fa08 m_data;
};

M0907fa08 *create0907fa08_0(void *x, const CHBStubClient *c) __asm__("FUN_0907f920");

class S0907fa08 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0907fa08");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S0907fa08::notify(const CNotifyRequest &msg)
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
        M0907fa08 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0907fa08_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0907fa08_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V090849b8_080641d0 {
    V090849b8_080641d0 & operator=(const V090849b8_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V090849b8_080b1208 {
    V090849b8_080b1208 & operator=(const V090849b8_080b1208 &o) __asm__("FUN_080b1208");
    char m_0[16];
};

struct D090849b8 {
    V090849b8_080641d0 m_f1;
    V090849b8_080641d0 m_f2;
    int m_f3;
    V090849b8_080b1208 m_f4;
    V090849b8_080641d0 m_f5;
    V090849b8_080641d0 m_f6;
    V090849b8_080641d0 m_f7;
    V090849b8_080b1208 m_f8;
    V090849b8_080641d0 m_f9;
    V090849b8_080b1208 m_f10;
    short m_f11;
    short m_f12;
    short m_f13;
    void set1(const V090849b8_080641d0 &v) { m_f1 = v; }
    void set2(const V090849b8_080641d0 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V090849b8_080b1208 &v) { m_f4 = v; }
    void set5(const V090849b8_080641d0 &v) { m_f5 = v; }
    void set6(const V090849b8_080641d0 &v) { m_f6 = v; }
    void set7(const V090849b8_080641d0 &v) { m_f7 = v; }
    void set8(const V090849b8_080b1208 &v) { m_f8 = v; }
    void set9(const V090849b8_080641d0 &v) { m_f9 = v; }
    void set10(const V090849b8_080b1208 &v) { m_f10 = v; }
    void set11(const short &v) { m_f11 = v; }
    void set12(const short &v) { m_f12 = v; }
    void set13(const short &v) { m_f13 = v; }
};

struct M090849b8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D090849b8 m_data;
};

M090849b8 *create090849b8_0(void *x, const CHBStubClient *c) __asm__("FUN_09083a78");

class S090849b8 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_090849b8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V090849b8_080641d0 m_v1;
    V090849b8_080641d0 m_v2;
    int m_v3;
    V090849b8_080b1208 m_v4;
    V090849b8_080641d0 m_v5;
    V090849b8_080641d0 m_v6;
    V090849b8_080641d0 m_v7;
    V090849b8_080b1208 m_v8;
    V090849b8_080641d0 m_v9;
    V090849b8_080b1208 m_v10;
    short m_v11;
    short m_v12;
    short m_v13;
    char m_pad1[2];
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
};

void S090849b8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[30];
        int n = 30;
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
        M090849b8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create090849b8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc000000c:
            if (m_s5 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000004:
            if (m_s6 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000005:
            if (m_s7 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000006:
            if (m_s8 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000007:
            if (m_s9 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000008:
            if (m_s10 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000009:
            if (m_s11 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000a:
            if (m_s12 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000b:
            if (m_s13 == 2) {
                m = create090849b8_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D090875cc {
};

struct M090875cc : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D090875cc m_data;
};

M090875cc *create090875cc_0(void *x, const CHBStubClient *c) __asm__("FUN_09087084");

class S090875cc {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_090875cc");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S090875cc::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[18];
        int n = 18;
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
        M090875cc *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create090875cc_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09121a64 {
};

struct M09121a64 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09121a64 m_data;
};

M09121a64 *create09121a64_0(void *x, const CHBStubClient *c) __asm__("FUN_09121988");

class S09121a64 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09121a64");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S09121a64::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M09121a64 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09121a64_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091225ac {
};

struct M091225ac : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091225ac m_data;
};

M091225ac *create091225ac_0(void *x, const CHBStubClient *c) __asm__("FUN_091224c4");

class S091225ac {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091225ac");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S091225ac::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M091225ac *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091225ac_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091253c4 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
};

struct M091253c4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091253c4 m_data;
};

M091253c4 *create091253c4_0(void *x, const CHBStubClient *c) __asm__("FUN_09123e88");

class S091253c4 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091253c4");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
};

void S091253c4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[59];
        int n = 59;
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
        M091253c4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091253c4_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091253c4_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091253c4_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091253c4_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091253c4_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create091253c4_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09128ec0 {
    char m_f1;
    char m_pad0[3];
    int m_f2;
    int m_f3;
    short m_f4;
    char m_pad1[2];
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    void set1(const char &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const short &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
};

struct M09128ec0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09128ec0 m_data;
};

M09128ec0 *create09128ec0_0(void *x, const CHBStubClient *c) __asm__("FUN_091289cc");

class S09128ec0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09128ec0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    char m_v1;
    char m_pad1[3];
    int m_v2;
    int m_v3;
    short m_v4;
    char m_pad2[2];
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
};

void S09128ec0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[16];
        int n = 16;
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
        M09128ec0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09128ec0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create09128ec0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create09128ec0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create09128ec0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create09128ec0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create09128ec0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create09128ec0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create09128ec0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create09128ec0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create09128ec0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0912b648_0808ab5c {
    V0912b648_0808ab5c & operator=(const V0912b648_0808ab5c &o) __asm__("FUN_0808ab5c");
    char m_0[16];
};

struct V0912b648_090734c4 {
    V0912b648_090734c4 & operator=(const V0912b648_090734c4 &o) __asm__("FUN_090734c4");
    char m_0[16];
};

struct V0912b648_090737f4 {
    V0912b648_090737f4 & operator=(const V0912b648_090737f4 &o) __asm__("FUN_090737f4");
    char m_0[8];
};

struct V0912b648_09073b14 {
    V0912b648_09073b14 & operator=(const V0912b648_09073b14 &o) __asm__("FUN_09073b14");
    char m_0[28];
};

struct V0912b648_09073eb0 {
    V0912b648_09073eb0 & operator=(const V0912b648_09073eb0 &o) __asm__("FUN_09073eb0");
    char m_0[60];
};

struct V0912b648_0912aacc {
    V0912b648_0912aacc & operator=(const V0912b648_0912aacc &o) __asm__("FUN_0912aacc");
    char m_0[28];
};

struct V0912b648_0912ae90 {
    V0912b648_0912ae90 & operator=(const V0912b648_0912ae90 &o) __asm__("FUN_0912ae90");
    char m_0[32];
};

struct D0912b648 {
    V0912b648_090734c4 m_f1;
    V0912b648_0912aacc m_f2;
    V0912b648_0808ab5c m_f3;
    V0912b648_0808ab5c m_f4;
    V0912b648_0912ae90 m_f5;
    V0912b648_090737f4 m_f6;
    int m_f7;
    int m_f8;
    short m_f9;
    char m_pad0[2];
    int m_f10;
    int m_f11;
    V0912b648_09073b14 m_f12;
    V0912b648_09073eb0 m_f13;
    void set1(const V0912b648_090734c4 &v) { m_f1 = v; }
    void set2(const V0912b648_0912aacc &v) { m_f2 = v; }
    void set3(const V0912b648_0808ab5c &v) { m_f3 = v; }
    void set4(const V0912b648_0808ab5c &v) { m_f4 = v; }
    void set5(const V0912b648_0912ae90 &v) { m_f5 = v; }
    void set6(const V0912b648_090737f4 &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const short &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const V0912b648_09073b14 &v) { m_f12 = v; }
    void set13(const V0912b648_09073eb0 &v) { m_f13 = v; }
};

struct M0912b648 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0912b648 m_data;
};

M0912b648 *create0912b648_0(void *x, const CHBStubClient *c) __asm__("FUN_0912a654");

class S0912b648 {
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
    void notify(const CNotifyRequest &msg) __asm__("FUN_0912b648");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0912b648_090734c4 m_v1;
    V0912b648_0912aacc m_v2;
    V0912b648_0808ab5c m_v3;
    V0912b648_0808ab5c m_v4;
    V0912b648_0912ae90 m_v5;
    V0912b648_090737f4 m_v6;
    int m_v7;
    int m_v8;
    short m_v9;
    char m_pad1[2];
    int m_v10;
    int m_v11;
    V0912b648_09073b14 m_v12;
    V0912b648_09073eb0 m_v13;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
};

void S0912b648::notify(const CNotifyRequest &msg)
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
        M0912b648 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0912b648_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000002:
            if (m_s2 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000008:
            if (m_s3 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000009:
            if (m_s4 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000006:
            if (m_s5 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000007:
            if (m_s6 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000001:
            if (m_s7 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000003:
            if (m_s8 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000004:
            if (m_s9 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000005:
            if (m_s10 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create0912b648_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0912ebb0_080641d0 {
    V0912ebb0_080641d0 & operator=(const V0912ebb0_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V0912ebb0_09074994 {
    V0912ebb0_09074994 & operator=(const V0912ebb0_09074994 &o) __asm__("FUN_09074994");
    char m_0[16];
};

struct V0912ebb0_09074b7c {
    V0912ebb0_09074b7c & operator=(const V0912ebb0_09074b7c &o) __asm__("FUN_09074b7c");
    char m_0[16];
};

struct V0912ebb0_09074cdc {
    V0912ebb0_09074cdc & operator=(const V0912ebb0_09074cdc &o) __asm__("FUN_09074cdc");
    char m_0[28];
};

struct V0912ebb0_09074db0 {
    V0912ebb0_09074db0 & operator=(const V0912ebb0_09074db0 &o) __asm__("FUN_09074db0");
    char m_0[12];
};

struct V0912ebb0_09074f9e {
    V0912ebb0_09074f9e & operator=(const V0912ebb0_09074f9e &o) __asm__("FUN_09074f9e");
    char m_0[40];
};

struct V0912ebb0_09075076 {
    V0912ebb0_09075076 & operator=(const V0912ebb0_09075076 &o) __asm__("FUN_09075076");
    char m_0[16];
};

struct V0912ebb0_m11 {
    char m_0[11];
};

struct V0912ebb0_m12 {
    int m_0[3];
};

struct V0912ebb0_m28 {
    char m_0[28];
};

struct V0912ebb0_m40 {
    char m_0[40];
};

struct V0912ebb0_m44 {
    char m_0[44];
};

struct D0912ebb0 {
    int m_f1;
    V0912ebb0_m12 m_f2;
    V0912ebb0_m44 m_f3;
    V0912ebb0_m11 m_f4;
    char m_pad0[1];
    V0912ebb0_m28 m_f5;
    V0912ebb0_m40 m_f6;
    V0912ebb0_09074994 m_f7;
    int m_f8;
    V0912ebb0_09074b7c m_f9;
    int m_f10;
    int m_f11;
    V0912ebb0_080641d0 m_f12;
    char m_f13;
    char m_pad1[3];
    int m_f14;
    int m_f15;
    V0912ebb0_09075076 m_f16;
    char m_f17;
    char m_pad2[3];
    V0912ebb0_09074cdc m_f18;
    V0912ebb0_080641d0 m_f19;
    V0912ebb0_09074f9e m_f20;
    V0912ebb0_09074db0 m_f21;
    int m_f22;
    int m_f23;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V0912ebb0_m12 &v) { m_f2 = v; }
    void set3(const V0912ebb0_m44 &v) { m_f3 = v; }
    void set4(const V0912ebb0_m11 &v) { m_f4 = v; }
    void set5(const V0912ebb0_m28 &v) { m_f5 = v; }
    void set6(const V0912ebb0_m40 &v) { m_f6 = v; }
    void set7(const V0912ebb0_09074994 &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const V0912ebb0_09074b7c &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const V0912ebb0_080641d0 &v) { m_f12 = v; }
    void set13(const char &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const V0912ebb0_09075076 &v) { m_f16 = v; }
    void set17(const char &v) { m_f17 = v; }
    void set18(const V0912ebb0_09074cdc &v) { m_f18 = v; }
    void set19(const V0912ebb0_080641d0 &v) { m_f19 = v; }
    void set20(const V0912ebb0_09074f9e &v) { m_f20 = v; }
    void set21(const V0912ebb0_09074db0 &v) { m_f21 = v; }
    void set22(const int &v) { m_f22 = v; }
    void set23(const int &v) { m_f23 = v; }
};

struct M0912ebb0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0912ebb0 m_data;
};

M0912ebb0 *create0912ebb0_0(void *x, const CHBStubClient *c) __asm__("FUN_0912dde4");

class S0912ebb0 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0912ebb0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V0912ebb0_m12 m_v2;
    V0912ebb0_m44 m_v3;
    V0912ebb0_m11 m_v4;
    char m_pad1[1];
    V0912ebb0_m28 m_v5;
    V0912ebb0_m40 m_v6;
    V0912ebb0_09074994 m_v7;
    int m_v8;
    V0912ebb0_09074b7c m_v9;
    int m_v10;
    int m_v11;
    V0912ebb0_080641d0 m_v12;
    char m_v13;
    char m_pad2[3];
    int m_v14;
    int m_v15;
    V0912ebb0_09075076 m_v16;
    char m_v17;
    char m_pad3[3];
    V0912ebb0_09074cdc m_v18;
    V0912ebb0_080641d0 m_v19;
    V0912ebb0_09074f9e m_v20;
    V0912ebb0_09074db0 m_v21;
    int m_v22;
    int m_v23;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
};

void S0912ebb0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[38];
        int n = 38;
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
        M0912ebb0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0912ebb0_0(this, &client);
            m->set(value());
            break;
        case 0xc000000b:
            if (m_s1 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000005:
            if (m_s2 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000006:
            if (m_s3 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000007:
            if (m_s4 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000008:
            if (m_s5 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000009:
            if (m_s6 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc000000a:
            if (m_s7 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc000000c:
            if (m_s8 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc000000d:
            if (m_s9 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc000000e:
            if (m_s10 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000000:
            if (m_s11 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000001:
            if (m_s12 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000002:
            if (m_s13 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000003:
            if (m_s14 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc0000004:
            if (m_s15 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000f:
            if (m_s16 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000010:
            if (m_s17 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000011:
            if (m_s18 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000012:
            if (m_s19 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000013:
            if (m_s20 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000014:
            if (m_s21 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000015:
            if (m_s22 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000016:
            if (m_s23 == 2) {
                m = create0912ebb0_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091319f0 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M091319f0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091319f0 m_data;
};

M091319f0 *create091319f0_0(void *x, const CHBStubClient *c) __asm__("FUN_091314fc");

class S091319f0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091319f0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S091319f0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[16];
        int n = 16;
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
        M091319f0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091319f0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091319f0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09135790_080641d0 {
    V09135790_080641d0 & operator=(const V09135790_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V09135790_087f8600 {
    V09135790_087f8600 & operator=(const V09135790_087f8600 &o) __asm__("FUN_087f8600");
    char m_0[36];
};

struct V09135790_09075624 {
    V09135790_09075624 & operator=(const V09135790_09075624 &o) __asm__("FUN_09075624");
    char m_0[28];
};

struct V09135790_09132ed8 {
    V09135790_09132ed8 & operator=(const V09135790_09132ed8 &o) __asm__("FUN_09132ed8");
    char m_0[16];
};

struct V09135790_09132f90 {
    V09135790_09132f90 & operator=(const V09135790_09132f90 &o) __asm__("FUN_09132f90");
    char m_0[12];
};

struct V09135790_09133010 {
    V09135790_09133010 & operator=(const V09135790_09133010 &o) __asm__("FUN_09133010");
    char m_0[12];
};

struct V09135790_09133090 {
    V09135790_09133090 & operator=(const V09135790_09133090 &o) __asm__("FUN_09133090");
    char m_0[12];
};

struct V09135790_09135000 {
    V09135790_09135000 & operator=(const V09135790_09135000 &o) __asm__("FUN_09135000");
    char m_0[32];
};

struct D09135790 {
    int m_f1;
    int m_f2;
    V09135790_09075624 m_f3;
    V09135790_09135000 m_f4;
    V09135790_087f8600 m_f5;
    V09135790_09132ed8 m_f6;
    V09135790_09132f90 m_f7;
    V09135790_080641d0 m_f8;
    int m_f9;
    V09135790_09133010 m_f10;
    int m_f11;
    int m_f12;
    V09135790_09133090 m_f13;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const V09135790_09075624 &v) { m_f3 = v; }
    void set4(const V09135790_09135000 &v) { m_f4 = v; }
    void set5(const V09135790_087f8600 &v) { m_f5 = v; }
    void set6(const V09135790_09132ed8 &v) { m_f6 = v; }
    void set7(const V09135790_09132f90 &v) { m_f7 = v; }
    void set8(const V09135790_080641d0 &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const V09135790_09133010 &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const V09135790_09133090 &v) { m_f13 = v; }
};

struct M09135790 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09135790 m_data;
};

M09135790 *create09135790_0(void *x, const CHBStubClient *c) __asm__("FUN_09134344");

class S09135790 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09135790");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    V09135790_09075624 m_v3;
    V09135790_09135000 m_v4;
    V09135790_087f8600 m_v5;
    V09135790_09132ed8 m_v6;
    V09135790_09132f90 m_v7;
    V09135790_080641d0 m_v8;
    int m_v9;
    V09135790_09133010 m_v10;
    int m_v11;
    int m_v12;
    V09135790_09133090 m_v13;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
};

void S09135790::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[45];
        int n = 45;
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
        M09135790 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09135790_0(this, &client);
            m->set(value());
            break;
        case 0xc0000001:
            if (m_s1 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000003:
            if (m_s2 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000000:
            if (m_s3 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000004:
            if (m_s4 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000005:
            if (m_s5 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000006:
            if (m_s6 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000007:
            if (m_s7 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000002:
            if (m_s8 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create09135790_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091393b8_080641d0 {
    V091393b8_080641d0 & operator=(const V091393b8_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct D091393b8 {
    int m_f1;
    V091393b8_080641d0 m_f2;
    int m_f3;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V091393b8_080641d0 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
};

struct M091393b8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091393b8 m_data;
};

M091393b8 *create091393b8_0(void *x, const CHBStubClient *c) __asm__("FUN_09138cc8");

class S091393b8 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091393b8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V091393b8_080641d0 m_v2;
    int m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S091393b8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[24];
        int n = 24;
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
        M091393b8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091393b8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091393b8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091393b8_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091393b8_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0913b860_080641d0 {
    V0913b860_080641d0 & operator=(const V0913b860_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V0913b860_0913b460 {
    V0913b860_0913b460 & operator=(const V0913b860_0913b460 &o) __asm__("FUN_0913b460");
    char m_0[16];
};

struct D0913b860 {
    int m_f1;
    V0913b860_080641d0 m_f2;
    int m_f3;
    V0913b860_0913b460 m_f4;
    int m_f5;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V0913b860_080641d0 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V0913b860_0913b460 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
};

struct M0913b860 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0913b860 m_data;
};

M0913b860 *create0913b860_0(void *x, const CHBStubClient *c) __asm__("FUN_0913b264");

class S0913b860 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0913b860");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V0913b860_080641d0 m_v2;
    int m_v3;
    V0913b860_0913b460 m_v4;
    int m_v5;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
};

void S0913b860::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[9];
        int n = 9;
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
        M0913b860 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0913b860_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0913b860_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0913b860_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0913b860_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0913b860_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0913b860_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0913db44_080641d0 {
    V0913db44_080641d0 & operator=(const V0913db44_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V0913db44_0913d74c {
    V0913db44_0913d74c & operator=(const V0913db44_0913d74c &o) __asm__("FUN_0913d74c");
    char m_0[32];
};

struct D0913db44 {
    int m_f1;
    V0913db44_080641d0 m_f2;
    V0913db44_080641d0 m_f3;
    int m_f4;
    int m_f5;
    V0913db44_0913d74c m_f6;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V0913db44_080641d0 &v) { m_f2 = v; }
    void set3(const V0913db44_080641d0 &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V0913db44_0913d74c &v) { m_f6 = v; }
};

struct M0913db44 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0913db44 m_data;
};

M0913db44 *create0913db44_0(void *x, const CHBStubClient *c) __asm__("FUN_0913d158");

class S0913db44 {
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
    virtual void vf33();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0913db44");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V0913db44_080641d0 m_v2;
    V0913db44_080641d0 m_v3;
    int m_v4;
    int m_v5;
    V0913db44_0913d74c m_v6;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
};

void S0913db44::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[32];
        int n = 32;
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
        M0913db44 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0913db44_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0913db44_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0913db44_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0913db44_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0913db44_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0913db44_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0913db44_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091402c4_080641d0 {
    V091402c4_080641d0 & operator=(const V091402c4_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V091402c4_0913f9b8 {
    V091402c4_0913f9b8 & operator=(const V091402c4_0913f9b8 &o) __asm__("FUN_0913f9b8");
    char m_0[28];
};

struct D091402c4 {
    int m_f1;
    V091402c4_0913f9b8 m_f2;
    int m_f3;
    V091402c4_080641d0 m_f4;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V091402c4_0913f9b8 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V091402c4_080641d0 &v) { m_f4 = v; }
};

struct M091402c4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091402c4 m_data;
};

M091402c4 *create091402c4_0(void *x, const CHBStubClient *c) __asm__("FUN_0913fe50");

class S091402c4 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091402c4");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V091402c4_0913f9b8 m_v2;
    int m_v3;
    V091402c4_080641d0 m_v4;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
};

void S091402c4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[9];
        int n = 9;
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
        M091402c4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091402c4_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091402c4_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091402c4_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091402c4_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091402c4_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091426a0_08985b70 {
    V091426a0_08985b70 & operator=(const V091426a0_08985b70 &o) __asm__("FUN_08985b70");
    char m_0[36];
};

struct D091426a0 {
    int m_f1;
    V091426a0_08985b70 m_f2;
    V091426a0_08985b70 m_f3;
    V091426a0_08985b70 m_f4;
    V091426a0_08985b70 m_f5;
    V091426a0_08985b70 m_f6;
    V091426a0_08985b70 m_f7;
    int m_f8;
    int m_f9;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V091426a0_08985b70 &v) { m_f2 = v; }
    void set3(const V091426a0_08985b70 &v) { m_f3 = v; }
    void set4(const V091426a0_08985b70 &v) { m_f4 = v; }
    void set5(const V091426a0_08985b70 &v) { m_f5 = v; }
    void set6(const V091426a0_08985b70 &v) { m_f6 = v; }
    void set7(const V091426a0_08985b70 &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
};

struct M091426a0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091426a0 m_data;
};

M091426a0 *create091426a0_0(void *x, const CHBStubClient *c) __asm__("FUN_09141dd8");

class S091426a0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091426a0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V091426a0_08985b70 m_v2;
    V091426a0_08985b70 m_v3;
    V091426a0_08985b70 m_v4;
    V091426a0_08985b70 m_v5;
    V091426a0_08985b70 m_v6;
    V091426a0_08985b70 m_v7;
    int m_v8;
    int m_v9;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
};

void S091426a0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[15];
        int n = 15;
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
        M091426a0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091426a0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091426a0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091426a0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091426a0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091426a0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create091426a0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000006:
            if (m_s6 == 2) {
                m = create091426a0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000005:
            if (m_s7 == 2) {
                m = create091426a0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create091426a0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create091426a0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09147520_09144260 {
    V09147520_09144260 & operator=(const V09147520_09144260 &o) __asm__("FUN_09144260");
    char m_0[104];
};

struct V09147520_091443ce {
    V09147520_091443ce & operator=(const V09147520_091443ce &o) __asm__("FUN_091443ce");
    char m_0[12];
};

struct V09147520_09144454 {
    V09147520_09144454 & operator=(const V09147520_09144454 &o) __asm__("FUN_09144454");
    char m_0[16];
};

struct V09147520_09144512 {
    V09147520_09144512 & operator=(const V09147520_09144512 &o) __asm__("FUN_09144512");
    char m_0[12];
};

struct V09147520_0914458e {
    V09147520_0914458e & operator=(const V09147520_0914458e &o) __asm__("FUN_0914458e");
    char m_0[28];
};

struct V09147520_09144654 {
    V09147520_09144654 & operator=(const V09147520_09144654 &o) __asm__("FUN_09144654");
    char m_0[20];
};

struct V09147520_091446fa {
    V09147520_091446fa & operator=(const V09147520_091446fa &o) __asm__("FUN_091446fa");
    char m_0[16];
};

struct V09147520_09144796 {
    V09147520_09144796 & operator=(const V09147520_09144796 &o) __asm__("FUN_09144796");
    char m_0[16];
};

struct V09147520_0914481a {
    V09147520_0914481a & operator=(const V09147520_0914481a &o) __asm__("FUN_0914481a");
    char m_0[16];
};

struct D09147520 {
    V09147520_091443ce m_f1;
    V09147520_09144260 m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    V09147520_09144454 m_f7;
    int m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    V09147520_09144512 m_f12;
    V09147520_09144512 m_f13;
    V09147520_09144512 m_f14;
    V09147520_09144512 m_f15;
    int m_f16;
    int m_f17;
    int m_f18;
    int m_f19;
    int m_f20;
    int m_f21;
    V09147520_09144796 m_f22;
    V09147520_0914458e m_f23;
    int m_f24;
    int m_f25;
    int m_f26;
    int m_f27;
    int m_f28;
    int m_f29;
    int m_f30;
    V09147520_091446fa m_f31;
    int m_f32;
    int m_f33;
    int m_f34;
    int m_f35;
    int m_f36;
    int m_f37;
    int m_f38;
    int m_f39;
    V09147520_09144654 m_f40;
    V09147520_09144654 m_f41;
    V09147520_09144654 m_f42;
    V09147520_0914481a m_f43;
    int m_f44;
    V09147520_09144454 m_f45;
    void set1(const V09147520_091443ce &v) { m_f1 = v; }
    void set2(const V09147520_09144260 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const V09147520_09144454 &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const V09147520_09144512 &v) { m_f12 = v; }
    void set13(const V09147520_09144512 &v) { m_f13 = v; }
    void set14(const V09147520_09144512 &v) { m_f14 = v; }
    void set15(const V09147520_09144512 &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
    void set19(const int &v) { m_f19 = v; }
    void set20(const int &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
    void set22(const V09147520_09144796 &v) { m_f22 = v; }
    void set23(const V09147520_0914458e &v) { m_f23 = v; }
    void set24(const int &v) { m_f24 = v; }
    void set25(const int &v) { m_f25 = v; }
    void set26(const int &v) { m_f26 = v; }
    void set27(const int &v) { m_f27 = v; }
    void set28(const int &v) { m_f28 = v; }
    void set29(const int &v) { m_f29 = v; }
    void set30(const int &v) { m_f30 = v; }
    void set31(const V09147520_091446fa &v) { m_f31 = v; }
    void set32(const int &v) { m_f32 = v; }
    void set33(const int &v) { m_f33 = v; }
    void set34(const int &v) { m_f34 = v; }
    void set35(const int &v) { m_f35 = v; }
    void set36(const int &v) { m_f36 = v; }
    void set37(const int &v) { m_f37 = v; }
    void set38(const int &v) { m_f38 = v; }
    void set39(const int &v) { m_f39 = v; }
    void set40(const V09147520_09144654 &v) { m_f40 = v; }
    void set41(const V09147520_09144654 &v) { m_f41 = v; }
    void set42(const V09147520_09144654 &v) { m_f42 = v; }
    void set43(const V09147520_0914481a &v) { m_f43 = v; }
    void set44(const int &v) { m_f44 = v; }
    void set45(const V09147520_09144454 &v) { m_f45 = v; }
};

struct M09147520 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09147520 m_data;
};

M09147520 *create09147520_0(void *x, const CHBStubClient *c) __asm__("FUN_091457b8");

class S09147520 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09147520");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V09147520_091443ce m_v1;
    V09147520_09144260 m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    V09147520_09144454 m_v7;
    int m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    V09147520_09144512 m_v12;
    V09147520_09144512 m_v13;
    V09147520_09144512 m_v14;
    V09147520_09144512 m_v15;
    int m_v16;
    int m_v17;
    int m_v18;
    int m_v19;
    int m_v20;
    int m_v21;
    V09147520_09144796 m_v22;
    V09147520_0914458e m_v23;
    int m_v24;
    int m_v25;
    int m_v26;
    int m_v27;
    int m_v28;
    int m_v29;
    int m_v30;
    V09147520_091446fa m_v31;
    int m_v32;
    int m_v33;
    int m_v34;
    int m_v35;
    int m_v36;
    int m_v37;
    int m_v38;
    int m_v39;
    V09147520_09144654 m_v40;
    V09147520_09144654 m_v41;
    V09147520_09144654 m_v42;
    V09147520_0914481a m_v43;
    int m_v44;
    V09147520_09144454 m_v45;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
    int m_s27;
    int m_s28;
    int m_s29;
    int m_s30;
    int m_s31;
    int m_s32;
    int m_s33;
    int m_s34;
    int m_s35;
    int m_s36;
    int m_s37;
    int m_s38;
    int m_s39;
    int m_s40;
    int m_s41;
    int m_s42;
    int m_s43;
    int m_s44;
    int m_s45;
};

void S09147520::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[92];
        int n = 92;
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
        M09147520 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09147520_0(this, &client);
            m->set(value());
            break;
        case 0xc0000021:
            if (m_s1 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000004:
            if (m_s2 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000000:
            if (m_s3 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000005:
            if (m_s4 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000006:
            if (m_s5 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000007:
            if (m_s6 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000001:
            if (m_s7 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000002:
            if (m_s8 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000003:
            if (m_s12 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000b:
            if (m_s13 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000c:
            if (m_s14 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000d:
            if (m_s15 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000f:
            if (m_s16 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000010:
            if (m_s17 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000011:
            if (m_s18 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000012:
            if (m_s19 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000013:
            if (m_s20 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000023:
            if (m_s21 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000022:
            if (m_s22 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000016:
            if (m_s23 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000024:
            if (m_s24 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000025:
            if (m_s25 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc0000026:
            if (m_s26 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        case 0xc0000014:
            if (m_s27 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set27(m_v27);
            }
            break;
        case 0xc0000015:
            if (m_s28 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set28(m_v28);
            }
            break;
        case 0xc0000017:
            if (m_s29 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set29(m_v29);
            }
            break;
        case 0xc0000018:
            if (m_s30 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set30(m_v30);
            }
            break;
        case 0xc000000e:
            if (m_s31 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set31(m_v31);
            }
            break;
        case 0xc0000019:
            if (m_s32 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set32(m_v32);
            }
            break;
        case 0xc000001a:
            if (m_s33 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set33(m_v33);
            }
            break;
        case 0xc000001b:
            if (m_s34 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set34(m_v34);
            }
            break;
        case 0xc000001c:
            if (m_s35 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set35(m_v35);
            }
            break;
        case 0xc000001d:
            if (m_s36 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set36(m_v36);
            }
            break;
        case 0xc000001e:
            if (m_s37 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set37(m_v37);
            }
            break;
        case 0xc000001f:
            if (m_s38 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set38(m_v38);
            }
            break;
        case 0xc0000020:
            if (m_s39 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set39(m_v39);
            }
            break;
        case 0xc0000027:
            if (m_s40 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set40(m_v40);
            }
            break;
        case 0xc0000028:
            if (m_s41 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set41(m_v41);
            }
            break;
        case 0xc0000029:
            if (m_s42 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set42(m_v42);
            }
            break;
        case 0xc000002a:
            if (m_s43 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set43(m_v43);
            }
            break;
        case 0xc000002b:
            if (m_s44 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set44(m_v44);
            }
            break;
        case 0xc000002c:
            if (m_s45 == 2) {
                m = create09147520_0(this, &client);
                m->m_data.set45(m_v45);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0914dfe0_0914b04c {
    V0914dfe0_0914b04c & operator=(const V0914dfe0_0914b04c &o) __asm__("FUN_0914b04c");
    char m_0[32];
};

struct V0914dfe0_0914b110 {
    V0914dfe0_0914b110 & operator=(const V0914dfe0_0914b110 &o) __asm__("FUN_0914b110");
    char m_0[32];
};

struct V0914dfe0_0914b260 {
    V0914dfe0_0914b260 & operator=(const V0914dfe0_0914b260 &o) __asm__("FUN_0914b260");
    char m_0[40];
};

struct V0914dfe0_0914b31c {
    V0914dfe0_0914b31c & operator=(const V0914dfe0_0914b31c &o) __asm__("FUN_0914b31c");
    char m_0[24];
};

struct V0914dfe0_0914b3c0 {
    V0914dfe0_0914b3c0 & operator=(const V0914dfe0_0914b3c0 &o) __asm__("FUN_0914b3c0");
    char m_0[24];
};

struct V0914dfe0_0914b464 {
    V0914dfe0_0914b464 & operator=(const V0914dfe0_0914b464 &o) __asm__("FUN_0914b464");
    char m_0[24];
};

struct V0914dfe0_0914b506 {
    V0914dfe0_0914b506 & operator=(const V0914dfe0_0914b506 &o) __asm__("FUN_0914b506");
    char m_0[20];
};

struct V0914dfe0_0914b59a {
    V0914dfe0_0914b59a & operator=(const V0914dfe0_0914b59a &o) __asm__("FUN_0914b59a");
    char m_0[20];
};

struct V0914dfe0_0914b640 {
    V0914dfe0_0914b640 & operator=(const V0914dfe0_0914b640 &o) __asm__("FUN_0914b640");
    char m_0[56];
};

struct V0914dfe0_0914b750 {
    V0914dfe0_0914b750 & operator=(const V0914dfe0_0914b750 &o) __asm__("FUN_0914b750");
    char m_0[16];
};

struct V0914dfe0_0914b7e4 {
    V0914dfe0_0914b7e4 & operator=(const V0914dfe0_0914b7e4 &o) __asm__("FUN_0914b7e4");
    char m_0[8];
};

struct V0914dfe0_0914b864 {
    V0914dfe0_0914b864 & operator=(const V0914dfe0_0914b864 &o) __asm__("FUN_0914b864");
    char m_0[24];
};

struct D0914dfe0 {
    V0914dfe0_0914b04c m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    int m_f13;
    V0914dfe0_0914b110 m_f14;
    V0914dfe0_0914b260 m_f15;
    V0914dfe0_0914b31c m_f16;
    V0914dfe0_0914b3c0 m_f17;
    V0914dfe0_0914b464 m_f18;
    V0914dfe0_0914b59a m_f19;
    V0914dfe0_0914b506 m_f20;
    int m_f21;
    V0914dfe0_0914b640 m_f22;
    int m_f23;
    int m_f24;
    int m_f25;
    int m_f26;
    V0914dfe0_0914b750 m_f27;
    int m_f28;
    int m_f29;
    V0914dfe0_0914b7e4 m_f30;
    V0914dfe0_0914b864 m_f31;
    int m_f32;
    int m_f33;
    int m_f34;
    int m_f35;
    int m_f36;
    int m_f37;
    void set1(const V0914dfe0_0914b04c &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const V0914dfe0_0914b110 &v) { m_f14 = v; }
    void set15(const V0914dfe0_0914b260 &v) { m_f15 = v; }
    void set16(const V0914dfe0_0914b31c &v) { m_f16 = v; }
    void set17(const V0914dfe0_0914b3c0 &v) { m_f17 = v; }
    void set18(const V0914dfe0_0914b464 &v) { m_f18 = v; }
    void set19(const V0914dfe0_0914b59a &v) { m_f19 = v; }
    void set20(const V0914dfe0_0914b506 &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
    void set22(const V0914dfe0_0914b640 &v) { m_f22 = v; }
    void set23(const int &v) { m_f23 = v; }
    void set24(const int &v) { m_f24 = v; }
    void set25(const int &v) { m_f25 = v; }
    void set26(const int &v) { m_f26 = v; }
    void set27(const V0914dfe0_0914b750 &v) { m_f27 = v; }
    void set28(const int &v) { m_f28 = v; }
    void set29(const int &v) { m_f29 = v; }
    void set30(const V0914dfe0_0914b7e4 &v) { m_f30 = v; }
    void set31(const V0914dfe0_0914b864 &v) { m_f31 = v; }
    void set32(const int &v) { m_f32 = v; }
    void set33(const int &v) { m_f33 = v; }
    void set34(const int &v) { m_f34 = v; }
    void set35(const int &v) { m_f35 = v; }
    void set36(const int &v) { m_f36 = v; }
    void set37(const int &v) { m_f37 = v; }
};

struct M0914dfe0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0914dfe0 m_data;
};

M0914dfe0 *create0914dfe0_0(void *x, const CHBStubClient *c) __asm__("FUN_0914c85c");

class S0914dfe0 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0914dfe0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0914dfe0_0914b04c m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    int m_v13;
    V0914dfe0_0914b110 m_v14;
    V0914dfe0_0914b260 m_v15;
    V0914dfe0_0914b31c m_v16;
    V0914dfe0_0914b3c0 m_v17;
    V0914dfe0_0914b464 m_v18;
    V0914dfe0_0914b59a m_v19;
    V0914dfe0_0914b506 m_v20;
    int m_v21;
    V0914dfe0_0914b640 m_v22;
    int m_v23;
    int m_v24;
    int m_v25;
    int m_v26;
    V0914dfe0_0914b750 m_v27;
    int m_v28;
    int m_v29;
    V0914dfe0_0914b7e4 m_v30;
    V0914dfe0_0914b864 m_v31;
    int m_v32;
    int m_v33;
    int m_v34;
    int m_v35;
    int m_v36;
    int m_v37;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
    int m_s27;
    int m_s28;
    int m_s29;
    int m_s30;
    int m_s31;
    int m_s32;
    int m_s33;
    int m_s34;
    int m_s35;
    int m_s36;
    int m_s37;
};

void S0914dfe0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[66];
        int n = 66;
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
        M0914dfe0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0914dfe0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000008:
            if (m_s3 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000007:
            if (m_s4 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000002:
            if (m_s5 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000003:
            if (m_s6 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000004:
            if (m_s7 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000005:
            if (m_s8 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000006:
            if (m_s9 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000d:
            if (m_s14 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000e:
            if (m_s15 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000f:
            if (m_s16 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000010:
            if (m_s17 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000011:
            if (m_s18 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000012:
            if (m_s19 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000013:
            if (m_s20 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000014:
            if (m_s21 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000015:
            if (m_s22 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000016:
            if (m_s23 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000017:
            if (m_s24 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000018:
            if (m_s25 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc0000019:
            if (m_s26 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        case 0xc000001a:
            if (m_s27 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set27(m_v27);
            }
            break;
        case 0xc000001b:
            if (m_s28 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set28(m_v28);
            }
            break;
        case 0xc000001c:
            if (m_s29 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set29(m_v29);
            }
            break;
        case 0xc000001d:
            if (m_s30 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set30(m_v30);
            }
            break;
        case 0xc000001e:
            if (m_s31 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set31(m_v31);
            }
            break;
        case 0xc000001f:
            if (m_s32 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set32(m_v32);
            }
            break;
        case 0xc0000022:
            if (m_s33 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set33(m_v33);
            }
            break;
        case 0xc0000020:
            if (m_s34 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set34(m_v34);
            }
            break;
        case 0xc0000021:
            if (m_s35 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set35(m_v35);
            }
            break;
        case 0xc0000023:
            if (m_s36 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set36(m_v36);
            }
            break;
        case 0xc0000024:
            if (m_s37 == 2) {
                m = create0914dfe0_0(this, &client);
                m->m_data.set37(m_v37);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09151ef0_0915426c {
    V09151ef0_0915426c & operator=(const V09151ef0_0915426c &o) __asm__("FUN_0915426c");
    char m_0[16];
};

struct V09151ef0_091542f4 {
    V09151ef0_091542f4 & operator=(const V09151ef0_091542f4 &o) __asm__("FUN_091542f4");
    char m_0[24];
};

struct V09151ef0_09154394 {
    V09151ef0_09154394 & operator=(const V09151ef0_09154394 &o) __asm__("FUN_09154394");
    char m_0[16];
};

struct V09151ef0_09154414 {
    V09151ef0_09154414 & operator=(const V09151ef0_09154414 &o) __asm__("FUN_09154414");
    char m_0[8];
};

struct V09151ef0_09154476 {
    V09151ef0_09154476 & operator=(const V09151ef0_09154476 &o) __asm__("FUN_09154476");
    char m_0[4];
};

struct D09151ef0 {
    V09151ef0_091542f4 m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    V09151ef0_0915426c m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    V09151ef0_09154394 m_f10;
    int m_f11;
    int m_f12;
    int m_f13;
    V09151ef0_09154414 m_f14;
    int m_f15;
    int m_f16;
    int m_f17;
    int m_f18;
    V09151ef0_09154476 m_f19;
    int m_f20;
    void set1(const V09151ef0_091542f4 &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const V09151ef0_0915426c &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const V09151ef0_09154394 &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const V09151ef0_09154414 &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
    void set19(const V09151ef0_09154476 &v) { m_f19 = v; }
    void set20(const int &v) { m_f20 = v; }
};

struct M09151ef0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09151ef0 m_data;
};

M09151ef0 *create09151ef0_0(void *x, const CHBStubClient *c) __asm__("FUN_091512b0");

class S09151ef0 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09151ef0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V09151ef0_091542f4 m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    V09151ef0_0915426c m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    V09151ef0_09154394 m_v10;
    int m_v11;
    int m_v12;
    int m_v13;
    V09151ef0_09154414 m_v14;
    int m_v15;
    int m_v16;
    int m_v17;
    int m_v18;
    V09151ef0_09154476 m_v19;
    int m_v20;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
};

void S09151ef0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[37];
        int n = 37;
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
        M09151ef0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09151ef0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000009:
            if (m_s1 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000003:
            if (m_s2 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000005:
            if (m_s3 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc000000f:
            if (m_s4 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000008:
            if (m_s5 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc000000d:
            if (m_s6 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc000000c:
            if (m_s7 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000004:
            if (m_s8 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc000000e:
            if (m_s9 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc000000a:
            if (m_s10 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000000:
            if (m_s11 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000001:
            if (m_s12 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000002:
            if (m_s13 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000b:
            if (m_s14 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc0000006:
            if (m_s15 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc0000007:
            if (m_s16 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000010:
            if (m_s17 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000011:
            if (m_s18 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000012:
            if (m_s19 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000013:
            if (m_s20 == 2) {
                m = create09151ef0_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0915711c_080641d0 {
    V0915711c_080641d0 & operator=(const V0915711c_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V0915711c_0915485e {
    V0915711c_0915485e & operator=(const V0915711c_0915485e &o) __asm__("FUN_0915485e");
    char m_0[20];
};

struct V0915711c_091548f2 {
    V0915711c_091548f2 & operator=(const V0915711c_091548f2 &o) __asm__("FUN_091548f2");
    char m_0[20];
};

struct V0915711c_091549e8 {
    V0915711c_091549e8 & operator=(const V0915711c_091549e8 &o) __asm__("FUN_091549e8");
    char m_0[4];
};

struct V0915711c_09154a98 {
    V0915711c_09154a98 & operator=(const V0915711c_09154a98 &o) __asm__("FUN_09154a98");
    char m_0[8];
};

struct V0915711c_09154b6c {
    V0915711c_09154b6c & operator=(const V0915711c_09154b6c &o) __asm__("FUN_09154b6c");
    char m_0[28];
};

struct V0915711c_09154c46 {
    V0915711c_09154c46 & operator=(const V0915711c_09154c46 &o) __asm__("FUN_09154c46");
    char m_0[64];
};

struct V0915711c_09154e16 {
    V0915711c_09154e16 & operator=(const V0915711c_09154e16 &o) __asm__("FUN_09154e16");
    char m_0[12];
};

struct V0915711c_09154eb2 {
    V0915711c_09154eb2 & operator=(const V0915711c_09154eb2 &o) __asm__("FUN_09154eb2");
    char m_0[16];
};

struct V0915711c_09154f3a {
    V0915711c_09154f3a & operator=(const V0915711c_09154f3a &o) __asm__("FUN_09154f3a");
    char m_0[24];
};

struct V0915711c_09154fea {
    V0915711c_09154fea & operator=(const V0915711c_09154fea &o) __asm__("FUN_09154fea");
    char m_0[48];
};

struct V0915711c_0915510c {
    V0915711c_0915510c & operator=(const V0915711c_0915510c &o) __asm__("FUN_0915510c");
    char m_0[64];
};

struct D0915711c {
    V0915711c_0915485e m_f1;
    V0915711c_091548f2 m_f2;
    V0915711c_091549e8 m_f3;
    V0915711c_09154a98 m_f4;
    V0915711c_09154b6c m_f5;
    V0915711c_09154c46 m_f6;
    V0915711c_09154e16 m_f7;
    int m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    int m_f13;
    int m_f14;
    int m_f15;
    int m_f16;
    int m_f17;
    V0915711c_09154eb2 m_f18;
    V0915711c_09154f3a m_f19;
    V0915711c_09154fea m_f20;
    V0915711c_0915510c m_f21;
    V0915711c_080641d0 m_f22;
    int m_f23;
    void set1(const V0915711c_0915485e &v) { m_f1 = v; }
    void set2(const V0915711c_091548f2 &v) { m_f2 = v; }
    void set3(const V0915711c_091549e8 &v) { m_f3 = v; }
    void set4(const V0915711c_09154a98 &v) { m_f4 = v; }
    void set5(const V0915711c_09154b6c &v) { m_f5 = v; }
    void set6(const V0915711c_09154c46 &v) { m_f6 = v; }
    void set7(const V0915711c_09154e16 &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const V0915711c_09154eb2 &v) { m_f18 = v; }
    void set19(const V0915711c_09154f3a &v) { m_f19 = v; }
    void set20(const V0915711c_09154fea &v) { m_f20 = v; }
    void set21(const V0915711c_0915510c &v) { m_f21 = v; }
    void set22(const V0915711c_080641d0 &v) { m_f22 = v; }
    void set23(const int &v) { m_f23 = v; }
};

struct M0915711c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0915711c m_data;
};

M0915711c *create0915711c_0(void *x, const CHBStubClient *c) __asm__("FUN_0915621c");

class S0915711c {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0915711c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0915711c_0915485e m_v1;
    V0915711c_091548f2 m_v2;
    V0915711c_091549e8 m_v3;
    V0915711c_09154a98 m_v4;
    V0915711c_09154b6c m_v5;
    V0915711c_09154c46 m_v6;
    V0915711c_09154e16 m_v7;
    int m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    int m_v13;
    int m_v14;
    int m_v15;
    int m_v16;
    int m_v17;
    V0915711c_09154eb2 m_v18;
    V0915711c_09154f3a m_v19;
    V0915711c_09154fea m_v20;
    V0915711c_0915510c m_v21;
    V0915711c_080641d0 m_v22;
    int m_v23;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
};

void S0915711c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[43];
        int n = 43;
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
        M0915711c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0915711c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000008:
            if (m_s7 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000009:
            if (m_s8 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000006:
            if (m_s9 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000007:
            if (m_s10 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000d:
            if (m_s14 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000e:
            if (m_s15 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000f:
            if (m_s16 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000010:
            if (m_s17 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000011:
            if (m_s18 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000012:
            if (m_s19 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000013:
            if (m_s20 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000014:
            if (m_s21 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000015:
            if (m_s22 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000016:
            if (m_s23 == 2) {
                m = create0915711c_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0915ac3c_09159d40 {
    V0915ac3c_09159d40 & operator=(const V0915ac3c_09159d40 &o) __asm__("FUN_09159d40");
    char m_0[24];
};

struct V0915ac3c_09159dfc {
    V0915ac3c_09159dfc & operator=(const V0915ac3c_09159dfc &o) __asm__("FUN_09159dfc");
    char m_0[32];
};

struct D0915ac3c {
    V0915ac3c_09159dfc m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    V0915ac3c_09159d40 m_f10;
    int m_f11;
    int m_f12;
    int m_f13;
    int m_f14;
    int m_f15;
    int m_f16;
    void set1(const V0915ac3c_09159dfc &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const V0915ac3c_09159d40 &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
};

struct M0915ac3c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0915ac3c m_data;
};

M0915ac3c *create0915ac3c_0(void *x, const CHBStubClient *c) __asm__("FUN_0915a2d0");

class S0915ac3c {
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
    virtual void vf33();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0915ac3c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0915ac3c_09159dfc m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    V0915ac3c_09159d40 m_v10;
    int m_v11;
    int m_v12;
    int m_v13;
    int m_v14;
    int m_v15;
    int m_v16;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
};

void S0915ac3c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[32];
        int n = 32;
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
        M0915ac3c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0915ac3c_0(this, &client);
            m->set(value());
            break;
        case 0xc000000d:
            if (m_s1 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc000000f:
            if (m_s2 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc000000e:
            if (m_s3 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000005:
            if (m_s4 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000006:
            if (m_s5 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000007:
            if (m_s6 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000008:
            if (m_s7 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000009:
            if (m_s8 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc000000a:
            if (m_s9 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc000000b:
            if (m_s10 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000003:
            if (m_s11 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000001:
            if (m_s12 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000000:
            if (m_s13 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000002:
            if (m_s14 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000c:
            if (m_s15 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc0000004:
            if (m_s16 == 2) {
                m = create0915ac3c_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0915dc20_0915c846 {
    V0915dc20_0915c846 & operator=(const V0915dc20_0915c846 &o) __asm__("FUN_0915c846");
    char m_0[28];
};

struct V0915dc20_0915c90c {
    V0915dc20_0915c90c & operator=(const V0915dc20_0915c90c &o) __asm__("FUN_0915c90c");
    char m_0[16];
};

struct V0915dc20_0915c990 {
    V0915dc20_0915c990 & operator=(const V0915dc20_0915c990 &o) __asm__("FUN_0915c990");
    char m_0[16];
};

struct V0915dc20_0915ca12 {
    V0915dc20_0915ca12 & operator=(const V0915dc20_0915ca12 &o) __asm__("FUN_0915ca12");
    char m_0[12];
};

struct D0915dc20 {
    V0915dc20_0915c846 m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    V0915dc20_0915c90c m_f8;
    V0915dc20_0915c990 m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    V0915dc20_0915ca12 m_f13;
    int m_f14;
    int m_f15;
    int m_f16;
    void set1(const V0915dc20_0915c846 &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const V0915dc20_0915c90c &v) { m_f8 = v; }
    void set9(const V0915dc20_0915c990 &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const V0915dc20_0915ca12 &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
};

struct M0915dc20 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0915dc20 m_data;
};

M0915dc20 *create0915dc20_0(void *x, const CHBStubClient *c) __asm__("FUN_0915cff0");

class S0915dc20 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0915dc20");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0915dc20_0915c846 m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    V0915dc20_0915c90c m_v8;
    V0915dc20_0915c990 m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    V0915dc20_0915ca12 m_v13;
    int m_v14;
    int m_v15;
    int m_v16;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
};

void S0915dc20::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[36];
        int n = 36;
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
        M0915dc20 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0915dc20_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000d:
            if (m_s14 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000e:
            if (m_s15 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000f:
            if (m_s16 == 2) {
                m = create0915dc20_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09161a9c_08086194 {
    V09161a9c_08086194 & operator=(const V09161a9c_08086194 &o) __asm__("FUN_08086194");
    char m_0[16];
};

struct V09161a9c_0915fbc8 {
    V09161a9c_0915fbc8 & operator=(const V09161a9c_0915fbc8 &o) __asm__("FUN_0915fbc8");
    char m_0[56];
};

struct V09161a9c_0915fcf4 {
    V09161a9c_0915fcf4 & operator=(const V09161a9c_0915fcf4 &o) __asm__("FUN_0915fcf4");
    char m_0[16];
};

struct V09161a9c_0915fd8a {
    V09161a9c_0915fd8a & operator=(const V09161a9c_0915fd8a &o) __asm__("FUN_0915fd8a");
    char m_0[4];
};

struct V09161a9c_0915fe00 {
    V09161a9c_0915fe00 & operator=(const V09161a9c_0915fe00 &o) __asm__("FUN_0915fe00");
    char m_0[20];
};

struct D09161a9c {
    int m_f1;
    char m_f2;
    char m_pad0[3];
    V09161a9c_08086194 m_f3;
    V09161a9c_0915fbc8 m_f4;
    int m_f5;
    int m_f6;
    V09161a9c_0915fcf4 m_f7;
    V09161a9c_0915fd8a m_f8;
    int m_f9;
    int m_f10;
    short m_f11;
    short m_f12;
    int m_f13;
    V09161a9c_0915fe00 m_f14;
    int m_f15;
    int m_f16;
    int m_f17;
    int m_f18;
    int m_f19;
    int m_f20;
    int m_f21;
    int m_f22;
    int m_f23;
    int m_f24;
    int m_f25;
    void set1(const int &v) { m_f1 = v; }
    void set2(const char &v) { m_f2 = v; }
    void set3(const V09161a9c_08086194 &v) { m_f3 = v; }
    void set4(const V09161a9c_0915fbc8 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const V09161a9c_0915fcf4 &v) { m_f7 = v; }
    void set8(const V09161a9c_0915fd8a &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const short &v) { m_f11 = v; }
    void set12(const short &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const V09161a9c_0915fe00 &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
    void set19(const int &v) { m_f19 = v; }
    void set20(const int &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
    void set22(const int &v) { m_f22 = v; }
    void set23(const int &v) { m_f23 = v; }
    void set24(const int &v) { m_f24 = v; }
    void set25(const int &v) { m_f25 = v; }
};

struct M09161a9c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09161a9c m_data;
};

M09161a9c *create09161a9c_0(void *x, const CHBStubClient *c) __asm__("FUN_091609b8");

class S09161a9c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09161a9c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    char m_v2;
    char m_pad1[3];
    V09161a9c_08086194 m_v3;
    V09161a9c_0915fbc8 m_v4;
    int m_v5;
    int m_v6;
    V09161a9c_0915fcf4 m_v7;
    V09161a9c_0915fd8a m_v8;
    int m_v9;
    int m_v10;
    short m_v11;
    short m_v12;
    int m_v13;
    V09161a9c_0915fe00 m_v14;
    int m_v15;
    int m_v16;
    int m_v17;
    int m_v18;
    int m_v19;
    int m_v20;
    int m_v21;
    int m_v22;
    int m_v23;
    int m_v24;
    int m_v25;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
};

void S09161a9c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[28];
        int n = 28;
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
        M09161a9c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09161a9c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000008:
            if (m_s2 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000001:
            if (m_s3 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000009:
            if (m_s5 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc000000a:
            if (m_s6 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000003:
            if (m_s7 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000004:
            if (m_s8 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000005:
            if (m_s9 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000006:
            if (m_s10 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000b:
            if (m_s11 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000c:
            if (m_s12 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000007:
            if (m_s13 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000d:
            if (m_s14 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000e:
            if (m_s15 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000f:
            if (m_s16 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000010:
            if (m_s17 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000011:
            if (m_s18 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000012:
            if (m_s19 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000013:
            if (m_s20 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000014:
            if (m_s21 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000015:
            if (m_s22 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000016:
            if (m_s23 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000017:
            if (m_s24 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000018:
            if (m_s25 == 2) {
                m = create09161a9c_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091648d0_0916680c {
    V091648d0_0916680c & operator=(const V091648d0_0916680c &o) __asm__("FUN_0916680c");
    char m_0[48];
};

struct V091648d0_09166916 {
    V091648d0_09166916 & operator=(const V091648d0_09166916 &o) __asm__("FUN_09166916");
    char m_0[60];
};

struct D091648d0 {
    V091648d0_0916680c m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    V091648d0_09166916 m_f13;
    int m_f14;
    int m_f15;
    int m_f16;
    int m_f17;
    int m_f18;
    int m_f19;
    int m_f20;
    int m_f21;
    void set1(const V091648d0_0916680c &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const V091648d0_09166916 &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
    void set19(const int &v) { m_f19 = v; }
    void set20(const int &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
};

struct M091648d0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091648d0 m_data;
};

M091648d0 *create091648d0_0(void *x, const CHBStubClient *c) __asm__("FUN_09163c84");

class S091648d0 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091648d0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V091648d0_0916680c m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    V091648d0_09166916 m_v13;
    int m_v14;
    int m_v15;
    int m_v16;
    int m_v17;
    int m_v18;
    int m_v19;
    int m_v20;
    int m_v21;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
};

void S091648d0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[38];
        int n = 38;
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
        M091648d0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091648d0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc000000f:
            if (m_s7 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000010:
            if (m_s8 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000011:
            if (m_s9 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000012:
            if (m_s10 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000013:
            if (m_s11 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000014:
            if (m_s12 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000006:
            if (m_s13 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000007:
            if (m_s14 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc0000008:
            if (m_s15 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc0000009:
            if (m_s16 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000000a:
            if (m_s17 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc000000b:
            if (m_s18 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc000000c:
            if (m_s19 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc000000d:
            if (m_s20 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc000000e:
            if (m_s21 == 2) {
                m = create091648d0_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091671f8 {
};

struct M091671f8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091671f8 m_data;
};

M091671f8 *create091671f8_0(void *x, const CHBStubClient *c) __asm__("FUN_09167134");

class S091671f8 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091671f8");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S091671f8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M091671f8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091671f8_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09169c5c_080641d0 {
    V09169c5c_080641d0 & operator=(const V09169c5c_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V09169c5c_09076084 {
    V09169c5c_09076084 & operator=(const V09169c5c_09076084 &o) __asm__("FUN_09076084");
    char m_0[16];
};

struct V09169c5c_09076178 {
    V09169c5c_09076178 & operator=(const V09169c5c_09076178 &o) __asm__("FUN_09076178");
    char m_0[28];
};

struct V09169c5c_090765f8 {
    V09169c5c_090765f8 & operator=(const V09169c5c_090765f8 &o) __asm__("FUN_090765f8");
    char m_0[16];
};

struct V09169c5c_09076748 {
    V09169c5c_09076748 & operator=(const V09169c5c_09076748 &o) __asm__("FUN_09076748");
    char m_0[8];
};

struct V09169c5c_09076800 {
    V09169c5c_09076800 & operator=(const V09169c5c_09076800 &o) __asm__("FUN_09076800");
    char m_0[40];
};

struct V09169c5c_09076ca8 {
    V09169c5c_09076ca8 & operator=(const V09169c5c_09076ca8 &o) __asm__("FUN_09076ca8");
    char m_0[36];
};

struct V09169c5c_09168a30 {
    V09169c5c_09168a30 & operator=(const V09169c5c_09168a30 &o) __asm__("FUN_09168a30");
    char m_0[28];
};

struct V09169c5c_09168b04 {
    V09169c5c_09168b04 & operator=(const V09169c5c_09168b04 &o) __asm__("FUN_09168b04");
    char m_0[48];
};

struct V09169c5c_09168bd8 {
    V09169c5c_09168bd8 & operator=(const V09169c5c_09168bd8 &o) __asm__("FUN_09168bd8");
    char m_0[40];
};

struct V09169c5c_09168cac {
    V09169c5c_09168cac & operator=(const V09169c5c_09168cac &o) __asm__("FUN_09168cac");
    char m_0[20];
};

struct V09169c5c_09168fe0 {
    V09169c5c_09168fe0 & operator=(const V09169c5c_09168fe0 &o) __asm__("FUN_09168fe0");
    char m_0[60];
};

struct D09169c5c {
    V09169c5c_09076084 m_f1;
    V09169c5c_09076ca8 m_f2;
    V09169c5c_09076178 m_f3;
    V09169c5c_09076748 m_f4;
    V09169c5c_09168a30 m_f5;
    V09169c5c_09168b04 m_f6;
    V09169c5c_09168bd8 m_f7;
    V09169c5c_09168fe0 m_f8;
    V09169c5c_09168cac m_f9;
    V09169c5c_090765f8 m_f10;
    int m_f11;
    char m_f12;
    char m_pad0[3];
    int m_f13;
    int m_f14;
    int m_f15;
    short m_f16;
    char m_pad1[2];
    int m_f17;
    int m_f18;
    short m_f19;
    char m_pad2[2];
    V09169c5c_09076800 m_f20;
    int m_f21;
    V09169c5c_080641d0 m_f22;
    void set1(const V09169c5c_09076084 &v) { m_f1 = v; }
    void set2(const V09169c5c_09076ca8 &v) { m_f2 = v; }
    void set3(const V09169c5c_09076178 &v) { m_f3 = v; }
    void set4(const V09169c5c_09076748 &v) { m_f4 = v; }
    void set5(const V09169c5c_09168a30 &v) { m_f5 = v; }
    void set6(const V09169c5c_09168b04 &v) { m_f6 = v; }
    void set7(const V09169c5c_09168bd8 &v) { m_f7 = v; }
    void set8(const V09169c5c_09168fe0 &v) { m_f8 = v; }
    void set9(const V09169c5c_09168cac &v) { m_f9 = v; }
    void set10(const V09169c5c_090765f8 &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const char &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const short &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
    void set19(const short &v) { m_f19 = v; }
    void set20(const V09169c5c_09076800 &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
    void set22(const V09169c5c_080641d0 &v) { m_f22 = v; }
};

struct M09169c5c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09169c5c m_data;
};

M09169c5c *create09169c5c_0(void *x, const CHBStubClient *c) __asm__("FUN_09168350");

class S09169c5c {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09169c5c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V09169c5c_09076084 m_v1;
    V09169c5c_09076ca8 m_v2;
    V09169c5c_09076178 m_v3;
    V09169c5c_09076748 m_v4;
    V09169c5c_09168a30 m_v5;
    V09169c5c_09168b04 m_v6;
    V09169c5c_09168bd8 m_v7;
    V09169c5c_09168fe0 m_v8;
    V09169c5c_09168cac m_v9;
    V09169c5c_090765f8 m_v10;
    int m_v11;
    char m_v12;
    char m_pad1[3];
    int m_v13;
    int m_v14;
    int m_v15;
    short m_v16;
    char m_pad2[2];
    int m_v17;
    int m_v18;
    short m_v19;
    char m_pad3[2];
    V09169c5c_09076800 m_v20;
    int m_v21;
    V09169c5c_080641d0 m_v22;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
};

void S09169c5c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[39];
        int n = 39;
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
        M09169c5c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09169c5c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000d:
            if (m_s14 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000e:
            if (m_s15 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc0000013:
            if (m_s16 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000014:
            if (m_s17 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc000000f:
            if (m_s18 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000015:
            if (m_s19 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000010:
            if (m_s20 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000011:
            if (m_s21 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000012:
            if (m_s22 == 2) {
                m = create09169c5c_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0916e384_0808ab5c {
    V0916e384_0808ab5c & operator=(const V0916e384_0808ab5c &o) __asm__("FUN_0808ab5c");
    char m_0[16];
};

struct V0916e384_0916d2d8 {
    V0916e384_0916d2d8 & operator=(const V0916e384_0916d2d8 &o) __asm__("FUN_0916d2d8");
    char m_0[20];
};

struct V0916e384_0916d3a4 {
    V0916e384_0916d3a4 & operator=(const V0916e384_0916d3a4 &o) __asm__("FUN_0916d3a4");
    char m_0[24];
};

struct V0916e384_0916d474 {
    V0916e384_0916d474 & operator=(const V0916e384_0916d474 &o) __asm__("FUN_0916d474");
    char m_0[60];
};

struct V0916e384_0916d548 {
    V0916e384_0916d548 & operator=(const V0916e384_0916d548 &o) __asm__("FUN_0916d548");
    char m_0[24];
};

struct V0916e384_m10 {
    char m_0[10];
};

struct V0916e384_m12 {
    char m_0[12];
};

struct V0916e384_m7 {
    char m_0[7];
};

struct V0916e384_w2 {
    int m_0[2];
};

struct D0916e384 {
    int m_f1;
    V0916e384_m10 m_f2;
    char m_pad0[2];
    V0916e384_m10 m_f3;
    char m_pad1[2];
    char m_f4;
    char m_f5;
    char m_pad2[2];
    int m_f6;
    V0916e384_m12 m_f7;
    V0916e384_m7 m_f8;
    char m_pad3[1];
    V0916e384_0916d548 m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    int m_f13;
    int m_f14;
    V0916e384_w2 m_f15;
    int m_f16;
    V0916e384_0916d2d8 m_f17;
    V0916e384_0916d3a4 m_f18;
    V0916e384_0916d474 m_f19;
    char m_f20;
    char m_pad4[1];
    short m_f21;
    int m_f22;
    short m_f23;
    char m_pad5[2];
    int m_f24;
    short m_f25;
    char m_pad6[2];
    V0916e384_0808ab5c m_f26;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V0916e384_m10 &v) { m_f2 = v; }
    void set3(const V0916e384_m10 &v) { m_f3 = v; }
    void set4(const char &v) { m_f4 = v; }
    void set5(const char &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const V0916e384_m12 &v) { m_f7 = v; }
    void set8(const V0916e384_m7 &v) { m_f8 = v; }
    void set9(const V0916e384_0916d548 &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const V0916e384_w2 &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const V0916e384_0916d2d8 &v) { m_f17 = v; }
    void set18(const V0916e384_0916d3a4 &v) { m_f18 = v; }
    void set19(const V0916e384_0916d474 &v) { m_f19 = v; }
    void set20(const char &v) { m_f20 = v; }
    void set21(const short &v) { m_f21 = v; }
    void set22(const int &v) { m_f22 = v; }
    void set23(const short &v) { m_f23 = v; }
    void set24(const int &v) { m_f24 = v; }
    void set25(const short &v) { m_f25 = v; }
    void set26(const V0916e384_0808ab5c &v) { m_f26 = v; }
};

struct M0916e384 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0916e384 m_data;
};

M0916e384 *create0916e384_0(void *x, const CHBStubClient *c) __asm__("FUN_0916cd74");

class S0916e384 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0916e384");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V0916e384_m10 m_v2;
    char m_pad1[2];
    V0916e384_m10 m_v3;
    char m_pad2[2];
    char m_v4;
    char m_v5;
    char m_pad3[2];
    int m_v6;
    V0916e384_m12 m_v7;
    V0916e384_m7 m_v8;
    char m_pad4[1];
    V0916e384_0916d548 m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    int m_v13;
    int m_v14;
    V0916e384_w2 m_v15;
    int m_v16;
    V0916e384_0916d2d8 m_v17;
    V0916e384_0916d3a4 m_v18;
    V0916e384_0916d474 m_v19;
    char m_v20;
    char m_pad5[1];
    short m_v21;
    int m_v22;
    short m_v23;
    char m_pad6[2];
    int m_v24;
    short m_v25;
    char m_pad7[2];
    V0916e384_0808ab5c m_v26;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
};

void S0916e384::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[41];
        int n = 41;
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
        M0916e384 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0916e384_0(this, &client);
            m->set(value());
            break;
        case 0xc000000c:
            if (m_s1 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc000000b:
            if (m_s2 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc000000d:
            if (m_s3 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc000000e:
            if (m_s4 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc000000f:
            if (m_s5 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000010:
            if (m_s6 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000011:
            if (m_s7 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc000000a:
            if (m_s8 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000012:
            if (m_s9 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000006:
            if (m_s10 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000007:
            if (m_s11 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000009:
            if (m_s12 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000008:
            if (m_s13 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000013:
            if (m_s14 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc0000005:
            if (m_s15 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc0000014:
            if (m_s16 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000015:
            if (m_s17 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000016:
            if (m_s18 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000017:
            if (m_s19 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000018:
            if (m_s20 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000000:
            if (m_s21 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000001:
            if (m_s22 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000002:
            if (m_s23 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000003:
            if (m_s24 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000004:
            if (m_s25 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc0000019:
            if (m_s26 == 2) {
                m = create0916e384_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09171bcc_09170fb0 {
    V09171bcc_09170fb0 & operator=(const V09171bcc_09170fb0 &o) __asm__("FUN_09170fb0");
    char m_0[32];
};

struct V09171bcc_09171140 {
    V09171bcc_09171140 & operator=(const V09171bcc_09171140 &o) __asm__("FUN_09171140");
    char m_0[8];
};

struct D09171bcc {
    int m_f1;
    V09171bcc_09170fb0 m_f2;
    char m_f3;
    char m_f4;
    char m_pad0[2];
    V09171bcc_09171140 m_f5;
    V09171bcc_09171140 m_f6;
    V09171bcc_09171140 m_f7;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V09171bcc_09170fb0 &v) { m_f2 = v; }
    void set3(const char &v) { m_f3 = v; }
    void set4(const char &v) { m_f4 = v; }
    void set5(const V09171bcc_09171140 &v) { m_f5 = v; }
    void set6(const V09171bcc_09171140 &v) { m_f6 = v; }
    void set7(const V09171bcc_09171140 &v) { m_f7 = v; }
};

struct M09171bcc : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09171bcc m_data;
};

M09171bcc *create09171bcc_0(void *x, const CHBStubClient *c) __asm__("FUN_09171668");

class S09171bcc {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09171bcc");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V09171bcc_09170fb0 m_v2;
    char m_v3;
    char m_v4;
    char m_pad1[2];
    V09171bcc_09171140 m_v5;
    V09171bcc_09171140 m_v6;
    V09171bcc_09171140 m_v7;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
};

void S09171bcc::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[24];
        int n = 24;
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
        M09171bcc *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09171bcc_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create09171bcc_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create09171bcc_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create09171bcc_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000006:
            if (m_s4 == 2) {
                m = create09171bcc_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create09171bcc_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000004:
            if (m_s6 == 2) {
                m = create09171bcc_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000005:
            if (m_s7 == 2) {
                m = create09171bcc_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09173a90 {
};

struct M09173a90 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09173a90 m_data;
};

M09173a90 *create09173a90_0(void *x, const CHBStubClient *c) __asm__("FUN_09173a50");

class S09173a90 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09173a90");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S09173a90::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[5];
        int n = 5;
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
        M09173a90 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09173a90_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09175044_0917694e {
    V09175044_0917694e & operator=(const V09175044_0917694e &o) __asm__("FUN_0917694e");
    char m_0[28];
};

struct D09175044 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    V09175044_0917694e m_f9;
    char m_f10;
    char m_pad0[3];
    int m_f11;
    int m_f12;
    int m_f13;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const V09175044_0917694e &v) { m_f9 = v; }
    void set10(const char &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
};

struct M09175044 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09175044 m_data;
};

M09175044 *create09175044_0(void *x, const CHBStubClient *c) __asm__("FUN_09174a28");

class S09175044 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09175044");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    V09175044_0917694e m_v9;
    char m_v10;
    char m_pad1[3];
    int m_v11;
    int m_v12;
    int m_v13;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
};

void S09175044::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[15];
        int n = 15;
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
        M09175044 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09175044_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create09175044_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09177614 {
};

struct M09177614 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09177614 m_data;
};

M09177614 *create09177614_0(void *x, const CHBStubClient *c) __asm__("FUN_09176e78");

class S09177614 {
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
    virtual void vf33();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09177614");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S09177614::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[32];
        int n = 32;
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
        M09177614 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09177614_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09179388 {
};

struct M09179388 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09179388 m_data;
};

M09179388 *create09179388_0(void *x, const CHBStubClient *c) __asm__("FUN_09179228");

class S09179388 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09179388");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S09179388::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M09179388 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09179388_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0917b080 {
};

struct M0917b080 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0917b080 m_data;
};

M0917b080 *create0917b080_0(void *x, const CHBStubClient *c) __asm__("FUN_0917a918");

class S0917b080 {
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
    void notify(const CNotifyRequest &msg) __asm__("FUN_0917b080");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0917b080::notify(const CNotifyRequest &msg)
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
        M0917b080 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0917b080_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0917cd90 {
};

struct M0917cd90 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0917cd90 m_data;
};

M0917cd90 *create0917cd90_0(void *x, const CHBStubClient *c) __asm__("FUN_0917cd50");

class S0917cd90 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0917cd90");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0917cd90::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[2];
        int n = 2;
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
        M0917cd90 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0917cd90_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0917df8c_0808ab5c {
    V0917df8c_0808ab5c & operator=(const V0917df8c_0808ab5c &o) __asm__("FUN_0808ab5c");
    char m_0[16];
};

struct V0917df8c_081153c4 {
    V0917df8c_081153c4 & operator=(const V0917df8c_081153c4 &o) __asm__("FUN_081153c4");
    char m_0[16];
};

struct D0917df8c {
    V0917df8c_081153c4 m_f1;
    V0917df8c_0808ab5c m_f2;
    void set1(const V0917df8c_081153c4 &v) { m_f1 = v; }
    void set2(const V0917df8c_0808ab5c &v) { m_f2 = v; }
};

struct M0917df8c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0917df8c m_data;
};

M0917df8c *create0917df8c_0(void *x, const CHBStubClient *c) __asm__("FUN_0917dca8");

class S0917df8c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0917df8c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0917df8c_081153c4 m_v1;
    V0917df8c_0808ab5c m_v2;
    int m_s1;
    int m_s2;
};

void S0917df8c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[21];
        int n = 21;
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
        M0917df8c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0917df8c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0917df8c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0917df8c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0917fab4 {
};

struct M0917fab4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0917fab4 m_data;
};

M0917fab4 *create0917fab4_0(void *x, const CHBStubClient *c) __asm__("FUN_0917fa74");

class S0917fab4 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0917fab4");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0917fab4::notify(const CNotifyRequest &msg)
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
        M0917fab4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0917fab4_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09181070_08444368 {
    V09181070_08444368 & operator=(const V09181070_08444368 &o) __asm__("FUN_08444368");
    char m_0[16];
};

struct D09181070 {
    V09181070_08444368 m_f1;
    void set1(const V09181070_08444368 &v) { m_f1 = v; }
};

struct M09181070 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09181070 m_data;
};

M09181070 *create09181070_0(void *x, const CHBStubClient *c) __asm__("FUN_09180da4");

class S09181070 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09181070");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V09181070_08444368 m_v1;
    int m_s1;
};

void S09181070::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[5];
        int n = 5;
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
        M09181070 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09181070_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create09181070_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09184c30_080641d0 {
    V09184c30_080641d0 & operator=(const V09184c30_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V09184c30_080d6bd4 {
    V09184c30_080d6bd4 & operator=(const V09184c30_080d6bd4 &o) __asm__("FUN_080d6bd4");
    char m_0[16];
};

struct V09184c30_08780c34 {
    V09184c30_08780c34 & operator=(const V09184c30_08780c34 &o) __asm__("FUN_08780c34");
    char m_0[40];
};

struct V09184c30_087acd44 {
    V09184c30_087acd44 & operator=(const V09184c30_087acd44 &o) __asm__("FUN_087acd44");
    char m_0[28];
};

struct V09184c30_08928358 {
    V09184c30_08928358 & operator=(const V09184c30_08928358 &o) __asm__("FUN_08928358");
    char m_0[36];
};

struct V09184c30_08928458 {
    V09184c30_08928458 & operator=(const V09184c30_08928458 &o) __asm__("FUN_08928458");
    char m_0[44];
};

struct V09184c30_0918253e {
    V09184c30_0918253e & operator=(const V09184c30_0918253e &o) __asm__("FUN_0918253e");
    char m_0[12];
};

struct V09184c30_091825cc {
    V09184c30_091825cc & operator=(const V09184c30_091825cc &o) __asm__("FUN_091825cc");
    char m_0[12];
};

struct V09184c30_09182fd8 {
    V09184c30_09182fd8 & operator=(const V09184c30_09182fd8 &o) __asm__("FUN_09182fd8");
    char m_0[32];
};

struct V09184c30_m72 {
    char m_0[72];
};

struct D09184c30 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    V09184c30_091825cc m_f5;
    V09184c30_08780c34 m_f6;
    V09184c30_08780c34 m_f7;
    V09184c30_08928458 m_f8;
    V09184c30_08928358 m_f9;
    V09184c30_m72 m_f10;
    V09184c30_0918253e m_f11;
    V09184c30_087acd44 m_f12;
    int m_f13;
    int m_f14;
    int m_f15;
    int m_f16;
    V09184c30_09182fd8 m_f17;
    int m_f18;
    V09184c30_080d6bd4 m_f19;
    int m_f20;
    V09184c30_080641d0 m_f21;
    int m_f22;
    int m_f23;
    int m_f24;
    int m_f25;
    int m_f26;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const V09184c30_091825cc &v) { m_f5 = v; }
    void set6(const V09184c30_08780c34 &v) { m_f6 = v; }
    void set7(const V09184c30_08780c34 &v) { m_f7 = v; }
    void set8(const V09184c30_08928458 &v) { m_f8 = v; }
    void set9(const V09184c30_08928358 &v) { m_f9 = v; }
    void set10(const V09184c30_m72 &v) { m_f10 = v; }
    void set11(const V09184c30_0918253e &v) { m_f11 = v; }
    void set12(const V09184c30_087acd44 &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const V09184c30_09182fd8 &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
    void set19(const V09184c30_080d6bd4 &v) { m_f19 = v; }
    void set20(const int &v) { m_f20 = v; }
    void set21(const V09184c30_080641d0 &v) { m_f21 = v; }
    void set22(const int &v) { m_f22 = v; }
    void set23(const int &v) { m_f23 = v; }
    void set24(const int &v) { m_f24 = v; }
    void set25(const int &v) { m_f25 = v; }
    void set26(const int &v) { m_f26 = v; }
};

struct M09184c30 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09184c30 m_data;
};

M09184c30 *create09184c30_0(void *x, const CHBStubClient *c) __asm__("FUN_09182b64");

class S09184c30 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09184c30");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    V09184c30_091825cc m_v5;
    V09184c30_08780c34 m_v6;
    V09184c30_08780c34 m_v7;
    V09184c30_08928458 m_v8;
    V09184c30_08928358 m_v9;
    V09184c30_m72 m_v10;
    V09184c30_0918253e m_v11;
    V09184c30_087acd44 m_v12;
    int m_v13;
    int m_v14;
    int m_v15;
    int m_v16;
    V09184c30_09182fd8 m_v17;
    int m_v18;
    V09184c30_080d6bd4 m_v19;
    int m_v20;
    V09184c30_080641d0 m_v21;
    int m_v22;
    int m_v23;
    int m_v24;
    int m_v25;
    int m_v26;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
};

void S09184c30::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[66];
        int n = 66;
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
        M09184c30 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09184c30_0(this, &client);
            m->set(value());
            break;
        case 0xc0000007:
            if (m_s1 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc000000a:
            if (m_s2 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000004:
            if (m_s3 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000000:
            if (m_s4 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000002:
            if (m_s5 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000006:
            if (m_s6 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000009:
            if (m_s7 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000003:
            if (m_s8 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000010:
            if (m_s10 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000001:
            if (m_s11 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000011:
            if (m_s12 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000012:
            if (m_s13 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000005:
            if (m_s14 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000b:
            if (m_s15 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc0000013:
            if (m_s16 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000000c:
            if (m_s17 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc000000d:
            if (m_s18 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000014:
            if (m_s19 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc000000e:
            if (m_s20 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc000000f:
            if (m_s21 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000015:
            if (m_s22 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000016:
            if (m_s23 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000017:
            if (m_s24 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000018:
            if (m_s25 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc0000019:
            if (m_s26 == 2) {
                m = create09184c30_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091888e8 {
    int m_f1;
    int m_f2;
    int m_f3;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
};

struct M091888e8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091888e8 m_data;
};

M091888e8 *create091888e8_0(void *x, const CHBStubClient *c) __asm__("FUN_091886f0");

class S091888e8 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091888e8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S091888e8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[8];
        int n = 8;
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
        M091888e8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091888e8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091888e8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091888e8_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091888e8_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09189e54 {
};

struct M09189e54 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09189e54 m_data;
};

M09189e54 *create09189e54_0(void *x, const CHBStubClient *c) __asm__("FUN_09189d84");

class S09189e54 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09189e54");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S09189e54::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M09189e54 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09189e54_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0918b2d4 {
};

struct M0918b2d4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0918b2d4 m_data;
};

M0918b2d4 *create0918b2d4_0(void *x, const CHBStubClient *c) __asm__("FUN_0918b174");

class S0918b2d4 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0918b2d4");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S0918b2d4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M0918b2d4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0918b2d4_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0918d25c_0918cd5c {
    V0918d25c_0918cd5c & operator=(const V0918d25c_0918cd5c &o) __asm__("FUN_0918cd5c");
    char m_0[68];
};

struct V0918d25c_0918ce30 {
    V0918d25c_0918ce30 & operator=(const V0918d25c_0918ce30 &o) __asm__("FUN_0918ce30");
    char m_0[40];
};

struct V0918d25c_0918cf04 {
    V0918d25c_0918cf04 & operator=(const V0918d25c_0918cf04 &o) __asm__("FUN_0918cf04");
    char m_0[32];
};

struct D0918d25c {
    V0918d25c_0918cd5c m_f1;
    V0918d25c_0918ce30 m_f2;
    int m_f3;
    int m_f4;
    V0918d25c_0918cf04 m_f5;
    void set1(const V0918d25c_0918cd5c &v) { m_f1 = v; }
    void set2(const V0918d25c_0918ce30 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const V0918d25c_0918cf04 &v) { m_f5 = v; }
};

struct M0918d25c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0918d25c m_data;
};

M0918d25c *create0918d25c_0(void *x, const CHBStubClient *c) __asm__("FUN_0918c964");

class S0918d25c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0918d25c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V0918d25c_0918cd5c m_v1;
    V0918d25c_0918ce30 m_v2;
    int m_v3;
    int m_v4;
    V0918d25c_0918cf04 m_v5;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
};

void S0918d25c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[11];
        int n = 11;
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
        M0918d25c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0918d25c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0918d25c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000002:
            if (m_s2 == 2) {
                m = create0918d25c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000001:
            if (m_s3 == 2) {
                m = create0918d25c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0918d25c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0918d25c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091908d0_080641d0 {
    V091908d0_080641d0 & operator=(const V091908d0_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V091908d0_08780c34 {
    V091908d0_08780c34 & operator=(const V091908d0_08780c34 &o) __asm__("FUN_08780c34");
    char m_0[40];
};

struct V091908d0_08928358 {
    V091908d0_08928358 & operator=(const V091908d0_08928358 &o) __asm__("FUN_08928358");
    char m_0[36];
};

struct V091908d0_08928458 {
    V091908d0_08928458 & operator=(const V091908d0_08928458 &o) __asm__("FUN_08928458");
    char m_0[44];
};

struct V091908d0_0918ec96 {
    V091908d0_0918ec96 & operator=(const V091908d0_0918ec96 &o) __asm__("FUN_0918ec96");
    char m_0[12];
};

struct V091908d0_0918ed14 {
    V091908d0_0918ed14 & operator=(const V091908d0_0918ed14 &o) __asm__("FUN_0918ed14");
    char m_0[24];
};

struct V091908d0_0918edb4 {
    V091908d0_0918edb4 & operator=(const V091908d0_0918edb4 &o) __asm__("FUN_0918edb4");
    char m_0[16];
};

struct V091908d0_0918ee58 {
    V091908d0_0918ee58 & operator=(const V091908d0_0918ee58 &o) __asm__("FUN_0918ee58");
    char m_0[32];
};

struct V091908d0_0918eee0 {
    V091908d0_0918eee0 & operator=(const V091908d0_0918eee0 &o) __asm__("FUN_0918eee0");
    char m_0[32];
};

struct V091908d0_0918ef7c {
    V091908d0_0918ef7c & operator=(const V091908d0_0918ef7c &o) __asm__("FUN_0918ef7c");
    char m_0[16];
};

struct D091908d0 {
    V091908d0_08928358 m_f1;
    V091908d0_08928458 m_f2;
    int m_f3;
    V091908d0_0918ec96 m_f4;
    V091908d0_08780c34 m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    V091908d0_0918ed14 m_f10;
    V091908d0_080641d0 m_f11;
    V091908d0_080641d0 m_f12;
    V091908d0_0918edb4 m_f13;
    V091908d0_0918ee58 m_f14;
    V091908d0_0918eee0 m_f15;
    V091908d0_0918ef7c m_f16;
    int m_f17;
    int m_f18;
    void set1(const V091908d0_08928358 &v) { m_f1 = v; }
    void set2(const V091908d0_08928458 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V091908d0_0918ec96 &v) { m_f4 = v; }
    void set5(const V091908d0_08780c34 &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const V091908d0_0918ed14 &v) { m_f10 = v; }
    void set11(const V091908d0_080641d0 &v) { m_f11 = v; }
    void set12(const V091908d0_080641d0 &v) { m_f12 = v; }
    void set13(const V091908d0_0918edb4 &v) { m_f13 = v; }
    void set14(const V091908d0_0918ee58 &v) { m_f14 = v; }
    void set15(const V091908d0_0918eee0 &v) { m_f15 = v; }
    void set16(const V091908d0_0918ef7c &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
};

struct M091908d0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091908d0 m_data;
};

M091908d0 *create091908d0_0(void *x, const CHBStubClient *c) __asm__("FUN_0918f558");

class S091908d0 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091908d0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V091908d0_08928358 m_v1;
    V091908d0_08928458 m_v2;
    int m_v3;
    V091908d0_0918ec96 m_v4;
    V091908d0_08780c34 m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    V091908d0_0918ed14 m_v10;
    V091908d0_080641d0 m_v11;
    V091908d0_080641d0 m_v12;
    V091908d0_0918edb4 m_v13;
    V091908d0_0918ee58 m_v14;
    V091908d0_0918eee0 m_v15;
    V091908d0_0918ef7c m_v16;
    int m_v17;
    int m_v18;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
};

void S091908d0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[39];
        int n = 39;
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
        M091908d0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091908d0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000003:
            if (m_s1 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000005:
            if (m_s3 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000000:
            if (m_s4 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000002:
            if (m_s6 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000d:
            if (m_s14 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000e:
            if (m_s15 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000f:
            if (m_s16 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000010:
            if (m_s17 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000011:
            if (m_s18 == 2) {
                m = create091908d0_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09193358 {
    int m_f1;
    int m_f2;
    char m_f3;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const char &v) { m_f3 = v; }
};

struct M09193358 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09193358 m_data;
};

M09193358 *create09193358_0(void *x, const CHBStubClient *c) __asm__("FUN_09193160");

class S09193358 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09193358");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    char m_v3;
    char m_pad1[3];
    int m_s1;
    int m_s2;
    int m_s3;
};

void S09193358::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M09193358 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09193358_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create09193358_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create09193358_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create09193358_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09194c98_09194580 {
    V09194c98_09194580 & operator=(const V09194c98_09194580 &o) __asm__("FUN_09194580");
    char m_0[4];
};

struct D09194c98 {
    char m_f1;
    char m_pad0[3];
    int m_f2;
    V09194c98_09194580 m_f3;
    void set1(const char &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const V09194c98_09194580 &v) { m_f3 = v; }
};

struct M09194c98 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09194c98 m_data;
};

M09194c98 *create09194c98_0(void *x, const CHBStubClient *c) __asm__("FUN_09194818");

class S09194c98 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09194c98");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    char m_v1;
    char m_pad1[3];
    int m_v2;
    V09194c98_09194580 m_v3;
    int m_s1;
    int m_s2;
    int m_s3;
};

void S09194c98::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[11];
        int n = 11;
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
        M09194c98 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09194c98_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create09194c98_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create09194c98_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create09194c98_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091964a0 {
};

struct M091964a0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091964a0 m_data;
};

M091964a0 *create091964a0_0(void *x, const CHBStubClient *c) __asm__("FUN_09196460");

class S091964a0 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091964a0");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S091964a0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[2];
        int n = 2;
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
        M091964a0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091964a0_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D09196e98 {
};

struct M09196e98 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09196e98 m_data;
};

M09196e98 *create09196e98_0(void *x, const CHBStubClient *c) __asm__("FUN_09196d08");

class S09196e98 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09196e98");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S09196e98::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[5];
        int n = 5;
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
        M09196e98 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09196e98_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091983d8 {
};

struct M091983d8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091983d8 m_data;
};

M091983d8 *create091983d8_0(void *x, const CHBStubClient *c) __asm__("FUN_091982d0");

class S091983d8 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091983d8");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S091983d8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M091983d8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091983d8_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0919a1f0_091996d2 {
    V0919a1f0_091996d2 & operator=(const V0919a1f0_091996d2 &o) __asm__("FUN_091996d2");
    char m_0[20];
};

struct D0919a1f0 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    V0919a1f0_091996d2 m_f5;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const V0919a1f0_091996d2 &v) { m_f5 = v; }
};

struct M0919a1f0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0919a1f0 m_data;
};

M0919a1f0 *create0919a1f0_0(void *x, const CHBStubClient *c) __asm__("FUN_09199dd8");

class S0919a1f0 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0919a1f0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    V0919a1f0_091996d2 m_v5;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
};

void S0919a1f0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[11];
        int n = 11;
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
        M0919a1f0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0919a1f0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0919a1f0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0919a1f0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0919a1f0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0919a1f0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0919a1f0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0919c668 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M0919c668 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0919c668 m_data;
};

M0919c668 *create0919c668_0(void *x, const CHBStubClient *c) __asm__("FUN_0919b9cc");

class S0919c668 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0919c668");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S0919c668::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[34];
        int n = 34;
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
        M0919c668 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0919c668_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0919c668_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D0919cf2c {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M0919cf2c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0919cf2c m_data;
};

M0919cf2c *create0919cf2c_0(void *x, const CHBStubClient *c) __asm__("FUN_0919ce40");

class S0919cf2c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0919cf2c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S0919cf2c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M0919cf2c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0919cf2c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0919cf2c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V0919fc90_0919f6d0 {
    V0919fc90_0919f6d0 & operator=(const V0919fc90_0919f6d0 &o) __asm__("FUN_0919f6d0");
    char m_0[40];
};

struct D0919fc90 {
    int m_f1;
    int m_f2;
    V0919fc90_0919f6d0 m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    int m_f10;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const V0919fc90_0919f6d0 &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
};

struct M0919fc90 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D0919fc90 m_data;
};

M0919fc90 *create0919fc90_0(void *x, const CHBStubClient *c) __asm__("FUN_0919edb4");

class S0919fc90 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_0919fc90");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    V0919fc90_0919f6d0 m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    int m_v10;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
};

void S0919fc90::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[36];
        int n = 36;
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
        M0919fc90 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create0919fc90_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create0919fc90_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create0919fc90_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create0919fc90_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create0919fc90_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create0919fc90_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create0919fc90_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create0919fc90_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create0919fc90_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create0919fc90_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create0919fc90_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091a2668_080641d0 {
    V091a2668_080641d0 & operator=(const V091a2668_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V091a2668_0871bf3c {
    V091a2668_0871bf3c & operator=(const V091a2668_0871bf3c &o) __asm__("FUN_0871bf3c");
    char m_0[32];
};

struct V091a2668_0871c0b8 {
    V091a2668_0871c0b8 & operator=(const V091a2668_0871c0b8 &o) __asm__("FUN_0871c0b8");
    char m_0[24];
};

struct V091a2668_0907a6d8 {
    V091a2668_0907a6d8 & operator=(const V091a2668_0907a6d8 &o) __asm__("FUN_0907a6d8");
    char m_0[20];
};

struct V091a2668_0907aaa4 {
    V091a2668_0907aaa4 & operator=(const V091a2668_0907aaa4 &o) __asm__("FUN_0907aaa4");
    char m_0[32];
};

struct V091a2668_m12 {
    int m_0[3];
};

struct V091a2668_m20 {
    char m_0[20];
};

struct V091a2668_m28 {
    char m_0[28];
};

struct V091a2668_m32 {
    char m_0[32];
};

struct D091a2668 {
    int m_f1;
    V091a2668_080641d0 m_f2;
    V091a2668_080641d0 m_f3;
    V091a2668_m20 m_f4;
    V091a2668_m28 m_f5;
    V091a2668_m32 m_f6;
    V091a2668_m12 m_f7;
    V091a2668_0907a6d8 m_f8;
    V091a2668_0871bf3c m_f9;
    V091a2668_0871c0b8 m_f10;
    V091a2668_0907aaa4 m_f11;
    int m_f12;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V091a2668_080641d0 &v) { m_f2 = v; }
    void set3(const V091a2668_080641d0 &v) { m_f3 = v; }
    void set4(const V091a2668_m20 &v) { m_f4 = v; }
    void set5(const V091a2668_m28 &v) { m_f5 = v; }
    void set6(const V091a2668_m32 &v) { m_f6 = v; }
    void set7(const V091a2668_m12 &v) { m_f7 = v; }
    void set8(const V091a2668_0907a6d8 &v) { m_f8 = v; }
    void set9(const V091a2668_0871bf3c &v) { m_f9 = v; }
    void set10(const V091a2668_0871c0b8 &v) { m_f10 = v; }
    void set11(const V091a2668_0907aaa4 &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
};

struct M091a2668 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091a2668 m_data;
};

M091a2668 *create091a2668_0(void *x, const CHBStubClient *c) __asm__("FUN_091a1b98");

class S091a2668 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091a2668");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V091a2668_080641d0 m_v2;
    V091a2668_080641d0 m_v3;
    V091a2668_m20 m_v4;
    V091a2668_m28 m_v5;
    V091a2668_m32 m_v6;
    V091a2668_m12 m_v7;
    V091a2668_0907a6d8 m_v8;
    V091a2668_0871bf3c m_v9;
    V091a2668_0871c0b8 m_v10;
    V091a2668_0907aaa4 m_v11;
    int m_v12;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
};

void S091a2668::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[17];
        int n = 17;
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
        M091a2668 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091a2668_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc000000b:
            if (m_s3 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000009:
            if (m_s5 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc000000a:
            if (m_s6 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000008:
            if (m_s7 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000003:
            if (m_s8 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000004:
            if (m_s9 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000005:
            if (m_s10 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000006:
            if (m_s11 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000007:
            if (m_s12 == 2) {
                m = create091a2668_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091a31ac_091a2f08 {
    V091a31ac_091a2f08 & operator=(const V091a31ac_091a2f08 &o) __asm__("FUN_091a2f08");
    char m_0[24];
};

struct V091a31ac_m4 {
    char m_0[4];
};

struct V091a31ac_m8 {
    char m_0[8];
};

struct D091a31ac {
    int m_f1;
    V091a31ac_m4 m_f2;
    V091a31ac_m8 m_f3;
    V091a31ac_091a2f08 m_f4;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V091a31ac_m4 &v) { m_f2 = v; }
    void set3(const V091a31ac_m8 &v) { m_f3 = v; }
    void set4(const V091a31ac_091a2f08 &v) { m_f4 = v; }
};

struct M091a31ac : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091a31ac m_data;
};

M091a31ac *create091a31ac_0(void *x, const CHBStubClient *c) __asm__("FUN_091a2c98");

class S091a31ac {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091a31ac");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V091a31ac_m4 m_v2;
    V091a31ac_m8 m_v3;
    V091a31ac_091a2f08 m_v4;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
};

void S091a31ac::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[9];
        int n = 9;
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
        M091a31ac *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091a31ac_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091a31ac_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091a31ac_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091a31ac_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091a31ac_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091a4ad8 {
    int m_f1;
    int m_f2;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
};

struct M091a4ad8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091a4ad8 m_data;
};

M091a4ad8 *create091a4ad8_0(void *x, const CHBStubClient *c) __asm__("FUN_091a496c");

class S091a4ad8 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091a4ad8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_s1;
    int m_s2;
};

void S091a4ad8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M091a4ad8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091a4ad8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091a4ad8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091a4ad8_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091a7c44_080641d0 {
    V091a7c44_080641d0 & operator=(const V091a7c44_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V091a7c44_08964040 {
    V091a7c44_08964040 & operator=(const V091a7c44_08964040 &o) __asm__("FUN_08964040");
    char m_0[20];
};

struct V091a7c44_08964190 {
    V091a7c44_08964190 & operator=(const V091a7c44_08964190 &o) __asm__("FUN_08964190");
    char m_0[48];
};

struct V091a7c44_091a5ea8 {
    V091a7c44_091a5ea8 & operator=(const V091a7c44_091a5ea8 &o) __asm__("FUN_091a5ea8");
    char m_0[12];
};

struct D091a7c44 {
    int m_f1;
    V091a7c44_091a5ea8 m_f2;
    V091a7c44_08964040 m_f3;
    V091a7c44_08964190 m_f4;
    int m_f5;
    V091a7c44_080641d0 m_f6;
    int m_f7;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V091a7c44_091a5ea8 &v) { m_f2 = v; }
    void set3(const V091a7c44_08964040 &v) { m_f3 = v; }
    void set4(const V091a7c44_08964190 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V091a7c44_080641d0 &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
};

struct M091a7c44 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091a7c44 m_data;
};

M091a7c44 *create091a7c44_0(void *x, const CHBStubClient *c) __asm__("FUN_091a6dcc");

class S091a7c44 {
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
    void notify(const CNotifyRequest &msg) __asm__("FUN_091a7c44");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V091a7c44_091a5ea8 m_v2;
    V091a7c44_08964040 m_v3;
    V091a7c44_08964190 m_v4;
    int m_v5;
    V091a7c44_080641d0 m_v6;
    int m_v7;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
};

void S091a7c44::notify(const CNotifyRequest &msg)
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
        M091a7c44 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091a7c44_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091a7c44_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091a7c44_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091a7c44_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091a7c44_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create091a7c44_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create091a7c44_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create091a7c44_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091ac5b0_091a9f40 {
    V091ac5b0_091a9f40 & operator=(const V091ac5b0_091a9f40 &o) __asm__("FUN_091a9f40");
    char m_0[12];
};

struct V091ac5b0_091a9f8c {
    V091ac5b0_091a9f8c & operator=(const V091ac5b0_091a9f8c &o) __asm__("FUN_091a9f8c");
    char m_0[8];
};

struct V091ac5b0_091a9fe4 {
    V091ac5b0_091a9fe4 & operator=(const V091ac5b0_091a9fe4 &o) __asm__("FUN_091a9fe4");
    char m_0[8];
};

struct V091ac5b0_091aa028 {
    V091ac5b0_091aa028 & operator=(const V091ac5b0_091aa028 &o) __asm__("FUN_091aa028");
    char m_0[8];
};

struct V091ac5b0_091aa06c {
    V091ac5b0_091aa06c & operator=(const V091ac5b0_091aa06c &o) __asm__("FUN_091aa06c");
    char m_0[8];
};

struct V091ac5b0_091aa0b0 {
    V091ac5b0_091aa0b0 & operator=(const V091ac5b0_091aa0b0 &o) __asm__("FUN_091aa0b0");
    char m_0[8];
};

struct V091ac5b0_091aa0f4 {
    V091ac5b0_091aa0f4 & operator=(const V091ac5b0_091aa0f4 &o) __asm__("FUN_091aa0f4");
    char m_0[8];
};

struct V091ac5b0_091aa138 {
    V091ac5b0_091aa138 & operator=(const V091ac5b0_091aa138 &o) __asm__("FUN_091aa138");
    char m_0[8];
};

struct V091ac5b0_091aa17c {
    V091ac5b0_091aa17c & operator=(const V091ac5b0_091aa17c &o) __asm__("FUN_091aa17c");
    char m_0[8];
};

struct V091ac5b0_091aa1c0 {
    V091ac5b0_091aa1c0 & operator=(const V091ac5b0_091aa1c0 &o) __asm__("FUN_091aa1c0");
    char m_0[8];
};

struct V091ac5b0_091aa202 {
    V091ac5b0_091aa202 & operator=(const V091ac5b0_091aa202 &o) __asm__("FUN_091aa202");
    char m_0[8];
};

struct V091ac5b0_091aa242 {
    V091ac5b0_091aa242 & operator=(const V091ac5b0_091aa242 &o) __asm__("FUN_091aa242");
    char m_0[8];
};

struct V091ac5b0_091aa286 {
    V091ac5b0_091aa286 & operator=(const V091ac5b0_091aa286 &o) __asm__("FUN_091aa286");
    char m_0[4];
};

struct V091ac5b0_091aa2f2 {
    V091ac5b0_091aa2f2 & operator=(const V091ac5b0_091aa2f2 &o) __asm__("FUN_091aa2f2");
    char m_0[48];
};

struct V091ac5b0_091aa362 {
    V091ac5b0_091aa362 & operator=(const V091ac5b0_091aa362 &o) __asm__("FUN_091aa362");
    char m_0[28];
};

struct D091ac5b0 {
    V091ac5b0_091a9f40 m_f1;
    V091ac5b0_091a9f8c m_f2;
    V091ac5b0_091a9fe4 m_f3;
    V091ac5b0_091aa028 m_f4;
    V091ac5b0_091aa06c m_f5;
    V091ac5b0_091aa0b0 m_f6;
    V091ac5b0_091aa0f4 m_f7;
    V091ac5b0_091aa138 m_f8;
    V091ac5b0_091aa17c m_f9;
    V091ac5b0_091aa1c0 m_f10;
    V091ac5b0_091aa202 m_f11;
    V091ac5b0_091aa242 m_f12;
    V091ac5b0_091aa286 m_f13;
    V091ac5b0_091aa286 m_f14;
    V091ac5b0_091aa286 m_f15;
    V091ac5b0_091aa286 m_f16;
    V091ac5b0_091aa286 m_f17;
    V091ac5b0_091aa286 m_f18;
    V091ac5b0_091aa286 m_f19;
    V091ac5b0_091aa286 m_f20;
    int m_f21;
    V091ac5b0_091aa2f2 m_f22;
    V091ac5b0_091aa362 m_f23;
    int m_f24;
    void set1(const V091ac5b0_091a9f40 &v) { m_f1 = v; }
    void set2(const V091ac5b0_091a9f8c &v) { m_f2 = v; }
    void set3(const V091ac5b0_091a9fe4 &v) { m_f3 = v; }
    void set4(const V091ac5b0_091aa028 &v) { m_f4 = v; }
    void set5(const V091ac5b0_091aa06c &v) { m_f5 = v; }
    void set6(const V091ac5b0_091aa0b0 &v) { m_f6 = v; }
    void set7(const V091ac5b0_091aa0f4 &v) { m_f7 = v; }
    void set8(const V091ac5b0_091aa138 &v) { m_f8 = v; }
    void set9(const V091ac5b0_091aa17c &v) { m_f9 = v; }
    void set10(const V091ac5b0_091aa1c0 &v) { m_f10 = v; }
    void set11(const V091ac5b0_091aa202 &v) { m_f11 = v; }
    void set12(const V091ac5b0_091aa242 &v) { m_f12 = v; }
    void set13(const V091ac5b0_091aa286 &v) { m_f13 = v; }
    void set14(const V091ac5b0_091aa286 &v) { m_f14 = v; }
    void set15(const V091ac5b0_091aa286 &v) { m_f15 = v; }
    void set16(const V091ac5b0_091aa286 &v) { m_f16 = v; }
    void set17(const V091ac5b0_091aa286 &v) { m_f17 = v; }
    void set18(const V091ac5b0_091aa286 &v) { m_f18 = v; }
    void set19(const V091ac5b0_091aa286 &v) { m_f19 = v; }
    void set20(const V091ac5b0_091aa286 &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
    void set22(const V091ac5b0_091aa2f2 &v) { m_f22 = v; }
    void set23(const V091ac5b0_091aa362 &v) { m_f23 = v; }
    void set24(const int &v) { m_f24 = v; }
};

struct M091ac5b0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091ac5b0 m_data;
};

M091ac5b0 *create091ac5b0_0(void *x, const CHBStubClient *c) __asm__("FUN_091ab500");

class S091ac5b0 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091ac5b0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V091ac5b0_091a9f40 m_v1;
    V091ac5b0_091a9f8c m_v2;
    V091ac5b0_091a9fe4 m_v3;
    V091ac5b0_091aa028 m_v4;
    V091ac5b0_091aa06c m_v5;
    V091ac5b0_091aa0b0 m_v6;
    V091ac5b0_091aa0f4 m_v7;
    V091ac5b0_091aa138 m_v8;
    V091ac5b0_091aa17c m_v9;
    V091ac5b0_091aa1c0 m_v10;
    V091ac5b0_091aa202 m_v11;
    V091ac5b0_091aa242 m_v12;
    V091ac5b0_091aa286 m_v13;
    V091ac5b0_091aa286 m_v14;
    V091ac5b0_091aa286 m_v15;
    V091ac5b0_091aa286 m_v16;
    V091ac5b0_091aa286 m_v17;
    V091ac5b0_091aa286 m_v18;
    V091ac5b0_091aa286 m_v19;
    V091ac5b0_091aa286 m_v20;
    int m_v21;
    V091ac5b0_091aa2f2 m_v22;
    V091ac5b0_091aa362 m_v23;
    int m_v24;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
};

void S091ac5b0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[73];
        int n = 73;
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
        M091ac5b0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091ac5b0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000009:
            if (m_s1 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000000:
            if (m_s2 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000001:
            if (m_s3 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000004:
            if (m_s6 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc000000a:
            if (m_s7 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000005:
            if (m_s8 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000006:
            if (m_s9 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000007:
            if (m_s10 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000008:
            if (m_s11 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000e:
            if (m_s13 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000f:
            if (m_s14 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000c:
            if (m_s15 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000d:
            if (m_s16 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000010:
            if (m_s17 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000011:
            if (m_s18 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000012:
            if (m_s19 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000013:
            if (m_s20 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000014:
            if (m_s21 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000015:
            if (m_s22 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000016:
            if (m_s23 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000017:
            if (m_s24 == 2) {
                m = create091ac5b0_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091afebc_080b1208 {
    V091afebc_080b1208 & operator=(const V091afebc_080b1208 &o) __asm__("FUN_080b1208");
    char m_0[16];
};

struct D091afebc {
    int m_f1;
    V091afebc_080b1208 m_f2;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V091afebc_080b1208 &v) { m_f2 = v; }
};

struct M091afebc : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091afebc m_data;
};

M091afebc *create091afebc_0(void *x, const CHBStubClient *c) __asm__("FUN_091afa18");

class S091afebc {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091afebc");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V091afebc_080b1208 m_v2;
    int m_s1;
    int m_s2;
};

void S091afebc::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[8];
        int n = 8;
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
        M091afebc *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091afebc_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091afebc_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091afebc_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091b1bec {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    int m_f13;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
};

struct M091b1bec : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091b1bec m_data;
};

M091b1bec *create091b1bec_0(void *x, const CHBStubClient *c) __asm__("FUN_091b1530");

class S091b1bec {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091b1bec");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    int m_v13;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
};

void S091b1bec::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[17];
        int n = 17;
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
        M091b1bec *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091b1bec_0(this, &client);
            m->set(value());
            break;
        case 0xc000000b:
            if (m_s1 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000000:
            if (m_s2 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000001:
            if (m_s3 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000002:
            if (m_s4 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000004:
            if (m_s6 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000005:
            if (m_s7 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000006:
            if (m_s8 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000007:
            if (m_s9 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000008:
            if (m_s10 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000009:
            if (m_s11 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000a:
            if (m_s12 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create091b1bec_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091b49a0_080b1208 {
    V091b49a0_080b1208 & operator=(const V091b49a0_080b1208 &o) __asm__("FUN_080b1208");
    char m_0[16];
};

struct V091b49a0_08732f30 {
    V091b49a0_08732f30 & operator=(const V091b49a0_08732f30 &o) __asm__("FUN_08732f30");
    char m_0[44];
};

struct V091b49a0_0873307c {
    V091b49a0_0873307c & operator=(const V091b49a0_0873307c &o) __asm__("FUN_0873307c");
    char m_0[20];
};

struct V091b49a0_087366bc {
    V091b49a0_087366bc & operator=(const V091b49a0_087366bc &o) __asm__("FUN_087366bc");
    char m_0[16];
};

struct V091b49a0_0873678e {
    V091b49a0_0873678e & operator=(const V091b49a0_0873678e &o) __asm__("FUN_0873678e");
    char m_0[8];
};

struct V091b49a0_0873680a {
    V091b49a0_0873680a & operator=(const V091b49a0_0873680a &o) __asm__("FUN_0873680a");
    char m_0[8];
};

struct V091b49a0_0873688c {
    V091b49a0_0873688c & operator=(const V091b49a0_0873688c &o) __asm__("FUN_0873688c");
    char m_0[12];
};

struct V091b49a0_08736984 {
    V091b49a0_08736984 & operator=(const V091b49a0_08736984 &o) __asm__("FUN_08736984");
    char m_0[40];
};

struct V091b49a0_08736b08 {
    V091b49a0_08736b08 & operator=(const V091b49a0_08736b08 &o) __asm__("FUN_08736b08");
    char m_0[12];
};

struct V091b49a0_08736b74 {
    V091b49a0_08736b74 & operator=(const V091b49a0_08736b74 &o) __asm__("FUN_08736b74");
    char m_0[16];
};

struct V091b49a0_087371fc {
    V091b49a0_087371fc & operator=(const V091b49a0_087371fc &o) __asm__("FUN_087371fc");
    char m_0[88];
};

struct D091b49a0 {
    V091b49a0_087366bc m_f1;
    int m_f2;
    V091b49a0_0873678e m_f3;
    V091b49a0_0873680a m_f4;
    int m_f5;
    V091b49a0_08736b74 m_f6;
    V091b49a0_0873688c m_f7;
    int m_f8;
    V091b49a0_08736984 m_f9;
    V091b49a0_08732f30 m_f10;
    V091b49a0_0873307c m_f11;
    int m_f12;
    int m_f13;
    int m_f14;
    int m_f15;
    V091b49a0_087371fc m_f16;
    V091b49a0_08736b08 m_f17;
    int m_f18;
    int m_f19;
    V091b49a0_080b1208 m_f20;
    int m_f21;
    void set1(const V091b49a0_087366bc &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const V091b49a0_0873678e &v) { m_f3 = v; }
    void set4(const V091b49a0_0873680a &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V091b49a0_08736b74 &v) { m_f6 = v; }
    void set7(const V091b49a0_0873688c &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const V091b49a0_08736984 &v) { m_f9 = v; }
    void set10(const V091b49a0_08732f30 &v) { m_f10 = v; }
    void set11(const V091b49a0_0873307c &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const V091b49a0_087371fc &v) { m_f16 = v; }
    void set17(const V091b49a0_08736b08 &v) { m_f17 = v; }
    void set18(const int &v) { m_f18 = v; }
    void set19(const int &v) { m_f19 = v; }
    void set20(const V091b49a0_080b1208 &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
};

struct M091b49a0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091b49a0 m_data;
};

M091b49a0 *create091b49a0_0(void *x, const CHBStubClient *c) __asm__("FUN_091b25a0");

class S091b49a0 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091b49a0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V091b49a0_087366bc m_v1;
    int m_v2;
    V091b49a0_0873678e m_v3;
    V091b49a0_0873680a m_v4;
    int m_v5;
    V091b49a0_08736b74 m_v6;
    V091b49a0_0873688c m_v7;
    int m_v8;
    V091b49a0_08736984 m_v9;
    V091b49a0_08732f30 m_v10;
    V091b49a0_0873307c m_v11;
    int m_v12;
    int m_v13;
    int m_v14;
    int m_v15;
    V091b49a0_087371fc m_v16;
    V091b49a0_08736b08 m_v17;
    int m_v18;
    int m_v19;
    V091b49a0_080b1208 m_v20;
    int m_v21;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
};

void S091b49a0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[69];
        int n = 69;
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
        M091b49a0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091b49a0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000009:
            if (m_s2 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc000000f:
            if (m_s3 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000001:
            if (m_s4 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc000000a:
            if (m_s5 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000002:
            if (m_s6 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000004:
            if (m_s7 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc000000b:
            if (m_s8 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc000000c:
            if (m_s9 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000007:
            if (m_s10 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000008:
            if (m_s11 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000003:
            if (m_s12 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000005:
            if (m_s13 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000006:
            if (m_s14 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000e:
            if (m_s15 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000d:
            if (m_s16 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc0000010:
            if (m_s17 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc0000011:
            if (m_s18 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000012:
            if (m_s19 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc0000013:
            if (m_s20 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000014:
            if (m_s21 == 2) {
                m = create091b49a0_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091b57e8_080641d0 {
    V091b57e8_080641d0 & operator=(const V091b57e8_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct D091b57e8 {
    char m_f1;
    char m_pad0[3];
    V091b57e8_080641d0 m_f2;
    int m_f3;
    int m_f4;
    void set1(const char &v) { m_f1 = v; }
    void set2(const V091b57e8_080641d0 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
};

struct M091b57e8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091b57e8 m_data;
};

M091b57e8 *create091b57e8_0(void *x, const CHBStubClient *c) __asm__("FUN_091b557c");

class S091b57e8 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091b57e8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    char m_v1;
    char m_pad1[3];
    V091b57e8_080641d0 m_v2;
    int m_v3;
    int m_v4;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
};

void S091b57e8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M091b57e8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091b57e8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091b57e8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091b57e8_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091b57e8_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091b57e8_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091b6ee0 {
    int m_f1;
    int m_f2;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
};

struct M091b6ee0 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091b6ee0 m_data;
};

M091b6ee0 *create091b6ee0_0(void *x, const CHBStubClient *c) __asm__("FUN_091b6d8c");

class S091b6ee0 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091b6ee0");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_s1;
    int m_s2;
};

void S091b6ee0::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M091b6ee0 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091b6ee0_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091b6ee0_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091b6ee0_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091b890c_091b83e0 {
    V091b890c_091b83e0 & operator=(const V091b890c_091b83e0 &o) __asm__("FUN_091b83e0");
    char m_0[20];
};

struct V091b890c_091b854c {
    V091b890c_091b854c & operator=(const V091b890c_091b854c &o) __asm__("FUN_091b854c");
    char m_0[28];
};

struct V091b890c_m2 {
    char m_0[2];
};

struct V091b890c_m6 {
    char m_0[6];
};

struct V091b890c_w2 {
    int m_0[2];
};

struct D091b890c {
    V091b890c_091b854c m_f1;
    V091b890c_091b83e0 m_f2;
    V091b890c_m6 m_f3;
    char m_pad0[2];
    V091b890c_m2 m_f4;
    char m_pad1[2];
    int m_f5;
    V091b890c_w2 m_f6;
    void set1(const V091b890c_091b854c &v) { m_f1 = v; }
    void set2(const V091b890c_091b83e0 &v) { m_f2 = v; }
    void set3(const V091b890c_m6 &v) { m_f3 = v; }
    void set4(const V091b890c_m2 &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const V091b890c_w2 &v) { m_f6 = v; }
};

struct M091b890c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091b890c m_data;
};

M091b890c *create091b890c_0(void *x, const CHBStubClient *c) __asm__("FUN_091b80a0");

class S091b890c {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091b890c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V091b890c_091b854c m_v1;
    V091b890c_091b83e0 m_v2;
    V091b890c_m6 m_v3;
    char m_pad1[2];
    V091b890c_m2 m_v4;
    char m_pad2[2];
    int m_v5;
    V091b890c_w2 m_v6;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
};

void S091b890c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[12];
        int n = 12;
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
        M091b890c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091b890c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091b890c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000002:
            if (m_s2 == 2) {
                m = create091b890c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000001:
            if (m_s3 == 2) {
                m = create091b890c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091b890c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create091b890c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create091b890c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091ba83c_091ba6c4 {
    V091ba83c_091ba6c4 & operator=(const V091ba83c_091ba6c4 &o) __asm__("FUN_091ba6c4");
    char m_0[20];
};

struct D091ba83c {
    V091ba83c_091ba6c4 m_f1;
    int m_f2;
    void set1(const V091ba83c_091ba6c4 &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
};

struct M091ba83c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091ba83c m_data;
};

M091ba83c *create091ba83c_0(void *x, const CHBStubClient *c) __asm__("FUN_091ba4b0");

class S091ba83c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091ba83c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V091ba83c_091ba6c4 m_v1;
    int m_v2;
    int m_s1;
    int m_s2;
};

void S091ba83c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M091ba83c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091ba83c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091ba83c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091ba83c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091bcd74_080641d0 {
    V091bcd74_080641d0 & operator=(const V091bcd74_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V091bcd74_080b1208 {
    V091bcd74_080b1208 & operator=(const V091bcd74_080b1208 &o) __asm__("FUN_080b1208");
    char m_0[16];
};

struct V091bcd74_0873946a {
    V091bcd74_0873946a & operator=(const V091bcd74_0873946a &o) __asm__("FUN_0873946a");
    char m_0[8];
};

struct D091bcd74 {
    V091bcd74_0873946a m_f1;
    V091bcd74_080641d0 m_f2;
    V091bcd74_080641d0 m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    V091bcd74_080b1208 m_f7;
    V091bcd74_080b1208 m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    int m_f13;
    int m_f14;
    void set1(const V091bcd74_0873946a &v) { m_f1 = v; }
    void set2(const V091bcd74_080641d0 &v) { m_f2 = v; }
    void set3(const V091bcd74_080641d0 &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const V091bcd74_080b1208 &v) { m_f7 = v; }
    void set8(const V091bcd74_080b1208 &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const int &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
};

struct M091bcd74 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091bcd74 m_data;
};

M091bcd74 *create091bcd74_0(void *x, const CHBStubClient *c) __asm__("FUN_091bbedc");

class S091bcd74 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091bcd74");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V091bcd74_0873946a m_v1;
    V091bcd74_080641d0 m_v2;
    V091bcd74_080641d0 m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    V091bcd74_080b1208 m_v7;
    V091bcd74_080b1208 m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    int m_v13;
    int m_v14;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
};

void S091bcd74::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[30];
        int n = 30;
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
        M091bcd74 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091bcd74_0(this, &client);
            m->set(value());
            break;
        case 0xc000000d:
            if (m_s1 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000000:
            if (m_s3 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000004:
            if (m_s4 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000003:
            if (m_s5 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000002:
            if (m_s6 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000005:
            if (m_s7 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000006:
            if (m_s8 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000007:
            if (m_s9 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000008:
            if (m_s10 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000009:
            if (m_s11 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000a:
            if (m_s12 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000b:
            if (m_s13 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000c:
            if (m_s14 == 2) {
                m = create091bcd74_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091bd730_080641d0 {
    V091bd730_080641d0 & operator=(const V091bd730_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct D091bd730 {
    short m_f1;
    short m_f2;
    int m_f3;
    V091bd730_080641d0 m_f4;
    void set1(const short &v) { m_f1 = v; }
    void set2(const short &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V091bd730_080641d0 &v) { m_f4 = v; }
};

struct M091bd730 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091bd730 m_data;
};

M091bd730 *create091bd730_0(void *x, const CHBStubClient *c) __asm__("FUN_091bd478");

class S091bd730 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091bd730");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    short m_v1;
    short m_v2;
    int m_v3;
    V091bd730_080641d0 m_v4;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
};

void S091bd730::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[8];
        int n = 8;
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
        M091bd730 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091bd730_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091bd730_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091bd730_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091bd730_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091bd730_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V091c06d4_080641d0 {
    V091c06d4_080641d0 & operator=(const V091c06d4_080641d0 &o) __asm__("FUN_080641d0");
    char m_0[4];
};

struct V091c06d4_0832d5f8 {
    V091c06d4_0832d5f8 & operator=(const V091c06d4_0832d5f8 &o) __asm__("FUN_0832d5f8");
    char m_0[16];
};

struct V091c06d4_089b4644 {
    V091c06d4_089b4644 & operator=(const V091c06d4_089b4644 &o) __asm__("FUN_089b4644");
    char m_0[28];
};

struct V091c06d4_0907cba8 {
    V091c06d4_0907cba8 & operator=(const V091c06d4_0907cba8 &o) __asm__("FUN_0907cba8");
    char m_0[80];
};

struct V091c06d4_0907d3f4 {
    V091c06d4_0907d3f4 & operator=(const V091c06d4_0907d3f4 &o) __asm__("FUN_0907d3f4");
    char m_0[80];
};

struct V091c06d4_091bf6c0 {
    V091c06d4_091bf6c0 & operator=(const V091c06d4_091bf6c0 &o) __asm__("FUN_091bf6c0");
    char m_0[40];
};

struct V091c06d4_091bf794 {
    V091c06d4_091bf794 & operator=(const V091c06d4_091bf794 &o) __asm__("FUN_091bf794");
    char m_0[44];
};

struct D091c06d4 {
    int m_f1;
    V091c06d4_089b4644 m_f2;
    V091c06d4_0907cba8 m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    int m_f12;
    V091c06d4_0832d5f8 m_f13;
    V091c06d4_0832d5f8 m_f14;
    int m_f15;
    int m_f16;
    int m_f17;
    V091c06d4_091bf6c0 m_f18;
    V091c06d4_0907d3f4 m_f19;
    char m_f20;
    char m_pad0[3];
    int m_f21;
    V091c06d4_080641d0 m_f22;
    short m_f23;
    char m_pad1[2];
    V091c06d4_091bf794 m_f24;
    int m_f25;
    char m_f26;
    void set1(const int &v) { m_f1 = v; }
    void set2(const V091c06d4_089b4644 &v) { m_f2 = v; }
    void set3(const V091c06d4_0907cba8 &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const int &v) { m_f12 = v; }
    void set13(const V091c06d4_0832d5f8 &v) { m_f13 = v; }
    void set14(const V091c06d4_0832d5f8 &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const int &v) { m_f17 = v; }
    void set18(const V091c06d4_091bf6c0 &v) { m_f18 = v; }
    void set19(const V091c06d4_0907d3f4 &v) { m_f19 = v; }
    void set20(const char &v) { m_f20 = v; }
    void set21(const int &v) { m_f21 = v; }
    void set22(const V091c06d4_080641d0 &v) { m_f22 = v; }
    void set23(const short &v) { m_f23 = v; }
    void set24(const V091c06d4_091bf794 &v) { m_f24 = v; }
    void set25(const int &v) { m_f25 = v; }
    void set26(const char &v) { m_f26 = v; }
};

struct M091c06d4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091c06d4 m_data;
};

M091c06d4 *create091c06d4_0(void *x, const CHBStubClient *c) __asm__("FUN_091bed24");

class S091c06d4 {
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091c06d4");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    V091c06d4_089b4644 m_v2;
    V091c06d4_0907cba8 m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    int m_v12;
    V091c06d4_0832d5f8 m_v13;
    V091c06d4_0832d5f8 m_v14;
    int m_v15;
    int m_v16;
    int m_v17;
    V091c06d4_091bf6c0 m_v18;
    V091c06d4_0907d3f4 m_v19;
    char m_v20;
    char m_pad1[3];
    int m_v21;
    V091c06d4_080641d0 m_v22;
    short m_v23;
    char m_pad2[2];
    V091c06d4_091bf794 m_v24;
    int m_v25;
    char m_v26;
    char m_pad3[3];
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
};

void S091c06d4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[52];
        int n = 52;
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
        M091c06d4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091c06d4_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000013:
            if (m_s7 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000011:
            if (m_s8 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000006:
            if (m_s9 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000012:
            if (m_s10 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc0000007:
            if (m_s11 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000008:
            if (m_s12 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000009:
            if (m_s14 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc000000a:
            if (m_s15 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc000000b:
            if (m_s16 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000000d:
            if (m_s17 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc000000f:
            if (m_s18 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc0000010:
            if (m_s19 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc000000e:
            if (m_s20 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc0000014:
            if (m_s21 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000015:
            if (m_s22 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000016:
            if (m_s23 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc0000017:
            if (m_s24 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000018:
            if (m_s25 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc0000019:
            if (m_s26 == 2) {
                m = create091c06d4_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091c4304 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    int m_f7;
    int m_f8;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
    void set8(const int &v) { m_f8 = v; }
};

struct M091c4304 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091c4304 m_data;
};

M091c4304 *create091c4304_0(void *x, const CHBStubClient *c) __asm__("FUN_091c3a60");

class S091c4304 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091c4304");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_v7;
    int m_v8;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
};

void S091c4304::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[26];
        int n = 26;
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
        M091c4304 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091c4304_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091c4304_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091c4304_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091c4304_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091c4304_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create091c4304_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create091c4304_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create091c4304_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create091c4304_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091c64b4 {
    short m_f1;
    char m_pad0[2];
    int m_f2;
    void set1(const short &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
};

struct M091c64b4 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091c64b4 m_data;
};

M091c64b4 *create091c64b4_0(void *x, const CHBStubClient *c) __asm__("FUN_091c6248");

class S091c64b4 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091c64b4");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    short m_v1;
    char m_pad1[2];
    int m_v2;
    int m_s1;
    int m_s2;
};

void S091c64b4::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[9];
        int n = 9;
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
        M091c64b4 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091c64b4_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091c64b4_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091c64b4_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091c7f90 {
};

struct M091c7f90 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091c7f90 m_data;
};

M091c7f90 *create091c7f90_0(void *x, const CHBStubClient *c) __asm__("FUN_091c7e24");

class S091c7f90 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091c7f90");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S091c7f90::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[5];
        int n = 5;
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
        M091c7f90 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091c7f90_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091c9580 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M091c9580 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091c9580 m_data;
};

M091c9580 *create091c9580_0(void *x, const CHBStubClient *c) __asm__("FUN_091c9418");

class S091c9580 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091c9580");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S091c9580::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[6];
        int n = 6;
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
        M091c9580 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091c9580_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091c9580_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091cb290 {
    int m_f1;
    int m_f2;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
};

struct M091cb290 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091cb290 m_data;
};

M091cb290 *create091cb290_0(void *x, const CHBStubClient *c) __asm__("FUN_091cae44");

class S091cb290 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091cb290");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_s1;
    int m_s2;
};

void S091cb290::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[13];
        int n = 13;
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
        M091cb290 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091cb290_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091cb290_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091cb290_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091cd2b8 {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M091cd2b8 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091cd2b8 m_data;
};

M091cd2b8 *create091cd2b8_0(void *x, const CHBStubClient *c) __asm__("FUN_091cceb4");

class S091cd2b8 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091cd2b8");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S091cd2b8::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[13];
        int n = 13;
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
        M091cd2b8 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091cd2b8_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091cd2b8_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091cf868 {
    int m_f1;
    int m_f2;
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    void set1(const int &v) { m_f1 = v; }
    void set2(const int &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
};

struct M091cf868 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091cf868 m_data;
};

M091cf868 *create091cf868_0(void *x, const CHBStubClient *c) __asm__("FUN_091cf188");

class S091cf868 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091cf868");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_v2;
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
};

void S091cf868::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[18];
        int n = 18;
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
        M091cf868 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091cf868_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091cf868_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create091cf868_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create091cf868_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create091cf868_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create091cf868_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create091cf868_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091d1464 {
};

struct M091d1464 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091d1464 m_data;
};

M091d1464 *create091d1464_0(void *x, const CHBStubClient *c) __asm__("FUN_091d12bc");

class S091d1464 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091d1464");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S091d1464::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M091d1464 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091d1464_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091d290c {
    int m_f1;
    void set1(const int &v) { m_f1 = v; }
};

struct M091d290c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091d290c m_data;
};

M091d290c *create091d290c_0(void *x, const CHBStubClient *c) __asm__("FUN_091d2824");

class S091d290c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091d290c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    int m_s1;
};

void S091d290c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[4];
        int n = 4;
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
        M091d290c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091d290c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create091d290c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct D091d3b94 {
};

struct M091d3b94 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D091d3b94 m_data;
};

M091d3b94 *create091d3b94_0(void *x, const CHBStubClient *c) __asm__("FUN_091d3b54");

class S091d3b94 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_091d3b94");
    char m_4[12];
    CHBStubClientList m_clients;
};

void S091d3b94::notify(const CNotifyRequest &msg)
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
        M091d3b94 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create091d3b94_0(this, &client);
            m->set(value());
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V09217e70_08444368 {
    V09217e70_08444368 & operator=(const V09217e70_08444368 &o) __asm__("FUN_08444368");
    char m_0[16];
};

struct V09217e70_0876d064 {
    V09217e70_0876d064 & operator=(const V09217e70_0876d064 &o) __asm__("FUN_0876d064");
    char m_0[16];
};

struct D09217e70 {
    V09217e70_0876d064 m_f1;
    V09217e70_0876d064 m_f2;
    int m_f3;
    V09217e70_08444368 m_f4;
    V09217e70_08444368 m_f5;
    int m_f6;
    int m_f7;
    void set1(const V09217e70_0876d064 &v) { m_f1 = v; }
    void set2(const V09217e70_0876d064 &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const V09217e70_08444368 &v) { m_f4 = v; }
    void set5(const V09217e70_08444368 &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const int &v) { m_f7 = v; }
};

struct M09217e70 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D09217e70 m_data;
};

M09217e70 *create09217e70_0(void *x, const CHBStubClient *c) __asm__("FUN_09217824");

class S09217e70 {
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
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_09217e70");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    V09217e70_0876d064 m_v1;
    V09217e70_0876d064 m_v2;
    int m_v3;
    V09217e70_08444368 m_v4;
    V09217e70_08444368 m_v5;
    int m_v6;
    int m_v7;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
};

void S09217e70::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[15];
        int n = 15;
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
        M09217e70 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create09217e70_0(this, &client);
            m->set(value());
            break;
        case 0xc0000001:
            if (m_s1 == 2) {
                m = create09217e70_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000000:
            if (m_s2 == 2) {
                m = create09217e70_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create09217e70_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create09217e70_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create09217e70_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create09217e70_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create09217e70_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

