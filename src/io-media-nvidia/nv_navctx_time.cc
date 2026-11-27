/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf();
    NvHmsf(const NvHmsf &o);
    NvHmsf &operator=(const NvHmsf &o) { memcpy(this, &o, 4); return *this; }
    bool operator!=(const NvHmsf &o) const;
    bool operator>(const NvHmsf &o) const;
    NvHmsf operator+(const NvHmsf &o) const;
};

struct gi_obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int f44();
};

struct gi_trk {
    unsigned char flags;
    char pad1[3];
    unsigned short mask;
    unsigned char b6;
    unsigned char pg;
    unsigned short count;
    char pad10[2];
};

struct gi_pent {
    unsigned short x;
    unsigned char y;
    unsigned char z;
};

struct gi_pg {
    unsigned int cnt;
    union {
        unsigned short num;
        gi_pent *ent;
    };
};

struct gi_rec {
    signed char flags;
    char pad1[7];
    unsigned char n;
    unsigned char v;
};

struct gi_sub {
    int x0;
};

struct gi_tl {
    char pad0[40];
    int x40;
};

struct gi_ctx {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gi_obj *obj();

    char pad4[76];
    gi_trk trk[99];
    char pad4f4[0xd78 - 0x4f4];
    gi_pg pg[16];
    char paddf8[0x8cf0 - 0xdf8];
    gi_sub s8cf0;
    char pad8cf4[0x15300 - 0x8cf4];
    int x15300;

    int trk_pos(unsigned int n, unsigned int m, unsigned int *pp, unsigned int *px, unsigned int *py) __asm__("FUN_08201c60");
    int lookup(int a, int b, unsigned int *pa, unsigned int *pb, gi_rec **pr) __asm__("FUN_08201da0");
    int time_get(const NvHmsf &t, unsigned int *pi, NvHmsf *out) __asm__("FUN_08201e60");

    unsigned int trk_len(unsigned int n) __asm__("FUN_082032c0");

    bool has(unsigned int n, unsigned int m)
    {
        if (n == 0 || n > trk[0].count)
            return false;
        unsigned int len = trk_len(n);
        if (m == 0 || m > len)
            return false;
        return true;
    }
    int use_a(int n) __asm__("FUN_081ff520");
    int use_b(int n) __asm__("FUN_081ff2c0");
    int mask_of(int v) __asm__("FUN_08203920");
    char *cur() __asm__("FUN_08202be0");
    gi_sub *tl() __asm__("FUN_08202d20");
    gi_tl *tl_info() __asm__("FUN_08202c00");
};

int gi_s8cf0_test(gi_sub *s, int a, int b, gi_rec **p, gi_rec **q) __asm__("FUN_0826e660");
int gi_sel(char *p, int a) __asm__("FUN_08269980");
int gi_mode2(int v) __asm__("FUN_08205b00");
int gi_first(int v) __asm__("FUN_08260bc0");
const NvHmsf *gi_tl_end(gi_sub *s) __asm__("FUN_0826a880");
const NvHmsf *gi_tl_dur(gi_sub *s, unsigned int i) __asm__("FUN_0826a8a0");
int gi_tl_next(gi_sub *s, unsigned int i, int d, unsigned int *pn) __asm__("FUN_0826aee0");
unsigned int gi_tl_count(gi_sub *s) __asm__("FUN_0826a7c0");
int gi_tl_flag(gi_sub *s, unsigned int i) __asm__("FUN_0826a8c0");

int gi_ctx::time_get(const NvHmsf &t, unsigned int *pi, NvHmsf *out)
{
    int k = gi_first(gi_mode2(obj()->f44()));
    if (__builtin_expect(gi_sel(cur() + 72, k) != 0, 0))
        return 0x8000002c;
    if (__builtin_expect(t > *gi_tl_end(tl()), 0))
        return 0x80000033;
    NvHmsf acc;
    unsigned int i = 1;
    for (;;) {
        NvHmsf sum = acc + *gi_tl_dur(tl(), i);
        if (sum > t)
            break;
        acc = sum;
        unsigned int next;
        if (__builtin_expect(gi_tl_next(tl(), i, 1, &next) == 0, 0))
            return 0x80000043;
        i = next;
    }
    if (__builtin_expect(i > gi_tl_count(tl()), 0))
        return 0x80000033;
    if (gi_tl_flag(tl(), i) && acc != t)
        return 0x8000002c;
    if (__builtin_expect(tl_info()->x40 == 0, 0))
        return 0x8000002c;
    *pi = i;
    *out = acc;
    return 0;
}

__asm__(".set _ZN6NvHmsfC1Ev, FUN_08112da0\n"
        ".set _ZNK6NvHmsfgtERKS_, FUN_08113060\n"
        ".set _ZNK6NvHmsfneERKS_, FUN_08113000\n"
        ".set _ZNK6NvHmsfplERKS_, FUN_081131e0");
