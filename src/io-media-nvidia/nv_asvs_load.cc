/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");
struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void bytes(char *d, int n);
    virtual void check(const char *id, int n);
    virtual unsigned u32();
    virtual unsigned short u16();
    virtual unsigned char byte();
    virtual void v8();
    virtual int read(int n);
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
};

extern const char asvs_id[] __asm__("d_082bb8b4");

struct ifo_field2 {
    unsigned short a;
    void load(sr_stream *p) throw(int) __asm__("FUN_08260440");
};

struct gi_ent {
    unsigned char count;
    unsigned char flags;
    unsigned short base;
    int x4;
    void load(sr_stream *p) throw(int) __asm__("FUN_081fe2c0");
};

struct CAsvs {
    unsigned short n;
    unsigned x4;
    unsigned x8;
    ifo_field2 f[4];
    unsigned x14[16];
    gi_ent ent[99];
    unsigned short tbl[0x644];
    void load(sr_stream *p) throw(int) __asm__("FUN_081fe060");
};

void CAsvs::load(sr_stream *p) throw(int)
{
    p->check(asvs_id, 12);
    n = p->u16() & 127;
    p->skip(2);
    x4 = p->u32();
    x8 = p->u32();
    unsigned i, j, k, m;
    for (i = 0; i < 4; i++)
        f[i].load(p);
    for (j = 0; j < 16; j++)
        x14[j] = p->u32();
    for (k = 0; k < 99; k++)
        ent[k].load(p);
    j = 0;
    for (k = 0; k < n; k++) {
        if (k > 98)
            break;
        for (m = 0; m < ent[k].count; m++) {
            if (j > 0x643)
                break;
            tbl[j++] = p->u16();
        }
    }
}
