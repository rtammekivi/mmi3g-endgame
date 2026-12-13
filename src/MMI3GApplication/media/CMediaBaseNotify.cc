/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct Base {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(int a);
    void unreg(int id) __asm__("FUN_0918f940");
    char pad4[0xf4 - 4];
    int m_f4;
};
struct C {
    void f() __asm__("FUN_08775aec");
    char pad0[20];
    Base m_14;
};
void C::f() {
    Base *b = &m_14;
    int v = b->m_f4;
    b->unreg(0xc0000002);
    b->v9(v);
}
