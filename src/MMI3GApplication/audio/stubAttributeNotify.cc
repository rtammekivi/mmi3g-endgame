/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

struct CL0906e90c { int m_0[2]; int m_address; };
struct CLL0906e90c { CL0906e90c &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct A0906e90c { A0906e90c &operator=(const A0906e90c &) __asm__("FUN_0906b168"); int m_[13]; };
struct M0906e90c {
    char m_raw[56];
    A0906e90c m_38;
    char m_pad[0xfc - 56 - 52];
    A0906e90c m_fc;
};
struct C0906e90c {
    void f(unsigned id) __asm__("FUN_0906e90c");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    M0906e90c *make(CL0906e90c &c) __asm__("FUN_0906e670");
    void send(int client, M0906e90c *msg) __asm__("FUN_0806ed8c");
    char m_0[16];
    CLL0906e90c m_clients;
    char m_pad[88];
    A0906e90c m_6c;
    char m_pad2[0x130 - 0x6c - 52];
    A0906e90c m_130;
    char m_pad3[0x1f4 - 0x130 - 52];
    int m_1f4;
    int m_1f8;
};

void C0906e90c::f(unsigned id)
{
    switch (id) {
    case 0xc0000000: {
        m_1f4 = 2;
        int client = findClient(id);
        if (client >= 0) {
            M0906e90c *msg = make(m_clients.at(client));
            msg->m_38 = m_6c;
            send(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_1f8 = 2;
        int client = findClient(id);
        if (client >= 0) {
            M0906e90c *msg = make(m_clients.at(client));
            msg->m_fc = m_130;
            send(client, msg);
        }
        break;
    }
    }
}

struct CL0906a740 { int m_0[2]; int m_address; };
struct CLL0906a740 { CL0906a740 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct StrA0906a740 { StrA0906a740 &operator=(const StrA0906a740 &s) __asm__("FUN_080641d0"); char *p; };
struct P0906a740 {
    int m_v0, m_v1, m_v2, m_v3, m_v4, m_v5;
    StrA0906a740 m_v6;
    int m_v7;
};
struct M0906a740 {
    char m_raw[56];
    P0906a740 m_data;
    P0906a740 &data() { return m_data; }
};
struct C0906a740 {
    void f(unsigned id) __asm__("FUN_0906a740");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    M0906a740 *make(CL0906a740 &c) __asm__("FUN_0906a594");
    void send(int client, M0906a740 *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_val[0]; }
    const int &v1() const { return m_val[1]; }
    const int &v2() const { return m_val[2]; }
    const int &v3() const { return m_val[3]; }
    const int &v4() const { return m_val[4]; }
    const int &v5() const { return m_val[5]; }
    const int &v7() const { return m_val7; }
    char m_0[16];
    CLL0906a740 m_clients;
    char m_pad[88];
    int m_val[6];
    StrA0906a740 m_s6;
    int m_val7;
    int m_state[8];
};

void C0906a740::f(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_state[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            M0906a740 *msg = make(m_clients.at(client));
            msg->data().m_v0 = v0();
            send(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_state[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            M0906a740 *msg = make(m_clients.at(client));
            msg->data().m_v1 = v1();
            send(client, msg);
        }
        break;
    }
    case 0xc0000002: {
        m_state[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            M0906a740 *msg = make(m_clients.at(client));
            msg->data().m_v2 = v2();
            send(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        m_state[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            M0906a740 *msg = make(m_clients.at(client));
            msg->data().m_v3 = v3();
            send(client, msg);
        }
        break;
    }
    case 0xc0000004: {
        m_state[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            M0906a740 *msg = make(m_clients.at(client));
            msg->data().m_v4 = v4();
            send(client, msg);
        }
        break;
    }
    case 0xc0000005: {
        m_state[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            M0906a740 *msg = make(m_clients.at(client));
            msg->data().m_v5 = v5();
            send(client, msg);
        }
        break;
    }
    case 0xc0000006: {
        m_state[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            M0906a740 *msg = make(m_clients.at(client));
            msg->data().m_v6 = m_s6;
            send(client, msg);
        }
        break;
    }
    case 0xc0000007: {
        m_state[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            M0906a740 *msg = make(m_clients.at(client));
            msg->data().m_v7 = v7();
            send(client, msg);
        }
        break;
    }
    }
}
