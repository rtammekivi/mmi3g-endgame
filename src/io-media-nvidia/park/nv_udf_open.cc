/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct ud_file {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void read(char *buf, int n);
    virtual void v4();
    virtual int get32();
    virtual int get16();
    virtual int get8();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
    void seek(int a, unsigned long long pos) __asm__("FUN_08182ac0");
    void skip(unsigned n, int a) __asm__("FUN_08182c00");
    char d[0x3c];
};

struct ud_fsfile {
    ud_fsfile(int a, void *src, unsigned n);
    ~ud_fsfile();
    void seek(int a, unsigned long long pos) __asm__("FUN_08182ac0");
    void skip(unsigned n, int a) __asm__("FUN_08182c00");
    char d[0x44];
};
__asm__(".set _ZN9ud_fsfileC1EiPvj, FUN_081828c0");
__asm__(".set _ZN9ud_fsfileD1Ev, FUN_08182a40");

unsigned ud_u32(ud_fsfile *f) throw(int) __asm__("FUN_08181440");
unsigned short ud_u16(ud_fsfile *f) throw(int) __asm__("FUN_08181520");
unsigned char ud_u8(ud_fsfile *f) throw(int) __asm__("FUN_08181600");

struct ud_ext {
    int x0;
    int x4;
    int x8;
    unsigned len;
    int x10;
    unsigned lba;
    unsigned x18;
    unsigned off;
};

struct ud_node {
    char name[0xfc];
    ud_ext ext;
};

struct ud_udf {
    int x0;
    int x4;
    ud_file file;
    int open(unsigned len, unsigned lba, ud_node *n) __asm__("FUN_08180a80");
};

int ud_udf::open(unsigned len, unsigned lba, ud_node *n)
{
    try {
        ud_fsfile f(1, this, 0x800);
        f.seek(0, (lba + len) << 11);
        f.skip(27, 0);
        n->ext.x18 = ud_u8(&f) == 4;
        register __typeof__(0xa8) k_0xa8 __asm__("r4") = 0xa8;
        f.skip(k_0xa8, 0);
        unsigned ea = ud_u32(&f);
        f.skip(34, 0);
        unsigned at = ud_u16(&f) & 7;
        switch (__builtin_expect(at, 3)) {
        case 0:
            { register int k_l __asm__("r3") = 0xb0;
            f.skip(ea + k_l, 0);
            }
            n->ext.x10 = ud_u32(&f);
            n->ext.len = ud_u32(&f);
            { __typeof__(n->ext.off) *pbv0_ = &(n->ext.off); *pbv0_ = 0; }
            break;
        case 3:
            n->ext.len = len;
            { int z_; __asm__ volatile ("" : "=z" (z_)); }
            n->ext.x10 = ea;
            { register int k_l __asm__("r3") = 0xb0;
            n->ext.off = ea + k_l;
            }
            break;
        default:
            return 0x80000043;
        }
        return 0;
    } catch (int e) {
        return e;
    }
}
