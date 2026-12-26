/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */

struct vp_item {
    int type;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    int i;
};

struct vp_lock {
    int d[2];
    vp_lock(void *m) __asm__("FUN_08165640");
    ~vp_lock() __asm__("FUN_08165740");
};
__asm__(".set _ZN7vp_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7vp_lockD1Ev, FUN_08165740");

struct vp_dec {
    virtual void v0(), v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9();
    virtual void v10(), v11(), v12(), v13(), v14(), v15(), v16(), v17(), v18(), v19();
    virtual int open(int a, int b, int c, int d);
    virtual void v21(), v22(), v23(), v24(), v25(), v26(), v27(), v28();
    virtual int flush();
    virtual int start(int a);
    virtual int range(int a, int b, int c, int f, int g, int h, int i);
    virtual int seek(int a, int b, int c, int f, int g);
    virtual int step(int a, int b, int c, int f, int g);
    virtual int stop();
    virtual int play(int a);
};

struct vp_regs;
struct vp_ctl;

struct vp_dev {
    virtual void v0(), v1(), v2();
    virtual vp_dec *dec();
    virtual vp_ctl *ctl();
    virtual void v5(), v6(), v7(), v8(), v9();
    virtual vp_regs *regs();
};

struct vp_player {
    virtual void v0(), v1();
    virtual vp_dev *dev();
};

struct vp_base0 {
    virtual void a0();
};

struct vp_q {
    char d[44];
};

struct vp_st {
    int pos;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int mutex[2];
    int cnt;
};

int vp_get(vp_q *q, vp_item *v, int timeout) __asm__("FUN_0820c040");
int vp_peek(vp_q *q, vp_item *v, int timeout) __asm__("FUN_0820c460");
int vp_mode(vp_regs *r) __asm__("FUN_08205e00");
int vp_err(vp_ctl *c, int r) __asm__("FUN_08211880");
int vp_ctl_set(vp_ctl *c, int a, int b) __asm__("FUN_08210f60");

struct vp_rx : vp_base0, vp_player {
    char pad8[0x1c - 8];
    unsigned last;
    char pad20[0x3c - 0x20];
    int mark;
    vp_st st;
    char pad64[0x2a4 - 0x64];
    vp_q q;
    char pad2d0[0x2d4 - 0x2d0];
    vp_q pq;
    char pad300[0x304 - 0x300];
    vp_item it;
    vp_item prev;
    long busy;
    int f358;
    int f35c;
    int f360;
    int f364;
    int f368;
    int f36c;
    int f370;
    int f374;
    int f378;
    int f37c;
    int f380;
    int reset() __asm__("FUN_0820aca0");
    bool in_range(int p) { return p >= 0 && p <= (int)last; }
    int run() __asm__("FUN_08209760");
};

int vp_rx::run()
{
    int r;
    for (;;) {
        if (busy) {
            if (st.f8 && it.d == mark) {
                if (!st.f12 && !st.f4) {
                    st.f12 = 1;
                    return dev()->dec()->stop();
                }
            }
            if (!vp_get(&q, &it, 0))
                return 0;
            int flag = 0;
            {
                vp_lock l(st.mutex);
                if (st.cnt == 0x200)
                    flag = 1;
                st.cnt--;
            }
            if (flag) {
                r = dev()->dec()->flush();
                if (r < 0)
                    return vp_err(dev()->ctl(), r);
            }
            busy = 0;
        }
        switch (it.type) {
        case 0:
            busy = 1;
            r = dev()->dec()->play(it.a);
            if (r)
                return vp_err(dev()->ctl(), r);
            break;
        case 1:
            if (it.i == f374 && st.pos >= 0 && (unsigned)st.pos <= last) {
                if (!f35c)
                    return 0;
                if (st.f4) {
                    if (vp_mode(dev()->regs()) == 7) {
                        st.f4 = 0;
                        r = dev()->dec()->start(it.e);
                        if (r)
                            return vp_err(dev()->ctl(), r);
                        reset();
                    }
                }
                r = dev()->dec()->seek(it.a, it.b, it.c, it.f, it.g);
                if (r == (int)0x80000012) {
                    f35c = 0;
                    break;
                }
                if (r)
                    return vp_err(dev()->ctl(), r);
                busy = 1;
                f36c = r;
                break;
            }
            busy = 1;
            r = dev()->dec()->play(it.a);
            if (r)
                return vp_err(dev()->ctl(), r);
            break;
        case 2:
            if (!f358)
                return 0;
            r = dev()->dec()->range(it.a, it.b, it.c, it.f, it.g, f37c, f380);
            if (r == (int)0x80000012) {
                f358 = 0;
                break;
            }
            if (r)
                return vp_err(dev()->ctl(), r);
            f368 = r;
            busy = 1;
            f380 = r;
            break;
        case 3:
            if (it.i == f378 && st.pos >= 0 && (unsigned)st.pos <= last) {
                if (!f360)
                    return 0;
                r = dev()->dec()->step(it.a, it.b, it.c, it.f, it.g);
                if (r == (int)0x80000012) {
                    f360 = 0;
                    break;
                }
                if (r)
                    return vp_err(dev()->ctl(), r);
                busy = 1;
                f370 = r;
                break;
            }
            busy = 1;
            r = dev()->dec()->play(it.a);
            if (r)
                return vp_err(dev()->ctl(), r);
            break;
        case 4:
            f37c = it.d;
            if (!in_range(st.pos))
                f380 = 1;
            else
                f380 = 0;
            if (st.f4) {
                st.f4 = 0;
                r = dev()->dec()->start(it.e);
                if (r)
                    return vp_err(dev()->ctl(), r);
                r = vp_ctl_set(dev()->ctl(), it.a, it.f);
                if (r)
                    return vp_err(dev()->ctl(), r);
                busy = 1;
                r = dev()->dec()->play(it.a);
                if (r)
                    return vp_err(dev()->ctl(), r);
                break;
            }
            if (!f364) {
                busy = 1;
                prev = it;
                r = dev()->dec()->open(prev.f, prev.g, 0, 0);
                if (r)
                    return vp_err(dev()->ctl(), r);
                f364 = 1;
                break;
            }
            if (!vp_peek(&pq, &it, 0))
                return 0;
            busy = 1;
            break;
        default:
            busy = 1;
            r = dev()->dec()->play(it.a);
            if (r)
                return vp_err(dev()->ctl(), r);
            break;
        }
    }
}
