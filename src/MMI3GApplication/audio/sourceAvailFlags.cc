/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
char *x084ec290(int a) __asm__("FUN_084ec290");
char *x084ec434(int a) __asm__("FUN_084ec434");
int y0809e6ec(char *a) __asm__("FUN_0809e6ec");
struct Sub5fc {
    char pad[52];
    int m_52;
};
struct Ctx {
    char pad[0xf8];
    int m_f8;
    char pad2[0x5fc - 0xfc];
    Sub5fc m_5fc;
};
struct F08364c38 {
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
    virtual void set(int flags);
    char pad[0x27c - 4];
    Ctx *m_27c;
    void run() __asm__("FUN_08364c38");
};
void F08364c38::run()
{
    int flags = 0;
    if (y0809e6ec(x084ec290(m_27c->m_5fc.m_52) + 0x1a8))
        flags = 1;
    if (*(int *)(0xf8 + (char *)m_27c)) {
        if (y0809e6ec(x084ec434(m_27c->m_5fc.m_52) + 0x1a8))
            flags |= 2;
    }
    set(flags);
}

void x08446a6c(char *self, unsigned id) __asm__("FUN_08446a6c");
void f08364adc(char *self) __asm__("FUN_08364adc");
void f08364c38(char *self) __asm__("FUN_08364c38");
void f08364828(char *self) __asm__("FUN_08364828");
void f0835e578(char *a) __asm__("FUN_0835e578");
void f0835e5b4(char *a) __asm__("FUN_0835e5b4");
void f0835e63c(char *a) __asm__("FUN_0835e63c");
void f0835e6d4(char *a) __asm__("FUN_0835e6d4");
void f0835e710(char *a) __asm__("FUN_0835e710");
void f08360338(char *a) __asm__("FUN_08360338");
void f083603a4(char *a) __asm__("FUN_083603a4");
void f0836045c(char *a) __asm__("FUN_0836045c");
void f083604dc(char *a) __asm__("FUN_083604dc");
void f083606c4(char *a) __asm__("FUN_083606c4");
void f08364cc4(char *self) __asm__("FUN_08364cc4");

struct A08364cc4 {
    char m_pad[0xbc];
    int m_bc;
    int m_c0;
    int m_c4;
    char m_pad2[0xf8 - 0xc8];
    int m_f8;
};
struct O08364cc4 {
    char m_pad[68];
    A08364cc4 m_44;
    char m_pad2[0x140 - 68 - sizeof(A08364cc4)];
    int m_140;
};

static inline A08364cc4 *A(char *self) { return &(*(O08364cc4 **)(self + 0x27c))->m_44; }

void f08364cc4(char *self)
{
    x08446a6c(self, 0xc000000a);
    f08364adc(self);
    f08364c38(self);
    f0835e578(*(char **)(self + 0x27c) + 0x6a8);
    f0835e5b4(*(char **)(self + 0x27c) + 0x6a8);
    if (A(self)->m_bc)
        f0835e63c(*(char **)(self + 0x27c) + 0x6a8);
    if (A(self)->m_c0)
        f08360338(*(char **)(self + 0x27c) + 0x6bc);
    if (A(self)->m_c4)
        f0835e6d4(*(char **)(self + 0x27c) + 0x6a8);
    f08364828(self);
    f083603a4(*(char **)(self + 0x27c) + 0x6bc);
    f0836045c(*(char **)(self + 0x27c) + 0x6bc);
    if (A(self)->m_f8) {
        f0835e710(*(char **)(self + 0x27c) + 0x6a8);
        f083604dc(*(char **)(self + 0x27c) + 0x6bc);
    }
    register O08364cc4 *o __asm__("r2") = *(O08364cc4 **)(self + 0x27c);
    if (o->m_140)
        f083606c4((char *)o + 0x6bc);
}
