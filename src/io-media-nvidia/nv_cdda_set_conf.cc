/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct cdda_notify {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual int Notify(int id, int what);
};

struct cdda_scope {
    cdda_notify *n;
    int what;
    int id;
    cdda_scope(cdda_notify *nn, int i, int w, int start) : what(w), id(i)
    {
        *(int *)&n = (int)nn;
        if (n && id != -1)
            n->Notify(id, start);
    }
    ~cdda_scope()
    {
        if (n && id != -1)
            n->Notify(id, what);
    }
};

struct NvEncCfg;
struct NvEnc;

int nv_enc_config(NvEnc *e, NvEncCfg *c) __asm__("FUN_080e05e0");

struct cdda_obj {
    virtual void m0();
    char pad4[36];
    char enc[0x10c - 40];
    cdda_notify *notify;
    int notify_id;
    int set_conf(NvEncCfg *c) __asm__("FUN_0810aa00");
};

int cdda_obj::set_conf(NvEncCfg *c)
{
    cdda_scope sc(notify, notify_id, 11, 2);
    return nv_enc_config((NvEnc *)enc, c);
}
