/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c _ZN9S08604578C1EPKv=0x08078b38 _ZN9S08604578D1Ev=0x08077774 _ZN9S0860c380C1EPKc=0x08609af8 _ZN9S0860c380D1Ev=0x08609ae0 */

extern char d_09cdbeb4[] __asm__("d_09cdbeb4");
extern const char d_09cdbe5c[] __asm__("d_09cdbe5c");
extern const char d_09cdbe4c[] __asm__("d_09cdbe4c");
extern const char d_09cdbe3c[] __asm__("d_09cdbe3c");
extern const char d_09cdbe2c[] __asm__("d_09cdbe2c");
extern const char d_09510970[] __asm__("d_09510970");
extern const char d_09510988[] __asm__("d_09510988");
struct Log {
    void *l;
    Log(void *ctx);
    ~Log();
    void printf(const char *fmt, ...) __asm__("FUN_08079ddc");
    void print(const char *fmt, ...) __asm__("FUN_08079c54");
};
void getv084277a0(const char *a, const char *b, int *out) __asm__("FUN_0807c07c");
char *open084277a0(const char *) __asm__("FUN_0847dc20");
void set084277a0(char *, const char &, const char &, bool) __asm__("FUN_0847ddfc");
void close084277a0(char *) __asm__("FUN_0847dc64");
void *f084277a0(void *ret) __asm__("FUN_084277a0");
void *f084277a0(void *ret)
{
    Log log(d_09cdbeb4);
    int a = -1;
    int b = -1;
    int c = -1;
    getv084277a0(d_09cdbe5c, d_09cdbe4c, &a);
    getv084277a0(d_09cdbe5c, d_09cdbe3c, &b);
    getv084277a0(d_09cdbe5c, d_09cdbe2c, &c);
    char *h = open084277a0(d_09510970);
    if (h) {
        log.printf(d_09510988, a, b, c);
        set084277a0(h, (char)a, (char)b, c > 0);
        close084277a0(h);
    }
    return ret;
}

extern char d_09ce2ec0[] __asm__("d_09ce2ec0");
extern const char d_095a1d68[] __asm__("d_095a1d68");
extern const char d_095a1d94[] __asm__("d_095a1d94");
extern const char d_095a1da4[] __asm__("d_095a1da4");
extern const char d_095a1df4[] __asm__("d_095a1df4");
extern const char d_095a1e38[] __asm__("d_095a1e38");
struct S08604578 {
    char *m_p;
    S08604578(const void *src);
    ~S08604578();
};
int parse08604578(char *s, const char *fmt, void **out) __asm__("FUN_0804c63c");
int apply08604578(char *self, void *h, int n) __asm__("FUN_089eb9f4");
int close08604578(void *h) __asm__("FUN_0804ad68");
int f08604578(char *self) __asm__("FUN_08604578");
int f08604578(char *self)
{
    Log log(d_09ce2ec0);
    void *h = 0;
    S08604578 name(self + 144);
    log.printf(d_095a1d68);
    int r = parse08604578(name.m_p + 17, d_095a1d94, &h);
    if (((h == 0) | (r != 0)) != 0) {
        log.printf(d_095a1da4);
    } else {
        if (!apply08604578(self, h, 0))
            log.print(d_095a1df4);
        if (close08604578(h))
            log.print(d_095a1e38);
    }
    return 1;
}

extern char d_09ce3138[] __asm__("d_09ce3138");
extern const char d_095a5db8[] __asm__("d_095a5db8");
extern const char d_095a5dc4[] __asm__("d_095a5dc4");
extern const char d_095a5dd8[] __asm__("d_095a5dd8");
struct S0860c380 {
    S0860c380(const char *s);
    ~S0860c380();
    bool empty() const __asm__("FUN_08609c70");
    char m[12];
};
class V0860c380 {
public:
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
    virtual void reset(int a, int b);
};
struct G0860c380 {
    S0860c380 name(int n) __asm__("FUN_086893d4");
    void update(int v, int b, bool over) __asm__("FUN_086880a0");
    void apply() __asm__("FUN_08688e38");
    void commit() __asm__("FUN_08686fc4");
    void notify() __asm__("FUN_08687904");
};
G0860c380 *get0860c380() __asm__("FUN_08681224");
V0860c380 *view0860c380(G0860c380 *g) __asm__("FUN_08677100");
void fill0860c380(char *self, S0860c380 &s) __asm__("FUN_0860c298");
unsigned pos0860c380(char *p) __asm__("FUN_086a5ab0");
int len0860c380(char *p) __asm__("FUN_086a5ac4");
void f0860c380(char *self, int on) __asm__("FUN_0860c380");
void f0860c380(char *self, int on)
{
    Log log(d_09ce3138);
    G0860c380 *g = get0860c380();
    if (on) {
        {
            S0860c380 s(d_095a5db8);
            fill0860c380(self, s);
        }
        log.printf(d_095a5dc4);
        view0860c380(g)->reset(0, 0);
    } else {
        log.printf(d_095a5dd8);
        view0860c380(get0860c380())->reset(0, 0);
    }
    int ok = g->name(0).empty() ^ 1;
    if (ok) {
        char *p = self + 0x468;
        unsigned a = pos0860c380(p);
        char *q = self + 0x73c;
        int v = *(int *)(q + 32);
        int b = len0860c380(p);
        g->update(v, b, *(unsigned *)(q + 40) > a);
        g->apply();
        g->commit();
        g->notify();
    }
}
