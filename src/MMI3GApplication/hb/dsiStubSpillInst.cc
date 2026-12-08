/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M0919bcdcnwEj=0x0807e738 _ZN9M0919bcdcC1ERKiij=0x0871a76c _ZN9M0919bda4nwEj=0x0807e738 _ZN9M0919bda4C1ERKiij=0x0871a76c _ZN9M0919be58nwEj=0x0807e738 _ZN9M0919be58C1ERKiij=0x0871a76c _ZN9M0919bf20nwEj=0x0807e738 _ZN9M0919bf20C1ERKiij=0x0871a76c _ZN9M0919bfd4nwEj=0x0807e738 _ZN9M0919bfd4C1ERKiij=0x0871a76c _ZN9M0919c09cnwEj=0x0807e738 _ZN9M0919c09cC1ERKiij=0x0871a76c _ZN9M0919c150nwEj=0x0807e738 _ZN9M0919c150C1ERKiij=0x0871a76c _ZN9M0919c218nwEj=0x0807e738 _ZN9M0919c218C1ERKiij=0x0871a76c _ZN9M0919c2ccnwEj=0x0807e738 _ZN9M0919c2ccC1ERKiij=0x0871a76c _ZN9M0919c394nwEj=0x0807e738 _ZN9M0919c394C1ERKiij=0x0871a76c _ZN9M0919c448nwEj=0x0807e738 _ZN9M0919c448C1ERKiij=0x0871a76c _ZN9M0919c508nwEj=0x0807e738 _ZN9M0919c508C1ERKiij=0x0871a76c */

struct CL0919bcdc { int m_0[2]; int m_address; };
struct CLL0919bcdc { CL0919bcdc &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919bcdc {
    M0919bcdc(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919bcdc { char m_[1]; };
struct O0919bcdc { O0919bcdc &operator=(const O0919bcdc &) __asm__("FUN_080b1208"); int m_[1]; };
class C0919bcdc {
public:
    void post(const int &p0, const long long &p1, const O0919bcdc &p2, const int &p3) __asm__("FUN_0919bcdc");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919bcdc *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919bcdc m_clients;
};
void C0919bcdc::post(const int &p0, const long long &p1, const O0919bcdc &p2, const int &p3)
{
    int client = findClient(0x8000000b);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919bcdc *msg = new M0919bcdc(address, 512, 0x8000000b);
        S0919bcdc &s = *(S0919bcdc *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(O0919bcdc *)((char *)&s + 76) = p2;
        *(int *)((char *)&s + 16) = p3;
        send(client, msg);
    }
}

struct CL0919bda4 { int m_0[2]; int m_address; };
struct CLL0919bda4 { CL0919bda4 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919bda4 {
    M0919bda4(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919bda4 { char m_[1]; };
class C0919bda4 {
public:
    void post(const int &p0, const long long &p1, const int &p2) __asm__("FUN_0919bda4");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919bda4 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919bda4 m_clients;
};
void C0919bda4::post(const int &p0, const long long &p1, const int &p2)
{
    int client = findClient(0x8000000a);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919bda4 *msg = new M0919bda4(address, 512, 0x8000000a);
        S0919bda4 &s = *(S0919bda4 *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(int *)((char *)&s + 16) = p2;
        send(client, msg);
    }
}

struct CL0919be58 { int m_0[2]; int m_address; };
struct CLL0919be58 { CL0919be58 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919be58 {
    M0919be58(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919be58 { char m_[1]; };
struct O0919be58 { O0919be58 &operator=(const O0919be58 &) __asm__("FUN_0832d5f8"); int m_[1]; };
class C0919be58 {
public:
    void post(const int &p0, const long long &p1, const O0919be58 &p2, const int &p3) __asm__("FUN_0919be58");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919be58 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919be58 m_clients;
};
void C0919be58::post(const int &p0, const long long &p1, const O0919be58 &p2, const int &p3)
{
    int client = findClient(0x80000009);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919be58 *msg = new M0919be58(address, 512, 0x80000009);
        S0919be58 &s = *(S0919be58 *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(O0919be58 *)(msg->m_raw + 116) = p2;
        *(int *)((char *)&s + 16) = p3;
        send(client, msg);
    }
}

struct CL0919bf20 { int m_0[2]; int m_address; };
struct CLL0919bf20 { CL0919bf20 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919bf20 {
    M0919bf20(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919bf20 { char m_[1]; };
class C0919bf20 {
public:
    void post(const int &p0, const long long &p1, const int &p2) __asm__("FUN_0919bf20");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919bf20 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919bf20 m_clients;
};
void C0919bf20::post(const int &p0, const long long &p1, const int &p2)
{
    int client = findClient(0x80000008);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919bf20 *msg = new M0919bf20(address, 512, 0x80000008);
        S0919bf20 &s = *(S0919bf20 *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(int *)((char *)&s + 16) = p2;
        send(client, msg);
    }
}

struct CL0919bfd4 { int m_0[2]; int m_address; };
struct CLL0919bfd4 { CL0919bfd4 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919bfd4 {
    M0919bfd4(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919bfd4 { char m_[1]; };
struct O0919bfd4 { O0919bfd4 &operator=(const O0919bfd4 &) __asm__("FUN_0832d5f8"); int m_[1]; };
class C0919bfd4 {
public:
    void post(const int &p0, const long long &p1, const O0919bfd4 &p2, const int &p3) __asm__("FUN_0919bfd4");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919bfd4 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919bfd4 m_clients;
};
void C0919bfd4::post(const int &p0, const long long &p1, const O0919bfd4 &p2, const int &p3)
{
    int client = findClient(0x80000007);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919bfd4 *msg = new M0919bfd4(address, 512, 0x80000007);
        S0919bfd4 &s = *(S0919bfd4 *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(O0919bfd4 *)(msg->m_raw + 100) = p2;
        *(int *)((char *)&s + 16) = p3;
        send(client, msg);
    }
}

struct CL0919c09c { int m_0[2]; int m_address; };
struct CLL0919c09c { CL0919c09c &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919c09c {
    M0919c09c(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919c09c { char m_[1]; };
class C0919c09c {
public:
    void post(const int &p0, const long long &p1, const int &p2) __asm__("FUN_0919c09c");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919c09c *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919c09c m_clients;
};
void C0919c09c::post(const int &p0, const long long &p1, const int &p2)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919c09c *msg = new M0919c09c(address, 512, 0x80000006);
        S0919c09c &s = *(S0919c09c *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(int *)((char *)&s + 16) = p2;
        send(client, msg);
    }
}

struct CL0919c150 { int m_0[2]; int m_address; };
struct CLL0919c150 { CL0919c150 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919c150 {
    M0919c150(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919c150 { char m_[1]; };
struct O0919c150 { O0919c150 &operator=(const O0919c150 &) __asm__("FUN_080641d0"); int m_[1]; };
class C0919c150 {
public:
    void post(const int &p0, const long long &p1, const O0919c150 &p2, const int &p3) __asm__("FUN_0919c150");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919c150 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919c150 m_clients;
};
void C0919c150::post(const int &p0, const long long &p1, const O0919c150 &p2, const int &p3)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919c150 *msg = new M0919c150(address, 512, 0x80000005);
        S0919c150 &s = *(S0919c150 *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(O0919c150 *)(msg->m_raw + 96) = p2;
        *(int *)((char *)&s + 16) = p3;
        send(client, msg);
    }
}

struct CL0919c218 { int m_0[2]; int m_address; };
struct CLL0919c218 { CL0919c218 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919c218 {
    M0919c218(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919c218 { char m_[1]; };
class C0919c218 {
public:
    void post(const int &p0, const long long &p1, const int &p2) __asm__("FUN_0919c218");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919c218 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919c218 m_clients;
};
void C0919c218::post(const int &p0, const long long &p1, const int &p2)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919c218 *msg = new M0919c218(address, 512, 0x80000004);
        S0919c218 &s = *(S0919c218 *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(int *)((char *)&s + 16) = p2;
        send(client, msg);
    }
}

struct CL0919c2cc { int m_0[2]; int m_address; };
struct CLL0919c2cc { CL0919c2cc &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919c2cc {
    M0919c2cc(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919c2cc { char m_[1]; };
struct O0919c2cc { O0919c2cc &operator=(const O0919c2cc &) __asm__("FUN_08444368"); int m_[1]; };
class C0919c2cc {
public:
    void post(const int &p0, const long long &p1, const O0919c2cc &p2, const int &p3) __asm__("FUN_0919c2cc");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919c2cc *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919c2cc m_clients;
};
void C0919c2cc::post(const int &p0, const long long &p1, const O0919c2cc &p2, const int &p3)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919c2cc *msg = new M0919c2cc(address, 512, 0x80000003);
        S0919c2cc &s = *(S0919c2cc *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(O0919c2cc *)(msg->m_raw + 80) = p2;
        *(int *)((char *)&s + 16) = p3;
        send(client, msg);
    }
}

struct CL0919c394 { int m_0[2]; int m_address; };
struct CLL0919c394 { CL0919c394 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919c394 {
    M0919c394(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919c394 { char m_[1]; };
class C0919c394 {
public:
    void post(const int &p0, const long long &p1, const int &p2) __asm__("FUN_0919c394");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919c394 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919c394 m_clients;
};
void C0919c394::post(const int &p0, const long long &p1, const int &p2)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919c394 *msg = new M0919c394(address, 512, 0x80000002);
        S0919c394 &s = *(S0919c394 *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(int *)((char *)&s + 16) = p2;
        send(client, msg);
    }
}

struct CL0919c448 { int m_0[2]; int m_address; };
struct CLL0919c448 { CL0919c448 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919c448 {
    M0919c448(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919c448 { char m_[1]; };
class C0919c448 {
public:
    void post(const int &p0, const long long &p1, const int &p2, const int &p3) __asm__("FUN_0919c448");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919c448 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919c448 m_clients;
};
void C0919c448::post(const int &p0, const long long &p1, const int &p2, const int &p3)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919c448 *msg = new M0919c448(address, 512, 0x80000001);
        S0919c448 &s = *(S0919c448 *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(int *)((char *)&s + 20) = p2;
        *(int *)((char *)&s + 16) = p3;
        send(client, msg);
    }
}

struct CL0919c508 { int m_0[2]; int m_address; };
struct CLL0919c508 { CL0919c508 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M0919c508 {
    M0919c508(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[152];
};
struct S0919c508 { char m_[1]; };
class C0919c508 {
public:
    void post(const int &p0, const long long &p1, const int &p2) __asm__("FUN_0919c508");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0919c508 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0919c508 m_clients;
};
void C0919c508::post(const int &p0, const long long &p1, const int &p2)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0919c508 *msg = new M0919c508(address, 512, 0x80000000);
        S0919c508 &s = *(S0919c508 *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
        *(int *)((char *)&s + 16) = p2;
        send(client, msg);
    }
}

