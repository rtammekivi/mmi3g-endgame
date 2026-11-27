/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct FpVcTarget {
    virtual void v0();
    virtual void v1();
    virtual void Start();
    virtual void Stop();
    virtual void Flush();
};

struct FpVcOwner {
    char pad[0xc0];
    FpVcTarget *t;
};

void fp_vc_start(FpVcOwner *o) __asm__("FUN_08194040");
void fp_vc_start(FpVcOwner *o)
{
    o->t->Start();
}

void fp_vc_stop(FpVcOwner *o) __asm__("FUN_08194060");
void fp_vc_stop(FpVcOwner *o)
{
    o->t->Stop();
}

void fp_vc_flush(FpVcOwner *o) __asm__("FUN_08194080");
void fp_vc_flush(FpVcOwner *o)
{
    o->t->Flush();
}
