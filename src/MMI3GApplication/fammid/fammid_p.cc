/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C0831b4d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int ready();
};
void a0831b4d0(C0831b4d0 *c) __asm__("FUN_08324b08");
int b0831b4d0(C0831b4d0 *c) __asm__("FUN_08324dde");
void c0831b4d0(C0831b4d0 *c, int v) __asm__("FUN_08324dcc");
void f0831b4d0(char *s) __asm__("FUN_0831b4d0");
void f0831b4d0(char *s)
{
    if (!(*(C0831b4d0 **)(s + 44))->ready())
        return;
    a0831b4d0(*(C0831b4d0 **)(s + 44));
    int r = b0831b4d0(*(C0831b4d0 **)(s + 44));
    if (r == 1) {
        c0831b4d0(*(C0831b4d0 **)(s + 44), 3);
        *(int *)(s + 48) = r;
    }
    *(int *)(s + 168) = 1;
    __asm__ volatile ("" : : "r"(s));
}

struct C0831c47c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int ready();
};
void a0831c47c(C0831c47c *c) __asm__("FUN_08324b08");
int b0831c47c(C0831c47c *c) __asm__("FUN_08324dde");
void c0831c47c(C0831c47c *c, int v) __asm__("FUN_08324dcc");
void f0831c47c(char *s) __asm__("FUN_0831c47c");
void f0831c47c(char *s)
{
    if (!(*(C0831c47c **)(s + 44))->ready())
        return;
    a0831c47c(*(C0831c47c **)(s + 44));
    int r = b0831c47c(*(C0831c47c **)(s + 44));
    if (r == 1) {
        c0831c47c(*(C0831c47c **)(s + 44), 3);
        *(int *)(s + 48) = r;
    }
    *(int *)(s + 140) = 1;
    __asm__ volatile ("" : : "r"(s));
}

struct C0831da1c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int ready();
};
void a0831da1c(C0831da1c *c) __asm__("FUN_08324b08");
int b0831da1c(C0831da1c *c) __asm__("FUN_08324dde");
void c0831da1c(C0831da1c *c, int v) __asm__("FUN_08324dcc");
void f0831da1c(char *s) __asm__("FUN_0831da1c");
void f0831da1c(char *s)
{
    if (!(*(C0831da1c **)(s + 44))->ready())
        return;
    a0831da1c(*(C0831da1c **)(s + 44));
    int r = b0831da1c(*(C0831da1c **)(s + 44));
    if (r == 1) {
        c0831da1c(*(C0831da1c **)(s + 44), 3);
        *(int *)(s + 48) = r;
    }
    *(int *)(s + 144) = 1;
    __asm__ volatile ("" : : "r"(s));
}
