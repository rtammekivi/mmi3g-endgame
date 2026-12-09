/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvUnk {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void release();
};

NvUnk *nv_obj_a_new(void *arg, int *hr) __asm__("FUN_08226dc0");
NvUnk *nv_obj_b_new(void *arg, int *hr) __asm__("FUN_08227be0");

int nv_obj_a_create(NvUnk **out, void *arg) __asm__("FUN_0816ff40");
int nv_obj_a_create(NvUnk **out, void *arg)
{
    if (!out)
        return 0x8000000f;
    int hr = 0x8000000a;
    NvUnk *o = nv_obj_a_new(arg, &hr);
    *out = o;
    if (!o)
        return 0x80000010;
    if (hr < 0) {
        o->release();
        *out = 0;
        return 0x8000000a;
    }
    return 0;
}

int nv_obj_b_create(NvUnk **out, void *arg) __asm__("FUN_0816ffc0");
int nv_obj_b_create(NvUnk **out, void *arg)
{
    if (!out)
        return 0x8000000f;
    int hr = 0x8000000a;
    NvUnk *o = nv_obj_b_new(arg, &hr);
    *out = o;
    if (!o)
        return 0x80000010;
    if (hr < 0) {
        o->release();
        *out = 0;
        return 0x8000000a;
    }
    return 0;
}
