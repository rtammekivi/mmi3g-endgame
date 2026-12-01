/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct nv_closer {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int lock(int h, int mode);
};

struct nv_guard {
    nv_closer *owner;
    int mode;
    int h;
    nv_guard(nv_closer *o, int hh, int id) : mode(9), h(hh)
    {
        *(int *)&owner = (int)o;
        if (owner && h != -1)
            owner->lock(h, id);
    }
    ~nv_guard()
    {
        if (owner && h != -1)
            owner->lock(h, mode);
    }
};

struct DspMixer {
    int set_a(unsigned ch, int v) __asm__("FUN_08144e80");
    int set_m(int v) __asm__("FUN_08144fa0");
    int set_b(unsigned ch, int v) __asm__("FUN_081450c0");
    int set_c(unsigned ch, int v) __asm__("FUN_081451e0");
    int set_d(unsigned ch, int v) __asm__("FUN_08145300");
    int set_e(unsigned ch, int v) __asm__("FUN_08145420");
};

struct nv_mix_ch {
    int a;
    int b;
    int c;
    int d;
    int e;
};

struct nv_obj {
    void *vptr;
    int x4;
    DspMixer *x8;
    int x12;
    nv_mix_ch ch[5];
    nv_closer *owner;
    int h;
    int get_caps(int *v) __asm__("FUN_080a40a0");
    int get_a(unsigned n, int *v) __asm__("FUN_080a40e0");
    int set_a(unsigned n, int v) __asm__("FUN_080a4120");
    int get_m(int *v) __asm__("FUN_080a4300");
    int set_m(int v) __asm__("FUN_080a4320");
    int get_b(unsigned n, int *v) __asm__("FUN_080a44a0");
    int set_b(unsigned n, int v) __asm__("FUN_080a44e0");
    int get_c(unsigned n, int *v) __asm__("FUN_080a46c0");
    int set_c(unsigned n, int v) __asm__("FUN_080a4700");
    int get_d(unsigned n, int *v) __asm__("FUN_080a48e0");
    int set_d(unsigned n, int v) __asm__("FUN_080a4920");
    int get_e(unsigned n, int *v) __asm__("FUN_080a4b00");
    int set_e(unsigned n, int v) __asm__("FUN_080a4b40");
};

int nv_obj::get_caps(int *v)
{
    if (!x8)
        return 0x8000000a;
    if (!v)
        return 0x8000000e;
    v[0] = 7;
    v[1] = 5;
    return 0;
}

int nv_obj::get_a(unsigned n, int *v)
{
    if (!x8)
        return 0x8000000a;
    if (!v)
        return 0x8000000e;
    if (n - 1 > 4)
        return 0x8000000f;
    *v = ch[n - 1].a;
    return 0;
}

int nv_obj::set_a(unsigned n, int v)
{
    nv_guard g(owner, h, 2);
    if (__builtin_expect(!x8, 0))
        return 0x8000000a;
    if (__builtin_expect(n - 1 > 4, 0))
        return 0x8000000f;
    int r = x8->set_a(n, v);
    bool ok = r >= 0;
    if (ok)
        ch[n - 1].a = v;
    return r;
}

int nv_obj::get_m(int *v)
{
    if (!x8)
        return 0x8000000a;
    if (!v)
        return 0x8000000e;
    *v = x12;
    return 0;
}

int nv_obj::set_m(int v)
{
    nv_guard g(owner, h, 3);
    if (__builtin_expect(!x8, 0))
        return 0x8000000a;
    int r = x8->set_m(v);
    bool ok = r >= 0;
    if (ok)
        x12 = v;
    return r;
}

int nv_obj::get_b(unsigned n, int *v)
{
    if (!x8)
        return 0x8000000a;
    if (!v)
        return 0x8000000e;
    if (n - 1 > 4)
        return 0x8000000f;
    *v = ch[n - 1].b;
    return 0;
}

int nv_obj::set_b(unsigned n, int v)
{
    nv_guard g(owner, h, 4);
    if (__builtin_expect(!x8, 0))
        return 0x8000000a;
    if (__builtin_expect(n - 1 > 4, 0))
        return 0x8000000f;
    int r = x8->set_b(n, v);
    bool ok = r >= 0;
    if (ok)
        ch[n - 1].b = v;
    return r;
}

int nv_obj::get_c(unsigned n, int *v)
{
    if (!x8)
        return 0x8000000a;
    if (!v)
        return 0x8000000e;
    if (n - 1 > 4)
        return 0x8000000f;
    *v = ch[n - 1].c;
    return 0;
}

int nv_obj::set_c(unsigned n, int v)
{
    nv_guard g(owner, h, 5);
    if (__builtin_expect(!x8, 0))
        return 0x8000000a;
    if (__builtin_expect(n - 1 > 4, 0))
        return 0x8000000f;
    int r = x8->set_c(n, v);
    bool ok = r >= 0;
    if (ok)
        ch[n - 1].c = v;
    return r;
}

int nv_obj::get_d(unsigned n, int *v)
{
    if (!x8)
        return 0x8000000a;
    if (!v)
        return 0x8000000e;
    if (n - 1 > 4)
        return 0x8000000f;
    *v = ch[n - 1].d;
    return 0;
}

int nv_obj::set_d(unsigned n, int v)
{
    nv_guard g(owner, h, 6);
    if (__builtin_expect(!x8, 0))
        return 0x8000000a;
    if (__builtin_expect(n - 1 > 4, 0))
        return 0x8000000f;
    int r = x8->set_d(n, v);
    bool ok = r >= 0;
    if (ok)
        ch[n - 1].d = v;
    return r;
}

int nv_obj::get_e(unsigned n, int *v)
{
    if (!x8)
        return 0x8000000a;
    if (!v)
        return 0x8000000e;
    if (n - 1 > 4)
        return 0x8000000f;
    *v = ch[n - 1].e;
    return 0;
}

int nv_obj::set_e(unsigned n, int v)
{
    nv_guard g(owner, h, 7);
    if (__builtin_expect(!x8, 0))
        return 0x8000000a;
    if (__builtin_expect(n - 1 > 4, 0))
        return 0x8000000f;
    int r = x8->set_e(n, v);
    bool ok = r >= 0;
    if (ok)
        ch[n - 1].e = v;
    return r;
}
