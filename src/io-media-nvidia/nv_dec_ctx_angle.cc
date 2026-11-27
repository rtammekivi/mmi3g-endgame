/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gj_Sink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void set(int a, int b, int c);
};

struct gj_If {
    virtual void f0();
    virtual void f1();
    virtual gj_If *f2();
};

struct gj_Cur {
    char pad[32];
    int a;
    int b;
    int c;
};

int gj_pgc_a(void *q) __asm__("FUN_0826aa40");
int gj_pgc_b(void *q) __asm__("FUN_0826ab40");
int gj_pgc_c(void *q) __asm__("FUN_0826ab80");

void gj_ctx_notify(char *p, int n, int flag) __asm__("FUN_082043a0");
void gj_ctx_notify(char *p, int n, int flag)
{
    int a = 0;
    int b = 0;
    int c = 0;
    if (n) {
        void *q = p + 0x606c;
        a = gj_pgc_a(q);
        b = gj_pgc_b(q);
        c = gj_pgc_c(q);
    }
    if (flag)
        a |= *(int *)(p + 0x81d8);
    gj_Cur *s = (gj_Cur *)(p + 0x152fc);
    if (s->a == a && s->b == b && s->c == c)
        return;
    gj_Cur *t = (gj_Cur *)(p + 0x152fc);
    t->a = a;
    t->b = b;
    t->c = c;
    ((gj_Sink *)((gj_If *)p)->f2()->f2())->set(a, b, c);
}

int gj_ctx_15748(char *p) __asm__("FUN_08204480");
int gj_ctx_15748(char *p)
{
    return *(int *)(p + 0x15748);
}
