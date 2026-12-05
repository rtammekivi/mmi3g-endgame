/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct pr_bits {
    virtual ~pr_bits() {}
    virtual void key();
    char d[28];
    pr_bits(int o, unsigned char *buf, unsigned start, unsigned size) throw(int);
    unsigned U32() throw(int) __asm__("FUN_08181440");
    unsigned bits(unsigned n) throw(int) __asm__("FUN_081817c0");
    void SkipBytes(int n) throw(int) __asm__("FUN_08181b60");
};
__asm__(".set _ZN7pr_bitsC1EiPhjj, FUN_08181fe0");
__asm__(".set _ZTV7pr_bits, 0x082b836c - 8");

struct pr_req {
    int type;
    unsigned char *buf;
    char pad8[28];
    int sub;
};

struct pr_rx {
    char pad0[44];
    int mode;
    char pad48[32];
    int f80;
    int f84;
    char pad88[0x3f4 - 88];
    int aob;
    int pack(pr_req *q, pr_bits *b) throw(int) __asm__("FUN_0820a1c0");
    int nav(pr_req *q, pr_bits *b, unsigned *out) throw(int) __asm__("FUN_0820a3c0");
    int pes(pr_req *q, pr_bits *b) throw(int) __asm__("FUN_0820a580");
    int read(pr_req *q) __asm__("FUN_08209dc0");
};

int pr_rx::read(pr_req *const q)
{
    try {
        pr_bits b(0, q->buf, 0, 0x800);
        int r = pack(q, &b);
        if (r)
            return r;
        unsigned code = b.U32();
        if (code == 0x1bb && mode == 7 && !aob) {
            b.SkipBytes(14);
            code = b.U32();
        }
        if (code == 0x1bb) {
            unsigned out;
            r = nav(q, &b, &out);
            if (r)
                return r;
            q->type = 4;
            if (f80) {
                f84 += f80 - out;
                f80 = 0;
            }
        } else if (code == 0x1bd) {
            r = pes(q, &b);
            if (r)
                return r;
            unsigned s = b.bits(8);
            if ((s & 0xe0) == 0x20) {
                q->type = 3;
                q->sub = s & 31;
            } else if ((s & 0xf8) == 0xa0) {
                q->type = 1;
                q->sub = s & 7;
            } else if ((s & 0xf8) == 0x80) {
                q->type = 1;
                q->sub = s & 7;
            } else if ((s & 0xf8) == 0x88) {
                q->type = 1;
                q->sub = s & 7;
            } else {
                q->type = 0;
            }
        } else if (code == 0x1e0) {
            q->type = 2;
            q->sub = 0;
            r = pes(q, &b);
            if (r)
                return r;
        } else if ((code & ~15) == 0x1c0) {
            goto mpa;
        } else if ((code & ~15) == 0x1d0) {
        mpa:
            q->type = 1;
            q->sub = code & 15;
            r = pes(q, &b);
            if (r)
                return r;
        } else {
            q->type = 0;
        }
        return 0;
    } catch (int e) {
        return e;
    }
}
