/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char vt9a31390[] __asm__("d_09a31390");
struct Str { char *p; };
int fmt080786c8(Str *, const char *, int) __asm__("FUN_080786c8");
void put084085bc(int, Str *) __asm__("FUN_084085bc");
void fin08077774(Str *) __asm__("FUN_08077774");

extern const char lit_0840868c[] __asm__("s_09506edc");
void g_0841914c(int, int *) __asm__("FUN_0841914c");
void f0840868c(int self, int *a) __asm__("FUN_0840868c");
void f0840868c(int self, int *a)
{
    Str s;
    s.p = vt9a31390;
    fmt080786c8(&s, lit_0840868c, *a + 17);
    put084085bc(self, &s);
    g_0841914c(self, a);
    fin08077774(&s);
}

extern const char lit_0840875c[] __asm__("s_09506f0c");
void g_08418cac(int, int *) __asm__("FUN_08418cac");
void f0840875c(int self, int *a) __asm__("FUN_0840875c");
void f0840875c(int self, int *a)
{
    Str s;
    s.p = vt9a31390;
    fmt080786c8(&s, lit_0840875c, *a + 17);
    put084085bc(self, &s);
    g_08418cac(self, a);
    fin08077774(&s);
}

extern const char lit_08408848[] __asm__("s_09506f4c");
void g_08418aa4(int, int *) __asm__("FUN_08418aa4");
void f08408848(int self, int *a) __asm__("FUN_08408848");
void f08408848(int self, int *a)
{
    Str s;
    s.p = vt9a31390;
    fmt080786c8(&s, lit_08408848, *a + 17);
    put084085bc(self, &s);
    g_08418aa4(self, a);
    fin08077774(&s);
}

extern const char lit_084088b0[] __asm__("s_09506f60");
void g_08418a00(int, int *) __asm__("FUN_08418a00");
void f084088b0(int self, int *a) __asm__("FUN_084088b0");
void f084088b0(int self, int *a)
{
    Str s;
    s.p = vt9a31390;
    fmt080786c8(&s, lit_084088b0, *a + 17);
    put084085bc(self, &s);
    g_08418a00(self, a);
    fin08077774(&s);
}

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
