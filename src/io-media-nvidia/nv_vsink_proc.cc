/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvVsMsg {
    union {
        int arg;
        float farg;
    };
    int type;
    int x8;
    int x12;
};

struct NvVsSinkIf;
struct NvVsClient {
    virtual void v0() = 0;
    virtual int release() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual int attach(NvVsSinkIf *sink) = 0;
    virtual int detach(NvVsSinkIf *sink) = 0;
};

struct NvVsItem {
    virtual void addref() = 0;
    virtual int release() = 0;
};

struct NvVsQueue;

struct NvVsSinkIf {
    virtual void s0() = 0;
};

struct NvVsPrimary {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual int kick() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual int do_open(int a) = 0;
    virtual int do_close() = 0;
    virtual int do_flush() = 0;
    virtual void v29() = 0;
    virtual int do_rate(float f) = 0;
    char pad[60];
};

struct NvVsink : NvVsPrimary, NvVsSinkIf {
    char pad2[100];
    int active;
    int flushed;
    NvVsClient *client;
    float rate;
    int process(NvVsMsg *m) __asm__("FUN_080e1920");
};

int nv_vs_queue_get(NvVsQueue *q, NvVsItem **item, int timeout) __asm__("FUN_080e2540");
void nv_vs_queue_reset(NvVsQueue *q) __asm__("FUN_080e2620");

int NvVsink::process(NvVsMsg *m)
{
    NvVsink *s = this;
    int r;
    switch (m->type) {
    case 0: {
        r = s->do_open(m->arg);
        if (__builtin_expect(r < 0, 1))
            return r;
        s->client = (NvVsClient *)m->arg;
        s->client->attach(this);
        s->active = 1;
        return 0;
    }
    case 1:
        if (!s->active)
            return 0;
        s->active = 0;
        s->client->detach(this);
        return s->do_close();
    case 2: {
        if (!s->active)
            return 0;
        NvVsItem *it;
        while ((r = nv_vs_queue_get((NvVsQueue *)((char *)s + 120), &it, 0)))
            it->release();
        nv_vs_queue_reset((NvVsQueue *)((char *)s + 120));
        s->flushed = r;
        return s->do_flush();
    }
    case 3:
        if (!s->active)
            return 0;
        s->flushed = 1;
        return 0;
    case 4:
        if (!s->active)
            return 0;
        return s->do_rate(m->farg);
    }
    return 0x8000000c;
}

int nv_vs_ret0_1ac0(NvVsink *s) __asm__("FUN_080e1ac0");
int nv_vs_ret0_1ac0(NvVsink *s)
{
    return 0;
}

int nv_vs_ret0_1ae0(NvVsink *s) __asm__("FUN_080e1ae0");
int nv_vs_ret0_1ae0(NvVsink *s)
{
    return 0;
}

int nv_vs_ret0_1b00(NvVsink *s) __asm__("FUN_080e1b00");
int nv_vs_ret0_1b00(NvVsink *s)
{
    return 0;
}

int nv_vs_ret0_1b20(NvVsink *s) __asm__("FUN_080e1b20");
int nv_vs_ret0_1b20(NvVsink *s)
{
    return 0;
}

int nv_vs_ret0_1b40(NvVsink *s) __asm__("FUN_080e1b40");
int nv_vs_ret0_1b40(NvVsink *s)
{
    return 0;
}

int nv_vs_ret0_1b60(NvVsink *s) __asm__("FUN_080e1b60");
int nv_vs_ret0_1b60(NvVsink *s)
{
    return 0;
}

int nv_vs_kick(NvVsink *s) __asm__("FUN_080e1b80");
int nv_vs_kick(NvVsink *s)
{
    return s->kick();
}

NvVsClient *nv_vs_client(NvVsink *s) __asm__("FUN_080e1ba0");
NvVsClient *nv_vs_client(NvVsink *s)
{
    return s->client;
}

float nv_vs_rate(NvVsink *s) __asm__("FUN_080e1bc0");
float nv_vs_rate(NvVsink *s)
{
    return s->rate;
}

int nv_vs_e27a0(char *p) __asm__("FUN_080e27a0");
int nv_vs_e0e00(char *p) __asm__("FUN_080e0e00");
int nv_vs_e0f80(char *p) __asm__("FUN_080e0f80");
int nv_vs_set_rate(char *p, float f) __asm__("FUN_080e16a0");
void nv_vs_nop(char *p) __asm__("FUN_080e16e0");
void nv_vs_call23(char *p) __asm__("FUN_080e1700");

int t_080e1be0(char *p) __asm__("FUN_080e1be0");
int t_080e1be0(char *p)
{
    return nv_vs_e27a0(p + 120);
}

void nv_vs_nop2(char *p) __asm__("FUN_080e1c00");
void nv_vs_nop2(char *p)
{
}

int t_080e1c20(char *p) __asm__("FUN_080e1c20");
int t_080e1c20(char *p)
{
    return nv_vs_e0e00(p - 68);
}

int t_080e1c40(char *p) __asm__("FUN_080e1c40");
int t_080e1c40(char *p)
{
    return nv_vs_e0e00(p - 64);
}

int t_080e1c60(char *p) __asm__("FUN_080e1c60");
int t_080e1c60(char *p)
{
    return nv_vs_e0f80(p - 68);
}

int t_080e1c80(char *p) __asm__("FUN_080e1c80");
int t_080e1c80(char *p)
{
    return nv_vs_e0f80(p - 64);
}

int t_080e1ca0(char *p, float f) __asm__("FUN_080e1ca0");
int t_080e1ca0(char *p, float f)
{
    return nv_vs_set_rate(p - 64, f);
}

void t_080e1cc0(char *p) __asm__("FUN_080e1cc0");
void t_080e1cc0(char *p)
{
    nv_vs_nop(p - 68);
}

void t_080e1ce0(char *p) __asm__("FUN_080e1ce0");
void t_080e1ce0(char *p)
{
    nv_vs_call23(p - 68);
}
