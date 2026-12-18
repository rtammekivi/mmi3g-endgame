/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
struct nv_sdev {
    virtual void v0();
    virtual int release();
    virtual void v2();
    virtual void v3();
    virtual int open(int a);
    virtual int busy();
    virtual int f6(int a, int b);
    virtual int f7();
    virtual int f8();
    virtual int f9();
    virtual int f10();
    virtual int f11();
    virtual int f12();
    virtual int f13(int a, int b, int c, long long d);
    virtual int f14();
    virtual int f15();
    virtual int f16();
};

struct nv_dev_slot {
    int a;
    int type;
    nv_sdev *dev;
};

int nv_sdev_create(int type, nv_sdev **out) __asm__("FUN_08113620");
int nv_dev_slot_set_type(nv_dev_slot *s, int type) __asm__("FUN_08105c60");
extern "C" void nv_bt_src_stop_begin(void *dev);
extern "C" void nv_bt_src_start_begin(void *dev);

void nv_dev_slot_init(nv_dev_slot *s) __asm__("FUN_08105880");
void nv_dev_slot_init(nv_dev_slot *s)
{
    s->dev = 0;
}

void nv_dev_slot_free(nv_dev_slot *s) __asm__("FUN_081058a0");
void nv_dev_slot_free(nv_dev_slot *s)
{
    if (s->dev) {
        if (s->type == 40)
            nv_bt_src_stop_begin(s->dev);
        s->dev->release();
        s->dev = 0;
    }
}

void nv_dev_slot_free2(nv_dev_slot *s) __asm__("FUN_081058e0");
void nv_dev_slot_free2(nv_dev_slot *s)
{
    if (s->dev) {
        if (s->type == 40)
            nv_bt_src_stop_begin(s->dev);
        s->dev->release();
        s->dev = 0;
    }
}

int nv_dev_slot_set_a(nv_dev_slot *s, int a) __asm__("FUN_08105920");
int nv_dev_slot_set_a(nv_dev_slot *s, int a)
{
    s->a = a;
    return 0;
}

int nv_dev_slot_close(nv_dev_slot *s) __asm__("FUN_08105940");
int nv_dev_slot_close(nv_dev_slot *s)
{
    int r = 0;
    if (s->dev) {
        if (s->type == 40)
            nv_bt_src_stop_begin(s->dev);
        r = s->dev->busy();
        if (r)
            return r;
        s->dev->release();
        s->dev = 0;
        return 0;
    }
    return r;
}

int nv_dev_slot_f6(nv_dev_slot *s, int a, int type) __asm__("FUN_08105980");
int nv_dev_slot_f6(nv_dev_slot *s, int a, int type)
{
    int r = nv_dev_slot_set_type(s, type);
    if (__builtin_expect(r < 0, 1))
        return r;
    return s->dev->f6(a, type);
}

int nv_dev_slot_f7(nv_dev_slot *s) __asm__("FUN_081059e0");
int nv_dev_slot_f7(nv_dev_slot *s)
{
    if (s->dev)
        return s->dev->f7();
    return 0;
}

int nv_dev_slot_f8(nv_dev_slot *s) __asm__("FUN_08105a20");
int nv_dev_slot_f8(nv_dev_slot *s)
{
    if (s->dev) {
        if (s->type == 40)
            nv_bt_src_start_begin(s->dev);
        return s->dev->f8();
    }
    return 0;
}

int nv_dev_slot_f9(nv_dev_slot *s) __asm__("FUN_08105a60");
int nv_dev_slot_f9(nv_dev_slot *s)
{
    if (s->dev)
        return s->dev->f9();
    return 0;
}

int nv_dev_slot_f10(nv_dev_slot *s) __asm__("FUN_08105aa0");
int nv_dev_slot_f10(nv_dev_slot *s)
{
    if (s->dev) {
        if (s->type == 40)
            nv_bt_src_stop_begin(s->dev);
        return s->dev->f10();
    }
    return 0;
}

int nv_dev_slot_f11(nv_dev_slot *s) __asm__("FUN_08105ae0");
int nv_dev_slot_f11(nv_dev_slot *s)
{
    if (s->dev)
        return s->dev->f11();
    return 0;
}

int nv_dev_slot_f12(nv_dev_slot *s) __asm__("FUN_08105b20");
int nv_dev_slot_f12(nv_dev_slot *s)
{
    if (s->dev)
        return s->dev->f12();
    return 0;
}

int nv_dev_slot_f13(nv_dev_slot *s, int a, int b, int c, long long d) __asm__("FUN_08105b60");
int nv_dev_slot_f13(nv_dev_slot *s, int a, int b, int c, long long d)
{
    if (s->dev)
        return s->dev->f13(a, b, c, d);
    return 0;
}

int nv_dev_slot_f14(nv_dev_slot *s) __asm__("FUN_08105ba0");
int nv_dev_slot_f14(nv_dev_slot *s)
{
    if (s->dev)
        return s->dev->f14();
    return 0;
}

int nv_dev_slot_f15(nv_dev_slot *s) __asm__("FUN_08105be0");
int nv_dev_slot_f15(nv_dev_slot *s)
{
    if (s->dev)
        return s->dev->f15();
    return 0;
}

int nv_dev_slot_f16(nv_dev_slot *s) __asm__("FUN_08105c20");
int nv_dev_slot_f16(nv_dev_slot *s)
{
    if (s->dev)
        return s->dev->f16();
    return 0;
}

int nv_dev_slot_set_type(nv_dev_slot *s, int type)
{
    int r;
    if (s->dev) {
        if (type == s->type)
            goto ok;
        r = s->dev->busy();
        if (r)
            return r;
        s->dev->release();
        s->dev = 0;
    }
    r = nv_sdev_create(type, &s->dev);
    if (r)
        return r;
    s->type = type;
    r = s->dev->open(s->a);
    if (r) {
        s->dev->release();
        s->dev = 0;
        return r;
    }
ok:
    return 0;
}
