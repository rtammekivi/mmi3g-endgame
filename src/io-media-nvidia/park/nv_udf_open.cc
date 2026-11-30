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
    int next(ud_file *f, ud_node *n, unsigned *len) __asm__("FUN_08180840");
    int open(unsigned len, unsigned lba, ud_node *n) __asm__("FUN_08180a80");
    int walk(ud_node *d, unsigned n, ud_node *o) __asm__("FUN_081804c0");
    int list(ud_node *d, unsigned n, unsigned skip, ud_node *arr) __asm__("FUN_08180640");
};

int ud_udf::walk(ud_node *d, unsigned n, ud_node *o)
{
    try {
        ud_ext *e = &d->ext;
        if (__builtin_expect(e->x18 == 0, 0))
            return 0x80000046;
        o->ext.lba = e->lba;
        file.seek(0, (e->lba + e->len) << 11);
        file.skip(e->off, 0);
        for (unsigned i = 0; i <= n; i++)
            if (__builtin_expect(next(&file, o, &o->ext.len) == 0, 0))
                return 0x80000046;
        return open(o->ext.len, o->ext.lba, o);
    } catch (int e) {
        return e;
    }
}

int ud_udf::list(ud_node *d, unsigned n, unsigned skip, ud_node *arr)
{
    try {
        ud_ext *e = &d->ext;
        if (__builtin_expect(e->x18 == 0, 0))
            return 0x80000046;
        file.seek(0, (e->lba + e->len) << 11);
        file.skip(e->off, 0);
        for (unsigned i = 0; i < skip + n; i++) {
            unsigned k = 0;
            if (i >= skip)
                k = i - skip;
            if (__builtin_expect(next(&file, &arr[k], &arr[k].ext.len) == 0, 0))
                return 0x80000046;
        }
        for (unsigned j = 0; j < n; j++) {
            int r = open(arr[j].ext.len, arr[j].ext.lba = d->ext.lba, &arr[j]);
            if (r)
                return r;
        }
        return 0;
    } catch (int e) {
        return e;
    }
}

int ud_udf::next(ud_file *f, ud_node *n, unsigned *len)
{
    try {
        if (f->get16() != 0x101)
            return 0;
        f->skip(17);
        int l = f->get8();
        f->skip(4);
        *len = f->get32();
        f->skip(8);
        int iu = f->get16();
        f->skip(iu);
        n->ext.x8 = l - 1;
        if (l) {
            f->skip(1);
            f->read(n->name, l - 1);
            n->name[l - 1] = 0;
        } else {
            n->name[0] = 0;
        }
        int pad;
        int t = l + iu;
        pad = (38 + t + 3) / 4 * 4 - 38 - t;
        f->skip(pad);
        return t + pad + 38;
    } catch (int e) {
        return e;
    }
}

int ud_udf::open(unsigned len, unsigned lba, ud_node *n)
{
    try {
        ud_fsfile f(1, this, 0x800);
        f.seek(0, (lba + len) << 11);
        f.skip(27, 0);
        n->ext.x18 = ud_u8(&f) == 4;
        f.skip(0xa8, 0);
        unsigned ea = ud_u32(&f);
        f.skip(34, 0);
        unsigned at = ud_u16(&f) & 7;
        switch (__builtin_expect(at, 3)) {
        case 0:
            f.skip(ea + 0xb0, 0);
            n->ext.x10 = ud_u32(&f);
            n->ext.len = ud_u32(&f);
            n->ext.off = 0;
            break;
        case 3:
            n->ext.len = len;
            n->ext.x10 = ea;
            n->ext.off = ea + 0xb0;
            break;
        default:
            return 0x80000043;
        }
        return 0;
    } catch (int e) {
        return e;
    }
}
