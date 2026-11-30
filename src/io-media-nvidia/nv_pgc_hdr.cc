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
    virtual unsigned short u16();
    virtual unsigned char byte();
    virtual void v8();
    virtual unsigned read(int n);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void skip(int n);
};

struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    void set_bcd(unsigned v) __asm__("FUN_0828b260");
};

struct ph_hdr {
    unsigned counts;
    NvHmsf time;
    unsigned uops;
    unsigned short audio[8];
    unsigned subp[32];
    unsigned short next;
    unsigned short prev;
    unsigned short goup;
    unsigned char still;
    unsigned char mode;
    unsigned palette[16];
    unsigned short cmd_off;
    unsigned short map_off;
    unsigned short cell_off;
    unsigned short pos_off;

    void load(sr_stream *p) throw(int) __asm__("FUN_0826b980");
};

void ph_hdr::load(sr_stream *const p) throw(int)
{
    counts = p->u32();
    time.set_bcd(p->u32());
    uops = p->u32();
    for (unsigned i = 0; i < 8; i++)
        audio[i] = p->u16();
    for (unsigned i = 0; i < 32; i++)
        subp[i] = p->u32();
    p->skip(1);
    next = p->read(15);
    p->skip(1);
    prev = p->read(15);
    goup = p->u16();
    still = p->byte();
    mode = p->byte();
    for (unsigned i = 0; i < 16; i++)
        palette[i] = p->u32();
    cmd_off = p->u16();
    map_off = p->u16();
    cell_off = p->u16();
    pos_off = p->u16();
}
