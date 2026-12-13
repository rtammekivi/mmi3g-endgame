/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct Sub { char pad[20]; long long m_id; };
struct C {
    void f() __asm__("FUN_0879a6d0");
    void g() __asm__("FUN_087be5d0");
    char pad0[0x37c];
    Sub m_37c;
};
void C::f() {
    Sub *s = &m_37c;
    if (s->m_id != 0)
        g();
}
