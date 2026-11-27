/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
struct NvRgba {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};

struct NvRenderIf;
struct NvRenderIfVt {
    void *s0;
    int (*release)(NvRenderIf *o);
    void *s2[5];
    int (*s7)(NvRenderIf *o, int id);
    void *s8[25];
    int (*s33)(NvRenderIf *o, int id, int x);
    int (*s34)(NvRenderIf *o, int id, NvRgba *c);
    void *s35[7];
    int (*s42)(NvRenderIf *o, int id, int x, void *r, float a, float b, float c);
};
struct NvRenderIf {
    NvRenderIfVt *vt;
};

NvRenderIf *nv_iface_get1(void) __asm__("FUN_08096720");
int nv_render_signal(void) __asm__("FUN_08162ea0");
void nv_delete(void *p) __asm__("_ZdlPv");

struct CNvmRenderManager {
    void *vt;
    void *vt2;
    int x8;
    int id;
    int rect[4];
    int f3() __asm__("FUN_0810ec60");
    int f4() __asm__("FUN_0810eca0");
    int f5() __asm__("FUN_0810ecc0");
    int f6() __asm__("FUN_0810ece0");
    int f7() __asm__("FUN_0810ed00");
    int f8(int *p) __asm__("FUN_0810ed20");
    int f9() __asm__("FUN_0810ed60");
    int f10() __asm__("FUN_0810ed80");
    int f11(int *p) __asm__("FUN_0810eda0");
    int f12() __asm__("FUN_0810edc0");
    int f13() __asm__("FUN_0810ede0");
    int f14() __asm__("FUN_0810ee00");
    int f15(int x) __asm__("FUN_0810ee20");
};

struct CNvmRenderManagerIpc {
    void *vt;
    int x4;
    int x8;
};

extern char ipc_vt[] __asm__("d_082b13f8");
extern char irm_vt[] __asm__("d_082b1cd4");

int CNvmRenderManager:: f3()
{
    NvRenderIf *o = nv_iface_get1();

    o->vt->s7(o, x8);
    o->vt->release(o);
    return 0;
}

int CNvmRenderManager:: f4()
{
    return 0;
}

int CNvmRenderManager:: f5()
{
    return 0;
}

int CNvmRenderManager:: f6()
{
    return 0;
}

int CNvmRenderManager:: f7()
{
    return 0;
}

int CNvmRenderManager:: f8(int *p)
{
    if (!p)
        return 0x8000000e;
    *p = nv_render_signal();
    return 0;
}

int CNvmRenderManager:: f9()
{
    return 0;
}

int CNvmRenderManager:: f10()
{
    return 0;
}

int CNvmRenderManager:: f11(int *p)
{
    *p = 1;
    return 0;
}

int CNvmRenderManager:: f12()
{
    return 0;
}

int CNvmRenderManager:: f13()
{
    return 0;
}

int CNvmRenderManager:: f14()
{
    return 0;
}

int CNvmRenderManager:: f15(int x)
{
    NvRenderIf *o = nv_iface_get1();
    NvRgba c;

    c.r = 0;
    c.g = 0;
    c.b = 0;
    c.a = 0xff;
    o->vt->s34(o, id, &c);
    if (o->vt->s42(o, id, x, rect, 1.0f, 0.0f, 1.0f) == 4)
        o->vt->s42(o, id, x, rect, 1.0f, 0.0f, 1.0f);
    return o->vt->s33(o, id, 0);
}

void ipc_ctor2(CNvmRenderManagerIpc *p) __asm__("FUN_0810ef00");
void ipc_ctor2(CNvmRenderManagerIpc *p)
{
    p->vt = ipc_vt;
    p->x4 = 0;
    p->x8 = 0;
}

void ipc_ctor1(CNvmRenderManagerIpc *p) __asm__("FUN_0810ef20");
void ipc_ctor1(CNvmRenderManagerIpc *p)
{
    p->vt = ipc_vt;
    p->x4 = 0;
    p->x8 = 0;
}

void ipc_dtor2(CNvmRenderManagerIpc *p) __asm__("FUN_0810ef40");
void ipc_dtor2(CNvmRenderManagerIpc *p)
{
    p->vt = irm_vt;
}

void ipc_dtor1(CNvmRenderManagerIpc *p) __asm__("FUN_0810ef60");
void ipc_dtor1(CNvmRenderManagerIpc *p)
{
    p->vt = irm_vt;
}

void ipc_dtor0(CNvmRenderManagerIpc *p) __asm__("FUN_0810ef80");
void ipc_dtor0(CNvmRenderManagerIpc *p)
{
    p->vt = irm_vt;
    nv_delete(p);
}
