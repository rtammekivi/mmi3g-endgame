/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CBase4A90C2Ev=0x0918de14 _ZN9CSub24A90C2Ev=0x084666e0 _ZN8CMem32A9C1Ev=0x08783874 _ZN8CMemA4A9C1Eii=0x087b44bc _ZN8CMemE8A9C1Ei=0x087b2bf0 _ZN7C087b4aC1EPvS0_S0_S0_=0x087b4a90 _ZTV7C087b4a=0x0960c44c */
#pragma interface
struct CBase4A90 { CBase4A90(); virtual ~CBase4A90(); virtual void v2(); virtual void v3(); int pad[3]; };
struct CSub24A90 { CSub24A90(); virtual ~CSub24A90(); int pad[3]; };
struct CMem32A9 { CMem32A9(); char pad[0x94 - 32]; };
struct CMemA4A9 { CMemA4A9(int a, int b); char pad[0xdc - 0xa4]; };
struct CMemE8A9 { CMemE8A9(int n); };

struct C087b4a : CBase4A90, CSub24A90 {
    C087b4a(void *a, void *b, void *c, void *d);
    int getX() __asm__("FUN_087b2b0a");
    CMem32A9 m_32; int m_94; void *m_98; int m_9c; int m_a0; CMemA4A9 m_a4; void *m_dc; void *m_e0; void *m_e4; CMemE8A9 m_e8;
};
C087b4a::C087b4a(void *a, void *b, void *c, void *d)
    : CBase4A90(), CSub24A90(), m_32(), m_94(0), m_98(a), m_9c(0), m_a0(0), m_a4(getX(), 0), m_dc(b), m_e0(c), m_e4(d), m_e8(16)
{}
