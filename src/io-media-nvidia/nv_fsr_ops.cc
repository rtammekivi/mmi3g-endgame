/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

struct fsr_unk {
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual int SetNormal(bool normal);
};

struct fsr_obj {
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
    virtual int v17();
    int apply_speed() __asm__("FUN_081a4640");
    int release_xd8() __asm__("FUN_081a4680");
    char pad[0x48 - 4];
    float speed;
    char pad2[0xd8 - 0x4c];
    fsr_unk *xd8;
    char pad3[0xf4 - 0xdc];
    fsr_unk *xf4;
};

int fsr_obj::apply_speed()
{
    fsr_unk *p = xf4;
    if (p) {
        int r = p->SetNormal(speed == 1.0);
        if (r < 0)
            return r;
    }
    return 0;
}

static inline void fsr_release(fsr_unk *&p)
{
    fsr_unk *t = p;
    if (t) {
        p = 0;
        t->Release();
    }
}

int fsr_obj::release_xd8()
{
    fsr_release(xd8);
    return 0;
}

int fsr_call17(fsr_obj *o) __asm__("FUN_081a46c0");
int fsr_call17(fsr_obj *o)
{
    return o->v17();
}

void fsr_trace_tcf(void) __asm__("FUN_081a46e0");
void fsr_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void fsr_mutex_tcf(void) __asm__("FUN_081a4720");
void fsr_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}
