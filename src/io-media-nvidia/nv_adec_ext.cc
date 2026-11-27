/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_ext {
    virtual void v0();
    virtual int release();
    virtual int f2();
    virtual int f3();
    virtual int f4();
};

struct nv_adec {
    void *vt;
    char pad4[0xd0];
    nv_ext *ext;
    char pad_d8[0x6b8];
    char sync[4];
};

void nv_sync_post(void *s) __asm__("FUN_08165a80");

int nv_adec_ext_f2(nv_adec *a) __asm__("FUN_080dff80");
int nv_adec_ext_f2(nv_adec *a)
{
    return a->ext->f2();
}

int nv_adec_ext_f3(nv_adec *a) __asm__("FUN_080dffa0");
int nv_adec_ext_f3(nv_adec *a)
{
    return a->ext->f3();
}

void nv_adec_nop(nv_adec *a) __asm__("FUN_080dffc0");
void nv_adec_nop(nv_adec *a)
{
}

int nv_adec_release_obj(nv_adec *a, nv_ext *o) __asm__("FUN_080dffe0");
int nv_adec_release_obj(nv_adec *a, nv_ext *o)
{
    return o->release();
}

int nv_adec_ext_f3b(nv_adec *a) __asm__("FUN_080e0000");
int nv_adec_ext_f3b(nv_adec *a)
{
    return a->ext->f3();
}

int nv_adec_ext_f4(nv_adec *a) __asm__("FUN_080e0020");
int nv_adec_ext_f4(nv_adec *a)
{
    return a->ext->f4();
}

void nv_adec_post(nv_adec *a) __asm__("FUN_080e0040");
void nv_adec_post(nv_adec *a)
{
    nv_sync_post(a->sync);
}
