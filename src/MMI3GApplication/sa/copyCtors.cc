/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZTV10CValueBase=0x09a31388 _ZN9T0913f994C1Ev=0x0913f994 _ZN9T0913b1a4C1Ev=0x0913b1a4 _ZN9S0914105cC1ERKS_=0x0914105c _ZN9S0913c810C1ERKS_=0x0913c810 */

struct CValueBase {
    CValueBase() {}
    virtual ~CValueBase();
};

struct T0913f994 { T0913f994(); T0913f994 &operator=(const T0913f994 &) __asm__("FUN_0913f9b8"); char m_[28]; };
struct W080641d0 { CValueBase v; W080641d0 &operator=(const W080641d0 &) __asm__("FUN_080641d0"); };
struct S0914105c {
    S0914105c(const S0914105c &o);
    int m_0;
    T0913f994 m_4;
    int m_32;
    W080641d0 m_36;
    int m_40;
};

S0914105c::S0914105c(const S0914105c &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_32 = o.m_32;
    m_36 = o.m_36;
    m_40 = o.m_40;
}

struct T0913b1a4 { T0913b1a4(); T0913b1a4 &operator=(const T0913b1a4 &) __asm__("FUN_0913b460"); char m_[16]; };
struct S0913c810 {
    S0913c810(const S0913c810 &o);
    int m_0;
    W080641d0 m_4;
    int m_8;
    T0913b1a4 m_12;
    int m_28;
};

S0913c810::S0913c810(const S0913c810 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_8 = o.m_8;
    m_12 = o.m_12;
    m_28 = o.m_28;
}
