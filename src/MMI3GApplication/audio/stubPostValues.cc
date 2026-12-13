/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9M09062c5cnwEj=0x0807e738 _ZN9M09062c5cC1ERKiij=0x09066fc0 _ZN9M0906b1acnwEj=0x0807e738 _ZN9M0906b1acC1ERKiij=0x0906c2ac __fpscr_values=0x09a61230 */

struct CStubClient {
    int m_0[2];
    int m_address;
};

struct CStubClientList {
    CStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct M09062c5c {
    M09062c5c(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_0[0x1e8];
    float m_value;
    char m_1ec[0x280 - 0x1ec];
};

struct S09062c5c {
    void post(const float &value) __asm__("FUN_09062c5c");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M09062c5c *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CStubClientList m_clients;
};

void S09062c5c::post(const float &value)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M09062c5c *msg = new M09062c5c(address, 0x200, 0x80000003);
        msg->m_value = value;
        send(client, msg);
    }
}

struct T0906b1ac {
    T0906b1ac &operator=(const T0906b1ac &o) __asm__("FUN_0906b168");
    char m_0[196];
};

struct D0906b1ac {
    void setFirst(const T0906b1ac &v) { m_56 = v; }
    void setSecond(const int &v) { m_252 = v; }
    void setThird(const int &v) { m_256 = v; }
    char m_0[56];
    T0906b1ac m_56;
    int m_252;
    int m_256;
};

struct M0906b1ac {
    M0906b1ac(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_0[56];
    D0906b1ac m_data;
    char m_tail[0x13c - 56 - 260];
};

struct S0906b1ac {
    void post4(const T0906b1ac &first, const int &second, const int &third) __asm__("FUN_0906b1ac");
    void post3(const T0906b1ac &first, const int &second, const int &third) __asm__("FUN_0906b26c");
    void post2(const T0906b1ac &first, const int &second, const int &third) __asm__("FUN_0906b32c");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0906b1ac *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CStubClientList m_clients;
};

void S0906b1ac::post4(const T0906b1ac &first, const int &second, const int &third)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0906b1ac *msg = new M0906b1ac(address, 0x200, 0x80000004);
        msg->m_data.setFirst(first);
        msg->m_data.setSecond(second);
        msg->m_data.setThird(third);
        send(client, msg);
    }
}

void S0906b1ac::post3(const T0906b1ac &first, const int &second, const int &third)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0906b1ac *msg = new M0906b1ac(address, 0x200, 0x80000003);
        msg->m_data.setFirst(first);
        msg->m_data.setSecond(second);
        msg->m_data.setThird(third);
        send(client, msg);
    }
}

void S0906b1ac::post2(const T0906b1ac &first, const int &second, const int &third)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0906b1ac *msg = new M0906b1ac(address, 0x200, 0x80000002);
        msg->m_data.setFirst(first);
        msg->m_data.setSecond(second);
        msg->m_data.setThird(third);
        send(client, msg);
    }
}
