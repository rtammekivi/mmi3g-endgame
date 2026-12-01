/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gj_Rect {
    char pad[16];
    short f;
    int g;
    short h;
    int i;
};

struct gj_Fmt {
    int x0;
    short a;
    short b;
    char pad[24];
    short c;
    char pad2[2];
    int d;
    int e;
    char pad3[20];
    gj_Rect q;
    char pad6[36];
};

struct gj_Sub {
    char pad[0x138];
};

struct gj_Cfg {
    void *vt;
    int x4;
    gj_Fmt fmt;
    gj_Sub sub;
    int state;
    int obj;
    int x1cc;
    int x1d0;
};

struct gj_If {
    virtual void f0();
    virtual void f1();
    virtual gj_If *get();
};

struct gj_If2 {
    virtual void f0();
    virtual void f1();
    virtual void set(int v);
};

struct gj_Ctl {
    virtual void f0();
    virtual void f1();
    virtual gj_Ctl *get();
    virtual gj_Ctl *ctl();
    virtual void set(int v);
    virtual void f5();
    virtual char *notifier();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual int mode(int v);
};

void gj_ctx_notify(char *p, int n, int flag) __asm__("FUN_082043a0");
int gj_valid_d(gj_Cfg *p, int v) __asm__("FUN_08206060");
int gj_valid_e(gj_Cfg *p, int v) __asm__("FUN_08206080");
void gj_sub_set(gj_Sub *s, int v) __asm__("FUN_08260ec0");

int gj_cfg_set_a(gj_Cfg *p, short v) __asm__("FUN_08205bc0");
int gj_cfg_set_a(gj_Cfg *p, short v)
{
    p->fmt.a = v;
    return 0;
}

int gj_cfg_set_fg(gj_Cfg *p, short v, int w) __asm__("FUN_08205be0");
int gj_cfg_set_fg(gj_Cfg *p, short v, int w)
{
    short *s = &p->fmt.q.f;
    gj_Rect *q = &p->fmt.q;
    q->g = w;
    *s = v;
    return 0;
}

int gj_cfg_set_hi(gj_Cfg *p, short v, int w) __asm__("FUN_08205c00");
int gj_cfg_set_hi(gj_Cfg *p, short v, int w)
{
    short *s = &p->fmt.q.h;
    gj_Rect *q = &p->fmt.q;
    q->i = w;
    *s = v;
    return 0;
}

int gj_cfg_set_d(gj_Cfg *p, int v) __asm__("FUN_08205c20");
int gj_cfg_set_d(gj_Cfg *p, int v)
{
    if (!gj_valid_d(p, v))
        return 0x80000039;
    p->fmt.d = v;
    return 0;
}

int gj_cfg_set_c(gj_Cfg *p, short v) __asm__("FUN_08205c60");
int gj_cfg_set_c(gj_Cfg *p, short v)
{
    p->fmt.c = v;
    return 0;
}

int gj_cfg_set_b(gj_Cfg *p, short v) __asm__("FUN_08205c80");
int gj_cfg_set_b(gj_Cfg *p, short v)
{
    p->fmt.b = v;
    return 0;
}

int gj_cfg_set_e(gj_Cfg *p, int v) __asm__("FUN_08205ca0");
int gj_cfg_set_e(gj_Cfg *p, int v)
{
    if (__builtin_expect(!gj_valid_e(p, v), 0))
        return 0x8000003a;
    p->fmt.e = v;
    gj_sub_set(&p->sub, v);
    return 0;
}

int gj_cfg_x8(gj_Cfg *p) __asm__("FUN_08205ce0");
int gj_cfg_x8(gj_Cfg *p)
{
    return p->fmt.x0;
}

void gj_cfg_set_x8(gj_Cfg *p, int v) __asm__("FUN_08205d00");
void gj_cfg_set_x8(gj_Cfg *p, int v)
{
    p->fmt.x0 = v;
}

int gj_cfg_obj(gj_Cfg *p) __asm__("FUN_08205d20");
int gj_cfg_obj(gj_Cfg *p)
{
    return p->obj;
}

void gj_cfg_set_obj(gj_Cfg *p, int v) __asm__("FUN_08205d40");
void gj_cfg_set_obj(gj_Cfg *p, int v)
{
    if (p->obj == v)
        return;
    p->obj = v;
    ((gj_If2 *)((gj_If *)p)->get()->get())->set(v);
}

int gj_cfg_x1cc(gj_Cfg *p) __asm__("FUN_08205d80");
int gj_cfg_x1cc(gj_Cfg *p)
{
    return p->x1cc;
}

void gj_cfg_set_x1cc(gj_Cfg *p, int v) __asm__("FUN_08205da0");
void gj_cfg_set_x1cc(gj_Cfg *p, int v)
{
    p->x1cc = v;
}

int gj_cfg_x1d0(gj_Cfg *p) __asm__("FUN_08205dc0");
int gj_cfg_x1d0(gj_Cfg *p)
{
    return p->x1d0;
}

void gj_cfg_set_x1d0(gj_Cfg *p, int v) __asm__("FUN_08205de0");
void gj_cfg_set_x1d0(gj_Cfg *p, int v)
{
    p->x1d0 = v;
}

int gj_cfg_state(gj_Cfg *p) __asm__("FUN_08205e00");
int gj_cfg_state(gj_Cfg *p)
{
    return p->state;
}

void gj_cfg_set_state(gj_Cfg *p, int s) __asm__("FUN_08205e20");
void gj_cfg_set_state(gj_Cfg *p, int s)
{
    gj_Ctl *c = (gj_Ctl *)p;
    c->get()->ctl()->mode(s);
    if (p->state == s)
        return;
    c->get()->get()->set(s);
    if (s == 1)
        gj_ctx_notify(c->get()->notifier(), 0, 0);
    else if (p->state == 1)
        gj_ctx_notify(c->get()->notifier(), 1, 0);
    p->state = s;
}
