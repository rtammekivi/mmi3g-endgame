/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct gp_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern gp_trace gp_trace_obj __asm__("d_083807ac");
extern char gp_trace_guard __asm__("d_0838079c");

void gp_trace_nop(gp_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void gp_trace_tcf(void) __asm__("FUN_08216b00");

static inline gp_trace *gp_trace_get(void)
{
    if (__builtin_expect(gp_trace_guard == 0, 0)) {
        gp_trace *t = &gp_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        gp_trace_guard = 1;
        atexit(gp_trace_tcf);
    }
    return &gp_trace_obj;
}

extern const char s_gp_menu[] __asm__("s_082bbf58");
extern const char s_gp_jump[] __asm__("s_082bbf80");
extern const char s_gp_final[] __asm__("s_082bbfa4");

struct gp_info {
    bool jump_ok(int a, int b) __asm__("FUN_082012e0");
};

struct gp_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual gp_info *info();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void *disc();
};

struct gp_base {
    virtual void v0();
    virtual void v1();
    virtual gp_dvd *dvd();
};

struct gp_b0 {
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void w23();
    virtual void w24();
    virtual void w25();
    virtual void w26();
    virtual void w27();
    virtual void w28();
    virtual void w29();
    virtual void w30();
    virtual void w31();
    virtual void w32();
    virtual void w33();
    virtual void jump(int title, int n);
    int x4;
};

void *gp_disc_id(void *disc) __asm__("FUN_08205ae0");
int gp_title_of(void *id) __asm__("FUN_082610c0");
char *gp_title_info(gp_info *info) __asm__("FUN_08202c20");
int gp_att_lookup(char *p, int a, int b, unsigned char **flags, int *q) __asm__("FUN_0826e660");

struct gp_ats : gp_b0, gp_base {
    char pad12[132 - 12];
    int att;

    void NextAtt() __asm__("FUN_082168c0");
    void Stop(int a) __asm__("FUN_082106c0");
};

void gp_ats::NextAtt()
{
    int title = gp_title_of(gp_disc_id(dvd()->disc()));
    int q;
    unsigned char *flags;
    if (gp_att_lookup(gp_title_info(dvd()->info()) + 64, title, att, &flags, &q) < 0)
        return;
    if (*flags >> 6 & 1) {
        gp_trace_nop(gp_trace_get(), 3, s_gp_menu);
        Stop(0);
        return;
    }
    att++;
    if (dvd()->info()->jump_ok(title, att)) {
        gp_trace_nop(gp_trace_get(), 3, s_gp_jump, att);
        jump(title, att);
        return;
    }
    gp_trace_nop(gp_trace_get(), 3, s_gp_final);
    Stop(0);
}
