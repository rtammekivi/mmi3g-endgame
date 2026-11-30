/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8CTt_SrptD1Ev,_ZN8CTt_SrptD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV8CTt_Srpt, 0x082c0f30 - 8");

struct sr_ctx {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void tt_count(unsigned n);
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
    virtual void tt_info(unsigned tt, unsigned vts, unsigned ptts);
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
};

struct vt_disc {
    char d[120];
    unsigned tt_info;
};
vt_disc *vt_disc_of(int *t) __asm__("FUN_08205ac0");

struct hc_Crc;
hc_Crc *vt_crc_of(void *nav) __asm__("FUN_081fede0");
void hc_crc_update(hc_Crc *c, const void *p, int n) __asm__("FUN_0824b920");

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct vt_tt {
    unsigned char type;
    unsigned char angles;
    unsigned short ptts;
    unsigned short parental;
    unsigned char vts;
    unsigned char ttn;
    unsigned sector;
};

struct CTt_Srpt : CBase {
    unsigned short n;
    vt_tt tt[99];
    CTt_Srpt(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_08269640");
    int seamless(int t) __asm__("FUN_08269980");
};

CTt_Srpt::CTt_Srpt(sr_title *o) : CBase(o)
{
}

void CTt_Srpt::load(sr_stream *const p) throw(int)
{
    hc_Crc *crc = vt_crc_of(title()->nav());
    if ((n = p->u16()) > 99)
        throw (int)0x80000043;
    title()->ctx()->tt_count(n);
    p->skip(2);
    unsigned last = p->u32();
    hc_crc_update(crc, &last, 4);
    for (unsigned i = 0; i < n; i++) {
        tt[i].type = p->byte();
        tt[i].angles = p->byte();
        tt[i].ptts = p->u16();
        tt[i].parental = p->u16();
        tt[i].vts = p->byte();
        tt[i].ttn = p->byte();
        tt[i].sector = p->u32();
        hc_crc_update(crc, &tt[i].ttn, 1);
        hc_crc_update(crc, &tt[i].sector, 4);
        if (vt_disc_of(title()->get())->tt_info)
            title()->ctx()->tt_info(i + 1, tt[i].vts, tt[i].ptts);
    }
}

int CTt_Srpt::seamless(int t)
{
    return (tt[t - 1].type >> 6) & 1;
}

extern "C" void FUN_08269620() __attribute__((alias("_ZN8CTt_SrptC1EP8sr_title")));
