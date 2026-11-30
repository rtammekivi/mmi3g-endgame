/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned u32();
};

struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    void set_bcd(unsigned v) __asm__("FUN_0828b260");
};

struct pp_cell {
    unsigned cat;
    NvHmsf time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct pp_cells {
    int dup;
    pp_cell c[1];
    void load(sr_stream *p, unsigned n) throw(int) __asm__("FUN_0826bf00");
};

void pp_cells::load(sr_stream *const p, unsigned n) throw(int)
{
    unsigned first[255];
    dup = 0;
    for (unsigned i = 0; i < n; i++) {
        c[i].cat = p->u32();
        c[i].time.set_bcd(p->u32());
        c[i].first = p->u32();
        c[i].ilvu_end = p->u32();
        c[i].last_vobu = p->u32();
        c[i].last = p->u32();
        first[i] = c[i].first;
    }
    for (unsigned i = 0; i < n; i++)
        for (unsigned j = i + 1; j < n; j++)
            if (first[i] == first[j] && first[i] != 0)
                dup = 1;
}
