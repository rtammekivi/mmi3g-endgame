/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvRenderIpcObj {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};

struct NvRenderRef {
    virtual void s0();
    virtual int release();
};

int nv_render_ipc_stop(NvRenderIpcObj *o) __asm__("FUN_08110ac0");
int nv_render_ipc_f0be0(NvRenderIpcObj *o) __asm__("FUN_08110be0");

struct CNvmRenderManagerIpc {
    void *vt;
    NvRenderIpcObj *obj;
    NvRenderRef *ref;
    int f3() __asm__("FUN_0810f140");
    int f4() __asm__("FUN_0810f1c0");
    int f5() __asm__("FUN_0810f1e0");
    int f6() __asm__("FUN_0810f200");
    int f7() __asm__("FUN_0810f220");
    int f8() __asm__("FUN_0810f240");
    int f9() __asm__("FUN_0810f260");
    int f10() __asm__("FUN_0810f280");
    int f11(int *p) __asm__("FUN_0810f2a0");
    int f12() __asm__("FUN_0810f2c0");
    int f13() __asm__("FUN_0810f2e0");
};

int CNvmRenderManagerIpc:: f3()
{
    if (obj) {
        nv_render_ipc_stop(obj);
        if (obj)
            obj->s4();
        obj = 0;
    }
    if (ref) {
        ref->release();
        ref = 0;
    }
    return 0;
}

int CNvmRenderManagerIpc:: f4()
{
    return 0;
}

int CNvmRenderManagerIpc:: f5()
{
    return 0;
}

int CNvmRenderManagerIpc:: f6()
{
    return 0;
}

int CNvmRenderManagerIpc:: f7()
{
    return 0;
}

int CNvmRenderManagerIpc:: f8()
{
    return 0;
}

int CNvmRenderManagerIpc:: f9()
{
    nv_render_ipc_f0be0(obj);
    return 0;
}

int CNvmRenderManagerIpc:: f10()
{
    return 0;
}

int CNvmRenderManagerIpc:: f11(int *p)
{
    *p = 1;
    return 0;
}

int CNvmRenderManagerIpc:: f12()
{
    return 0;
}

int CNvmRenderManagerIpc:: f13()
{
    return 0;
}
