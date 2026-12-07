/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Reg26A {
    char m_0[4];
    char m_4[1];
};

void *getA26A() __asm__("FUN_0804d424");
unsigned getB26A(void *o, int k) __asm__("FUN_08074ca0");
int putB26A(int k) __asm__("FUN_08074ad4");
Reg26A *getReg26A() __asm__("FUN_08182a38");
void *find26A(void *reg, int idx, int a) __asm__("FUN_0808dd9c");
void *newObj26A(unsigned size) __asm__("FUN_0807e738");
void assertFail26A(int line, const char *s) __asm__("FUN_08084cfc");
void use26A(void *o, int b) __asm__("FUN_08c6ecd0");
void add26A(void *reg, int idx, void *o, int a) __asm__("FUN_08066678");

int key72d8() __asm__("FUN_090046ea");
void init72d8(void *o, int idx, int z, int b) __asm__("FUN_090047d8");
extern const char str72d8[] __asm__("s_0971d3e8");

void *make089c72d8(int a, int b, int c) __asm__("FUN_089c72d8");
void *make089c72d8(int a, int b, int c)
{
    if (c)
        assertFail26A(0x28a, str72d8);
    void *o = getA26A();
    unsigned char idx = getB26A(o, key72d8());
    putB26A(key72d8());
    Reg26A *reg = getReg26A();
    void *r = find26A(reg->m_4, idx, a);
    if (!r) {
        r = newObj26A(0x600);
        if (r)
            init72d8(r, idx, 0, b);
        add26A(reg, idx, r, a);
    } else
        use26A(r, b);
    return r;
}

int key7b4c() __asm__("FUN_089f03f8");
void init7b4c(void *o, int idx, int z, int b) __asm__("FUN_089f04bc");
extern const char str7b4c[] __asm__("s_0971d614");

void *make089c7b4c(int a, int b, int c) __asm__("FUN_089c7b4c");
void *make089c7b4c(int a, int b, int c)
{
    if (c)
        assertFail26A(0x28a, str7b4c);
    void *o = getA26A();
    unsigned char idx = getB26A(o, key7b4c());
    putB26A(key7b4c());
    Reg26A *reg = getReg26A();
    void *r = find26A(reg->m_4, idx, a);
    if (!r) {
        r = newObj26A(0x1ac8);
        if (r)
            init7b4c(r, idx, 0, b);
        add26A(reg, idx, r, a);
    } else
        use26A(r, b);
    return r;
}
