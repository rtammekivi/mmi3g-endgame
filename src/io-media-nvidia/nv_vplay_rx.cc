/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gl_Core;

struct gl_Ctl {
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual int v20(int a, int b, int type, int c);
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual int v35(int a);
};

struct gl_Sink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gl_Ctl *ctl();
    virtual gl_Core *core();
};

struct gl_Src {
    virtual void d1();
    virtual void d0();
    virtual gl_Sink *get();
    int v;
};

struct gl_Base3 {
    virtual void d1();
};

struct gl_Base {
    virtual void d1();
};

struct gl_Req {
    int type;
    int c;
    int w8;
    int w12;
    int id;
    int w20;
    int w24;
    int w28;
    int w32;
    int w36;
};

struct gl_S {
    int w0;
    int w4;
    int f344;
    int f348;
    char pad10[12];
    int f358;
    int f35c;
    int f360;
    int f364;
    int f368;
    int f36c;
    int f370;
};

struct gl_Rx : gl_Base, gl_Src, gl_Base3 {
    char pad16[24];
    int running;
    char pad44[40];
    int f84;
    char pad88[0x24c];
    char q2a4[0x30];
    char q2d4[0x58];
    char q32c[4];
    int f330;
    char pad334[8];
    gl_S s;
    char pad374[0x18];
    int f38c;
    int f390;
};

struct gl_Cnt {
    char pad[88];
    char mutex[8];
    int count;
};

struct gl_Lock {
    int w[2];
};

int gl_rx_id(gl_Rx *t, const char *name, int b, int c) __asm__("FUN_0820a840");
int gl_rx_req(gl_Rx *t, gl_Req *q) __asm__("FUN_08209dc0");
int gl_q_start(void *q, gl_Req *r, int n) __asm__("FUN_0820c380");
int gl_q_next(void *q, void *p, int n) __asm__("FUN_0820c1e0");
int gl_rx_update(gl_Rx *t) __asm__("FUN_08209760");
int gl_rx_step(gl_Rx *t) __asm__("FUN_0820aca0");
int gl_rx_skip(gl_Rx *t) __asm__("FUN_0820ac60");
int gl_core_fail(gl_Core *c, int r) __asm__("FUN_08211880");
int gl_core_open(gl_Core *c, int v) __asm__("FUN_08211520");
int gl_core_play(gl_Core *c) __asm__("FUN_08215380");
int gl_core_cmd(gl_Core *c, int v) __asm__("FUN_08214f20");
int gl_core_stop(gl_Core *c) __asm__("FUN_082168c0");
int gl_core_load(gl_Core *c, int a, int b) __asm__("FUN_08210f60");
int gl_core_set(gl_Core *c, int v) __asm__("FUN_082152e0");
int gl_core_pause(gl_Core *c) __asm__("FUN_08215340");
int gl_core_info(gl_Core *c) __asm__("FUN_08216640");
void gl_lock(gl_Lock *l, void *m) __asm__("FUN_08165640");
void gl_unlock(gl_Lock *l) __asm__("FUN_08165740");

bool gl_rx_idle(gl_Rx *t) __asm__("FUN_08208ba0");
bool gl_rx_idle(gl_Rx *t)
{
    return t->running == 0;
}

int gl_rx_open(gl_Rx *t, const char *name, int b, int c) __asm__("FUN_08208bc0");
int gl_rx_open(gl_Rx *t, const char *name, int b, int c)
{
    gl_Req q;
    q.type = 0;
    q.c = c;
    q.w12 = 0;
    q.id = gl_rx_id(t, name, b, c);
    q.w20 = 0;
    q.w24 = 0;
    q.w28 = 0;
    q.w32 = 0;
    q.w36 = 0;
    int r = gl_rx_req(t, &q);
    if (r != 0)
        return gl_core_fail(t->get()->core(), r);
    q.w24 = t->f84;
    if (q.type == 4) {
        r = gl_core_open(t->get()->core(), c);
        if (r != 0)
            return gl_core_fail(t->get()->core(), r);
    }
    if (gl_q_start(t->q2a4, &q, 0) == 0)
        return gl_core_fail(t->get()->core(), 0x80000012);
    return gl_rx_update(t);
}

int gl_rx_c1(gl_Rx *t) __asm__("FUN_08208d20");
int gl_rx_c1(gl_Rx *t)
{
    t->s.f358 = 1;
    return gl_rx_update(t);
}

int gl_rx_c2(gl_Rx *t) __asm__("FUN_08208d40");
int gl_rx_c2(gl_Rx *t)
{
    t->s.f35c = 1;
    return gl_rx_update(t);
}

int gl_rx_c3(gl_Rx *t) __asm__("FUN_08208d60");
int gl_rx_c3(gl_Rx *t)
{
    t->s.f360 = 1;
    return gl_rx_update(t);
}

int gl_rx_c4(gl_Rx *t) __asm__("FUN_08208d80");
int gl_rx_c4(gl_Rx *t)
{
    gl_S *s = &t->s;
    if (s->f368)
        return 0;
    s->f368 = 1;
    if (s->f36c && s->f370)
        return gl_core_play(t->get()->core());
    return 0;
}

int gl_rx_c5(gl_Rx *t) __asm__("FUN_08208e00");
int gl_rx_c5(gl_Rx *t)
{
    gl_S *s = &t->s;
    if (s->f36c)
        return 0;
    s->f36c = 1;
    if (s->f368 && s->f370)
        return gl_core_play(t->get()->core());
    return 0;
}

int gl_rx_c6(gl_Rx *t) __asm__("FUN_08208e80");
int gl_rx_c6(gl_Rx *t)
{
    gl_S *s = &t->s;
    if (s->f370)
        return 0;
    s->f370 = 1;
    if (s->f368 && s->f36c)
        return gl_core_play(t->get()->core());
    return 0;
}

int gl_rx_c7(gl_Rx *t, int a) __asm__("FUN_08208f00");
int gl_rx_c7(gl_Rx *t, int a)
{
    return gl_core_cmd(t->get()->core(), a);
}

int gl_rx_load(gl_Rx *t, int a) __asm__("FUN_08209080");
int gl_rx_set(gl_Rx *t, int a) __asm__("FUN_08209200");
int gl_rx_pause(gl_Rx *t, int a) __asm__("FUN_08209240");

int gl_rx_c8(gl_Rx *t, unsigned int id, int a) __asm__("FUN_08208f40");
int gl_rx_c8(gl_Rx *t, unsigned int id, int a)
{
    switch (id) {
    case 0:
        return gl_rx_load(t, a);
    case 1:
        return gl_rx_set(t, a);
    case 2:
        return gl_rx_pause(t, a);
    case 3:
        t->f390++;
        return gl_rx_step(t);
    case 4:
        t->f38c++;
        t->f390 = 1;
        return gl_rx_step(t);
    case 5:
        t->f38c++;
        t->f390 = 1;
        return gl_rx_skip(t);
    case 6:
        return gl_core_stop(t->get()->core());
    }
    return 0x80000045;
}




int gl_rx_info(gl_Rx *t) __asm__("FUN_08209280");

int gl_cnt_full(gl_Cnt *c) __asm__("FUN_082092c0");

bool gl_in_range(gl_Cnt *c, int i) __asm__("FUN_08209320");
