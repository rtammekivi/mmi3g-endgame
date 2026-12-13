/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct T { void call(const long long &id, int a, const int &b, const int &c) __asm__("FUN_0845c28c"); };
struct C {
    void f(unsigned x) __asm__("FUN_08775b2c");
    char pad0[0x330];
    T *m_330;
};
void C::f(unsigned x) {
    m_330->call(x, 0, 1, 0);
}
