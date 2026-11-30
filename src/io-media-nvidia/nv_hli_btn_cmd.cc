/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */

struct sr_title;

struct sp_proxy {
    void *vt0;
    void *vt1;
    char d[0x9dc - 8];
    sp_proxy(sr_title *o);
    ~sp_proxy()
    {
        vt1 = (void *)0x082bb72c;
        vt0 = (void *)0x082bb6a4;
    }
    int exec(unsigned *cmd, unsigned *line) __asm__("FUN_082623e0");
};

struct hc_btn {
    unsigned pos0;
    unsigned pos1;
    unsigned nb;
    unsigned cmd[2];
};

struct hc_info {
    virtual void v0();
    virtual void v1();
    virtual sr_title *ctx();

    char pad4[52];
    hc_btn btn[36];

    unsigned index(unsigned n) __asm__("FUN_0826d440");
    int run(unsigned n) __asm__("FUN_0826d020");
};

int hc_info::run(unsigned n)
{
    unsigned i = index(n);
    sp_proxy px(ctx());
    return px.exec(btn[i].cmd, 0);
}
