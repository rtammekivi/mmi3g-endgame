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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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
            if (m_clients.find(CHBStubClient(ids[i], -1, CHBProcess())) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(msg.m_attr, -1, CHBProcess());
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

