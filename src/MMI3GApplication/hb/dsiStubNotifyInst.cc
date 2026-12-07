/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CL0907f960 { int m_0[2]; int m_address; };
struct CLL0907f960 { CL0907f960 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0907f960 {
    char m_raw[56];
    int m_56;
};
struct C0907f960 {
    void f(unsigned id) __asm__("FUN_0907f960");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    M0907f960 *make(CL0907f960 &c) __asm__("FUN_0907f920");
    void send(int client, M0907f960 *msg) __asm__("FUN_0806ed8c");
    char m_0[16];
    CLL0907f960 m_clients;
    char m_pad[88];
    int m_108;
    const int &v108() const { return m_108; }
};

void C0907f960::f(unsigned id)
{
    if (id == 0xc0000000) {
        *(int *)((char *)this + 64 + 48) = 2;
        int client = findClient(id);
        if (client >= 0) {
            M0907f960 *msg = make(m_clients.at(client));
            msg->m_56 = v108();
            send(client, msg);
        }
    }
}

struct CL0913195c { int m_0[2]; int m_address; };
struct CLL0913195c { CL0913195c &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0913195c {
    char m_raw[56];
    int m_56;
};
struct C0913195c {
    void f(unsigned id) __asm__("FUN_0913195c");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    M0913195c *make(CL0913195c &c) __asm__("FUN_091314fc");
    void send(int client, M0913195c *msg) __asm__("FUN_0806ed8c");
    char m_0[16];
    CLL0913195c m_clients;
    char m_pad[88];
    int m_108;
    const int &v108() const { return m_108; }
};

void C0913195c::f(unsigned id)
{
    if (id == 0xc0000000) {
        *(int *)((char *)this + 64 + 48) = 2;
        int client = findClient(id);
        if (client >= 0) {
            M0913195c *msg = make(m_clients.at(client));
            msg->m_56 = v108();
            send(client, msg);
        }
    }
}

struct CL0919c5bc { int m_0[2]; int m_address; };
struct CLL0919c5bc { CL0919c5bc &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919c5bc {
    char m_raw[56];
    int m_56;
};
struct C0919c5bc {
    void f(unsigned id) __asm__("FUN_0919c5bc");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    M0919c5bc *make(CL0919c5bc &c) __asm__("FUN_0919b9cc");
    void send(int client, M0919c5bc *msg) __asm__("FUN_0806ed8c");
    char m_0[16];
    CLL0919c5bc m_clients;
    char m_pad[88];
    int m_108;
    const int &v108() const { return m_108; }
};

void C0919c5bc::f(unsigned id)
{
    if (id == 0xc0000000) {
        *(int *)((char *)this + 64 + 48) = 2;
        int client = findClient(id);
        if (client >= 0) {
            M0919c5bc *msg = make(m_clients.at(client));
            msg->m_56 = v108();
            send(client, msg);
        }
    }
}

struct CL0919ce80 { int m_0[2]; int m_address; };
struct CLL0919ce80 { CL0919ce80 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919ce80 {
    char m_raw[56];
    int m_56;
};
struct C0919ce80 {
    void f(unsigned id) __asm__("FUN_0919ce80");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    M0919ce80 *make(CL0919ce80 &c) __asm__("FUN_0919ce40");
    void send(int client, M0919ce80 *msg) __asm__("FUN_0806ed8c");
    char m_0[16];
    CLL0919ce80 m_clients;
    char m_pad[88];
    int m_108;
    const int &v108() const { return m_108; }
};

void C0919ce80::f(unsigned id)
{
    if (id == 0xc0000000) {
        *(int *)((char *)this + 64 + 48) = 2;
        int client = findClient(id);
        if (client >= 0) {
            M0919ce80 *msg = make(m_clients.at(client));
            msg->m_56 = v108();
            send(client, msg);
        }
    }
}

struct CL091c94e8 { int m_0[2]; int m_address; };
struct CLL091c94e8 { CL091c94e8 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M091c94e8 {
    char m_raw[56];
    int m_56;
};
struct C091c94e8 {
    void f(unsigned id) __asm__("FUN_091c94e8");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    M091c94e8 *make(CL091c94e8 &c) __asm__("FUN_091c9418");
    void send(int client, M091c94e8 *msg) __asm__("FUN_0806ed8c");
    char m_0[16];
    CLL091c94e8 m_clients;
    char m_pad[88];
    int m_108;
    const int &v108() const { return m_108; }
};

void C091c94e8::f(unsigned id)
{
    if (id == 0xc0000000) {
        *(int *)((char *)this + 64 + 48) = 2;
        int client = findClient(id);
        if (client >= 0) {
            M091c94e8 *msg = make(m_clients.at(client));
            msg->m_56 = v108();
            send(client, msg);
        }
    }
}

struct CL091cd168 { int m_0[2]; int m_address; };
struct CLL091cd168 { CL091cd168 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M091cd168 {
    char m_raw[56];
    int m_56;
};
struct C091cd168 {
    void f(unsigned id) __asm__("FUN_091cd168");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    M091cd168 *make(CL091cd168 &c) __asm__("FUN_091cceb4");
    void send(int client, M091cd168 *msg) __asm__("FUN_0806ed8c");
    char m_0[16];
    CLL091cd168 m_clients;
    char m_pad[88];
    int m_108;
    const int &v108() const { return m_108; }
};

void C091cd168::f(unsigned id)
{
    if (id == 0xc0000000) {
        *(int *)((char *)this + 64 + 48) = 2;
        int client = findClient(id);
        if (client >= 0) {
            M091cd168 *msg = make(m_clients.at(client));
            msg->m_56 = v108();
            send(client, msg);
        }
    }
}

