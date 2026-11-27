/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvVsMsg {
    int arg;
    int type;
    int x8;
    int x12;
};

struct NvVsink {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void kick() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
};

void nv_vs_msg_init(NvVsMsg *m, int type) __asm__("FUN_080e1780");
int nv_vs_post(NvVsink *s, NvVsMsg *m) __asm__("FUN_080e17e0");

int nv_vs_post_arg(NvVsink *s, int a) __asm__("FUN_080e1140");
int nv_vs_post_arg(NvVsink *s, int a)
{
    NvVsMsg m;
    nv_vs_msg_init(&m, 0);
    m.arg = a;
    return nv_vs_post(s, &m);
}

int nv_vs_post1(NvVsink *s) __asm__("FUN_080e1180");
int nv_vs_post1(NvVsink *s)
{
    NvVsMsg m;
    nv_vs_msg_init(&m, 1);
    return nv_vs_post(s, &m);
}

int nv_vs_post2(NvVsink *s) __asm__("FUN_080e11c0");
int nv_vs_post2(NvVsink *s)
{
    NvVsMsg m;
    nv_vs_msg_init(&m, 2);
    return nv_vs_post(s, &m);
}

int nv_vs_post3(NvVsink *s) __asm__("FUN_080e1200");
int nv_vs_post3(NvVsink *s)
{
    NvVsMsg m;
    nv_vs_msg_init(&m, 3);
    return nv_vs_post(s, &m);
}

int nv_vs_call5(NvVsink *s) __asm__("FUN_080e1240");
int nv_vs_call5(NvVsink *s)
{
    s->v5();
    return 0;
}

int nv_vs_call6(NvVsink *s) __asm__("FUN_080e1260");
int nv_vs_call6(NvVsink *s)
{
    s->v6();
    return 0;
}
