/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN3DscC1Eiix=0x087b5bdc _ZN3SubC1Ev=0x08774414 _ZN4Sub2C1Ev=0x087b5a80 _ZN9S087b5c9cC1Ei=0x087b5c9c */

struct Dsc {
    Dsc(int owner, int flags, long long s);
    char m_pad[32];
};

struct Sub {
    Sub();
    char m_pad[40];
};

struct Sub2 {
    Sub2();
    char m_pad[12];
};

extern const long long g0 __asm__("s_0960d748");
extern const long long g1 __asm__("s_0960d750");
extern const long long g2 __asm__("s_0960d758");
extern const long long g3 __asm__("s_0960d760");
extern const char name __asm__("s_0960d768");
extern char vt __asm__("d_0960d6fc");
int self(void *p) __asm__("FUN_087b59ee");
int lookup(const char *s) __asm__("FUN_08454168");

struct S087b5c9c {
    S087b5c9c(int p);
    void *m_vt;
    Dsc m_4;
    Dsc m_24;
    Dsc m_44;
    Dsc m_64;
    int m_84;
    int m_88;
    int m_8c;
    int m_90;
    int m_94;
    int m_98;
    int m_9c;
    int m_a0;
    long long m_a4;
    Sub m_ac;
    Sub2 m_d4;
    char m_pade0[0x114 - 0xe0];
    int m_114;
};

S087b5c9c::S087b5c9c(int p)
    : m_vt(&vt), m_4(self(this), 0x80000000, g0), m_24(self(this), 0x80000003, g1), m_44(self(this), 0x80000001, g2),
      m_64(self(this), 0x80000004, g3), m_84(p), m_88(lookup(&name)), m_8c(0), m_90(0), m_94(0), m_98(0), m_9c(0), m_a0(0), m_a4(0), m_114(0)
{
}
