/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9A0843fa34D1Ev=0x08094ab4 _ZdlPv=0x0807e414 _ZN9L0843fa34D1Ev=0x0843f790 _ZN9M0843fa34D1Ev=0x0843f7c0 _ZTV9C0843fa34=0x0951a884 _ZN9C0843fa34D2Ev=0x0843fa34 */

struct A0843fa34 {
    ~A0843fa34();
};
struct B0843fa34 {
    virtual ~B0843fa34();
};
struct L0843fa34 {
    struct E {
        int m_0;
        A0843fa34 *m_4;
    };
    int m_count;
    char m_pad[24];
    E *at(int i) __asm__("FUN_0843f930");
    ~L0843fa34();
};
struct M0843fa34 {
    struct E {
        int m_0;
        B0843fa34 *m_4;
    };
    int m_count;
    E *at(int i) __asm__("FUN_0843f97c");
    ~M0843fa34();
};
struct C0843fa34 {
    virtual void v0();
    L0843fa34 m_4;
    M0843fa34 m_32;
    ~C0843fa34();
};
C0843fa34::~C0843fa34()
{
    int i;
    for (i = 0; i < m_4.m_count; i++)
        delete m_4.at(i)->m_4;
    for (i = 0; i < m_32.m_count; i++)
        delete m_32.at(i)->m_4;
}
