/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf();
    NvHmsf &operator=(const NvHmsf &o) { memcpy(this, &o, 4); return *this; }
    bool operator>(const NvHmsf &o) const;
    bool operator<=(const NvHmsf &o) const;
    NvHmsf operator+(const NvHmsf &o) const;
    NvHmsf operator-(const NvHmsf &o) const;
    unsigned int Seconds() const;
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
    virtual int f32();
    virtual void v9();
    virtual int f40();
};

struct gi_tmap {
    char pad0[12];
    unsigned char unit;
    char pad13;
    unsigned short count;
    int sector(int n) __asm__("FUN_08268260");
};

struct gi_cells {
    int at(int n) __asm__("FUN_0826db80");
    int step(int dir, unsigned int n) __asm__("FUN_0826dbe0");
};

struct gi_pgc;

struct gi_ctx {
    virtual void v0();
    virtual void v1();
    virtual gi_obj *obj();

    char pad4[0x205c - 4];
    gi_tmap tmap;
    char pad206c[0x8760 - 0x206c];
    gi_cells cells;
    char pad8761[0x8784 - 0x8761];
    NvHmsf cell_time;
    char pad8788[0x1574c - 0x8788];
    int attr;

    int time_get(const NvHmsf &t, unsigned int *pi, NvHmsf *out) __asm__("FUN_08201e60");
    int time_seek(const NvHmsf &t, int *cell, int *lbn) __asm__("FUN_08202020");
    int stream() __asm__("FUN_08202de0");
    gi_pgc *pgc() __asm__("FUN_08202d40");
    int cur_cell() __asm__("FUN_08203780");
    int check(int *p) __asm__("FUN_08200d00");
    int apply(int *p) __asm__("FUN_08200f80");

    int set_attr2(int a);
};

int gi_map(int v) __asm__("FUN_08205e00");
int gi_attr_set(int a, int b, int c, int d, int *e) __asm__("FUN_08207440");
int gi_pgc_lbn(gi_pgc *p, int n) __asm__("FUN_0826acc0");

inline int gi_ctx::set_attr2(int a)
{
    int r = gi_attr_set(obj()->f32(), gi_map(obj()->f40()), stream(), a, &attr);
    if (r)
        return r;
    r = check(&attr);
    if (r)
        return r;
    r = apply(&attr);
    if (r)
        return r;
    return 0;
}

int gi_ctx::time_seek(const NvHmsf &t, int *cell, int *lbn)
{
    NvHmsf acc;
    unsigned int i;
    int r = time_get(t, &i, &acc);
    if (r)
        return r;
    gi_tmap *m = &tmap;
    if (__builtin_expect(m->unit == 0, 0))
        return 0x8000002c;
    unsigned int n = t.Seconds() / m->unit;
    unsigned int c;
    if (n == 0) {
        c = 1;
        *lbn = gi_pgc_lbn(pgc(), 1);
    } else if (n >= m->count) {
        *lbn = m->sector(m->count - 1);
        r = set_attr2(*lbn);
        if (r)
            return r;
        *cell = cur_cell();
        return 0;
    } else {
        *lbn = m->sector(n - 1);
        r = set_attr2(*lbn);
        if (r)
            return r;
        c = cur_cell();
        if (c < i)
            *lbn = m->sector(n);
    }
    if (c < i) {
        r = set_attr2(*lbn);
        if (r)
            return r;
        NvHmsf sum = acc + cell_time;
        while (sum > t) {
            unsigned int n2 = (sum - t).Seconds() * 2;
            int s = cells.step(-1, n2);
            if (s == 0 && (s = cells.at(21)) == 0)
                break;
            *lbn += s;
            r = set_attr2(*lbn);
            if (r)
                return r;
            sum = acc + cell_time;
        }
    } else {
        r = set_attr2(*lbn);
        if (r)
            return r;
        NvHmsf sum = acc + cell_time;
        while (sum <= t) {
            unsigned int n2 = (t - sum).Seconds() * 2;
            int s = cells.step(1, n2);
            if (s == 0 && (s = cells.at(20)) == 0)
                goto done;
            *lbn += s;
            r = set_attr2(*lbn);
            if (r)
                return r;
            sum = acc + cell_time;
        }
        if (sum > t) {
            int s = cells.at(21);
            if (s) {
                *lbn += s;
                r = set_attr2(*lbn);
                if (r)
                    return r;
            }
        }
    }
done:
    *cell = cur_cell();
    return 0;
}

__asm__(".set _ZN6NvHmsfC1Ev, FUN_08112da0\n"
        ".set _ZNK6NvHmsfgtERKS_, FUN_08113060\n"
        ".set _ZNK6NvHmsfleERKS_, FUN_08113180\n"
        ".set _ZNK6NvHmsfplERKS_, FUN_081131e0\n"
        ".set _ZNK6NvHmsfmiERKS_, FUN_081132e0\n"
        ".set _ZNK6NvHmsf7SecondsEv, FUN_08113440");
