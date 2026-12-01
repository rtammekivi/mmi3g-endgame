/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 strcmp=0x08045a50 */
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

extern "C" int strcmp(const char *a, const char *b) throw();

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
    int find(ud_node *d, const char *name, ud_node *o) __asm__("FUN_08180140");
    int count(ud_node *d, int *n) __asm__("FUN_081802e0");
};

int ud_udf::find(ud_node *d, const char *name, ud_node *o)
{
    try {
        unsigned len;
        ud_ext *e = &d->ext;
        if (__builtin_expect(e->x18 == 0, 0))
            return 0x80000046;
        o->ext.lba = e->lba;
        file.seek(0, (e->lba + e->len) << 11);
        file.skip(e->off, 0);
        ud_ext *x = e;
        for (;;) {
            if (__builtin_expect(next(&file, o, &len) == 0, 0))
                return 0x80000046;
            if (strcmp(o->name, name) == 0)
                return open(len, x->lba, o);
        }
    } catch (int e) {
        return e;
    }
}

int ud_udf::count(ud_node *d, int *n)
{
    try {
        ud_node t;
        unsigned len;
        ud_ext *te = &t.ext;
        *n = 0;
        ud_ext *e = &d->ext;
        if (__builtin_expect(e->x18 == 0, 0))
            return 0x80000046;
        file.seek(0, (e->lba + e->len) << 11);
        file.skip(e->off, 0);
        ud_ext *x = te;
        for (;;) {
            if (__builtin_expect(next(&file, &t, &len) == 0, 0))
                return 0;
            (*n)++;
        }
    } catch (int e) {
        return e;
    }
}
