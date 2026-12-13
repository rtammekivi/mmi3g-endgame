/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct R { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(int b, const int &a); };
struct Sub { R *m_r; R *r() { return m_r; } };
struct D {
    void g(const unsigned &a, int b) __asm__("FUN_08793b60");
    char pad[64];
    Sub m_40;
};
void D::g(const unsigned &a, int b) {
    m_40.m_r->v12(b, a);
}
