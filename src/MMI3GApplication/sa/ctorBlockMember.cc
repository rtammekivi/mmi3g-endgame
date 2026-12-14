/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9B0905d9a8C2Ev=0x08075b40 _ZTV9S0905d9a8=0x0998a820 _ZN9S0905d9a8C1ERK9P0905d9a8=0x0905d9a8 __movstrSI12_i4=0x0804d180 */

struct P0905d9a8 { int a, b, c; };
struct B0905d9a8 {
    B0905d9a8();
    virtual void v0();
    char m_4[16];
};
struct S0905d9a8 : B0905d9a8 {
    S0905d9a8(const P0905d9a8 &o);
    virtual void v0();
    P0905d9a8 m_20;
};
S0905d9a8::S0905d9a8(const P0905d9a8 &o) : m_20(o)
{
}

