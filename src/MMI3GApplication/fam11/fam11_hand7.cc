/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char as[] __asm__("s_095a86dc");

struct V16 {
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
};
void f08668f74(char *self) __asm__("FUN_08668f74");
void f08668f74(char *self)
{
    (*(V16 **)(self + 0x1e4))->v16();
}

void s08623368(char *) __asm__("FUN_08632b78");
void f08623368(char *self) __asm__("FUN_08623368");
void f08623368(char *self)
{
    char *q = self + 124;
    s08623368(self + 20);
    if (!*(V16 **)(q + 32))
        hbAssertFailed(262, as);
    (*(V16 **)(q + 32))->v16();
}
