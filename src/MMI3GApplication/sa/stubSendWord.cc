/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9M0913d568nwEj=0x0807e738 _ZN9M0913d568C1ERKiij=0x0913efb8 */

struct CL0913d568 { int m_0[2]; int m_address; };
struct CLL0913d568 { CL0913d568 &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct D0913d568 { char g0[64]; int f64; };
struct M0913d568 {
    M0913d568(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[56];
    D0913d568 d;
    char m_tail[12];
};
class C0913d568 {
public:
    void post(const int &p0) __asm__("FUN_0913d568");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M0913d568 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL0913d568 m_clients;
};
void C0913d568::post(const int &p0)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M0913d568 *msg = new M0913d568(address, 512, 0x80000001);
        D0913d568 &d = msg->d;
        d.f64 = p0;
        send(client, msg);
    }
}
