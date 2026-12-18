/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9B0805e320C2Ev=0x0805ecc0 _ZN9B0805e320D2Ev=0x0805ecd8 _ZTV9H0805e320=0x080782c4 _ZdlPv=0x08054dcc _ZN9H0805e320C1Eii=0x0805e320 _ZN9H0805e320D1Ev=0x0805e354 _ZN9H0805e320D0Ev=0x0805e378 */
struct sigaction;
extern "C" int sigaction(int sig, const struct sigaction *act, struct sigaction *old);

extern int sigusr1Pending __asm__("d_0807faf4");
extern const struct sigaction sigusr1Action __asm__("d_080807bc");

int installSigusr1() __asm__("FUN_0805e2e4");
int installSigusr1()
{
    if (sigusr1Pending) {
        bool ok = sigaction(16, &sigusr1Action, 0) != -1;
        sigusr1Pending = ok ^ true;
    }
    return 1;
}

struct B0805e320 {
    B0805e320();
    virtual void v0();
    virtual void v1();
    virtual ~B0805e320();
};

struct H0805e320 : B0805e320 {
    int m_4;
    int m_8;
    H0805e320(int a, int b);
    virtual void v0();
    virtual void v1();
    virtual ~H0805e320();
};

H0805e320::H0805e320(int a, int b) : m_4(b), m_8(a)
{
}

H0805e320::~H0805e320()
{
    m_8 = 0;
}
