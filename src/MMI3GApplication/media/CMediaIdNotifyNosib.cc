/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
struct P { char pad[0xc0]; long long m_c0; char pad2[0x138 - 0xc8]; int m_138;
    void g() __asm__("FUN_08462428"); };
struct C { char pad[52]; P *m_34;
    void f2() __asm__("FUN_087ae6d4");
};
void C::f2() {
    P *p = m_34;
    const long long &r = p->m_c0;
    if (p->m_138 == 2 && r != 0) p->g();
}
