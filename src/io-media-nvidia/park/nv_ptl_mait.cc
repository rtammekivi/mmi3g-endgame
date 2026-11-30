/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CPtl_MaitD1Ev,_ZN9CPtl_MaitD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV9CPtl_Mait, 0x082c0f60 - 8");

struct sr_ctx {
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void ptl_info(unsigned vts, unsigned char mask);
};

struct sr_title {
    virtual void v0();
    virtual void v1();
    virtual sr_ctx *ctx();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *nav();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int *get();
};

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
    virtual void v13();
    virtual void v14();
    virtual void seek(unsigned off, int whence);
};

struct vt_disc {
    char d[32];
    unsigned short country;
    char d34[124 - 34];
    unsigned ptl_info;
};
vt_disc *vt_disc_of(int *t) __asm__("FUN_08205ac0");

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CPtl_Mait : CBase {
    unsigned short ptl[8][100];
    unsigned short id;
    unsigned valid;
    CPtl_Mait(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_08269a20");
    unsigned short level(int vts, int lvl) __asm__("FUN_08269e00");
};

CPtl_Mait::CPtl_Mait(sr_title *o) : CBase(o), id(0xffff), valid(0)
{
}

void CPtl_Mait::load(sr_stream *const p) throw(int)
{
    unsigned nc = p->u16();
    unsigned nv = p->u16();
    p->skip(4);
    if (nc > 0xff)
        throw (int)0x80000043;
    if (nv > 99)
        throw (int)0x80000043;
    int found = 0;
    unsigned off = 0;
    for (unsigned i = 0; i < nc; i++) {
        id = p->u16();
        p->skip(2);
        off = p->u16();
        p->skip(2);
        int c = id;
        if (c == vt_disc_of(title()->get())->country) {
            found = 1;
            break;
        }
    }
    if (!found) {
        id = vt_disc_of(title()->get())->country;
        valid = found;
    } else {
        valid = 1;
        p->seek(off, 0);
        for (unsigned l = 0; l < 8; l++)
            for (unsigned j = 0; j < nv + 1; j++)
                ptl[l][j] = p->u16();
        if (vt_disc_of(title()->get())->ptl_info)
            for (unsigned j = 0; j < nv + 1; j++) {
                unsigned mask = 0;
                for (unsigned l = 0; l < 8; l++)
                    if (ptl[l][j])
                        mask |= 1 << (7 - l);
                title()->ctx()->ptl_info(j, mask);
            }
    }
}

unsigned short CPtl_Mait::level(int vts, int lvl)
{
    if (!valid)
        return 0xffff;
    return ptl[8 - lvl][vts];
}

extern "C" void FUN_08269a00() __attribute__((alias("_ZN9CPtl_MaitC1EP8sr_title")));
