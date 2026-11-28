/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
/* asmtree-syms: __movstr_i4_odd=0x0804527c */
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

int gj_valid_d(gj_Cfg *p, int v) __asm__("FUN_08206060");
int gj_valid_e(gj_Cfg *p, int v) __asm__("FUN_08206080");
void gj_sub_set(gj_Sub *s, int v) __asm__("FUN_08260ec0");

int gj_cfg_set_fmt(gj_Cfg *p, const gj_Fmt *f) __asm__("FUN_08205b60");
int gj_cfg_set_fmt(gj_Cfg *p, const gj_Fmt *f)
{
    if (__builtin_expect(!gj_valid_d(p, f->d), 0))
        return 0x80000039;
    if (__builtin_expect(!gj_valid_e(p, f->e), 0))
        return 0x8000003a;
    p->fmt = *f;
    return 0;
}
