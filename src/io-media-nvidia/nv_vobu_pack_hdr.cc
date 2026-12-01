/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct pk_bits {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned u32();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual unsigned bits(int n);
    virtual void v10();
    virtual void v11();
    virtual void skip_bytes(int n);
    virtual void skip(int n);
};

struct pk_hdr {
    int x0;
    int pos;
    int data;
    int size;
    int x10;
    unsigned scr;
    int x18;
    unsigned pts;
    unsigned dts;
};

struct pk_nav {
    char pad[28];
    unsigned lbn;
};

struct pk_parser {
    int pack(pk_hdr *h, pk_bits *b) throw(int) __asm__("FUN_0820a1c0");
    int nav(pk_nav *n, pk_bits *b, unsigned *out) throw(int) __asm__("FUN_0820a3c0");
    int pes(pk_hdr *h, pk_bits *b) throw(int) __asm__("FUN_0820a580");
};

int pk_parser::pack(pk_hdr *h, pk_bits *b) throw(int)
{
    if (__builtin_expect(b->u32() != 0x1ba, 0))
        return 0x80000043;
    if (__builtin_expect(b->bits(2) != 1, 0))
        return 0x80000043;
    h->scr = 0;
    h->scr |= b->bits(3) << 30;
    if (__builtin_expect(b->bits(1) != 1, 0))
        return 0x80000043;
    h->scr |= b->bits(15) << 15;
    if (__builtin_expect(b->bits(1) != 1, 0))
        return 0x80000043;
    h->scr |= b->bits(15);
    if (__builtin_expect(b->bits(1) != 1, 0))
        return 0x80000043;
    b->skip(9);
    if (__builtin_expect(b->bits(1) != 1, 0))
        return 0x80000043;
    if (__builtin_expect(b->bits(24) != 0x189c3, 0))
        return 0x80000043;
    if (__builtin_expect(b->bits(8) != 0xf8, 0))
        return 0x80000043;
    return 0;
}

int pk_parser::nav(pk_nav *n, pk_bits *b, unsigned *out) throw(int)
{
    b->skip_bytes(20);
    unsigned id = b->u32();
    if (__builtin_expect(id != 0x1bf, 0))
        return 0x80000043;
    if (__builtin_expect(b->bits(16) != 0x3d4, 0))
        return 0x80000043;
    if (__builtin_expect(b->bits(8) != 0, 0))
        return 0x80000043;
    b->skip_bytes(12);
    n->lbn = b->u32();
    b->skip_bytes(0x3c3);
    if (__builtin_expect(b->u32() != id, 0))
        return 0x80000043;
    if (__builtin_expect(b->bits(16) != 0x3fa, 0))
        return 0x80000043;
    if (__builtin_expect(b->bits(8) != 1, 0))
        return 0x80000043;
    b->skip_bytes(44);
    *out = b->u32();
    return 0;
}

int pk_parser::pes(pk_hdr *h, pk_bits *b) throw(int)
{
    unsigned len = b->bits(16);
    b->skip(8);
    unsigned flags = b->bits(2);
    b->skip(6);
    unsigned hlen = b->bits(8);
    unsigned rem = hlen;
    h->pts = 0;
    if (flags & 2) {
        b->skip(4);
        h->pts |= b->bits(3) << 30;
        b->skip(1);
        h->pts |= b->bits(15) << 15;
        b->skip(1);
        h->pts |= b->bits(15);
        b->skip(1);
        rem -= 5;
    }
    h->dts = 0;
    if (flags & 1) {
        b->skip(4);
        h->dts |= b->bits(3) << 30;
        b->skip(1);
        h->dts |= b->bits(15) << 15;
        b->skip(1);
        h->dts |= b->bits(15);
        b->skip(1);
        rem -= 5;
    }
    if (rem)
        b->skip_bytes(rem);
    h->data = h->pos + hlen + 23;
    h->size = len - hlen - 3;
    return 0;
}
