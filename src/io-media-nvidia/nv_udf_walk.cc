/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct ud_file {
    void seek(int a, unsigned long long pos) __asm__("FUN_08182ac0");
    void skip(unsigned n, int a) __asm__("FUN_08182c00");
    char d[0x40];
};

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
