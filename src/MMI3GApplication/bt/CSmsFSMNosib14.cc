/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
void reg(void *o, int id, int v) __asm__("FUN_08718b30");
void init(void *o) __asm__("FUN_087189b4");
extern char vt96fb924[] __asm__("d_096fb924");
extern char vt96fb9c4[] __asm__("d_096fb9c4");

extern char vt970b120[] __asm__("d_0970b120");
void base91cc768(void *p) __asm__("FUN_091cc768");

struct T0897c5d8 {
    void *m_vptr;
    char m_pad[12];
    void *m_vptr2;
    void f() __asm__("FUN_0897c5d8");
};

void T0897c5d8::f()
{
    m_vptr = vt970b120;
    m_vptr2 = vt970b120 + 76;
    base91cc768(this);
}

struct T08986f54 {
    void *m_vptr;
    char m_pad[12];
    void *m_vptr2;
    void f() __asm__("FUN_08986f54");
};

void T08986f54::f()
{
    m_vptr = vt96fb924;
    m_vptr2 = vt96fb9c4;
    reg(this, 0x80000001, 0);
    reg(this, 0x80000000, 0);
    reg(this, 0x80000003, 0);
    reg(this, 0x80000005, 0);
    init(this);
}
