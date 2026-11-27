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

int gj_valid_d(gj_Cfg *p, int v) __asm__("FUN_08206060");
int gj_valid_e(gj_Cfg *p, int v) __asm__("FUN_08206080");
void gj_sub_set(gj_Sub *s, int v) __asm__("FUN_08260ec0");

int gj_cfg_reset(gj_Cfg *p) __asm__("FUN_08205aa0");
int gj_cfg_reset(gj_Cfg *p)
{
    p->state = 0;
    return 0;
}

gj_Fmt *gj_cfg_fmt(gj_Cfg *p) __asm__("FUN_08205ac0");
gj_Fmt *gj_cfg_fmt(gj_Cfg *p)
{
    return &p->fmt;
}

gj_Sub *gj_cfg_sub(gj_Cfg *p) __asm__("FUN_08205ae0");
gj_Sub *gj_cfg_sub(gj_Cfg *p)
{
    return &p->sub;
}

gj_Sub *gj_cfg_sub_c(gj_Cfg *p) __asm__("FUN_08205b00");
gj_Sub *gj_cfg_sub_c(gj_Cfg *p)
{
    return &p->sub;
}

void *gj_cfg_sub2(gj_Cfg *p) __asm__("FUN_08205b20");
void *gj_cfg_sub2(gj_Cfg *p)
{
    return (char *)p + 0x104;
}

void *gj_cfg_sub2_c(gj_Cfg *p) __asm__("FUN_08205b40");
void *gj_cfg_sub2_c(gj_Cfg *p)
{
    return (char *)p + 0x104;
}
