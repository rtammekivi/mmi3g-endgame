/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct P8 {
    int a, b;
};

struct T087b9834 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28(const P8 &p);
    void f(const P8 &a, const P8 &b) __asm__("FUN_087b9834");
    char m_4[0x460];
    int m_464;
};

void g08465bd4(int o, const P8 &p) __asm__("FUN_08465bd4");

void T087b9834::f(const P8 &a, const P8 &b)
{
    g08465bd4(m_464, P8(a));
    v28(P8(b));
}
