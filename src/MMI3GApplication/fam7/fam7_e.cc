/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char vt9a31390[] __asm__("d_09a31390");
struct Str { char *p; };
int fmt080786c8(Str *, const char *, int) __asm__("FUN_080786c8");
void put084085bc(int, Str *) __asm__("FUN_084085bc");
void fin08077774(Str *) __asm__("FUN_08077774");

#define S1(addr, callee, lit, expr) \
    extern const char lit_##addr[] __asm__(lit); \
    void g_##callee(int, int *) __asm__("FUN_" #callee); \
    void f##addr(int self, int *a) __asm__("FUN_" #addr); \
    void f##addr(int self, int *a) \
    { \
        Str s; \
        s.p = vt9a31390; \
        fmt080786c8(&s, lit_##addr, expr); \
        put084085bc(self, &s); \
        g_##callee(self, a); \
        fin08077774(&s); \
    }

S1(0840868c, 0841914c, "s_09506edc", *a + 17)
S1(0840875c, 08418cac, "s_09506f0c", *a + 17)
S1(08408848, 08418aa4, "s_09506f4c", *a + 17)
S1(084088b0, 08418a00, "s_09506f60", *a + 17)

extern const char lit_084086f4[] __asm__("s_09506ef4");
void g_08418d50(int, unsigned short *) __asm__("FUN_08418d50");
void f084086f4(int self, unsigned short *a) __asm__("FUN_084086f4");
void f084086f4(int self, unsigned short *a)
{
    Str s;
    s.p = vt9a31390;
    fmt080786c8(&s, lit_084086f4, *a);
    put084085bc(self, &s);
    g_08418d50(self, a);
    fin08077774(&s);
}

extern const char lit_0840861c[] __asm__("s_09506ec0");
void g_084189a0(int, int, int *) __asm__("FUN_084189a0");
void f0840861c(int self, int a, int *c) __asm__("FUN_0840861c");
void f0840861c(int self, int a, int *c)
{
    Str s;
    s.p = vt9a31390;
    fmt080786c8(&s, lit_0840861c, *c + 17);
    put084085bc(self, &s);
    g_084189a0(self, a, c);
    fin08077774(&s);
}
