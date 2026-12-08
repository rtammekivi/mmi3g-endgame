/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9M086c1aecnwEj=0x0807e738 _ZN9M086c1aecC1ERKiij=0x086c4148 _ZN9M086c1cbcnwEj=0x0807e738 _ZN9M086c1cbcC1ERKiij=0x086c4148 */

struct CL086c1aec { int m_0[2]; int m_address; };
struct CLL086c1aec { CL086c1aec &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M086c1aec {
    M086c1aec(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    struct Sub { int m_w[69]; };
    char m_raw[276];
    int &word(int off) { return *(int *)(m_raw + off); }
    Sub &sub(int off) { return *(Sub *)(m_raw + off); }
};
class C086c1aec {
public:
    void post(const int &v) __asm__("FUN_086c1aec");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M086c1aec *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL086c1aec m_clients;
};
void C086c1aec::post(const int &v)
{
    int client = findClient(0x80000008);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M086c1aec *msg = new M086c1aec(address, 512, 0x80000008);
        msg->word(216) = v;
        send(client, msg);
    }
}

struct CL086c1cbc { int m_0[2]; int m_address; };
struct CLL086c1cbc { CL086c1cbc &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M086c1cbc {
    M086c1cbc(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    struct Sub { int m_w[69]; };
    char m_raw[276];
    int &word(int off) { return *(int *)(m_raw + off); }
    Sub &sub(int off) { return *(Sub *)(m_raw + off); }
};
class C086c1cbc {
public:
    void post(const int &v) __asm__("FUN_086c1cbc");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M086c1cbc *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL086c1cbc m_clients;
};
void C086c1cbc::post(const int &v)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M086c1cbc *msg = new M086c1cbc(address, 512, 0x80000005);
        msg->word(216) = v;
        send(client, msg);
    }
}
