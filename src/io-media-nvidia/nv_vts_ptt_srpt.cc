/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_allocate_exception=0x08045c00 __cxa_throw=0x080458e8 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned u32();
    virtual unsigned short u16();
    virtual unsigned char byte();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
};

struct vp_ptt {
    unsigned short pgcn;
    unsigned char pgn;
};

struct vp_ttu {
    unsigned n;
    vp_ptt *ptt;
};

struct vp_srpt {
    void *vt;
    void *owner;
    unsigned short n;
    vp_ttu ttu[99];
    vp_ptt ptt[1];

    void load(sr_stream *p) throw(int) __asm__("FUN_08268320");
};

void vp_srpt::load(sr_stream *const p) throw(int)
{
    unsigned off[99];
    n = p->u16();
    p->skip(2);
    unsigned end = p->u32();
    if (n != 0) {
        if (n > 99)
            throw (int)0x80000043;
        for (unsigned i = 0; i < n; i++)
            off[i] = p->u32();
        for (unsigned i = 0; i < n - 1u; i++)
            ttu[i].n = (off[i + 1] - off[i]) >> 2;
        ttu[n - 1].n = (end - off[n - 1] + 1) >> 2;
        unsigned total = 0;
        for (unsigned t = 0; t < n; t++) {
            ttu[t].ptt = &ptt[total];
            for (unsigned j = 0; j < ttu[t].n; j++) {
                ttu[t].ptt[j].pgcn = p->u16();
                p->skip(1);
                ttu[t].ptt[j].pgn = p->byte();
            }
            total += ttu[t].n;
        }
    }
}
